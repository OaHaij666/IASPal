#include "engine.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <Unreal/Core/Containers/ScriptArray.hpp>
#include <Unreal/Core/HAL/Platform.hpp>
#include <Unreal/CoreUObject/UObject/Class.hpp>
#include <Unreal/CoreUObject/UObject/FStrProperty.hpp>
#include <Unreal/CoreUObject/UObject/UnrealType.hpp>
#include <Unreal/FString.hpp>
#include <Unreal/FText.hpp>
#include <Unreal/FSoftObjectPath.hpp>
#include <Unreal/FWeakObjectPtr.hpp>
#include <Unreal/Property/FEnumProperty.hpp>
#include <Unreal/Property/FTextProperty.hpp>
#include <Unreal/SoftObjectPtr.hpp>
#include <Unreal/UObject.hpp>
#include <Unreal/UObjectGlobals.hpp>
#include <Unreal/UnrealInitializer.hpp>

#include <Windows.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <map>
#include <new>
#include <unordered_map>

namespace iaspal::game {
namespace {

using namespace RC::Unreal;

int utf_length(std::size_t length) {
    if (length > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::runtime_error("Unreal string is too long");
    return static_cast<int>(length);
}

[[noreturn]] void error(std::string_view message, std::wstring_view name) {
    throw std::runtime_error(std::string(message) + " " + narrow(name));
}

void check_game_thread() {
    if (!on_game_thread()) throw std::runtime_error("IASPal reflection requires the game thread");
}

template<class T>
T* checked_property(FProperty* property, std::wstring_view name) {
    auto* typed = CastField<T>(property);
    if (!typed) error("Incompatible Unreal property", name);
    return typed;
}

FNumericProperty* numeric_property(FProperty* property, std::wstring_view name) {
    if (auto* enumeration = CastField<FEnumProperty>(property)) return enumeration->GetUnderlyingProperty();
    return checked_property<FNumericProperty>(property, name);
}

bool unsigned_property(FNumericProperty* property) {
    constexpr auto mask = CASTCLASS_FByteProperty | CASTCLASS_FUInt16Property |
                          CASTCLASS_FUInt32Property | CASTCLASS_FUInt64Property;
    return (property->GetClass().GetClassCastFlags() & mask) != 0;
}

struct ReflectedField {
    FProperty* property;
    int offset;
};

struct Layout {
    explicit Layout(UStruct* type) : owner(type) {
        for (auto* property : TFieldRange<FProperty>(type, EFieldIterationFlags::IncludeSuper | EFieldIterationFlags::IncludeDeprecated)) {
            fields.try_emplace(property->GetName(), ReflectedField{property, property->GetOffset_ForInternal()});
        }
    }

    FWeakObjectPtr owner;
    std::map<std::wstring, ReflectedField, std::less<>> fields;
};

struct Method {
    FWeakObjectPtr owner;
    FWeakObjectPtr object;
    std::vector<FProperty*> params;
    std::size_t size = 0;
    std::size_t alignment = alignof(std::max_align_t);
};

const Layout& layout_for(UStruct* type) {
    // Name lookup is on the frame path. Cache only layouts whose owner still
    // has the same UE serial, so class reload and address reuse cannot make a
    // stale FProperty offset look valid.
    static std::unordered_map<UStruct*, Layout> layouts;
    auto found = layouts.find(type);
    if (found != layouts.end()) {
        if (found->second.owner.Get() == type) return found->second;
        layouts.erase(found);
    }
    if (layouts.size() >= 512) layouts.clear();
    return layouts.try_emplace(type, type).first->second;
}

std::shared_ptr<const Method> method_for(Object* object, std::wstring_view name) {
    using Methods = std::map<std::wstring, std::shared_ptr<const Method>, std::less<>>;
    static std::unordered_map<UClass*, Methods> classes;
    auto* cls = object->GetClassPrivate();
    if (!cls) return {};
    if (classes.size() >= 256 && classes.find(cls) == classes.end()) classes.clear();
    auto& methods = classes[cls];
    if (auto found = methods.find(name); found != methods.end()) {
        if (found->second->owner.Get() == cls && found->second->object.Get()) return found->second;
        methods.erase(found);
    }
    const std::wstring terminated(name);
    auto* function = object->GetFunctionByNameInChain(terminated.c_str());
    if (!function) return {};

    auto method = std::make_shared<Method>();
    method->owner = cls;
    method->object = function;
    method->size = function->GetParmsSize();
    for (auto* param : TFieldRange<FProperty>(function, EFieldIterationFlags::IncludeDeprecated)) {
        if (!param->HasAnyPropertyFlags(CPF_Parm)) continue;
        const auto offset = param->GetOffset_ForInternal();
        const auto size = param->GetSize();
        const auto alignment = param->GetMinAlignment();
        if (offset < 0 || size <= 0 || static_cast<std::size_t>(offset) + size > method->size ||
            alignment <= 0 || (alignment & (alignment - 1)) != 0)
            error("Invalid Unreal parameter layout for", name);
        method->params.push_back(param);
        method->alignment = std::max(method->alignment, static_cast<std::size_t>(alignment));
    }
    return methods.emplace(terminated, std::move(method)).first->second;
}

// Unreal initializes and destroys each reflected value. This matters for
// FString, FText, arrays, and out parameters with nontrivial UScriptStructs.
class ParameterBuffer {
public:
    explicit ParameterBuffer(const Method& method)
        : method_(method), allocated_(method.size > small_.size() || method.alignment > stack_alignment),
          data_(allocated_ ? ::operator new(method.size, std::align_val_t(method.alignment)) : small_.data()) {
        std::memset(data_, 0, method.size);
    }
    ParameterBuffer(const ParameterBuffer&) = delete;
    ParameterBuffer& operator=(const ParameterBuffer&) = delete;
    ~ParameterBuffer() {
        while (initialized_ != 0) method_.params[--initialized_]->DestroyValue_InContainer(data_);
        if (allocated_) ::operator delete(data_, std::align_val_t(method_.alignment));
    }
    void initialize() {
        for (auto* parameter : method_.params) {
            parameter->InitializeValue_InContainer(data_);
            ++initialized_;
        }
    }
    void* data() const { return data_; }

private:
    static constexpr std::size_t stack_alignment = 64;
    alignas(stack_alignment) std::array<std::byte, 512> small_;
    const Method& method_;
    bool allocated_;
    void* data_;
    std::size_t initialized_ = 0;
};

} // namespace

bool on_game_thread() {
    return RC::Unreal::IsGameThreadInitialized() && RC::Unreal::IsInGameThread();
}

std::wstring widen(std::string_view text) {
    if (text.empty()) return {};
    const int length = utf_length(text.size());
    const int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), length, nullptr, 0);
    if (!count) throw std::runtime_error("Invalid UTF-8 text");
    std::wstring result(count, L'\0');
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), length, result.data(), count))
        throw std::runtime_error("Invalid UTF-8 text");
    return result;
}

std::string narrow(std::wstring_view text) {
    if (text.empty()) return {};
    const int length = utf_length(text.size());
    const int count = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), length, nullptr, 0, nullptr, nullptr);
    if (!count) throw std::runtime_error("Invalid UTF-16 text");
    std::string result(count, '\0');
    if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), length, result.data(), count, nullptr, nullptr))
        throw std::runtime_error("Invalid UTF-16 text");
    return result;
}

struct WeakObject::State {
    explicit State(Object* object) : pointer(object) {}
    FWeakObjectPtr pointer;
};

WeakObject::WeakObject(Object* object) {
    if (object) state_ = std::make_shared<State>(object);
}

Object* WeakObject::get() const noexcept {
    return state_ ? state_->pointer.Get() : nullptr;
}

struct Name::State {
    explicit State(std::wstring_view name) : value(std::wstring(name).c_str(), FNAME_Add) {}
    FName value;
};

Name::Name(std::wstring_view name) : state_(std::make_shared<State>(name)) {}

Args::Field Args::field(std::wstring_view name, bool required) const {
    const auto& layout = layout_for(type_);
    auto found = layout.fields.find(name);
    if (found != layout.fields.end()) {
        auto [property, offset] = found->second;
        if (!parameters_ || property->HasAnyPropertyFlags(CPF_Parm)) {
            if (offset >= 0 && property->GetArrayDim() == 1)
                return {property, static_cast<std::byte*>(data_) + offset};
        }
    }
    if (required) error("Missing or unsupported Unreal field", name);
    return {};
}

bool Args::has(std::wstring_view name) const {
    return field(name, false).property != nullptr;
}

Args Args::member(std::wstring_view name) const {
    auto [property, value] = field(name);
    auto* structure = checked_property<FStructProperty>(property, name);
    UScriptStruct* type = structure->GetStruct();
    if (!type) error("Unresolved Unreal struct type for", name);
    return Args(value, type);
}

Object* Args::read_object(std::wstring_view name) const {
    auto [property, value] = field(name);
    return checked_property<FObjectPropertyBase>(property, name)->GetObjectPropertyValue(value);
}

std::vector<Object*> Args::read_objects(std::wstring_view name) const {
    auto [property, value] = field(name);
    auto* array = static_cast<FScriptArray*>(value);
    auto* inner = checked_property<FArrayProperty>(property, name)->GetInner();
    auto* item = checked_property<FObjectPropertyBase>(inner, name);
    const auto count = array->Num();
    const auto stride = inner->GetElementSize();
    auto* data = static_cast<const std::byte*>(array->GetData());
    if (count < 0 || stride <= 0 || (count > 0 && !data)) error("Invalid Unreal object array", name);

    std::vector<Object*> result;
    result.reserve(count);
    for (int i = 0; i < count; ++i) {
        result.push_back(item->GetObjectPropertyValue(data + std::size_t(i) * stride));
    }
    return result;
}

bool Args::read_bool(std::wstring_view name) const {
    auto [property, value] = field(name);
    return checked_property<FBoolProperty>(property, name)->GetPropertyValue(value);
}

std::int64_t Args::read_integer(std::wstring_view name) const {
    auto [property, value] = field(name);
    auto* number = numeric_property(property, name);
    if (!number || !number->IsInteger()) error("Expected an Unreal integer for", name);
    if (unsigned_property(number)) {
        const auto integer = number->GetUnsignedIntPropertyValue(value);
        if (integer > std::uint64_t(std::numeric_limits<std::int64_t>::max()))
            error("Unreal integer exceeds supported range for", name);
        return static_cast<std::int64_t>(integer);
    }
    return number->GetSignedIntPropertyValue(value);
}

double Args::read_number(std::wstring_view name) const {
    auto [property, value] = field(name);
    auto* number = numeric_property(property, name);
    if (number && number->IsFloatingPoint()) return number->GetFloatingPointPropertyValue(value);
    return static_cast<double>(read_integer(name));
}

std::wstring Args::read_string(std::wstring_view name) const {
    auto [property, value] = field(name);
    if (CastField<FNameProperty>(property)) return static_cast<FName*>(value)->ToString();
    if (CastField<FTextProperty>(property)) return static_cast<FText*>(value)->ToString();
    if (CastField<FStrProperty>(property)) {
        const auto& string = *static_cast<const FString*>(value);
        return string.Len() ? std::wstring(*string, string.Len()) : std::wstring{};
    }
    error("Expected Unreal Name, Text, or String for", name);
}

void Args::set(std::wstring_view name, Object* object) const {
    auto [property, value] = field(name);
    checked_property<FObjectPropertyBase>(property, name)->SetObjectPropertyValue(value, object);
}

void Args::set(std::wstring_view name, bool boolean) const {
    auto [property, value] = field(name);
    checked_property<FBoolProperty>(property, name)->SetPropertyValue(value, boolean);
}

void Args::write_integer(std::wstring_view name, std::int64_t integer) const {
    auto [property, value] = field(name);
    auto* number = numeric_property(property, name);
    if (!number || !number->IsInteger()) error("Expected an Unreal integer for", name);
    const auto bits = number->GetElementSize() * 8;
    if (bits <= 0 || bits > 64) error("Unsupported Unreal integer width for", name);
    if (unsigned_property(number)) {
        if (integer < 0 || (bits < 64 && static_cast<std::uint64_t>(integer) >= (std::uint64_t{1} << bits)))
            error("Integer outside Unreal destination range for", name);
        number->SetIntPropertyValue(value, static_cast<std::uint64_t>(integer));
    } else {
        if (bits < 64) {
            const auto upper_bound = std::int64_t{1} << (bits - 1);
            if (integer < -upper_bound || integer >= upper_bound)
                error("Integer outside Unreal destination range for", name);
        }
        number->SetIntPropertyValue(value, integer);
    }
}

void Args::set(std::wstring_view name, double scalar) const {
    auto [property, value] = field(name);
    auto* number = numeric_property(property, name);
    if (!number || !number->IsFloatingPoint() || !std::isfinite(scalar))
        error("Expected an Unreal floating-point value for", name);
    if (number->GetElementSize() == sizeof(float) && std::abs(scalar) > std::numeric_limits<float>::max())
        error("Number outside Unreal float range for", name);
    number->SetFloatingPointPropertyValue(value, scalar);
}

void Args::set(std::wstring_view name, std::wstring_view text) const {
    auto [property, value] = field(name);
    if (CastField<FNameProperty>(property)) {
        *static_cast<FName*>(value) = FName(std::wstring(text).c_str(), FNAME_Add);
    } else if (CastField<FTextProperty>(property)) {
        static_cast<FText*>(value)->SetString(FString(std::wstring(text)));
    } else if (CastField<FStrProperty>(property)) {
        *static_cast<FString*>(value) = FString(std::wstring(text));
    } else {
        error("Expected Unreal Name, Text, or String for", name);
    }
}

void Args::set(std::wstring_view name, const Name& cached) const {
    auto [property, value] = field(name);
    checked_property<FNameProperty>(property, name);
    *static_cast<FName*>(value) = cached.state_ ? cached.state_->value : FName();
}

void Args::set_asset(std::wstring_view name, std::wstring_view path) const {
    auto [property, value] = field(name);
    auto* storage = checked_property<FSoftObjectProperty>(property, name);
    if (storage->GetElementSize() != FSoftObjectPtr::StaticSize())
        error("Unexpected Unreal soft object size for", name);
    *static_cast<FSoftObjectPtr*>(value) = FSoftObjectPath(FString(std::wstring(path)));
}

void Args::set(std::wstring_view name, ias::Vec vector) const {
    auto inner = member(name);
    inner.set(L"X", vector.x);
    inner.set(L"Y", vector.y);
    inner.set(L"Z", vector.z);
}

void Args::set(std::wstring_view name, ias::Quat quaternion) const {
    auto inner = member(name);
    inner.set(L"X", quaternion.x);
    inner.set(L"Y", quaternion.y);
    inner.set(L"Z", quaternion.z);
    inner.set(L"W", quaternion.w);
}

void Args::set(std::wstring_view name, ias::Pose transform) const {
    auto inner = member(name);
    inner.set(L"Translation", transform.p);
    inner.set(L"Rotation", transform.q);
    inner.set(L"Scale3D", ias::Vec{1.0, 1.0, 1.0});
}

void Args::set(std::wstring_view name, const std::array<double, 2>& value) const {
    auto inner = member(name);
    inner.set(L"X", value[0]);
    inner.set(L"Y", value[1]);
}

void Args::set(std::wstring_view name, const std::array<double, 4>& value) const {
    auto inner = member(name);
    inner.set(L"R", value[0]);
    inner.set(L"G", value[1]);
    inner.set(L"B", value[2]);
    inner.set(L"A", value[3]);
}

Object* Engine::find(std::wstring_view path) const {
    check_game_thread();
    return UObjectGlobals::StaticFindObject<Object*>(nullptr, nullptr, std::wstring(path).c_str());
}

Object* Engine::find_first(std::wstring_view class_name) const {
    check_game_thread();
    return UObjectGlobals::FindFirstOf(class_name);
}

std::vector<Object*> Engine::find_all(std::wstring_view class_name) const {
    check_game_thread();
    std::vector<Object*> objects;
    UObjectGlobals::FindAllOf(class_name, objects);
    return objects;
}

Object* Engine::load(std::wstring_view path) const {
    if (auto* object = find(path); valid(object)) return object;
    auto* library = find(L"/Script/Engine.Default__KismetSystemLibrary");
    // Load through the engine so generated Blueprint classes and loose mod PAKs
    // work even when their assets are absent from the asset registry.
    return call<Object*>(library, L"LoadAsset_Blocking", [&](Args& args) {
        args.set_asset(L"Asset", path);
    });
}

bool Engine::valid(Object* object) const {
    return object && FWeakObjectPtr(object).Get() == object;
}

bool Engine::is_a(Object* object, Object* type) const {
    return valid(object) && valid(type) && type->IsA<UClass>() && object->IsA(static_cast<UClass*>(type));
}

bool Engine::is_a(Object* object, std::wstring_view class_path) const {
    return is_a(object, find(class_path));
}

std::wstring Engine::name(Object* object) const {
    return valid(object) ? object->GetName() : std::wstring{};
}

std::wstring Engine::full_name(Object* object) const {
    return valid(object) ? object->GetFullName() : std::wstring{};
}

Object* Engine::construct(Object* type, Object* outer) const {
    check_game_thread();
    if (!valid(type) || !type->IsA<UClass>() || !valid(outer)) return nullptr;
    FStaticConstructObjectParameters params{static_cast<UClass*>(type), outer};
    params.SetFlags = EObjectFlags::RF_Transient;
    return UObjectGlobals::StaticConstructObject(params);
}

bool Engine::has_function(Object* object, std::wstring_view method) const {
    check_game_thread();
    return valid(object) && method_for(object, method) != nullptr;
}

Args Engine::properties(Object* object) const {
    check_game_thread();
    if (!valid(object)) throw std::runtime_error("Invalid UObject");
    return Args(object, object->GetClassPrivate());
}

void Engine::invoke(Object* object, std::wstring_view method, void* before, Callback make_args,
                    void* after, Callback read_return) const {
    check_game_thread();
    if (!valid(object)) error("Invalid UObject calling", method);
    auto cached = method_for(object, method);
    if (!cached) error("Missing Unreal function", method);
    auto* function = static_cast<UFunction*>(cached->object.Get());
    if (!function) error("Expired Unreal function", method);

    ParameterBuffer parameters(*cached);
    parameters.initialize();
    Args args(parameters.data(), function, true);
    make_args(before, args);
    object->ProcessEvent(function, parameters.data());
    if (read_return) read_return(after, args);
}

} // namespace iaspal::game
