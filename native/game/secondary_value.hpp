#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <initializer_list>
#include <memory>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace ias::game::secondary {

namespace detail {
struct Table;
struct Function;
struct Text;
}

class Context;
[[noreturn]] void badNumber();
[[noreturn]] void badRecord();

class Value {
  public:
    constexpr Value() noexcept = default;
    constexpr Value(bool value) noexcept : type_(Type::Boolean) { data_.number = value; }
    template <typename Number, typename = std::enable_if_t<std::is_arithmetic_v<Number> &&
                                                           !std::is_same_v<Number, bool>>>
    constexpr Value(Number value) noexcept : type_(Type::Number) { data_.number = static_cast<double>(value); }

    // Borrowed static text. Use Context::text for strings with dynamic storage.
    Value(const char *literal) noexcept
        : Value(std::string_view(literal ? literal : "")) {}

    bool isNil() const noexcept { return type_ == Type::Nil; }
    bool isBool() const noexcept { return type_ == Type::Boolean; }
    bool isNumber() const noexcept { return type_ == Type::Number; }
    bool isString() const noexcept { return type_ == Type::String || type_ == Type::Text; }
    bool isTable() const noexcept { return type_ == Type::Table; }
    bool isFunction() const noexcept { return type_ == Type::Function; }
    bool truth() const noexcept { return !isNil() && (!isBool() || data_.number != 0); }
    double number() const {
        if (isNumber())
            return data_.number;
        badNumber();
    }
    std::string_view string() const;

    friend bool operator==(Value a, Value b) noexcept;
    friend bool operator!=(Value a, Value b) noexcept { return !(a == b); }
    friend bool operator<(Value a, Value b);
    friend bool operator<=(Value a, Value b);

  private:
    enum class Type : uint8_t { Nil, Boolean, Number, String, Text, Table, Function };
    union Payload {
        double number;
        const char *string;
        const detail::Text *text;
        detail::Table *table;
        detail::Function *function;
        constexpr Payload() : number(0) {}
    };
    Payload data_{};
    uint32_t size_ = 0;
    Type type_ = Type::Nil;

    explicit Value(detail::Table *table) noexcept : type_(Type::Table) { data_.table = table; }
    explicit Value(detail::Function *function) noexcept : type_(Type::Function) { data_.function = function; }
    explicit Value(const detail::Text *text) noexcept : type_(Type::Text) { data_.text = text; }
    explicit Value(std::string_view string) noexcept : size_(static_cast<uint32_t>(string.size())),
                                                       type_(Type::String) {
        data_.string = string.data();
    }

    std::size_t arrayIndex() const noexcept {
        if (!isNumber() || !(data_.number >= 1 && data_.number <= UINT32_MAX))
            return 0;
        const auto index = static_cast<std::size_t>(data_.number);
        return index == data_.number ? index : 0;
    }

    friend class Context;
    friend struct detail::Table;
    friend struct ValueHash;
};

struct ValueHash {
    std::size_t operator()(Value value) const noexcept;
};

namespace detail {

struct Entry {
    Value key, value;
};

struct Table {
    static constexpr std::size_t inlineCapacity = 8;
    std::array<Value, inlineCapacity> values{};
    std::vector<Value> extra;
    std::vector<Entry> fields;
    // Allocated only for records with enough named fields to need hashing.
    struct FieldIndex;
    std::unique_ptr<FieldIndex> indices;
    Value meta;
    std::unique_ptr<std::shared_ptr<void>> attachment;
    std::size_t size = 0;
    std::size_t border = 0;
    Table *next = nullptr;
    bool marked = false;
    bool staleFields = false;

    Table();
    ~Table();
    Value &at(std::size_t index) noexcept {
        return index < inlineCapacity ? values[index] : extra[index - inlineCapacity];
    }
    Value at(std::size_t index) const noexcept {
        return index < inlineCapacity ? values[index] : extra[index - inlineCapacity];
    }
    Value raw(Value key) const;
    Value field(Value key) const;
    void assign(Value key, Value value);
    void resize(std::size_t size);
    std::size_t find(Value key) const;
    void insert(Value key, Value value);
    void compact();
    void reindex();
};

} // namespace detail

class Row {
  public:
    Row() = default;
    Row(std::initializer_list<Value> values);

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    Value operator[](std::size_t index) const noexcept;
    void append(Value value);
    void append(const Row &values);

  private:
    static constexpr std::size_t inlineCapacity = 8;
    std::array<Value, inlineCapacity> values_{};
    std::vector<Value> extra_;
    std::size_t size_ = 0;
};

struct Cell {
    Value value;

  private:
    bool marked_ = false;
    Cell *next_ = nullptr;
    friend class Context;
};

class Context {
  public:
    using Body = std::function<Row(Context &, const Row &)>;

    Context();
    ~Context();
    Context(const Context &) = delete;
    Context &operator=(const Context &) = delete;

    Value table(const Row &array = {});
    Value text(std::string_view string);
    Value get(Value record, Value key) const {
        const auto value = rawGet(record, key);
        return !value.isNil() || record.data_.table->meta.isNil()
            ? value : lookupPrototype(record, key);
    }
    Value rawGet(Value record, Value key) const {
        if (!record.isTable())
            badRecord();
        auto *table = record.data_.table;
        const auto index = key.arrayIndex();
        return index && index <= table->size ? table->at(index - 1) : table->field(key);
    }
    void set(Value record, Value key, Value value) {
        if (!record.isTable())
            badRecord();
        auto *table = record.data_.table;
        const auto index = key.arrayIndex();
        if (index && index <= table->border && !value.isNil())
            table->at(index - 1) = value;
        else
            assign(record, key, value);
    }
    // A retained prefix may contain optional slots. Its storage is valid
    // until the record is modified or collected.
    const Value *inlinePrefix(Value record, std::size_t count) const noexcept {
        if (!record.isTable() || count > detail::Table::inlineCapacity)
            return nullptr;
        const auto *table = record.data_.table;
        return table->size >= count ? table->values.data() : nullptr;
    }
    template <std::size_t Count>
    void writeNumericPrefix(Value record, const std::array<double, Count> &numbers) {
        static_assert(Count <= detail::Table::inlineCapacity);
        if (!record.isTable())
            badRecord();
        auto *table = record.data_.table;
        if (table->border >= Count) {
            for (std::size_t i = 0; i < Count; ++i)
                table->values[i] = numbers[i];
        } else {
            for (std::size_t i = 0; i < Count; ++i)
                set(record, i + 1, numbers[i]);
        }
    }
    std::size_t length(Value value) const;
    std::vector<std::pair<Value, Value>> pairs(Value record) const;
    Row next(Value record, Value previous = {}) const;
    void setMeta(Value record, Value meta);
    Value meta(Value record) const;
    std::shared_ptr<void> &attachment(Value record);

    Cell *cell(Value initial = {});
    Value function(Body body, std::initializer_list<Cell *> captures = {});
    Value function(Body body, std::vector<Cell *> captures);
    Row invoke(Value function, const Row &args = {});
    Value global(std::string_view name) const;
    Value getGlobal(std::string_view name) const { return global(name); }
    void setGlobal(std::string_view name, Value value);

    // At safe boundaries between updates, native callers supply the live
    // profile values. Compiled functions root their captured cells.
    bool collectionDue() const noexcept;
    void collect(const std::vector<Value> &roots = {});

  private:
    struct Storage;
    std::unique_ptr<Storage> storage_;
    Value lookupPrototype(Value record, Value key) const;
    void assign(Value record, Value key, Value value);
    void mark(Value value);
};

} // namespace ias::game::secondary
