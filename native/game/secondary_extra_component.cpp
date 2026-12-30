#include "secondary_extra.hpp"

#include <array>

namespace ias::game::secondary {
namespace {

constexpr std::array request{"requestX", "requestY", "requestZ"};
constexpr std::array velocity{"vx", "vy", "vz"};

std::size_t historyWidth(bool display) {
    return display ? 6 : 9;
}

void copyCoordinates(Context &context, Value to, Value from, int first, int count) {
    for (int i = first; i < first + count; ++i)
        context.set(to, i, context.rawGet(from, i));
}

void copyFields(Context &context, Value to, Value from, const std::array<const char *, 3> &keys) {
    for (const auto *key : keys)
        context.set(to, key, context.rawGet(from, key));
}

Row priorSample(Context &context, const Row &args) {
    const auto particles = args[0];
    const auto prior = args[1];
    const bool display = args[2].truth();
    const auto count = context.length(particles);
    const auto stride = historyWidth(display);
    for (std::size_t i = 1, offset = 0; i <= count; ++i, offset += stride) {
        const auto particle = context.rawGet(particles, i);
        for (std::size_t axis = 0; axis < 3; ++axis) {
            context.set(prior, offset + 1 + axis, context.rawGet(particle, 1 + axis));
            if (display) {
                context.set(prior, offset + 4 + axis, context.rawGet(particle, request[axis]));
            } else {
                context.set(prior, offset + 4 + axis, context.rawGet(particle, 7 + axis));
                context.set(prior, offset + 7 + axis, context.rawGet(particle, velocity[axis]));
            }
        }
    }
    return {};
}

bool sameHistory(Context &context, Value particle, Value history, std::size_t offset, bool display) {
    for (std::size_t axis = 0; axis < 3; ++axis) {
        if (context.rawGet(particle, 1 + axis) != context.rawGet(history, offset + 1 + axis))
            return false;
        if (display) {
            if (context.rawGet(particle, request[axis]) != context.rawGet(history, offset + 4 + axis))
                return false;
        } else {
            if (context.rawGet(particle, 7 + axis) != context.rawGet(history, offset + 4 + axis) ||
                context.rawGet(particle, velocity[axis]) != context.rawGet(history, offset + 7 + axis))
                return false;
        }
    }
    return true;
}

bool sameCoordinates(Context &context, Value a, Value b) {
    if (a == b)
        return true;
    for (int i = 1; i <= 7; ++i)
        if (context.rawGet(a, i) != context.rawGet(b, i))
            return false;
    return true;
}

Row sameFrames(Context &context, const Row &args) {
    const auto [particles, peers, targets, frames, over, prior] =
        std::array{args[0], args[1], args[2], args[3], args[4], args[5]};
    const bool display = args[6].truth();
    const auto count = context.length(particles);
    const auto stride = historyWidth(display);
    for (std::size_t i = 1, offset = 0; i <= count; ++i, offset += stride) {
        const auto particle = context.rawGet(particles, i);
        const auto peer = context.rawGet(peers, i);
        if (prior.truth() && !sameHistory(context, particle, prior, offset, display))
            return {false};

        const auto id = context.rawGet(particle, "node");
        const auto target = context.rawGet(targets, id);
        const auto frame = context.rawGet(frames, context.rawGet(peer, "node"));
        if (!sameCoordinates(context, target, frame))
            return {false};

        if (display) {
            const auto override = context.rawGet(over, id);
            const auto frameRequest = override.truth() ? override : target;
            for (std::size_t axis = 0; axis < 3; ++axis)
                if (context.rawGet(frameRequest, 1 + axis) != context.rawGet(peer, request[axis]))
                    return {false};
        }
    }
    return {true};
}

Row adoptComponent(Context &context, const Row &args) {
    const auto [particles, peers, writable, over, outputs] =
        std::array{args[0], args[1], args[2], args[3], args[4]};
    const bool display = args[5].truth();
    const auto count = context.length(particles);
    for (std::size_t i = 1; i <= count; ++i) {
        const auto particle = context.rawGet(particles, i);
        const auto peer = context.rawGet(peers, i);
        copyCoordinates(context, particle, peer, 1, 3);
        copyFields(context, particle, peer, display ? request : velocity);
        if (!display)
            copyCoordinates(context, particle, peer, 7, 3);

        if (over.truth() && outputs.truth() && context.rawGet(writable, i).truth()) {
            const auto dst = context.rawGet(over, context.rawGet(particle, "node"));
            const auto src = context.rawGet(outputs, context.rawGet(peer, "node"));
            copyCoordinates(context, dst, src, 1, 7);
        }
    }
    return {};
}

Row saveComponent(Context &context, const Row &args) {
    const auto [particles, targets, outputs, savedParticles, savedTargets, savedOutputs] =
        std::array{args[0], args[1], args[2], args[3], args[4], args[5]};
    const auto count = context.length(particles);
    for (std::size_t i = 1; i <= count; ++i) {
        const auto particle = context.rawGet(particles, i);
        const auto saved = context.rawGet(savedParticles, i);
        copyCoordinates(context, saved, particle, 1, 3);
        copyCoordinates(context, saved, particle, 7, 3);
        copyFields(context, saved, particle, velocity);

        const auto id = context.rawGet(particle, "node");
        const auto target = context.rawGet(savedTargets, id);
        const auto source = context.rawGet(targets, id);
        copyCoordinates(context, target, source, 1, 7);
        if (outputs.truth()) {
            const auto output = context.rawGet(outputs, id);
            if (output.truth())
                copyCoordinates(context, context.rawGet(savedOutputs, id), output, 1, 7);
        }
    }
    return {};
}

} // namespace

void installComponentKernels(Context &context) {
    const auto api = context.table();
    context.set(api, "priorSample", context.function(priorSample));
    context.set(api, "sameFrames", context.function(sameFrames));
    context.set(api, "adoptComponent", context.function(adoptComponent));
    context.set(api, "saveComponent", context.function(saveComponent));
    context.setGlobal("IASPalComponentKernels", api);
}

} // namespace ias::game::secondary
