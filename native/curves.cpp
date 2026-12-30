// Independent IAS pose drivers. Guided, same-tick cloth is routed separately.
#include "solver.h"
#include <algorithm>
#include <cmath>
namespace ias {
constexpr double pi = 3.14159265358979323846;
static std::array<double, 3> angles(Quat q) {
    auto [x, y, z, w] = q;
    auto r11 = 1 - 2 * (y * y + z * z), r21 = 2 * (x * y + w * z), r31 = 2 * (x * z - w * y);
    auto cy = std::sqrt(r11 * r11 + r21 * r21);
    auto a = std::atan2(2 * (y * z + w * x), 1 - 2 * (x * x + y * y)), b = std::atan2(-r31, cy),
         c = std::atan2(r21, r11);
    if (cy < .000002) {
        a = std::atan2(-2 * (y * z - w * x), 1 - 2 * (x * x + z * z));
        c = 0;
    } else {
        auto aa = a + (a > 0 ? -pi : pi), bb = (b >= 0 ? pi : -pi) - b, cc = c + (c > 0 ? -pi : pi);
        if (std::abs(aa) + std::abs(bb) + std::abs(cc) < std::abs(a) + std::abs(b) + std::abs(c)) {
            a = aa;
            b = bb;
            c = cc;
        }
    }
    return {a * (180 / pi), b * (180 / pi), c * (180 / pi)};
}
Vec Curve::evaluate(double x) const {
    if (!(x > knots.front().angle))
        return knots.front().value;
    if (x >= knots.back().angle)
        return knots.back().value;
    const auto next =
        std::lower_bound(knots.begin(), knots.end(), x, [](const Knot &p, double v) { return p.angle < v; });
    const auto &a = *(next - 1), &b = *next;
    const double h = b.angle - a.angle, t = (x - a.angle) / h;
    auto f = kind == 4 ? t * t * t * (10 + t * (6 * t - 15)) : kind ? t * t * (3 - 2 * t) : t;
    Vec v = a.value + (b.value - a.value) * f;
    if (kind == 2 || kind == 3)
        v = v + a.tangent * (h * t * ((1 - t) * (1 - t))) + b.tangent * (h * t * t * (t - 1));
    return v;
}
Quat Rule::evaluate(const Poses &input) const {
    std::array<double, 3> values[2]{};
    for (size_t i = 0; i < inputs.size(); ++i) {
        const auto &d = inputs[i];
        values[i] = angles(d.neutral.inverse() * (input[d.parent].q.inverse() * input[d.node].q));
    }
    Vec sum;
    for (size_t i = 0; i < curves.size(); ++i) {
        const auto &axis = curves[i];
        auto a = axis.evaluate(values[0][i] * axis.first);
        if (inputs.size() > 1) {
            auto b = axis.evaluate(values[1][axis.axis] * axis.second);
            auto combine = [this](double x, double y) {
                if (mode == 1)
                    return std::max(x, y);
                if (mode == 3)
                    return std::clamp(x + y, -180., 180.);
                return std::min(x, y);
            };
            a = {combine(a.x, b.x), combine(a.y, b.y), combine(a.z, b.z)};
        }
        sum = sum + a;
    }
    auto [a, b, c] = sum * (pi / 180) * .5;
    double sx = std::sin(a), sy = std::sin(b), sz = std::sin(c), cx = std::cos(a), cy = std::cos(b),
           cz = std::cos(c);
    double i = -sz * sy, j = cz * sy, k = sz * cy, s = cz * cy;
    Quat q{s * sx + i * cx, j * cx + k * sx, -j * sx + k * cx, s * cx - i * sx};
    if (influence >= 1)
        return q;
    double angle = std::acos(std::min(1., std::abs(q.w)));
    if (angle < 1.e-8)
        return {};
    auto factor = (q.w < 0 ? -1 : 1) * std::sin(influence * angle) / std::sin(angle);
    return {factor * q.x, factor * q.y, factor * q.z, std::cos(influence * angle)};
}
} // namespace ias
