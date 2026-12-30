#include "../../native/game/pose.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>

using iaspal::FaceState;
using iaspal::Pose;
using iaspal::SourceBone;
using iaspal::Transform;
using iaspal::Vec3;
using nlohmann::json;

namespace {

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

void near(double actual, double expected) {
    if (std::abs(actual-expected) >= 1.e-7) {
        throw std::runtime_error(std::to_string(actual)+" != "+std::to_string(expected));
    }
}

struct Fixture {
    std::vector<SourceBone> reference;
    json avatar{{"scale",1.},{"bones",json::array()}};
    std::size_t hand, foot, helper;
    std::set<std::string> selected{"face"};

    std::size_t add(const std::string& target, const std::string& source, std::size_t parent, Vec3 v) {
        avatar["bones"].push_back({{"name",target},{"parent",parent},{"p",{v.x,v.y,v.z}},{"q",{0,0,0,1}}});
        if (!source.empty()) reference.push_back({source,{v,{}}});
        return avatar["bones"].size();
    }

    Fixture() {
        const auto root = add("root","root",0,{0,0,0});
        const auto hips = add("hips","pelvis",root,{0,0,94});
        const auto chest = add("chest","spine_03",hips,{0,0,130});
        const auto head = add("head","head",chest,{0,0,160});
        helper = add("morph_helper","",head,{0,0,161})-1;
        avatar["bones"][helper]["expressions"] = {
            {"face",{{"eyes_closed",{0,0,-.03}},{"smile",{0,.01,0}},{"frown",{0,-.01,0}},{"mouth_a",{.1,0,0}}}},
            {"second",{{"shape",{.02,0,0}}}}
        };
        for (const std::string side : {"l","r"}) {
            const double sign = side == "l" ? 1 : -1;
            const auto shoulder = add(side+"_shoulder","upperarm_"+side,chest,{10*sign,0,138});
            const auto elbow = add(side+"_elbow","lowerarm_"+side,shoulder,{27*sign,0,138});
            const auto h = add(side+"_hand","hand_"+side,elbow,{44*sign,0,138});
            const auto thigh = add(side+"_thigh","thigh_"+side,hips,{8*sign,0,89});
            const auto knee = add(side+"_knee","calf_"+side,thigh,{8*sign,0,46});
            const auto f = add(side+"_foot","foot_"+side,knee,{8*sign,0,3});
            if (side == "l") { hand=h-1; foot=f-1; }
        }
        avatar["expressions"] = {
            {"channels", json::array({
                {{"id","eyes_closed"},{"name","eyes_closed"},{"min",0},{"max",1},{"default",0}},
                {{"id","smile"},{"name","smile"},{"min",0},{"max",1},{"default",0},{"group","emotion"}},
                {{"id","frown"},{"name","frown"},{"min",0},{"max",1},{"default",0},{"group","emotion"}},
                {{"id","mouth_a"},{"name","mouth_a"},{"min",0},{"max",1},{"default",0}},
                {{"id","shape"},{"name","shape"},{"min",-1},{"max",1},{"default",.25},{"scale",.5},{"baseline",.25}},
            })},
            {"blink","eyes_closed"},{"automatic",true},{"idle",true},
            {"units",{{"face",{"eyes_closed","smile","frown","mouth_a"}},{"second",{"shape"}}}}
        };
    }

    std::vector<Transform> samples(const Pose& p) const {
        std::vector<Transform> result;
        for (const auto& name : p.source_names()) {
            const auto found = std::find_if(reference.begin(),reference.end(),[&](const auto& row) { return row.name == name; });
            check(found != reference.end(),"unexpected source mapping");
            result.push_back(found->reference);
        }
        return result;
    }
};

void test_face_and_physics() {
    Fixture f;
    Pose pose(f.avatar,f.reference);
    FaceState face(f.avatar);
    face.select(f.selected);
    pose.select(f.selected);
    const auto source = f.samples(pose);
    const auto offset = [&]() {
        return pose.animated()[f.helper].p - pose.animated()[f.helper-1].p;
    };
    check(face.rows().size() == 8,"visible channels");
    pose.animate(source,.08,false,false,face);
    near(offset().z,-2);
    pose.animate(source,.22,false,false,face);
    near(offset().z,1);
    near(offset().x,.6);
    face.action("faceSet","eyes_closed",.5);
    pose.animate(source,3.58,false,false,face);
    near(offset().z,-.5);
    face.action("faceSet","smile",1);
    pose.animate(source,0,false,false,face);
    near(offset().y,1);
    face.action("faceSet","frown",1);
    pose.animate(source,0,false,false,face);
    near(offset().y,-1);
    face.action("faceReset");
    pose.animate(source,.08,false,false,face);
    near(offset().z,-2);

    f.selected={"second"};
    pose.select(f.selected);
    face.select(f.selected);
    check(face.rows().size() == 1 && face.rows().front().key == "shape","variant channel visibility");
    face.action("faceSet","shape",1);
    pose.animate(source,0,false,false,face);
    near(offset().x,3);
    near(offset().z,1);
    auto simulated = pose.animated();
    std::vector<unsigned char> written(simulated.size());
    const std::size_t parent = f.helper-1;
    written[parent]=1;
    simulated[parent]={{10,20,30},{0,0,std::sqrt(.5),std::sqrt(.5)}};
    const auto& display = pose.compose(simulated,written);
    near(display[f.helper].p.x,10);
    near(display[f.helper].p.y,23);
    near(display[f.helper].p.z,31);
    near(pose.animated()[f.helper].p.x,3);
}

void test_limbs_and_writes() {
    const Fixture f;
    Pose pose(f.avatar,f.reference);
    FaceState face(f.avatar);
    auto source = f.samples(pose);
    const auto endpoint = [&](const std::string& name, const Vec3& t) {
        const auto& names = pose.source_names();
        const auto i = std::find(names.begin(),names.end(),name)-names.begin();
        check(static_cast<std::size_t>(i) < source.size(),"no source endpoint");
        source[i].p=t;
    };
    endpoint("hand_l",{30,14,138});
    endpoint("foot_l",{8,12,20});
    pose.animate(source,0,false,false,face);
    const auto uncorrected = pose.animated();
    near(uncorrected[f.hand].p.x,44);
    near(uncorrected[f.foot].p.z,3);
    pose.animate(source,.18,true,true,face);
    near(pose.animated()[f.hand].p.x,30);
    near(pose.animated()[f.hand].p.y,14);
    near(pose.animated()[f.foot].p.y,12);
    near(pose.animated()[f.foot].p.z,20);
    pose.animate(source,.14,false,true,face);
    near(pose.animated()[f.foot].p.z,3);

    const auto& render = pose.palette_bones(0);
    check(pose.writes(render).size() == render.size(),"initial commit did not write all bones");
    check(pose.writes(render).empty(),"unchanged transforms were committed again");
    endpoint("root",{1,2,3});
    pose.animate(source,0,false,false,face);
    check(pose.writes(render).size() < render.size(),"local pose cache did not propagate parent motion");
    check(pose.writes(render,true).size() == render.size(),"force commit did not refresh leaders");
}

void test_reference_display_names() {
    Fixture f;
    f.reference.front().name = "Root";
    f.reference[1].name = "Pelvis";
    Pose pose(f.avatar, f.reference);
    check(pose.source_names().at(0) == "Root", "root FName display case was lost");
    check(pose.source_names().at(1) == "Pelvis", "pelvis FName display case was lost");
    check(f.samples(pose).size() == f.reference.size(), "FName display case changed bone matches");
}

} // namespace

int main() {
    test_face_and_physics();
    test_limbs_and_writes();
    test_reference_display_names();
    std::cout << "PASS native pose mapping, arm and leg IK, face timing and values, physics descendants, palette writes\n";
}
