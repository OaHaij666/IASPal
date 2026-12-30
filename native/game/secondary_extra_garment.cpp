#include "secondary_extra.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>

namespace ias::game::secondary {
namespace {

using Angles = std::array<double, 3>;
constexpr double pi = 3.141592653589793238462643383279502884;
constexpr double radians = pi / 180.0;
constexpr double degrees = 180.0 / pi;

struct Axis {
    double firstScale = 1, secondScale = 1;
    std::size_t secondAxis = 0;
    int kind = 0;
    std::vector<Knot> knots;
};

struct Mapping {
    std::array<Axis, 3> axes;
    double influence = 1;
    int mode = 0;
    std::size_t firstAxis = 0;
    bool dual = false;
};

double number(Context &context, Value table, std::size_t index) {
    return context.rawGet(table, index).number();
}

int integral(Value value, int first, int last, const char *message) {
    const double number = value.number();
    if (!(number >= first && number <= last) || number != std::floor(number))
        throw std::invalid_argument(message);
    return static_cast<int>(number);
}

Quat quaternion(Context &context, Value table, std::size_t first) {
    if (const auto *values = context.inlinePrefix(table, first + 3)) {
        const auto *q = values + first - 1;
        return {q[0].number(), q[1].number(), q[2].number(), q[3].number()};
    }
    return {number(context, table, first), number(context, table, first + 1),
            number(context, table, first + 2), number(context, table, first + 3)};
}

Angles triplet(Context &context, Value row, std::size_t first = 1) {
    if (const auto *values = context.inlinePrefix(row, first + 2)) {
        const auto *a = values + first - 1;
        return {a[0].number(), a[1].number(), a[2].number()};
    }
    return {number(context, row, first), number(context, row, first + 1),
            number(context, row, first + 2)};
}

Angles angles(Quat q) {
    const auto [x, y, z, w] = q;
    const double r11 = 1 - 2 * (y*y + z*z);
    const double r21 = 2 * (x*y + w*z);
    const double r31 = 2 * (x*z - w*y);
    const double cy = std::sqrt(r11*r11 + r21*r21);
    double a = std::atan2(2 * (y*z + w*x), 1 - 2*(x*x + y*y));
    double b = std::atan2(-r31, cy);
    double c = std::atan2(r21, r11);
    if (cy < .000002) {
        a = std::atan2(-2 * (y*z - w*x), 1 - 2*(x*x + z*z));
        c = 0;
    } else {
        const double aa = a + (a > 0 ? -pi : pi);
        const double bb = (b >= 0 ? pi : -pi) - b;
        const double cc = c + (c > 0 ? -pi : pi);
        if (std::abs(aa) + std::abs(bb) + std::abs(cc) < std::abs(a) + std::abs(b) + std::abs(c)) {
            a = aa;
            b = bb;
            c = cc;
        }
    }
    return {a*degrees, b*degrees, c*degrees};
}

template<std::size_t Count>
Row writeResult(Context &context, Value output, const std::array<double, Count> &values) {
    if (!output.truth())
        output = context.table();
    context.writeNumericPrefix(output, values);
    return {output};
}

Row driverAngles(Context &context, const Row &args) {
    const int offset = args[4].isNil() ? 1
        : integral(args[4], 1, 4, "invalid garment quaternion offset");
    if (offset != 1 && offset != 4)
        throw std::invalid_argument("invalid garment quaternion offset");
    const auto source = quaternion(context, args[0], static_cast<std::size_t>(offset));
    const auto parent = quaternion(context, args[1], static_cast<std::size_t>(offset));
    const auto inverseNeutral = quaternion(context, args[2], 1);
    return writeResult(context, args[3], angles(inverseNeutral * (parent.inverse() * source)));
}

Vec interpolate(const Axis& axis, double x) {
    const auto& points = axis.knots;
    if (axis.kind == 0) {
        // The legacy linear route walks in authored order. Repeated knot times
        // are valid here, and a tie chooses the first matching point interval.
        for (size_t i = 0; i < points.size(); ++i) {
            const auto& end = points[i];
            if (x <= end.angle) {
                if (i == 0) return end.value;
                const auto& start = points[i-1];
                const double t = (x - start.angle) / (end.angle - start.angle);
                return start.value + (end.value - start.value) * t;
            }
        }
        return points.back().value;
    }

    size_t lo = 0, hi = points.size() - 1;
    if (x <= points[lo].angle) return points[lo].value;
    if (x >= points[hi].angle) return points[hi].value;
    while (hi - lo > 1) {
        const size_t mid = (lo + hi) / 2;
        if (x < points[mid].angle) hi = mid;
        else lo = mid;
    }
    const auto& a = points[lo];
    const auto& b = points[hi];
    const double h = b.angle - a.angle;
    const double t = (x - a.angle) / h;
    const double eased = axis.kind == 4 ? t*t*t*(10 + t*(6*t - 15)) : t*t*(3 - 2*t);
    const Vec delta = a.value + (b.value - a.value) * eased;
    if (axis.kind == 1 || axis.kind == 4) return delta;
    const double left = h*t*std::pow(1-t,2);
    const double right = h*t*t*(t-1);
    return delta + a.tangent*left + b.tangent*right;
}

Quat mappedRotation(const Mapping& rule, const Angles& first, const Angles* second) {
    Vec sum;
    for (size_t i = rule.firstAxis; i < rule.axes.size(); ++i) {
        const auto& axis = rule.axes[i];
        auto xyz = interpolate(axis, first[i] * axis.firstScale);
        if (second) {
            const auto other = interpolate(axis, (*second)[axis.secondAxis] * axis.secondScale);
            const auto combine = [mode = rule.mode](double a, double b) {
                if (mode == 1) return std::max(a, b);
                if (mode == 3) return std::max(-180.0, std::min(180.0, a+b));
                return std::min(a, b);
            };
            xyz = {combine(xyz.x, other.x), combine(xyz.y, other.y), combine(xyz.z, other.z)};
        }
        sum = sum + xyz;
    }
    const auto [a,b,c] = (sum * radians) * .5;
    const double sx = std::sin(a), cx = std::cos(a);
    const double sy = std::sin(b), cy = std::cos(b);
    const double sz = std::sin(c), cz = std::cos(c);
    // Axis convention and composition order match the IAS Z * Y * X rule.
    const double i = -sz*sy, j = cz*sy, k = sz*cy, s = cz*cy;
    const Quat q{s*sx + i*cx, j*cx + k*sx, -j*sx + k*cx, s*cx - i*sx};
    if (!(rule.influence < 1)) return q;
    const double sign = q.w < 0 ? -1 : 1;
    const double angle = std::acos(std::min(1.0, std::abs(q.w)));
    if (angle < 1.e-8) return {};
    const double scale = sign * std::sin(rule.influence * angle) / std::sin(angle);
    return {scale*q.x, scale*q.y, scale*q.z, std::cos(rule.influence*angle)};
}

Row evaluate(Context &context, const Row &args, const Mapping &rule) {
    const auto first = triplet(context, args[0]);
    Angles second{};
    const bool useSecond = args[1].truth();
    if (useSecond) {
        if (!rule.dual)
            throw std::invalid_argument("garment rule has only one driver");
        second = triplet(context, args[1]);
    }
    const auto q = mappedRotation(rule, first, useSecond ? &second : nullptr);
    return writeResult(context, args[2], std::array{q.x, q.y, q.z, q.w});
}

Axis parseAxis(Context &context, Value source, bool curves, bool dual) {
    Axis axis;
    axis.firstScale = number(context, source, 1);
    if (dual) {
        axis.secondScale = number(context, source, 2);
        axis.secondAxis = static_cast<std::size_t>(
            integral(context.rawGet(source, 3), 1, 3, "invalid second garment axis") - 1);
    }
    const auto kind = context.rawGet(source, 5);
    if (curves && kind.truth())
        axis.kind = integral(kind, 0, 4, "invalid garment interpolation");

    const auto points = context.rawGet(source, 4);
    const auto count = context.length(points);
    if (count == 0)
        throw std::invalid_argument("empty garment curve");
    axis.knots.reserve(count);
    for (std::size_t i = 1; i <= count; ++i) {
        const auto row = context.rawGet(points, i);
        const auto [x, y, z] = triplet(context, row, 2);
        axis.knots.push_back({number(context, row, 1), {x, y, z}, {}});
    }

    if (axis.kind == 2 || axis.kind == 3) {
        const auto tangents = context.rawGet(source, 6);
        if (context.length(tangents) != count)
            throw std::invalid_argument("missing garment tangents");
        for (std::size_t i = 1; i <= count; ++i) {
            const auto [x, y, z] = triplet(context, context.rawGet(tangents, i));
            axis.knots[i - 1].tangent = {x, y, z};
        }
    }
    return axis;
}

Row bindRule(Context &context, const Row &args) {
    const auto source = args[0];
    const bool curves = args[1].truth();
    Mapping program;
    if (!args[2].isNil())
        program.firstAxis = static_cast<std::size_t>(integral(args[2], 1, 4, "invalid first garment axis") - 1);

    const auto mode = context.get(source, "mode");
    if (mode.isNumber() && (mode.number() == 1 || mode.number() == 3))
        program.mode = static_cast<int>(mode.number());
    const auto influence = context.get(source, "influence");
    if (influence.truth())
        program.influence = influence.number();
    program.dual = context.rawGet(context.get(source, "inputs"), 2).truth();

    const auto axes = context.get(source, "axes");
    if (context.length(axes) != program.axes.size())
        throw std::invalid_argument("invalid garment axis count");
    for (std::size_t i = program.firstAxis; i < program.axes.size(); ++i)
        program.axes[i] = parseAxis(context, context.rawGet(axes, i + 1), curves, program.dual);

    return {context.function([program = std::move(program)](Context &active, const Row &inputs) {
        return evaluate(active, inputs, program);
    })};
}

} // namespace

void installGarmentKernels(Context &context) {
    const auto api = context.table();
    context.set(api, "driverAngles", context.function(driverAngles));
    context.set(api, "bindRule", context.function(bindRule));
    context.setGlobal("IASPalGarmentKernels", api);
}

} // namespace ias::game::secondary
