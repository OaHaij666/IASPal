#pragma once

#include "../solver.h"

#include <array>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace RC::Unreal {
class UObject;
class UStruct;
class FProperty;
}

namespace iaspal::game {

using Object = RC::Unreal::UObject;

std::wstring widen(std::string_view text);
std::string narrow(std::wstring_view text);
bool on_game_thread();

// Use for an object held across ticks, loads, world transitions or GC.
class WeakObject {
public:
    WeakObject() = default;
    Object* get() const noexcept;

private:
    explicit WeakObject(Object* object);
    struct State;
    std::shared_ptr<const State> state_;
    friend class Engine;
};

class Name {
public:
    Name() = default;

private:
    explicit Name(std::wstring_view name);
    struct State;
    std::shared_ptr<const State> state_;
    friend class Engine;
    friend class Args;
};

// Borrowed fields of a live object or one ProcessEvent argument buffer.
// Throw std::runtime_error on a missing field or an incompatible UE type.
class Args {
public:
    bool has(std::wstring_view name) const;
    Args member(std::wstring_view name) const;

    template<class R>
    R get(std::wstring_view name) const {
        if constexpr (std::is_same_v<R, Object*>) {
            return read_object(name);
        } else if constexpr (std::is_same_v<R, bool>) {
            return read_bool(name);
        } else if constexpr (std::is_integral_v<R>) {
            auto value = read_integer(name);
            if constexpr (std::is_unsigned_v<R>) {
                if (value < 0 || static_cast<std::uint64_t>(value) > std::numeric_limits<R>::max())
                    throw std::runtime_error("Unreal integer does not fit the requested type");
            } else if (value < std::numeric_limits<R>::min() || value > std::numeric_limits<R>::max()) {
                throw std::runtime_error("Unreal integer does not fit the requested type");
            }
            return static_cast<R>(value);
        } else if constexpr (std::is_floating_point_v<R>) {
            return static_cast<R>(read_number(name));
        } else if constexpr (std::is_same_v<R, std::wstring>) {
            return read_string(name);
        } else if constexpr (std::is_same_v<R, std::vector<Object*>>) {
            return read_objects(name);
        } else if constexpr (std::is_same_v<R, ias::Vec>) {
            auto field = member(name);
            return {field.get<double>(L"X"), field.get<double>(L"Y"), field.get<double>(L"Z")};
        } else if constexpr (std::is_same_v<R, ias::Quat>) {
            auto field = member(name);
            return {field.get<double>(L"X"), field.get<double>(L"Y"), field.get<double>(L"Z"), field.get<double>(L"W")};
        } else if constexpr (std::is_same_v<R, ias::Pose>) {
            auto field = member(name);
            return {field.get<ias::Vec>(L"Translation"), field.get<ias::Quat>(L"Rotation")};
        } else if constexpr (std::is_same_v<R, std::array<double, 2>>) {
            auto field = member(name);
            return {field.get<double>(L"X"), field.get<double>(L"Y")};
        } else if constexpr (std::is_same_v<R, std::array<double, 4>>) {
            auto field = member(name);
            return {field.get<double>(L"R"), field.get<double>(L"G"), field.get<double>(L"B"), field.get<double>(L"A")};
        } else {
            static_assert(!std::is_same_v<R, R>, "Unsupported Unreal property type");
        }
    }

    void set(std::wstring_view name, Object* value) const;
    void set(std::wstring_view name, std::nullptr_t) const { set(name, static_cast<Object*>(nullptr)); }
    void set(std::wstring_view name, bool value) const;
    void set(std::wstring_view name, double value) const;
    void set(std::wstring_view name, std::wstring_view value) const;
    void set(std::wstring_view name, const wchar_t* value) const { set(name, std::wstring_view(value)); }
    void set(std::wstring_view name, const Name& value) const;
    void set_asset(std::wstring_view name, std::wstring_view path) const;
    void set(std::wstring_view name, ias::Vec value) const;
    void set(std::wstring_view name, ias::Quat value) const;
    void set(std::wstring_view name, ias::Pose value) const;
    void set(std::wstring_view name, const std::array<double, 2>& value) const;
    void set(std::wstring_view name, const std::array<double, 4>& value) const;

    template<class T, std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<T, bool>, int> = 0>
    void set(std::wstring_view name, T value) const {
        if constexpr (std::is_unsigned_v<T> && sizeof(T) >= sizeof(std::int64_t)) {
            if (value > static_cast<T>(std::numeric_limits<std::int64_t>::max()))
                throw std::runtime_error("Integer outside supported Unreal argument range");
        }
        write_integer(name, static_cast<std::int64_t>(value));
    }

private:
    struct Field {
        RC::Unreal::FProperty* property;
        void* value;
    };

    Args(void* data, RC::Unreal::UStruct* type, bool parameters = false)
        : data_(data), type_(type), parameters_(parameters) {}

    Field field(std::wstring_view name, bool required = true) const;
    Object* read_object(std::wstring_view name) const;
    std::vector<Object*> read_objects(std::wstring_view name) const;
    bool read_bool(std::wstring_view name) const;
    std::int64_t read_integer(std::wstring_view name) const;
    double read_number(std::wstring_view name) const;
    std::wstring read_string(std::wstring_view name) const;
    void write_integer(std::wstring_view name, std::int64_t value) const;

    void* data_;
    RC::Unreal::UStruct* type_;
    bool parameters_;
    friend class Engine;
};

// Reflection and object construction are game-thread operations.
// A raw Object* is for immediate use; store WeakObject when preserving it.
class Engine {
public:
    using Args = iaspal::game::Args;

    Object* find(std::wstring_view path) const;
    Object* find_first(std::wstring_view class_name) const;
    std::vector<Object*> find_all(std::wstring_view class_name) const;
    Object* load(std::wstring_view path) const;
    bool valid(Object* object) const;
    bool is_a(Object* object, std::wstring_view class_path) const;
    bool is_a(Object* object, Object* type) const;
    std::wstring name(Object* object) const;
    std::wstring full_name(Object* object) const;
    Object* construct(Object* type, Object* outer) const;
    WeakObject weak(Object* object) const { return WeakObject(object); }
    Name key(std::wstring_view value) const { return Name(value); }
    bool has_function(Object* object, std::wstring_view method) const;
    Args properties(Object* object) const;

    template<class R>
    R get(Object* object, std::wstring_view property) const {
        return properties(object).get<R>(property);
    }

    template<class T>
    void set(Object* object, std::wstring_view property, T&& value) const {
        properties(object).set(property, std::forward<T>(value));
    }

    template<class R = void, class Populate, std::enable_if_t<std::is_invocable_v<Populate&, Args&>, int> = 0>
    R call(Object* object, std::wstring_view method, Populate&& populate,
           std::wstring_view output = L"ReturnValue") const {
        if constexpr (std::is_void_v<R>) {
            auto before = [&populate](Args& args) { std::invoke(populate, args); };
            invoke(object, method, std::addressof(before), apply<decltype(before)>, nullptr, nullptr);
        } else {
            std::optional<R> result;
            auto before = [&populate](Args& args) { std::invoke(populate, args); };
            auto after = [&result, output](Args& args) { result.emplace(args.get<R>(output)); };
            invoke(object, method, std::addressof(before), apply<decltype(before)>,
                   std::addressof(after), apply<decltype(after)>);
            return std::move(result.value());
        }
    }

    template<class R = void>
    R call(Object* object, std::wstring_view method) const {
        return call<R>(object, method, [](Args&) {});
    }

private:
    template<class Func>
    static void apply(void* context, Args& args) {
        (*static_cast<Func*>(context))(args);
    }

    using Callback = void (*)(void*, Args&);
    void invoke(Object*, std::wstring_view, void*, Callback, void*, Callback) const;
};

}
