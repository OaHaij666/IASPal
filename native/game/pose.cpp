#include "pose.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace iaspal {
namespace {

using Json = nlohmann::json;
constexpr double pi = 3.14159265358979323846;

double length(Vec3 v) { return std::sqrt(v.squared()); }
Vec3 perpendicular(Vec3 v, Vec3 n) { return v - n * v.dot(n); }

std::string source_key(std::string name) {
    // The Palworld mapping uses ASCII names. FName resolves these without
    // regard to case while GetBoneName preserves the author's spelling.
    for (char& c : name) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return name;
}

std::optional<Vec3> unit(Vec3 v) {
    const double d = length(v);
    if (d > 1.e-6) return v * (1 / d);
    return {};
}

Vec3 vec(const Json& a) {
    return {a.at(0).get<double>(), a.at(1).get<double>(), a.at(2).get<double>()};
}

double dot(Quat a, Quat b) {
    return a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w;
}

Quat normalize(Quat q) {
    const double n = std::sqrt(dot(q, q));
    if (n < 1.e-8) return {};
    return {q.x/n, q.y/n, q.z/n, q.w/n};
}

Quat product(Quat a, Quat b) { return normalize(a * b); }

Quat blend(Quat a, Quat b, double t) {
    const double u = 1 - t;
    if (dot(a,b) < 0) t = -t;
    return normalize({u*a.x + t*b.x, u*a.y + t*b.y, u*a.z + t*b.z, u*a.w + t*b.w});
}

Quat turn(Vec3 a, Vec3 b, double limit = pi) {
    const auto x = unit(a), y = unit(b);
    if (!x || !y) return {};
    const double d = std::clamp(x->dot(*y), -1., 1.);
    if (d > 1 - 1.e-12) return {};
    auto axis = unit(x->cross(*y));
    if (!axis) axis = unit(x->cross(std::abs(x->x) < .8 ? Vec3{1,0,0} : Vec3{0,1,0}));
    const double h = std::min(std::acos(d), limit) * .5;
    const auto p = *axis * std::sin(h);
    return {p.x, p.y, p.z, std::cos(h)};
}

Quat from_basis(Vec3 x, Vec3 y, Vec3 z) {
    const double tr = x.x + y.y + z.z;
    if (tr > 0) {
        const double s = std::sqrt(tr + 1) * 2;
        return normalize({(y.z-z.y)/s, (z.x-x.z)/s, (x.y-y.x)/s, .25*s});
    }
    if (x.x > y.y && x.x > z.z) {
        const double s = std::sqrt(1 + x.x - y.y - z.z) * 2;
        return normalize({.25*s, (y.x+x.y)/s, (z.x+x.z)/s, (y.z-z.y)/s});
    }
    if (y.y > z.z) {
        const double s = std::sqrt(1 - x.x + y.y - z.z) * 2;
        return normalize({(y.x+x.y)/s, .25*s, (z.y+y.z)/s, (z.x-x.z)/s});
    }
    const double s = std::sqrt(1 - x.x - y.y + z.z) * 2;
    return normalize({(z.x+x.z)/s, (z.y+y.z)/s, .25*s, (x.y-y.x)/s});
}

std::optional<Quat> hand_frame(const std::array<std::optional<Vec3>, 4>& points) {
    if (std::any_of(points.begin(), points.end(), [](const auto& p) { return !p; })) return {};
    const auto forward = unit(*points[1] - *points[0]);
    const auto across = unit(*points[3] - *points[2]);
    if (!forward || !across) return {};
    const auto normal = unit(across->cross(*forward));
    if (!normal) return {};
    return from_basis(*unit(forward->cross(*normal)), *forward, *normal);
}

bool rotation_changed(Quat a, Quat b) {
    const double sign = dot(a,b) < 0 ? -1 : 1;
    const Quat difference{a.x-sign*b.x, a.y-sign*b.y, a.z-sign*b.z, a.w-sign*b.w};
    return dot(difference,difference) > 1.90e-9;
}

const std::unordered_map<std::string,std::string>& source_map() {
    static const auto map = [] {
        std::unordered_map<std::string,std::string> result{
            {"root","root"}, {"boss","pelvis"}, {"hips","pelvis"}, {"spine1","spine_01"},
            {"spine2","spine_02"}, {"chest","spine_03"}, {"neck","neck_01"}, {"head","head"}
        };
        const std::array<std::pair<const char*,const char*>,8> limbs{{
            {"clavicle","clavicle"}, {"shoulder","upperarm"}, {"elbow","lowerarm"}, {"hand","hand"},
            {"thigh","thigh"}, {"knee","calf"}, {"foot","foot"}, {"ball","ball"}
        }};
        for (const std::string side : {"l", "r"}) {
            for (const auto& [ias, pal] : limbs) result.emplace(side+"_"+ias, std::string(pal)+"_"+side);
            for (const std::string finger : {"thumb","index","middle","ring","pinky"}) {
                for (int i = 1; i <= 3; ++i) {
                    const auto number = std::to_string(i);
                    result.emplace(side+"_"+finger+"_finger"+number, finger+"_0"+number+"_"+side);
                }
            }
        }
        return result;
    }();
    return map;
}

std::string optional_string(const Json& row, const char* key) {
    const auto value = row.find(key);
    return value != row.end() && value->is_string() ? value->get<std::string>() : std::string{};
}

std::string formatted(double value, unsigned digits) {
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::fixed << std::setprecision(digits) << value;
    return out.str();
}

} // namespace

FaceState::FaceState(const Json& descriptor) {
    const auto found = descriptor.find("expressions");
    if (found == descriptor.end() || !found->is_object()) return;
    const auto& expressions = *found;
    eyes_ = default_eyes_ = expressions.value("automatic", false);
    idle_ = default_idle_ = expressions.value("idle", false);
    std::unordered_map<std::string, std::vector<std::size_t>> by_name;
    for (const auto& row : expressions.at("channels")) {
        Channel c;
        c.id = row.at("id").get<std::string>();
        c.name = row.at("name").get<std::string>();
        c.source = optional_string(row, "source_object");
        c.group = optional_string(row, "group");
        c.min = row.at("min").get<double>();
        c.max = row.at("max").get<double>();
        c.initial = c.value = row.at("default").get<double>();
        c.baseline = row.value("baseline", 0.);
        c.scale = row.value("scale", 1.);
        c.bias = row.value("eye_bias", 0.);
        c.threshold = row.value("threshold", .5);
        c.binary = optional_string(row, "mode") == "BINARY";
        if (c.max <= c.min || c.scale == 0) throw std::invalid_argument("Invalid expression range: " + c.id);

        auto lower = c.name;
        for (auto& letter : lower) {
            if (letter >= 'A' && letter <= 'Z') letter = char(letter - 'A' + 'a');
        }
        c.mouth = lower.size() == 7 && lower.compare(0,6,"mouth_") == 0 &&
                  std::string_view("aiueo").find(lower.back()) != std::string_view::npos &&
                  c.initial == 0 && c.min <= 0 && c.max >= 1;
        auto& same = by_name[c.name];
        const auto impl = std::find_if(same.begin(), same.end(), [&](std::size_t idx) {
            const auto& old = channels_[idx];
            return c.source.empty() && old.source.empty() && c.min == old.min &&
                   c.max == old.max && c.initial == old.initial;
        });
        if (impl != same.end()) {
            channels_by_id_.emplace(c.id,*impl);
            continue;
        }
        c.distinct = !same.empty();
        for (auto i : same) channels_[i].distinct = true;
        same.push_back(channels_.size());
        if (!channels_by_id_.emplace(c.id, channels_.size()).second) {
            throw std::invalid_argument("Duplicate expression channel: " + c.id);
        }
        channels_.push_back(std::move(c));
    }
    const auto blink = expressions.find("blink");
    if (blink != expressions.end() && blink->is_string()) blink_ = channels_by_id_.at(blink->get<std::string>());
    for (const auto& [fid, ids] : expressions.at("units").items()) {
        auto& unit = units_[fid];
        for (const auto& id : ids) unit.push_back(channels_by_id_.at(id.get<std::string>()));
    }
}

void FaceState::select(const std::set<std::string>& chosen) {
    visible_.clear();
    mouths_.clear();
    for (auto& channel : channels_) channel.visible = false;
    for (const auto& fid : chosen) {
        const auto found = units_.find(fid);
        if (found == units_.end()) continue;
        for (auto idx : found->second) channels_[idx].visible = true;
    }
    for (std::size_t idx = 0; idx < channels_.size(); ++idx) {
        if (!channels_[idx].visible) continue;
        visible_.push_back(idx);
        if (channels_[idx].mouth) mouths_.push_back(idx);
    }
}

std::vector<FaceRow> FaceState::rows() const {
    static const std::unordered_map<std::string,std::string> labels{
        {"eyes_closed","闭眼"}, {"smile","微笑"}, {"frown","皱眉"}, {"pain","痛苦"}
    };
    std::vector<FaceRow> result;
    if (blink_ && channels_[*blink_].visible) {
        result.push_back({"自动眨眼", eyes_ ? "开" : "关", "eyes", {}});
        result.push_back({"眨眼间隔", formatted(interval_,1)+" 秒", "interval", {}});
        result.push_back({"眨眼时长", formatted(duration_,2)+" 秒", "duration", {}});
    }
    if (!mouths_.empty()) result.push_back({"待机口型", idle_ ? "开" : "关", "idle", {}});
    for (auto idx : visible_) {
        const auto& c = channels_[idx];
        const auto translated = labels.find(c.name);
        auto label = translated == labels.end() ? c.name : translated->second;
        if (c.distinct) label += " · " + (c.source.empty() ? c.id.substr(0,6) : c.source);
        result.push_back({std::move(label), formatted(c.value,2), c.id, (c.value-c.min)/(c.max-c.min)});
    }
    return result;
}

bool FaceState::action(std::string_view op, std::string_view key, std::optional<double> step) {
    if (channels_.empty() || (step && !std::isfinite(*step))) return false;
    if (op == "faceReset") {
        phase_ = time_ = 0;
        interval_ = 3.8;
        duration_ = .16;
        eyes_ = default_eyes_;
        idle_ = default_idle_;
        for (auto idx : visible_) channels_[idx].value = channels_[idx].initial;
        return true;
    }
    if (op == "faceSet") {
        const auto found = channels_by_id_.find(std::string(key));
        if (found == channels_by_id_.end() || !channels_[found->second].visible) return false;
        auto& c = channels_[found->second];
        c.value = step ? c.min + (c.max-c.min)*std::clamp(*step,0.,1.) : c.initial;
        if (std::abs(c.value-c.initial) < 1.e-8) c.value = c.initial;
        if (!c.group.empty() && c.value != c.initial) {
            for (auto idx : visible_) {
                auto& other = channels_[idx];
                if (&other != &c && other.group == c.group) other.value = other.initial;
            }
        }
        return true;
    }
    if (op != "faceOption") return false;
    if (key == "eyes") { eyes_ = !eyes_; return true; }
    if (key == "idle") { idle_ = !idle_; return true; }
    if (!(key == "interval" || key == "duration") || !step) return false;
    const double old_interval = interval_, old_duration = duration_;
    if (key == "interval") interval_ = *step == 0 ? 3.8 : std::clamp(interval_ + *step * .1, 1., 10.);
    else duration_ = *step == 0 ? .16 : std::clamp(duration_ + *step * .01, .08, .5);
    if (phase_ < old_duration) phase_ = phase_ / old_duration * duration_;
    else phase_ = duration_ + (phase_ - old_duration) / (old_interval - old_duration) * (interval_ - duration_);
    return true;
}

void FaceState::advance(double dt) {
    const bool has_blink = blink_ && channels_[*blink_].visible;
    std::optional<double> eye;
    if (has_blink && eyes_) {
        phase_ = std::fmod(phase_ + dt, interval_);
        const auto& c = channels_[*blink_];
        if (c.value == c.initial && phase_ < duration_) {
            eye = c.initial + (c.max-c.initial)*std::sin(phase_*pi/duration_);
        }
    }
    std::optional<std::size_t> lip;
    double amount = 0;
    if (idle_ && !mouths_.empty()) {
        time_ += dt;
        const double phase = std::fmod(time_,2.7);
        if (phase < .6 && std::all_of(mouths_.begin(),mouths_.end(),
                [&](auto idx) { return channels_[idx].value == 0; })) {
            const double cycle = std::floor(time_/2.7);
            lip = mouths_[static_cast<std::size_t>(std::fmod(cycle, static_cast<double>(mouths_.size())))];
            const double wave = std::sin(phase*pi/.6);
            amount = .06*wave*wave;
        }
    }
    double bias = 0;
    for (auto idx : visible_) {
        auto& c = channels_[idx];
        double value = idx == blink_ && eye ? *eye : idx == lip ? amount : c.value;
        if (c.binary) value = value >= c.threshold ? 1 : 0;
        c.weight = (value - c.baseline) / c.scale;
        bias = std::max(bias, value*c.bias);
    }
    if (has_blink && bias > 0) {
        auto& c = channels_[*blink_];
        if (c.value == c.initial) c.weight = std::max(c.weight,bias);
    }
}

double FaceState::weight(std::string_view id) const {
    const auto idx = channels_by_id_.at(std::string(id));
    return channels_[idx].visible ? channels_[idx].weight : 0;
}

Pose::Pose(const Json& descriptor, const std::vector<SourceBone>& reference) {
    std::unordered_map<std::string, const SourceBone*> refs;
    for (const auto& bone : reference) refs.emplace(source_key(bone.name), &bone);
    const auto& definition = descriptor.at("bones");
    if (!definition.is_array() || definition.empty()) throw std::invalid_argument("Empty pose skeleton");
    const double morph_scale = 100 * descriptor.at("scale").get<double>();
    std::unordered_map<std::string,std::size_t> names, source_indexes;
    bones_.reserve(definition.size());
    for (const auto& row : definition) {
        Bone bone;
        const std::size_t count = bones_.size();
        const auto parent = row.at("parent").get<std::size_t>();
        if (parent > count) throw std::invalid_argument("Pose bones must be in parent-first order");
        if (parent) bone.parent = parent-1;
        bone.name = row.at("name").get<std::string>();
        bone.ref = vec(row.at("p"));
        const auto& q = row.at("q");
        bone.bind = {q.at(0).get<double>(), -q.at(1).get<double>(), -q.at(2).get<double>(), q.at(3).get<double>()};
        bone.offset = bone.ref - (bone.parent ? bones_[*bone.parent].ref : Vec3{});
        bone.active_offset = bone.offset;
        if (const auto mapped = source_map().find(bone.name); mapped != source_map().end()) {
            if (const auto src = refs.find(mapped->second); src != refs.end()) {
                auto [entry, added] = source_indexes.emplace(src->first,source_names_.size());
                bone.source = entry->second;
                if (added) {
                    source_names_.push_back(src->second->name);
                    source_refs_.push_back(src->second->reference);
                    need_position_.push_back(false);
                }
            }
        }
        if (!bone.parent || bone.name == "boss") {
            if (!bone.source) throw std::invalid_argument("No source reference for root bone: " + bone.name);
            bone.root_offset = bone.ref - source_refs_[*bone.source].p;
            need_position_[*bone.source] = true;
        }
        if (const auto expressions = row.find("expressions"); expressions != row.end()) {
            for (const auto& [fid, shifts] : expressions->items()) {
                for (const auto& [channel, displacement] : shifts.items()) {
                    bone.moves.push_back({fid, channel, vec(displacement)*morph_scale, {}});
                }
            }
        }
        names[bone.name] = count;
        bone_names_.push_back(bone.name);
        bones_.push_back(std::move(bone));
    }
    bind_limbs(names);

    const auto render_count = descriptor.value("render_count", bones_.size());
    if (render_count == 0 || render_count > bones_.size()) throw std::invalid_argument("Invalid render bone count");
    if (const auto palettes = descriptor.find("palettes"); palettes != descriptor.end()) {
        for (const auto& entries : *palettes) {
            auto& palette = palettes_.emplace_back();
            if (entries.empty() || entries.size() > 239) throw std::invalid_argument("Invalid pose palette size");
            std::set<std::size_t> included;
            for (const auto& entry : entries) {
                const auto id = entry.get<std::size_t>();
                if (!id || id > render_count || !included.insert(id-1).second) throw std::invalid_argument("Invalid bone in pose palette");
                const auto parent = bones_[id-1].parent;
                if (parent && included.count(*parent) == 0) throw std::invalid_argument("Missing pose palette ancestor");
                palette.push_back(id-1);
            }
            for (auto required : {"head","l_hand","l_foot"}) {
                if (included.count(names.at(required)) == 0) throw std::invalid_argument("Missing pose palette anchor");
            }
        }
    } else {
        auto& palette = palettes_.emplace_back();
        for (std::size_t i = 0; i < render_count; ++i) palette.push_back(i);
    }

    for (std::size_t i = 0; i < bones_.size(); ++i) {
        auto& bone = bones_[i];
        (bone.before_ik ? before_ik_ : after_ik_).push_back(i);
        if (bone.twist) twists_.push_back(i);
    }
    animated_.resize(bones_.size());
    composed_.resize(bones_.size());
    simulated_.resize(bones_.size());
    source_delta_.resize(source_names_.size());
    source_frames_.resize(source_names_.size());
    writes_.reserve(render_count);
}

void Pose::bind_limbs(const std::unordered_map<std::string, std::size_t>& names) {
    for (std::size_t side_index = 0; side_index < 2; ++side_index) {
        const std::string side = side_index ? "r_" : "l_";
        const auto index = [&](const char* part) { return names.at(side + part); };
        for (const bool arm : {true,false}) {
            const auto a = index(arm ? "shoulder" : "thigh");
            const auto b = index(arm ? "elbow" : "knee");
            const auto c = index(arm ? "hand" : "foot");
            const auto clavicle = names.find(side+"clavicle");
            auto& first = bones_[a];
            auto& middle = bones_[b];
            auto& end = bones_[c];
            if (!first.source || !middle.source || !end.source || middle.parent != a || end.parent != b) {
                throw std::invalid_argument("Unsupported limb: " + first.name);
            }
            first.correction = turn(middle.offset, source_refs_[*middle.source].p-source_refs_[*first.source].p);
            middle.correction = turn(end.offset, source_refs_[*end.source].p-source_refs_[*middle.source].p);
            std::optional<std::size_t> shoulder;
            if (arm && clavicle != names.end()) {
                shoulder = clavicle->second;
                std::array<std::optional<Vec3>, 4> ias, pal;
                const std::array<const char*,4> points{"hand","middle_finger1","index_finger1","pinky_finger1"};
                for (std::size_t i = 0; i < points.size(); ++i) {
                    const auto found = names.find(side+points[i]);
                    if (found == names.end()) continue;
                    const auto& bone = bones_[found->second];
                    ias[i] = bone.ref;
                    if (bone.source) pal[i] = source_refs_[*bone.source].p;
                }
                const auto pal_hand = hand_frame(pal), ias_hand = hand_frame(ias);
                end.correction = pal_hand && ias_hand ? product(*pal_hand,ias_hand->inverse()) : middle.correction;
                for (auto& bone : bones_) {
                    if (bone.name.compare(0,2,side) == 0 && bone.name.find("_finger") != std::string::npos) {
                        bone.correction = end.correction;
                    }
                }
                if (const auto it = names.find(side+"hand_twist"); it != names.end()) bones_[it->second].twist = c;
            }
            chains_[side_index + (arm ? 0 : 2)] = {
                a,b,c,shoulder,length(middle.offset),length(end.offset),{}
            };
            for (auto node = std::optional<std::size_t>(c); node && !bones_[*node].before_ik; node = bones_[*node].parent) {
                bones_[*node].before_ik = true;
            }
            for (auto node : {a,b,c}) need_position_[*bones_[node].source] = true;
        }
    }
}

void Pose::select(const std::set<std::string>& chosen) {
    movers_.clear();
    for (std::size_t i = 0; i < bones_.size(); ++i) {
        auto& bone = bones_[i];
        bone.selected_moves.clear();
        bone.active_offset = bone.offset;
        for (std::size_t k = 0; k < bone.moves.size(); ++k) {
            if (chosen.count(bone.moves[k].fid)) bone.selected_moves.push_back(k);
        }
        if (!bone.selected_moves.empty()) movers_.push_back(i);
    }
    rebind_face_ = force_ = true;
}

void Pose::bind_face(FaceState& face) {
    for (auto idx : movers_) {
        auto& bone = bones_[idx];
        for (auto i : bone.selected_moves) {
            auto& move = bone.moves[i];
            const auto found = face.channels_by_id_.find(move.channel);
            if (found == face.channels_by_id_.end()) {
                throw std::invalid_argument("Unknown expression channel: " + move.channel);
            }
            move.index = found->second;
        }
    }
    rebind_face_ = false;
}

void Pose::forward(const std::vector<std::size_t>& order) {
    for (auto idx : order) {
        auto& bone = bones_[idx];
        auto& pose = animated_[idx];
        if (bone.source) bone.rotation = product(source_delta_[*bone.source],bone.correction);
        else bone.rotation = bone.parent ? bones_[*bone.parent].rotation : Quat{};
        if (bone.root_offset) {
            pose.p = source_frames_[*bone.source].p + bone.rotation.rotate(*bone.root_offset);
        } else {
            pose.p = animated_[*bone.parent].p + bones_[*bone.parent].rotation.rotate(bone.active_offset);
        }
    }
}

void Pose::solve(Chain& chain, double weight) {
    const double far = chain.upper+chain.lower-.001;
    const double near = std::abs(chain.upper-chain.lower)+.001;
    if (weight <= 0 || far <= near) return;
    auto& first = bones_[chain.upper_bone];
    auto& middle = bones_[chain.lower_bone];
    auto& end = bones_[chain.end_bone];
    auto& a = animated_[chain.upper_bone].p;
    auto& b = animated_[chain.lower_bone].p;
    auto& c = animated_[chain.end_bone].p;
    const Vec3 live_a = source_frames_[*first.source].p;
    const Vec3 live_b = source_frames_[*middle.source].p;
    const Vec3 live_c = source_frames_[*end.source].p;
    const Vec3 target = weight == 1 ? live_c : c + (live_c-c)*weight;
    if (chain.clavicle && length(target-a) > far) {
        auto& shoulder = bones_[*chain.clavicle].rotation;
        const Vec3 p = animated_[*chain.clavicle].p;
        const Vec3 old = a-p, aim = target-p;
        const double u = length(old), w = length(aim);
        if (u*w > 1.e-6) {
            const double beta = std::acos(std::clamp(old.dot(aim)/(u*w),-1.,1.));
            const double required = std::acos(std::clamp((u*u+w*w-far*far)/(2*u*w),-1.,1.));
            const Quat delta = turn(old,aim,std::clamp(beta-required,0.,pi/12));
            shoulder = product(delta,shoulder);
            a = p + delta.rotate(old);
            b = p + delta.rotate(b-p);
            c = p + delta.rotate(c-p);
            first.rotation = product(delta,first.rotation);
            middle.rotation = product(delta,middle.rotation);
        }
    }
    const Vec3 direction = target-a;
    const auto axis = unit(direction);
    if (!axis) return;
    const double d = std::clamp(length(direction),near,far);
    const double along = (d*d+chain.upper*chain.upper-chain.lower*chain.lower)/(2*d);
    const double height = std::sqrt(std::max(0.,chain.upper*chain.upper-along*along));
    std::optional<Vec3> pole;
    if (const auto src_axis = unit(live_c-live_a)) {
        const Vec3 source_pole = perpendicular(live_b-live_a,*src_axis);
        if (length(source_pole) > .6) {
            pole = unit(perpendicular(turn(*src_axis,*axis).rotate(source_pole),*axis));
        }
    }
    if (!pole && chain.pole) pole = unit(perpendicular(*chain.pole,*axis));
    if (!pole) pole = unit(perpendicular({0,chain.clavicle ? -1. : 1.,0},*axis));
    if (!pole) pole = unit(perpendicular({1,0,0},*axis));
    chain.pole = pole;
    const Vec3 pivot = a + (*axis*along + *pole*height);
    const Vec3 endpoint = a + *axis*d;
    const Quat delta = turn(b-a,pivot-a);
    const Quat hinge = turn(delta.rotate(c-b),endpoint-pivot);
    first.rotation = product(delta,first.rotation);
    middle.rotation = product(hinge,product(delta,middle.rotation));
    b = a + first.rotation.rotate(middle.active_offset);
    c = b + middle.rotation.rotate(end.active_offset);
}

void Pose::animate(const std::vector<Transform>& source, double dt, bool grounded, bool compensate, FaceState& face) {
    if (source.size() != source_names_.size()) throw std::invalid_argument("Source pose size changed");
    dt = std::max(0.,dt);
    source_frames_ = source;
    for (std::size_t i = 0; i < source_names_.size(); ++i) source_delta_[i] = product(source[i].q,source_refs_[i].q.inverse());
    if (rebind_face_) bind_face(face);
    face.advance(dt);
    for (auto idx : movers_) {
        auto& bone = bones_[idx];
        bone.active_offset = bone.offset;
        for (auto i : bone.selected_moves) {
            const auto& move = bone.moves[i];
            const auto& channel = face.channels_[*move.index];
            if (channel.visible) bone.active_offset = bone.active_offset + move.displacement*channel.weight;
        }
    }
    forward(before_ik_);
    leg_weight_ = std::clamp(leg_weight_ + (grounded ? dt/.18 : -dt/.14),0.,1.);
    if (compensate) {
        for (std::size_t i = 0; i < chains_.size(); ++i) solve(chains_[i],i < 2 ? 1 : leg_weight_);
    }
    forward(after_ik_);
    for (auto idx : twists_) {
        auto& bone = bones_[idx];
        bone.rotation = blend(bones_[*bone.parent].rotation,bones_[*bone.twist].rotation,.65);
    }
    for (std::size_t i = 0; i < bones_.size(); ++i) animated_[i].q = product(bones_[i].rotation,bones_[i].bind);
    has_physics_ = false;
}

const ias::Poses& Pose::compose(const ias::Poses& physics_poses, const std::vector<unsigned char>& written) {
    if (written.empty()) {
        has_physics_ = false;
        return animated_;
    }
    if (physics_poses.size() != bones_.size() || written.size() != bones_.size()) {
        throw std::invalid_argument("Physics pose size changed");
    }
    for (std::size_t idx = 0; idx < bones_.size(); ++idx) {
        const auto& bone = bones_[idx];
        auto& out = composed_[idx];
        simulated_[idx] = written[idx];
        if (written[idx]) {
            out = physics_poses[idx];
        } else if (bone.parent && simulated_[*bone.parent] && !bone.source) {
            const auto p = *bone.parent;
            const auto turn = product(composed_[p].q,animated_[p].q.inverse());
            out = {composed_[p].p + turn.rotate(animated_[idx].p-animated_[p].p),product(turn,animated_[idx].q)};
            simulated_[idx] = 1;
        } else {
            out = animated_[idx];
        }
    }
    has_physics_ = true;
    return composed_;
}

const std::vector<PoseWrite>& Pose::writes(const std::vector<std::size_t>& render_bones, bool force) {
    force = force || force_ || last_physics_ != has_physics_ || frames_ % 600 == 0;
    writes_.clear();
    const auto& display = has_physics_ ? composed_ : animated_;
    for (const auto idx : render_bones) {
        auto& bone = bones_.at(idx);
        const auto& pose = display[idx];
        const auto parent = bone.parent ? bones_[*bone.parent].sent : Transform{};
        const bool inherited = bone.parent && bones_[*bone.parent].changed;
        if (inherited && !force) {
            bone.sent.p = parent.p + parent.q.rotate(bone.local.p);
            bone.sent.q = product(parent.q,bone.local.q);
        }
        bone.changed = inherited;
        if (force || (pose.p-bone.sent.p).squared() > .000025 || rotation_changed(bone.sent.q,pose.q)) {
            bone.changed = true;
            writes_.push_back({idx,pose});
            bone.sent = pose;
            const auto inv = parent.q.inverse();
            bone.local = {inv.rotate(pose.p-parent.p),product(inv,pose.q)};
        }
    }
    ++frames_;
    last_physics_ = has_physics_;
    force_ = false;
    return writes_;
}

} // namespace iaspal
