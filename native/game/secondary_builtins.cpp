#include "secondary_builtins.hpp"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>

namespace ias::game::secondary {
namespace {

constexpr double pi = 3.141592653589793238462643383279502884;

std::int64_t integer(Value value) {
    const auto x = value.number();
    constexpr double bound = 9223372036854775808.0;
    if (x < -bound || !(x < bound) || std::trunc(x) != x)
        throw std::runtime_error("expected an integral IAS value");
    return static_cast<std::int64_t>(x);
}

std::string asText(Value value) {
    if (value.isString())
        return std::string(value.string());
    const auto number = value.number();
    if (number >= -9223372036854775808.0 && number < 9223372036854775808.0 &&
        std::trunc(number) == number)
        return std::to_string(static_cast<std::int64_t>(number));
    char buffer[48];
    const int length = std::snprintf(buffer, sizeof(buffer), "%.14g", number);
    if (length < 0 || static_cast<std::size_t>(length) >= sizeof(buffer))
        throw std::runtime_error("could not format IAS numeric value");
    return std::string(buffer, static_cast<std::size_t>(length));
}

Row unpack(Context &ctx, const Row &args) {
    const auto table = args[0];
    const auto first = args[1].isNil() ? 1 : integer(args[1]);
    const auto last = args[2].isNil() ? static_cast<std::int64_t>(ctx.length(table)) : integer(args[2]);
    if (!table.isTable())
        throw std::runtime_error("expected an IAS collection to unpack");
    Row result;
    if (first > last)
        return result;
    constexpr auto maximum = std::uint64_t{65536};
    const auto span = static_cast<std::uint64_t>(last) - static_cast<std::uint64_t>(first);
    if (span >= maximum)
        throw std::runtime_error("IAS collection exceeds unpack limit");
    for (std::uint64_t offset = 0; offset <= span; ++offset)
        result.append(ctx.get(table, static_cast<double>(first + static_cast<std::int64_t>(offset))));
    return result;
}

Row join(Context &ctx, const Row &args) {
    const auto collection = args[0];
    if (!collection.isTable())
        throw std::runtime_error("expected an IAS collection to join");
    const auto separator = args[1].isNil() ? std::string_view{} : args[1].string();
    const auto length = ctx.length(collection);
    std::string joined;
    for (std::size_t index = 1; index <= length; ++index) {
        if (index > 1)
            joined += separator;
        joined += asText(ctx.get(collection, static_cast<double>(index)));
    }
    return {ctx.text(joined)};
}

Row formatDriverKey(Context &ctx, const Row &args) {
    // The two driver nodes and four neutral quaternion components form a
    // cache key. 17 significant digits preserve distinct double values.
    if (args[0].string() != "%d/%d/%.17g/%.17g/%.17g/%.17g")
        throw std::runtime_error("invalid IAS driver key format");
    char key[160];
    const int length = std::snprintf(key, sizeof(key), "%lld/%lld/%.17g/%.17g/%.17g/%.17g",
                                     static_cast<long long>(integer(args[1])),
                                     static_cast<long long>(integer(args[2])),
                                     args[3].number(), args[4].number(), args[5].number(), args[6].number());
    if (length < 0 || static_cast<std::size_t>(length) >= sizeof(key))
        throw std::runtime_error("could not format IAS driver cache key");
    return {ctx.text(std::string_view(key, static_cast<std::size_t>(length)))};
}

Row check(Context &, const Row &args) {
    if (args[0].truth())
        return args;
    throw std::runtime_error(args[1].isString() ? std::string(args[1].string()) : "invalid IAS physics profile");
}

Row checkedCall(Context &ctx, const Row &args) {
    Row inputs;
    for (std::size_t i = 1; i < args.size(); ++i)
        inputs.append(args[i]);
    try {
        Row result{true};
        result.append(ctx.invoke(args[0], inputs));
        return result;
    } catch (const std::runtime_error &error) {
        // A missing native parent is a failed probe in route selection.
        return {false, ctx.text(error.what())};
    }
}

Row valueType(Context &, const Row &args) {
    const auto value = args[0];
    if (value.isNil()) return {"nil"};
    if (value.isNumber()) return {"number"};
    if (value.isString()) return {"string"};
    if (value.isBool()) return {"boolean"};
    if (value.isTable()) return {"table"};
    return {"function"};
}

Row nextArrayValue(Context &ctx, const Row &args) {
    const auto index = args[1].number() + 1.;
    const auto value = ctx.get(args[0], index);
    if (value.isNil())
        return {};
    return {index, value};
}

Row minimum(Context &, const Row &args) {
    auto best = args[0];
    best.number();
    for (std::size_t i = 1; i < args.size(); ++i) {
        const auto value = args[i];
        if (value.number() < best.number())
            best = value;
    }
    return {best};
}

Row maximum(Context &, const Row &args) {
    auto best = args[0];
    best.number();
    for (std::size_t i = 1; i < args.size(); ++i) {
        const auto value = args[i];
        if (best.number() < value.number())
            best = value;
    }
    return {best};
}

template<double (*f)(double)>
Row unaryMath(Context &, const Row &args) {
    return {f(args[0].number())};
}

} // namespace

Value concatenate(Context &ctx, Value first, Value second) {
    auto value = asText(first);
    value += asText(second);
    return ctx.text(value);
}

void installBuiltins(Context &ctx) {
    ctx.setGlobal("assert", ctx.function(check));
    ctx.setGlobal("pcall", ctx.function(checkedCall));
    ctx.setGlobal("type", ctx.function(valueType));
    ctx.setGlobal("print", ctx.function([](Context &, const Row &args) -> Row {
        for (std::size_t i = 0; i < args.size(); ++i) {
            if (i)
                std::fputc('\t', stdout);
            const auto text = asText(args[i]);
            std::fwrite(text.data(), 1, text.size(), stdout);
        }
        std::fputc('\n', stdout);
        return {};
    }));
    ctx.setGlobal("setmetatable", ctx.function([](Context &c, const Row &args) -> Row {
        c.setMeta(args[0], args[1]);
        return {args[0]};
    }));
    ctx.setGlobal("next", ctx.function([](Context &c, const Row &args) -> Row {
        return c.next(args[0], args[1]);
    }));
    ctx.setGlobal("pairs", ctx.function([](Context &c, const Row &args) -> Row {
        return {c.global("next"), args[0], {}};
    }));
    auto *indexStep = ctx.cell(ctx.function(nextArrayValue));
    ctx.setGlobal("ipairs", ctx.function([indexStep](Context &, const Row &args) -> Row {
        return {indexStep->value, args[0], 0};
    }, {indexStep}));

    const auto collections = ctx.table();
    const auto unpackFunction = ctx.function(unpack);
    ctx.set(collections, "unpack", unpackFunction);
    ctx.set(collections, "concat", ctx.function(join));
    ctx.setGlobal("unpack", unpackFunction);
    ctx.setGlobal("table", collections);
    const auto strings = ctx.table();
    ctx.set(strings, "format", ctx.function(formatDriverKey));
    ctx.setGlobal("string", strings);

    const auto math = ctx.table();
    const auto atan2 = ctx.function([](Context &, const Row &args) -> Row {
        return {std::atan2(args[0].number(), args[1].isNil() ? 1. : args[1].number())};
    });
    ctx.set(math, "atan", atan2);
    ctx.set(math, "atan2", atan2);
    ctx.set(math, "abs", ctx.function(unaryMath<std::fabs>));
    ctx.set(math, "acos", ctx.function(unaryMath<std::acos>));
    ctx.set(math, "ceil", ctx.function(unaryMath<std::ceil>));
    ctx.set(math, "cos", ctx.function(unaryMath<std::cos>));
    ctx.set(math, "floor", ctx.function(unaryMath<std::floor>));
    ctx.set(math, "min", ctx.function(minimum));
    ctx.set(math, "max", ctx.function(maximum));
    ctx.set(math, "sin", ctx.function(unaryMath<std::sin>));
    ctx.set(math, "sqrt", ctx.function(unaryMath<std::sqrt>));
    ctx.set(math, "rad", ctx.function([](Context &, const Row &args) -> Row {
        return {args[0].number() * (pi / 180.)};
    }));
    ctx.set(math, "deg", ctx.function([](Context &, const Row &args) -> Row {
        return {args[0].number() * (180. / pi)};
    }));
    ctx.set(math, "pi", pi);
    ctx.set(math, "huge", std::numeric_limits<double>::infinity());
    ctx.setGlobal("math", math);
}

} // namespace ias::game::secondary
