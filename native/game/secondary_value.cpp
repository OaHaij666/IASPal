#include "secondary_value.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <new>
#include <stdexcept>
#include <string>
#include <unordered_map>

namespace ias::game::secondary {
namespace detail {

// Index entries refer into the record's insertion-ordered fields so a read
// only has one contiguous probe chain. Named particle slots dominate this
// work, and most of their keys fit into two overlapping 32-bit loads.
static std::uint64_t fieldHash(Value key) noexcept {
    std::uint64_t bits;
    if (key.isString()) {
        const auto text = key.string();
        const auto size = text.size();
        const auto *const bytes = text.data();
        if (size > 8) {
            bits = std::hash<std::string_view>{}(text);
        } else if (size >= 4) {
            std::uint32_t first, last;
            std::memcpy(&first, bytes, 4);
            std::memcpy(&last, bytes + size - 4, 4);
            bits = (std::uint64_t{first} << 32) | last;
        } else {
            bits = 0;
            for (std::size_t i = 0; i < size; ++i)
                bits = (bits << 8) | static_cast<unsigned char>(bytes[i]);
        }
        bits ^= (size + 1) * 0x9e3779b97f4a7c15ULL;
    } else {
        bits = ValueHash{}(key);
    }
    bits ^= bits >> 29;
    bits *= 0x9e3779b97f4a7c15ULL;
    return bits ^ (bits >> 32);
}

struct Table::FieldIndex {
    struct Slot {
        std::uint64_t hash = 0;
        std::size_t row = 0;
    };
    static constexpr std::size_t maxLinearFields = 8;
    std::vector<Slot> slots;

    std::size_t find(Value key, const std::vector<Entry> &fields) const {
        const auto hash = fieldHash(key);
        const auto mask = slots.size() - 1;
        auto i = static_cast<std::size_t>(hash) & mask;
        while (const auto index = slots[i].row) {
            if (slots[i].hash == hash && fields[index - 1].key == key)
                return index - 1;
            i = (i + 1) & mask;
        }
        return fields.size();
    }

    bool fits(std::size_t fieldCount) const noexcept { return fieldCount <= slots.size() / 2; }

    void insert(Value key, std::size_t index) {
        const auto hash = fieldHash(key);
        const auto mask = slots.size() - 1;
        auto i = static_cast<std::size_t>(hash) & mask;
        while (slots[i].row)
            i = (i + 1) & mask;
        slots[i] = {hash, index + 1};
    }

    void build(const std::vector<Entry> &fields) {
        std::size_t size = 2 * maxLinearFields;
        while (size / 2 < fields.size())
            size *= 2;
        slots.assign(size, Slot{});
        for (std::size_t i = 0; i < fields.size(); ++i)
            if (!fields[i].key.isNil())
                insert(fields[i].key, i);
    }
};

Table::Table() = default;
Table::~Table() = default;

struct Function {
    Context::Body body;
    std::vector<Cell *> captures;
    Function *next = nullptr;
    bool marked = false;
};

struct Text {
    std::string bytes;
    mutable bool marked = false;
};

// Recycle the small records used for per-update scratch data. The payload
// is destroyed immediately, so native attachments and large arrays retire
// with the old record even when its storage can satisfy a later allocation.
template <typename T, std::size_t Limit>
class Slots {
  public:
    ~Slots() {
        while (auto *slot = first_) {
            first_ = slot->next;
            ::operator delete(slot);
        }
    }

    T *construct() {
        if (!first_)
            return new T;
        auto *slot = first_;
        first_ = slot->next;
        --size_;
        return new (slot) T;
    }

    void destroy(T *object) noexcept {
        if (size_ == Limit) {
            delete object;
            return;
        }
        object->~T();
        first_ = new (object) Available{first_};
        ++size_;
    }

  private:
    struct Available { Available *next; };
    static_assert(sizeof(T) >= sizeof(Available) && alignof(T) >= alignof(Available));
    Available *first_ = nullptr;
    std::size_t size_ = 0;
};

std::size_t Table::find(Value key) const {
    if (indices)
        return indices->find(key, fields);
    const auto found = std::find_if(fields.begin(), fields.end(), [key](const auto &row) {
        return row.key == key;
    });
    return static_cast<std::size_t>(found - fields.begin());
}

Value Table::raw(Value key) const {
    const auto index = key.arrayIndex();
    if (index && index <= size)
        return at(index - 1);
    return field(key);
}

Value Table::field(Value key) const {
    if (const auto i = find(key); i < fields.size())
        return fields[i].value;
    return {};
}

void Table::resize(std::size_t count) {
    if (count > inlineCapacity)
        extra.resize(count - inlineCapacity);
    size = count;
}

void Table::reindex() {
    if (fields.size() <= FieldIndex::maxLinearFields) {
        indices.reset();
        return;
    }
    try {
        if (!indices)
            indices = std::make_unique<FieldIndex>();
        indices->build(fields);
    } catch (...) {
        indices.reset();
        throw;
    }
}

void Table::insert(Value key, Value value) {
    if (const auto i = find(key); i < fields.size()) {
        fields[i].value = value;
        staleFields |= value.isNil();
    } else if (!value.isNil()) {
        fields.push_back({key, value});
        if (indices && indices->fits(fields.size()))
            indices->insert(key, fields.size() - 1);
        else if (fields.size() > FieldIndex::maxLinearFields)
            reindex();
    }
}

void Table::assign(Value key, Value value) {
    const auto index = key.arrayIndex();
    if (index && index <= size) {
        at(index - 1) = value;
    } else if (index && index <= std::max<std::size_t>(inlineCapacity, size * 2) && !value.isNil()) {
        // Sparse numerical fields can come into range as the sequence grows.
        // Transfer these without leaving a second entry for the same key.
        const auto prior = size;
        resize(index);
        bool relocated = false;
        for (auto &row : fields) {
            const auto number = row.key.arrayIndex();
            if (number > prior && number <= index) {
                at(number - 1) = row.value;
                row = {};
                relocated = true;
            }
        }
        at(index - 1) = value;
        if (relocated) {
            staleFields = true;
            if (indices)
                reindex();
        }
    } else {
        insert(key, value);
    }
    if (index == 0)
        return;
    if (!value.isNil() && index == border + 1) {
        do {
            ++border;
        } while (!raw(border + 1).isNil());
    } else if (value.isNil() && index <= border) {
        border = index - 1;
    }
}

void Table::compact() {
    if (!staleFields)
        return;
    staleFields = false;
    const auto end = std::remove_if(fields.begin(), fields.end(), [](const auto &row) {
        return row.value.isNil();
    });
    if (end != fields.end()) {
        fields.erase(end, fields.end());
        reindex();
    }
}

} // namespace detail

struct Context::Storage {
    detail::Table *tables = nullptr;
    detail::Function *functions = nullptr;
    Cell *cells = nullptr;
    std::unordered_map<Value, Value, ValueHash> globals;
    std::unordered_map<std::string_view, std::unique_ptr<detail::Text>> strings;
    detail::Slots<detail::Table, 16384> tableSlots;
    detail::Slots<Cell, 8192> cellSlots;
    std::vector<Value> gray;
    std::vector<detail::Table *> weak;
    std::size_t allocations = 0;
    std::size_t threshold = 8192;
};

void badNumber() {
    throw std::runtime_error("Expected a numeric secondary-motion value");
}

void badRecord() {
    throw std::runtime_error("Expected a secondary-motion record");
}

std::string_view Value::string() const {
    if (type_ == Type::String)
        return {data_.string, size_};
    if (type_ == Type::Text)
        return data_.text->bytes;
    throw std::runtime_error("Expected a secondary-motion string");
}

bool operator==(Value a, Value b) noexcept {
    if (a.type_ != b.type_)
        return a.isString() && b.isString() && a.string() == b.string();
    switch (a.type_) {
    case Value::Type::Nil:
        return true;
    case Value::Type::Boolean:
    case Value::Type::Number:
        return a.data_.number == b.data_.number;
    case Value::Type::String:
        return a.size_ == b.size_ &&
               (a.size_ == 0 || a.data_.string == b.data_.string ||
                std::memcmp(a.data_.string, b.data_.string, a.size_) == 0);
    case Value::Type::Text:
        return a.data_.text == b.data_.text || a.string() == b.string();
    case Value::Type::Table:
        return a.data_.table == b.data_.table;
    case Value::Type::Function:
        return a.data_.function == b.data_.function;
    }
    return false;
}

bool operator<(Value a, Value b) {
    if (a.isNumber() && b.isNumber())
        return a.data_.number < b.data_.number;
    if (a.isString() && b.isString())
        return a.string() < b.string();
    throw std::runtime_error("Invalid ordering of secondary-motion values");
}

bool operator<=(Value a, Value b) {
    if (a.isNumber() && b.isNumber())
        return a.data_.number <= b.data_.number;
    if (a.isString() && b.isString())
        return a.string() <= b.string();
    throw std::runtime_error("Invalid ordering of secondary-motion values");
}

std::size_t ValueHash::operator()(Value value) const noexcept {
    switch (value.type_) {
    case Value::Type::Nil:
        return 0;
    case Value::Type::Boolean:
        return value.data_.number != 0 ? 1 : 2;
    case Value::Type::Number:
        return std::hash<double>{}(value.data_.number);
    case Value::Type::String:
    case Value::Type::Text:
        return std::hash<std::string_view>{}(value.string());
    case Value::Type::Table:
        return std::hash<detail::Table *>{}(value.data_.table);
    case Value::Type::Function:
        return std::hash<detail::Function *>{}(value.data_.function);
    }
    return 0;
}

Row::Row(std::initializer_list<Value> values) {
    for (auto value : values)
        append(value);
}

Value Row::operator[](std::size_t index) const noexcept {
    if (index >= size_)
        return {};
    return index < inlineCapacity ? values_[index] : extra_[index - inlineCapacity];
}

void Row::append(Value value) {
    if (size_ < inlineCapacity)
        values_[size_] = value;
    else
        extra_.push_back(value);
    ++size_;
}

void Row::append(const Row &values) {
    const auto count = values.size();
    for (std::size_t i = 0; i < count; ++i)
        append(values[i]);
}

Context::Context() : storage_(std::make_unique<Storage>()) {}

Context::~Context() {
    while (auto *table = storage_->tables) {
        storage_->tables = table->next;
        delete table;
    }
    while (auto *function = storage_->functions) {
        storage_->functions = function->next;
        delete function;
    }
    while (auto *cell = storage_->cells) {
        storage_->cells = cell->next_;
        delete cell;
    }
}

Value Context::table(const Row &array) {
    auto *record = storage_->tableSlots.construct();
    try {
        record->resize(array.size());
    } catch (...) {
        storage_->tableSlots.destroy(record);
        throw;
    }
    for (std::size_t i = 0; i != array.size(); ++i) {
        const auto value = array[i];
        record->at(i) = value;
        if (!value.isNil())
            record->border = i + 1;
    }
    record->next = storage_->tables;
    storage_->tables = record;
    ++storage_->allocations;
    return Value(storage_->tables);
}

Value Context::text(std::string_view string) {
    if (const auto found = storage_->strings.find(string); found != storage_->strings.end())
        return Value(found->second.get());
    auto text = std::make_unique<detail::Text>();
    text->bytes.assign(string);
    const auto *address = text.get();
    storage_->strings.emplace(address->bytes, std::move(text));
    ++storage_->allocations;
    return Value(address);
}

Value Context::lookupPrototype(Value record, Value key) const {
    for (unsigned depth = 0; depth < 128; ++depth) {
        record = rawGet(record.data_.table->meta, "__index");
        if (record.isNil())
            return {};
        const auto value = rawGet(record, key);
        if (!value.isNil() || record.data_.table->meta.isNil())
            return value;
    }
    throw std::runtime_error("Cyclic secondary-motion record lookup");
}

void Context::assign(Value record, Value key, Value value) {
    if (key.isNil() || (key.isNumber() && std::isnan(key.data_.number)))
        throw std::runtime_error("Invalid secondary-motion record key");
    record.data_.table->assign(key, value);
}

std::size_t Context::length(Value value) const {
    if (value.isTable())
        return value.data_.table->border;
    if (value.type_ == Value::Type::String)
        return value.size_;
    if (value.type_ == Value::Type::Text)
        return value.data_.text->bytes.size();
    throw std::runtime_error("Expected a secondary-motion record or string for length");
}

std::vector<std::pair<Value, Value>> Context::pairs(Value value) const {
    if (!value.isTable())
        throw std::runtime_error("Expected a secondary-motion record for iteration");
    const auto &record = *value.data_.table;
    std::vector<std::pair<Value, Value>> result;
    result.reserve(record.size + record.fields.size());
    for (std::size_t i = 0; i < record.size; ++i) {
        if (!record.at(i).isNil())
            result.emplace_back(i + 1, record.at(i));
    }
    for (const auto &row : record.fields) {
        if (!row.value.isNil())
            result.emplace_back(row.key, row.value);
    }
    return result;
}

Row Context::next(Value value, Value previous) const {
    if (!value.isTable())
        throw std::runtime_error("Expected a secondary-motion record for iteration");
    const auto &record = *value.data_.table;
    const auto index = previous.arrayIndex();
    if (previous.isNil() || (index && index <= record.size)) {
        for (std::size_t i = index; i < record.size; ++i) {
            if (!record.at(i).isNil())
                return {i + 1, record.at(i)};
        }
        previous = {};
    }
    const auto start = previous.isNil() ? 0 : record.find(previous) + 1;
    for (std::size_t i = start; i < record.fields.size(); ++i) {
        const auto &row = record.fields[i];
        if (!row.value.isNil())
            return {row.key, row.value};
    }
    return {};
}

void Context::setMeta(Value record, Value meta) {
    if (!record.isTable() || (!meta.isTable() && !meta.isNil()))
        throw std::runtime_error("Invalid secondary-motion record prototype");
    record.data_.table->meta = meta;
}

Value Context::meta(Value record) const {
    if (!record.isTable())
        throw std::runtime_error("Expected a secondary-motion record");
    return record.data_.table->meta;
}

std::shared_ptr<void> &Context::attachment(Value record) {
    if (!record.isTable())
        throw std::runtime_error("Expected a secondary-motion record for native cache");
    auto &data = record.data_.table->attachment;
    if (!data)
        data = std::make_unique<std::shared_ptr<void>>();
    return *data;
}

Cell *Context::cell(Value initial) {
    auto *cell = storage_->cellSlots.construct();
    cell->value = initial;
    cell->next_ = storage_->cells;
    storage_->cells = cell;
    ++storage_->allocations;
    return cell;
}

Value Context::function(Body body, std::initializer_list<Cell *> captures) {
    return function(std::move(body), std::vector<Cell *>(captures));
}

Value Context::function(Body body, std::vector<Cell *> captures) {
    storage_->functions = new detail::Function{std::move(body), std::move(captures), storage_->functions};
    ++storage_->allocations;
    return Value(storage_->functions);
}

Row Context::invoke(Value function, const Row &args) {
    if (!function.isFunction())
        throw std::runtime_error("Expected a compiled secondary-motion function");
    return function.data_.function->body(*this, args);
}

Value Context::global(std::string_view name) const {
    if (name.size() > UINT32_MAX)
        return {};
    const auto found = storage_->globals.find(Value(name));
    return found == storage_->globals.end() ? Value{} : found->second;
}

void Context::setGlobal(std::string_view name, Value value) {
    storage_->globals.insert_or_assign(text(name), value);
}

void Context::mark(Value value) {
    if (value.isTable() && !value.data_.table->marked) {
        value.data_.table->marked = true;
        storage_->gray.push_back(value);
    } else if (value.isFunction() && !value.data_.function->marked) {
        value.data_.function->marked = true;
        storage_->gray.push_back(value);
    } else if (value.type_ == Value::Type::Text) {
        value.data_.text->marked = true;
    }
}

bool Context::collectionDue() const noexcept {
    return storage_->allocations >= storage_->threshold;
}

void Context::collect(const std::vector<Value> &roots) {
    auto isLive = [](Value value) {
        if (value.isTable())
            return value.data_.table->marked;
        if (value.isFunction())
            return value.data_.function->marked;
        return true;
    };

    for (const auto &entry : storage_->globals) {
        mark(entry.first);
        mark(entry.second);
    }
    for (const auto root : roots)
        mark(root);

    auto &gray = storage_->gray;
    auto &weak = storage_->weak;
    do {
        while (!gray.empty()) {
            const auto value = gray.back();
            gray.pop_back();
            if (value.isFunction()) {
                for (auto *cell : value.data_.function->captures) {
                    if (!cell->marked_) {
                        cell->marked_ = true;
                        mark(cell->value);
                    }
                }
                continue;
            }

            auto &record = *value.data_.table;
            mark(record.meta);
            for (std::size_t i = 0; i < record.size; ++i)
                mark(record.at(i));
            const auto mode = record.meta.isTable() ? rawGet(record.meta, "__mode") : Value{};
            const bool weakKey = mode.isString() && mode.string().find('k') != std::string_view::npos;
            if (weakKey)
                weak.push_back(&record);
            for (const auto &row : record.fields) {
                if (row.value.isNil())
                    continue;
                if (!weakKey || row.key.isString())
                    mark(row.key);
                if (!weakKey || isLive(row.key))
                    mark(row.value);
            }
        }
        // Values of weak-keyed entries are retained only when their keys
        // are reachable through another path. A newly traced value may keep
        // another weak key alive, so repeat until no new nodes are found.
        for (auto *record : weak)
            for (const auto &row : record->fields)
                if (isLive(row.key))
                    mark(row.value);
    } while (!gray.empty());

    for (auto *record : weak) {
        for (auto &row : record->fields) {
            if (!isLive(row.key)) {
                row.value = {};
                record->staleFields = true;
            }
        }
    }
    weak.clear();

    std::size_t retained = 0;
    auto sweep = [&retained](auto **node, auto next, auto marked, auto destroy) {
        while (auto *entry = *node) {
            if (entry->*marked) {
                ++retained;
                entry->*marked = false;
                node = &(entry->*next);
            } else {
                *node = entry->*next;
                destroy(entry);
            }
        }
    };
    for (auto *record = storage_->tables; record; record = record->next)
        if (record->marked)
            record->compact();

    sweep(&storage_->tables, &detail::Table::next, &detail::Table::marked,
          [this](auto *table) { storage_->tableSlots.destroy(table); });
    sweep(&storage_->functions, &detail::Function::next, &detail::Function::marked,
          [](auto *function) { delete function; });
    sweep(&storage_->cells, &Cell::next_, &Cell::marked_,
          [this](auto *cell) { storage_->cellSlots.destroy(cell); });
    for (auto it = storage_->strings.begin(); it != storage_->strings.end();) {
        if (!it->second->marked) {
            it = storage_->strings.erase(it);
        } else {
            it->second->marked = false;
            ++it;
        }
    }
    storage_->allocations = 0;
    storage_->threshold = std::clamp<decltype(retained)>(retained / 2, 8192, 131072);
}

} // namespace ias::game::secondary
