#pragma once

namespace ias {
struct Vec;
}

namespace ias::game::secondary {

class Context;
class Value;

void installLocalStrip(Context& context);
Vec projectStaticContacts(Context& context, Value row, Vec point, Vec parent, Vec axis, int budget);

} // namespace ias::game::secondary
