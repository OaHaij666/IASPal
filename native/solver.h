// IASPal secondary motion. Metres, seconds and XYZW throughout. Each skin
// part owns a Solver, including all history and render interpolation buffers.
#pragma once
#include <array>
#include <vector>

namespace ias {
using Id = unsigned;
struct Vec {
    double x = 0, y = 0, z = 0;
    Vec operator+(Vec b) const { return {x + b.x, y + b.y, z + b.z}; }
    Vec operator-(Vec b) const { return {x - b.x, y - b.y, z - b.z}; }
    Vec operator*(double f) const { return {x * f, y * f, z * f}; }
    double dot(Vec b) const { return x * b.x + y * b.y + z * b.z; }
    double squared() const { return dot(*this); }
    Vec cross(Vec b) const { return {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x}; }
    bool operator==(Vec b) const { return x == b.x && y == b.y && z == b.z; }
};
struct Quat {
    double x = 0, y = 0, z = 0, w = 1;
    Quat inverse() const { return {-x, -y, -z, w}; }
    Vec rotate(Vec v) const;
    Quat operator*(Quat b) const;
};
struct Pose {
    Vec p;
    Quat q;
};
using Poses = std::vector<Pose>;

struct Bone {
    Id id, parent;
    Pose rest;
    Id rule = 0;
    bool passive = false;
};
struct Knot {
    double angle;
    Vec value, tangent;
};
struct Curve {
    double first, second;
    Id axis, kind;
    std::vector<Knot> knots;
    Vec evaluate(double angle) const;
};
struct Driver {
    Id node, parent;
    Quat neutral;
};
struct Rule {
    std::vector<Driver> inputs;
    int mode;
    double influence;
    std::array<Curve, 3> curves;
    Quat evaluate(const Poses &input) const;
};
struct Collider {
    Id first, second;
    Vec a, b;
    double radius;
    int type;
    bool inside;
    Vec start, axis;
    double reciprocal;
    void sample(const Poses &pose);
    Vec project(Vec point, double width, Vec fallback) const;
};
enum class Limit { Cone, Hinge, Ellipse };
struct Joint {
    Id node;
    double stiffness, damping, cosine, sine, radius;
    std::vector<Id> contacts;
    bool hasDirection;
    Vec direction, axis;
    Limit limit = Limit::Cone;
    double angleX = 0, angleY = 0;
    Vec position, previous, rest, last;
    Vec constrain(Vec v, Vec parent, Vec desired, double length, Vec normal) const;
};
struct Chain {
    Id attach = 0;
    bool swing, bend;
    Vec force;
    std::vector<Joint> joints;
};
struct Anchor {
    Id root, attach;
    std::vector<Id> nodes;
    Pose frame(const Poses &sample, const Poses &results) const;
};
struct Result {
    int ticks;
    bool reset;
};
class Solver {
  public:
    explicit Solver(Id count);
    double fixed = 1.0 / 60;
    Poses input, output;
    std::vector<Id> sources, read;
    std::vector<Bone> bones;
    std::vector<Rule> rules;
    std::vector<Collider> cols;
    std::vector<Chain> chains;
    void prepare();
    Result step(double dt, bool restart);

  private:
    double remainder = 0;
    bool initialized = false, hasPrior = false;
    Poses pose, previous, substep, local, branch, solved, current, prior, shown, resolved;
    std::vector<unsigned char> driven, ready, inherited;
    std::vector<Anchor> anchors;
    std::vector<Id> active;
    void sample();
    void integrate(Chain &, const Poses &, bool reset);
    void tick(const Poses &, bool reset);
    void display();
};
} // namespace ias
