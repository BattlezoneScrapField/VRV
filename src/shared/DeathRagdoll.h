#pragma once
#include "WreckBox.h"
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include <vector>

namespace vrv { namespace ragdoll {
using wreck::Add;
using wreck::Cross;
using wreck::Dot;
using wreck::Scale;
using wreck::Sub;

inline float Length(Vector v) { return std::sqrt(Dot(v, v)); }
inline bool Finite(Vector v) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}
inline Vector Limit(Vector v, float maximum) {
    const float length = Length(v);
    if(!std::isfinite(length)) return Vector(0, 0, 0);
    return length > maximum ? Scale(v, maximum / length) : v;
}
inline Vector Unit(Vector v, Vector fallback) {
    const float length = Length(v);
    return std::isfinite(length) && length > 0.0001f ? Scale(v, 1 / length) : fallback;
}

inline Matrix ParentLocal(const Matrix& world, const Matrix& parent) {
    const auto local = [&parent](Vector v) {
        return Vector(Dot(v, parent.right) / Dot(parent.right, parent.right),
            Dot(v, parent.up) / Dot(parent.up, parent.up), Dot(v, parent.front) / Dot(parent.front, parent.front));
    };
    return Matrix(local(world.right), local(world.up), local(world.front), local(Sub(world.posit, parent.posit)));
}

// Knee/Elbow: pilot hinges with a fixed anatomical bend direction. Neck: a
// dead walker's head assembly that slumps under its own weight.
enum class JointRole { Attachment, Core, Brace, Limb, Hinge, End, Ankle, Arm, ArmHinge, ArmEnd, Knee, Elbow, Neck };

inline bool Starts(std::string_view name, std::string_view prefix) { return name.substr(0, prefix.size()) == prefix; }
inline bool Has(std::string_view name, std::string_view part) { return name.find(part) != name.npos; }

inline JointRole BoneRole(std::string_view name, bool walker) {
    if(walker) {
        if(name == "main_body" || name == "mainbody" || name == "base") return JointRole::Core;
        if(name == "arm_l" || name == "arm_r") return JointRole::Arm;
        if(name == "elbow_l" || name == "elbow_r") return JointRole::ArmHinge;
        if(name == "forearm_l" || name == "forearm_r") return JointRole::ArmEnd;
        if(name == "lgun" || name == "rgun") return JointRole::Attachment;
        if(name == "neck" || name == "head" || name == "head2") return JointRole::Neck;
        // Manipulators: Hadean claws, Scion four-arm rig, Cerberi crane.
        const bool crane = name.size() == 6 && Starts(name, "jnt") && name[4] == '_' && (name[3] == '3' || name[3] == '6');
        if((Starts(name, "arm_") && Has(name, "_jnt")) || Has(name, "arm_shoulder") || (crane && name[5] == '1'))
            return JointRole::Arm;
        if(Starts(name, "grip_") || (Has(name, "arm_") && Has(name, "elbow")) || (crane && name[5] == '2'))
            return JointRole::ArmHinge;
        if((Has(name, "arm_") && Has(name, "wrist")) || (crane && name[5] == '3')) return JointRole::ArmEnd;
        const bool constructionLeg = name.size() == 6 && name.find("jnt") == 0 && name[4] == '_' &&
            (name[3] == '1' || name[3] == '2' || name[3] == '4' || name[3] == '5');
        if(name == "lquad" || name == "rquad" || name == "leg_l" || name == "leg_r" ||
           name == "lthigh" || name == "rthigh" || name.find("thigh_") == 0 ||
           (name.find("_thigh") != name.npos && name.find("piston_") != 0) ||
           name.find("leg_inner") != name.npos || (constructionLeg && name[5] == '1')) return JointRole::Limb;
        if(name.find("_ankle") != name.npos || name.find("ankle_") == 0 || name == "lankle" || name == "rankle")
            return JointRole::Ankle;
        if(name == "lcalf" || name == "rcalf" || name.find("_knee") != name.npos ||
           name.find("knee_") == 0 || name.find("lknee") == 0 || name.find("rknee") == 0 ||
           name.find("leg_middle") != name.npos || (constructionLeg && name[5] == '2'))
            return JointRole::Hinge;
        if(name == "lfoot" || name == "rfoot" || name.find("foot_") == 0 ||
           name.find("leg_outer") != name.npos || name == "eff1" || name == "eff2" || name == "eff4" || name == "eff5" ||
           ((name.find("leg_") == 0 || name.find("hindleg_") == 0) && name.find("_tip") != name.npos))
            return JointRole::End;
    } else {
        // ISDF/Scion/Cerberi pilots share one naming; the Hadean and elite
        // sniper rigs keep the Maya chain names (jnt26/24 legs, jnt23/19 arms).
        if(name == "hip" || name == "pelvis" || name == "cube1") return JointRole::Core;
        if(name == "torso" || name == "head") return JointRole::Brace;
        if(name == "larm" || name == "rarm" || name == "lthigh" || name == "rthigh" ||
           name == "jnt26_1" || name == "jnt24_1" || name == "jnt23_1" || name == "jnt19_1") return JointRole::Limb;
        if(name == "lknee" || name == "rknee" || name == "lcalf" || name == "rcalf" ||
           name == "jnt26_2" || name == "jnt24_2") return JointRole::Knee;
        if(name == "lfarm" || name == "rfarm" || name == "jnt23_2" || name == "jnt19_2") return JointRole::Elbow;
        if(name == "lankle" || name == "rnkle" || name == "rankle") return JointRole::Hinge;
        if(name == "lwrist" || name == "rwrist" || name == "lfoot" || name == "rfoot" || name == "lhand" ||
           name == "rhand" || name == "ltip" || name == "rtip" || name == "ltoe_tip" || name == "rtoe_tip" ||
           name == "toe_l" || name == "toe_r" || name == "eff26" || name == "eff24" || name == "eff31" ||
           name == "eff31_1" || name == "eff23" || name == "eff19") return JointRole::End;
    }
    return JointRole::Attachment;
}

class Body {
public:
    static constexpr size_t MaxJoints = 128;

private:
    struct Joint {
        Matrix start;
        Vector rest, point, velocity;
        int parent, child = -1;
        float radius, inverseMass;
        JointRole role;
        bool recovering = false;
        int leg = -1;
    };
    struct Link { int a, b; float minimum, maximum; int leg = -1; float flexedMaximum = 0; };
    struct NativeJoint { Matrix local; int parent; Vector hinge{1, 0, 0}; };
    std::vector<Joint> joints_;
    std::vector<Link> links_;
    std::vector<NativeJoint> native_;
    std::vector<Matrix> poses_;
    std::vector<int> simulated_;
    std::vector<int> legs_;
    int core_ = -1, axisX_ = -1, axisY_ = -1;
    bool walker_ = false;
    float time_ = 0;
    static constexpr unsigned SettleSteps = 25;
    unsigned quietSteps_ = 0;
    // T-960: a corpse that has been slow and supported for a moment is put
    // to sleep even if constraint noise keeps resetting the quiet counter.
    float supportedAt_ = -1.0f;
    // T-1026: fallback sleep timer for a limp corpse wedged on steep terrain
    // where trunkNormal stays near the lying cutoff despite zero movement.
    float stuckAt_ = -1.0f;
    std::array<float, MaxJoints> flex_{};
    // T-960: a pilot is a pelvis and a chest joined by a flexible spine, not
    // one welded brick. Cones keep each segment inside its anatomical range
    // (measured in the pelvis frame); bends keep knees and elbows folding
    // only the way a human joint folds.
    struct Cone { int a, b; Vector axis; float cosine; bool upper = false; };
    struct Bend { int upper, joint, lower; Vector side; bool upperFrame = false; };
    std::vector<Cone> cones_;
    std::vector<Bend> bends_;
    bool pilot_ = false;
    float scale_ = 1;
    int upper_ = -1, upperA_ = -1, upperB_ = -1;
    // T-966: a cone is a muscle limit while the body is still falling. Once a
    // corpse lies on the ground and stops moving, the spine goes limp so the
    // chest folds down instead of balancing the body upright on its hips.
    bool limp_ = false;

    Matrix PelvisFrame(bool rest = false) const {
        const auto& body = joints_[core_];
        const auto& x = joints_[axisX_];
        const auto& y = joints_[axisY_];
        return rest ? Frame(Sub(x.rest, body.rest), Sub(y.rest, body.rest)) :
            Frame(Sub(x.point, body.point), Sub(y.point, body.point));
    }

    Matrix ChestFrame(bool rest = false) const {
        if(upper_ < 0 || upperA_ < 0 || upperB_ < 0 || core_ < 0) return PelvisFrame(rest);
        const auto& a = joints_[upperA_];
        const auto& b = joints_[upperB_];
        const auto& body = joints_[core_];
        return rest ? Frame(Sub(b.rest, a.rest), Sub(Scale(Add(a.rest, b.rest), 0.5f), body.rest)) :
            Frame(Sub(b.point, a.point), Sub(Scale(Add(a.point, b.point), 0.5f), body.point));
    }

    void LinkRange(int a, int b, float shortest, float longest) {
        const float length = Length(Sub(joints_[a].point, joints_[b].point));
        links_.push_back({a, b, length * shortest, length * longest});
    }

    void AddCone(int a, int b, Vector axis, float angle, bool upper = false) {
        const auto frame = upper ? ChestFrame(true) : PelvisFrame(true);
        cones_.push_back({a, b, wreck::Unrotate(frame, Unit(axis, frame.up)), std::cos(angle), upper});
    }

    void SolveCone(const Cone& cone, const Matrix& frame) {
        // A limp corpse's spine has no muscle tone left; the chest may fold
        // over the pelvis instead of being held up at the standing limit.
        if(limp_ && cone.a == core_ && cone.b == upper_) return;
        auto& a = joints_[cone.a];
        auto& b = joints_[cone.b];
        const Vector delta = Sub(b.point, a.point);
        const float length = Length(delta);
        if(length < 0.0001f) return;
        const Vector axis = wreck::Rotate(frame, cone.axis);
        const Vector direction = Scale(delta, 1 / length);
        const float cosine = Dot(direction, axis);
        if(cosine >= cone.cosine) return;
        const Vector across = Unit(Sub(direction, Scale(axis, cosine)), Unit(Cross(axis, frame.right), frame.front));
        const float sine = std::sqrt((std::max)(0.0f, 1 - cone.cosine * cone.cosine));
        const Vector wanted = Scale(Add(Scale(axis, cone.cosine), Scale(across, sine)), length);
        // T-966: a full one-sided snap moved the chest up to half a metre in a
        // single pass. Ground clamping fought it, and the position jump became
        // velocity: a standing corpse launched itself 3 m into the air and
        // never slept. The limit is projected softly and split between both
        // ends; a dead joint still turns only the limb it limits.
        constexpr float relax = 0.35f;
        Vector fix = Scale(Sub(wanted, delta), relax);
        fix = Limit(fix, 0.02f * scale_);
        const float total = a.inverseMass + b.inverseMass;
        a.point = Sub(a.point, Scale(fix, a.inverseMass / total));
        b.point = Add(b.point, Scale(fix, b.inverseMass / total));
    }

    void SolveBend(const Bend& bend, const Matrix& frame) {
        auto& upper = joints_[bend.upper];
        auto& joint = joints_[bend.joint];
        auto& lower = joints_[bend.lower];
        const Vector line = Sub(lower.point, upper.point);
        const float lineSquared = Dot(line, line);
        if(lineSquared < 1e-6f) return;
        const Vector relative = Sub(joint.point, upper.point);
        const Vector offset = Sub(relative, Scale(line, Dot(relative, line) / lineSquared));
        Vector side = wreck::Rotate(frame, bend.side);
        side = Unit(Sub(side, Scale(line, Dot(side, line) / lineSquared)), side);
        const float wrong = Dot(offset, side);
        if(wrong >= 0) return;
        // T-966: the same cap as a cone. A knee far on the wrong side used to
        // be teleported back in one pass; the jump became velocity. Distribute
        // softly across the hinge and its two neighbours so floor clamps never fight it.
        const float mag = (std::min)((0.004f * scale_ - wrong) * 0.45f, 0.02f * scale_);
        const Vector push = Scale(side, mag);
        joint.point = Add(joint.point, Scale(push, 0.70f));
        upper.point = Sub(upper.point, Scale(push, 0.15f));
        lower.point = Sub(lower.point, Scale(push, 0.15f));
    }

    static void Aim(Matrix& pose, Vector from, Vector to) {
        if(!Finite(from) || !Finite(to)) return;
        const float cosine = (std::clamp)(Dot(from, to), -1.0f, 1.0f);
        Vector axis = Cross(from, to);
        if(cosine < -0.999f) axis = Cross(from, std::fabs(from.y) < 0.9f ? Vector(0, 1, 0) : Vector(1, 0, 0));
        const auto turn = Scale(Unit(axis, Vector(0, 1, 0)), std::acos(cosine));
        if(!Finite(turn)) return;
        const Vector r = wreck::Turn(pose.right, turn, 1);
        const Vector u = wreck::Turn(pose.up, turn, 1);
        const Vector f = wreck::Turn(pose.front, turn, 1);
        if(Finite(r) && Finite(u) && Finite(f)) {
            pose.right = r;
            pose.up = u;
            pose.front = f;
        }
    }

    void SolveLength(const Link& link) {
        auto& a = joints_[link.a];
        auto& b = joints_[link.b];
        const Vector delta = Sub(b.point, a.point);
        const float length = Length(delta);
        if(length < 0.0001f) {
            if(link.minimum > 0.0f) b.point = Add(a.point, Sub(b.rest, a.rest));
            return;
        }
        float maximum = link.maximum;
        if(link.leg >= 0) maximum -= flex_[link.leg] * (maximum - link.flexedMaximum);
        const float target = (std::clamp)(length, link.minimum, maximum);
        // SRC-843: under-relaxed projection. Soft convergence prevents constraint
        // fighting and joint explosion while preserving bone lengths.
        const auto correction = Scale(delta, 0.88f * (length - target) / (length * (a.inverseMass + b.inverseMass)));
        a.point = Add(a.point, Scale(correction, a.inverseMass));
        b.point = Sub(b.point, Scale(correction, b.inverseMass));
    }

    // SRC-843: a bone keeps its exact length, while the brace network that
    // only stiffens the torso gets 3% of slack so it never fights the pose
    // forever and shivers the unit on the ground.
    void LinkLength(int a, int b) {
        const float length = Length(Sub(joints_[a].point, joints_[b].point));
        links_.push_back({a, b, length, length});
    }

    void LinkLengthSlack(int a, int b) {
        const float length = Length(Sub(joints_[a].point, joints_[b].point));
        links_.push_back({a, b, length * 0.97f, length * 1.03f});
    }

    static Matrix Frame(Vector a, Vector b) {
        const Vector right = Unit(a, Vector(1, 0, 0));
        const Vector reference = std::fabs(right.y) < 0.9f ? Vector(0, 1, 0) : Vector(1, 0, 0);
        const Vector perpendicular = Unit(Sub(reference, Scale(right, Dot(right, reference))), Vector(0, 0, 1));
        const Vector up = Unit(Sub(b, Scale(right, Dot(right, b))), perpendicular);
        return Matrix(right, up, Cross(right, up), Vector(0, 0, 0));
    }

    static Vector Remap(const Matrix& from, const Matrix& to, Vector value) {
        return Add(Add(Scale(to.right, Dot(value, from.right)), Scale(to.up, Dot(value, from.up))),
            Scale(to.front, Dot(value, from.front)));
    }

    static Matrix Compose(const Matrix& local, const Matrix& moved) {
        const auto rotate = [&moved](Vector v) {
            return Add(Add(Scale(moved.right, v.x), Scale(moved.up, v.y)), Scale(moved.front, v.z));
        };
        return Matrix(rotate(local.right), rotate(local.up), rotate(local.front), Add(moved.posit, rotate(local.posit)));
    }

    static Matrix Follow(const Matrix& rest, const Matrix& basis, const Matrix& moved) {
        return Compose(ParentLocal(rest, basis), moved);
    }

    void RebuildWalkerRig() {
        for(size_t i = 1; i < native_.size(); ++i) {
            const auto& bind = native_[i];
            const auto desired = poses_[i];
            auto placed = Compose(bind.local, poses_[bind.parent]);
            const auto role = joints_[i].role;
            if(role == JointRole::Limb || role == JointRole::Hinge || role == JointRole::Ankle || role == JointRole::End ||
               role == JointRole::Arm || role == JointRole::ArmHinge || role == JointRole::ArmEnd) {
                // Solver points guide joint rotation. The actual model
                // always uses its native local translation and scale.
                const auto r = Unit(placed.right, Vector(1, 0, 0));
                const auto u = Unit(placed.up, Vector(0, 1, 0));
                const auto f = Unit(placed.front, Vector(0, 0, 1));
                const auto toRight = Unit(desired.right, r);
                const auto toUp = Unit(desired.up, u);
                const auto toFront = Unit(desired.front, f);
                const float trace = Dot(r, toRight) + Dot(u, toUp) + Dot(f, toFront);
                const auto crossed = Add(Add(Cross(r, toRight), Cross(u, toUp)), Cross(f, toFront));
                Vector turn;
                if(role == JointRole::Limb || role == JointRole::Arm) {
                    const float angle = std::acos((std::clamp)((trace - 1.0f) * 0.5f, -1.0f, 1.0f));
                    turn = Scale(Unit(crossed, r), (std::min)(1.1f, angle));
                } else {
                    const auto axis = Unit(Add(Add(Scale(r, bind.hinge.x), Scale(u, bind.hinge.y)), Scale(f, bind.hinge.z)), r);
                    const float parallel = Dot(axis, r) * Dot(axis, toRight) + Dot(axis, u) * Dot(axis, toUp) +
                        Dot(axis, f) * Dot(axis, toFront);
                    const float travel = (role == JointRole::Hinge || role == JointRole::ArmHinge) ? 1.4f : 0.8f;
                    const float angle = std::atan2(Dot(axis, crossed), trace - parallel);
                    turn = Scale(axis, (std::clamp)(angle, -travel, travel));
                }
                placed.right = wreck::Turn(placed.right, turn, 1);
                placed.up = wreck::Turn(placed.up, turn, 1);
                placed.front = wreck::Turn(placed.front, turn, 1);
            }
            poses_[i] = placed;
        }
    }

    void UpdatePoses() {
        if(core_ >= 0) {
            const auto& body = joints_[core_];
            const auto& x = joints_[axisX_];
            const auto& y = joints_[axisY_];
            const auto before = Frame(Sub(x.rest, body.rest), Sub(y.rest, body.rest));
            const auto current = Frame(Sub(x.point, body.point), Sub(y.point, body.point));
            poses_[core_] = Matrix(Remap(before, current, body.start.right), Remap(before, current, body.start.up),
                Remap(before, current, body.start.front), Add(body.point, Remap(before, current, Sub(body.start.posit, body.rest))));
        }
        for(size_t i = 0; i < poses_.size(); ++i) {
            if(static_cast<int>(i) == core_) continue;
            const auto& joint = joints_[i];
            if(joint.parent < 0) poses_[i] = joint.start;
            else poses_[i] = Follow(joint.start, joints_[joint.parent].start, poses_[joint.parent]);
            if(joint.role == JointRole::Attachment) continue;
            auto& pose = poses_[i];
            const Vector followed = pose.posit;
            pose.posit = joint.point;
            if(pilot_ && static_cast<int>(i) == upper_ && upperB_ >= 0) {
                // The chest turns with its shoulder line, not with the pelvis.
                const auto& a = joints_[upperA_];
                const auto& b = joints_[upperB_];
                const auto& body = joints_[core_];
                const auto before = Frame(Sub(b.rest, a.rest), Sub(Scale(Add(a.rest, b.rest), 0.5f), body.rest));
                const auto current = Frame(Sub(b.point, a.point), Sub(Scale(Add(a.point, b.point), 0.5f), body.point));
                pose.right = Remap(before, current, joint.start.right);
                pose.up = Remap(before, current, joint.start.up);
                pose.front = Remap(before, current, joint.start.front);
                continue;
            }
            if(pilot_ && joint.role == JointRole::Brace && joint.parent >= 0 &&
               joints_[joint.parent].role == JointRole::Brace) {
                // The head nods on its neck toward where the solver put it.
                const auto& parent = joints_[joint.parent];
                const Vector from = Sub(followed, poses_[joint.parent].posit);
                const Vector to = Sub(joint.point, parent.point);
                if(Length(from) > 0.01f && Length(to) > 0.01f) Aim(pose, Unit(from, pose.up), Unit(to, pose.up));
                continue;
            }
            if(joint.child < 0 || joint.role == JointRole::Brace) continue;
            const auto& other = joints_[joint.child];
            const auto initial = Sub(other.start.posit, joint.start.posit);
            const auto current = Sub(other.point, joint.point);
            if(Length(initial) < 0.025f || Length(current) < 0.025f) continue;
            const auto tip = Follow(other.start, joint.start, pose);
            const Vector from = Unit(Sub(tip.posit, pose.posit), pose.up);
            Aim(pose, from, Unit(current, from));
        }
        RebuildWalkerRig();
    }

public:
    bool Start(const std::vector<Matrix>& pose, const std::vector<int>& parents,
               Vector velocity, Vector spin, bool walker, float now, const std::vector<JointRole>& roles = {},
               std::optional<Vector> chassis = {}, Vector facing = Vector(0, 0, 0)) {
        if(pose.size() < 4 || pose.size() > MaxJoints || pose.size() != parents.size()) return false;
        if(!roles.empty() && (roles.size() != pose.size() || pose.size() + 2 > MaxJoints)) return false;
        joints_.clear();
        links_.clear();
        native_.clear();
        simulated_.clear();
        legs_.clear();
        cones_.clear();
        bends_.clear();
        upper_ = upperA_ = upperB_ = -1;
        flex_.fill(0);
        poses_ = pose;
        const auto core = std::find(roles.begin(), roles.end(), JointRole::Core);
        if(!roles.empty() && core == roles.end()) return false;
        core_ = roles.empty() ? -1 : static_cast<int>(std::distance(roles.begin(), core));
        walker_ = walker;
        pilot_ = !walker && core_ >= 0;
        scale_ = 1;
        if(pilot_) {
            // Contact radii follow the body: a 1.8 m trooper and a tiny or
            // giant modded pilot both rest on their own mesh surface.
            Vector low(1e30f, 1e30f, 1e30f), high(-1e30f, -1e30f, -1e30f);
            for(size_t i = 0; i < pose.size(); ++i) {
                if(roles[i] == JointRole::Attachment) continue;
                const auto p = pose[i].posit;
                low = Vector((std::min)(low.x, p.x), (std::min)(low.y, p.y), (std::min)(low.z, p.z));
                high = Vector((std::max)(high.x, p.x), (std::max)(high.y, p.y), (std::max)(high.z, p.z));
            }
            const float diagonal = Length(Sub(high, low));
            if(std::isfinite(diagonal)) scale_ = (std::clamp)(diagonal / 1.95f, 0.05f, 3.0f);
        }
        quietSteps_ = 0;
        supportedAt_ = -1.0f;
        stuckAt_ = -1.0f;
        limp_ = false;
        const bool hasChassis = walker && core_ >= 0 && chassis && Finite(*chassis);
        const Vector origin = hasChassis ? *chassis : pose[core_ >= 0 ? core_ : 0].posit;
        time_ = now;
        velocity = Limit(velocity, walker ? 18.0f : 30.0f);
        spin = Limit(spin, walker ? 0.5f : 3.5f);
        std::vector<int> braces;
        for(size_t i = 0; i < pose.size(); ++i) {
            const int nativeParent = parents[i];
            int parent = nativeParent;
            if((i == 0 && parent != -1) || (i && (parent < 0 || parent >= static_cast<int>(i)))) return false;
            const auto point = hasChassis && static_cast<int>(i) == core_ ? origin : pose[i].posit;
            const auto offset = Sub(point, origin);
            if(!Finite(offset) || Length(offset) > 30 ||
               Dot(pose[i].right, pose[i].right) < 1e-5f || Dot(pose[i].up, pose[i].up) < 1e-5f ||
               Dot(pose[i].front, pose[i].front) < 1e-5f) return false;
            const auto role = roles.empty() ? JointRole::Hinge : roles[i];
            if(core_ >= 0) {
                if(role != JointRole::Attachment)
                    while(parent >= 0 && roles[parent] == JointRole::Attachment) parent = parents[parent];
                if(pilot_) {
                    // Arms hang from the chest and the head from the neck;
                    // only orphaned segments fall back onto the pelvis.
                    const bool trunk = parent >= 0 && (roles[parent] == JointRole::Core || roles[parent] == JointRole::Brace);
                    if(parent < 0 || ((role == JointRole::Brace || role == JointRole::Limb) && !trunk)) parent = core_;
                } else if(parent < 0 || role == JointRole::Brace || role == JointRole::Limb) parent = core_;
                if(role == JointRole::Core) parent = -1;
            }
            const bool anchored = role == JointRole::Core || role == JointRole::Brace || role == JointRole::Limb;
            // SRC-843: parts sank into the terrain on the old 7.5/14 cm
            // contact radii; keep each limb centre clear of its mesh.
            float radius = hasChassis ? (role == JointRole::Core ? 0.85f : 0.45f) :
                walker ? (role == JointRole::End ? 1.5f : 0.5f) : (anchored ? 0.3f : 0.22f);
            if(pilot_) {
                const bool head = role == JointRole::Brace && parent >= 0 && roles[parent] == JointRole::Brace;
                const float size = role == JointRole::Core ? 0.13f : role == JointRole::Brace ? (head ? 0.12f : 0.14f) :
                    role == JointRole::Limb ? 0.10f : (role == JointRole::Knee || role == JointRole::Elbow) ? 0.075f :
                    role == JointRole::Hinge ? 0.065f : 0.045f;
                radius = size * scale_;
            }
            const float inverseMass = hasChassis ? (role == JointRole::Core ? 0.08f : anchored ? 0.18f : 0.8f) :
                (role == JointRole::Core ? 0.25f : anchored ? 0.5f : 1.0f);
            joints_.push_back({pose[i], point, point, Limit(Add(velocity, Cross(spin, offset)), walker ? 20.0f : 34.0f),
                parent, -1, radius, inverseMass, role});
            if(hasChassis) {
                native_.push_back({nativeParent < 0 ? pose[i] : ParentLocal(pose[i], pose[nativeParent]), nativeParent});
                if(role == JointRole::Limb) {
                    joints_.back().leg = static_cast<int>(i);
                    legs_.push_back(static_cast<int>(i));
                } else if(parent >= 0 && static_cast<size_t>(parent) < i) {
                    joints_.back().leg = joints_[parent].leg;
                }
            }
            if(anchored && !pilot_) braces.push_back(static_cast<int>(i));
            if(role != JointRole::Attachment) simulated_.push_back(static_cast<int>(i));
        }
        std::vector<int> cluster;
        if(core_ >= 0) {
            const auto probe = [&](Vector offset) {
                const int id = static_cast<int>(joints_.size());
                auto rest = pose[core_];
                rest.posit = Add(origin, offset);
                joints_.push_back({rest, rest.posit, rest.posit,
                    Limit(Add(velocity, Cross(spin, offset)), walker ? 20.0f : 34.0f), core_, -1,
                    walker ? 0.55f : pilot_ ? 0.08f * scale_ : 0.13f, hasChassis ? 0.12f : 0.7f, JointRole::Brace});
                braces.push_back(id);
                simulated_.push_back(id);
                return id;
            };
            const Vector right = Unit(Vector(pose.front().right.x, 0, pose.front().right.z), Vector(1, 0, 0));
            axisX_ = probe(Scale(right, walker ? 2.0f : pilot_ ? 0.18f * scale_ : 0.25f));
            axisY_ = probe(Vector(0, walker ? 1.7f : pilot_ ? 0.20f * scale_ : 0.32f, 0));
            if(pilot_) braces.insert(braces.begin(), core_);
            else for(size_t i = 0; i < braces.size(); ++i)
                for(size_t j = i + 1; j < braces.size(); ++j) LinkLengthSlack(braces[i], braces[j]);
        }
        if(pilot_) {
            // Pelvis (core, probes, thighs) and chest (torso, shoulders) are
            // two rigid segments; the spine between them bends and twists.
            cluster.assign(joints_.size(), -1);
            std::vector<std::vector<int>> members(1, braces);
            for(int id : braces) cluster[id] = 0;
            for(size_t i = 0; i < pose.size(); ++i) {
                const auto& joint = joints_[i];
                if(joint.role == JointRole::Brace && joint.parent == core_) {
                    cluster[i] = static_cast<int>(members.size());
                    members.push_back({static_cast<int>(i)});
                    if(upper_ < 0) upper_ = static_cast<int>(i);
                } else if(joint.role == JointRole::Limb && joint.parent >= 0 && cluster[joint.parent] >= 0) {
                    cluster[i] = cluster[joint.parent];
                    members[cluster[i]].push_back(static_cast<int>(i));
                    if(cluster[i] > 0 && members[cluster[i]].front() == upper_) {
                        if(upperA_ < 0) upperA_ = static_cast<int>(i);
                        else if(upperB_ < 0) upperB_ = static_cast<int>(i);
                    }
                }
            }
            if(upperB_ < 0) upperA_ = -1;
            for(size_t c = 0; c < members.size(); ++c) {
                const auto& group = members[c];
                for(size_t i = 0; i < group.size(); ++i)
                    for(size_t j = i + 1; j < group.size(); ++j) LinkLengthSlack(group[i], group[j]);
                if(!c) continue;
                const int torso = group.front();
                LinkLength(core_, torso);
                // T-1026: allow realistic spine bend/slump when limp instead of
                // locking shoulders into a rigid 7% plank relative to the pelvis.
                for(int id : group) if(id != torso) LinkRange(core_, id, 0.72f, 1.12f);
                // T-960: the spine limit applies to the chest itself. A limb
                // never gets a pelvis-relative cone: dragging a leg with the
                // torso flipped a standing corpse over its own feet.
                const auto reach = Sub(joints_[torso].rest, joints_[core_].rest);
                if(Length(reach) > 0.06f * scale_) AddCone(core_, torso, reach, 0.55f, false);
            }
            // Only add cones for joints not already welded inside a rigid cluster;
            // head/neck cones evaluate in the chest frame so spine bending never fights them.
            for(size_t i = 0; i < pose.size(); ++i) {
                const auto& joint = joints_[i];
                if(joint.role != JointRole::Brace || joint.parent < 0 || joints_[joint.parent].role != JointRole::Brace) continue;
                LinkLength(joint.parent, static_cast<int>(i));
                const auto neck = Sub(joint.rest, joints_[joint.parent].rest);
                if(Length(neck) > 0.03f * scale_)
                    AddCone(joint.parent, static_cast<int>(i), neck, 0.95f, cluster[joint.parent] > 0);
                if(cluster[joint.parent] > 0)
                    for(int id : members[cluster[joint.parent]])
                        if(id != joint.parent) LinkRange(static_cast<int>(i), id, 0.85f, 1.1f);
            }
        }
        unsigned movingLinks = 0;
        for(int i : simulated_) {
            auto& joint = joints_[i];
            if(joint.parent < 0 || joint.role == JointRole::Brace || joint.role == JointRole::Limb) continue;
            auto& parent = joints_[joint.parent];
            const float span = Length(Sub(joint.point, parent.point));
            LinkLength(joint.parent, i);
            if(span > 0.025f) {
                ++movingLinks;
                if(parent.child < 0 || span > Length(Sub(joints_[parent.child].point, parent.point))) parent.child = i;
            }
            if(parent.parent < 0 || span < 0.025f || parent.role == JointRole::Limb) continue;
            const auto grandparent = joints_[parent.parent].point;
            const float upper = Length(Sub(parent.point, grandparent));
            const float across = Length(Sub(joint.point, grandparent));
            if(upper > 0.025f) {
                const float squared = upper * upper + span * span;
                if(joint.leg >= 0 && parent.role == JointRole::Hinge) {
                    const float twiceProduct = 2 * upper * span;
                    const float restAngle = std::acos((std::clamp)((across * across - squared) / twiceProduct, -1.0f, 1.0f));
                    constexpr float maxBend = 2.62f;
                    const float limit = std::sqrt((std::max)(0.0f, squared + std::cos(maxBend) * twiceProduct));
                    const float relaxed = (std::min)(maxBend, restAngle + 0.60f);
                    const float flexed = std::sqrt((std::max)(0.0f, squared + std::cos(relaxed) * twiceProduct));
                    const float reach = (std::min)(across, flexed);
                    links_.push_back({parent.parent, i, (std::min)(across, limit), across, joint.leg, reach});
                } else {
                    // Knees and elbows fold to ~35 degrees; other joints keep
                    // the old ~71 degree floor.
                    const bool deep = parent.role == JointRole::Knee || parent.role == JointRole::Elbow;
                    const float limit = std::sqrt((std::max)(0.0f, squared - (walker ? 0.0f : deep ? 1.64f : 0.64f) * upper * span));
                    links_.push_back({parent.parent, i, (std::min)(across, limit), upper + span});
                }
            }
        }
        if(pilot_) {
            const auto frame = PelvisFrame(true);
            Vector forward = Vector(facing.x, 0, facing.z);
            const bool facingKnown = Length(forward) > 0.01f && Finite(forward);
            forward = Unit(forward, frame.front);
            for(int i : simulated_) {
                const auto& joint = joints_[i];
                if(joint.parent < 0 || static_cast<size_t>(i) >= pose.size()) continue;
                const auto& parent = joints_[joint.parent];
                if(parent.role == JointRole::Limb && joint.role != JointRole::Limb && joint.role != JointRole::Brace) {
                    // Hip: a leg swings well forward, less back. Shoulder:
                    // nearly a hemisphere around the rest direction.
                    const auto rest = Unit(Sub(joint.rest, parent.rest), frame.up);
                    const bool leg = cluster[joint.parent] == 0;
                    const bool upperBody = cluster[joint.parent] > 0;
                    Vector axis = rest;
                    if(leg && facingKnown) {
                        const auto ahead = Sub(forward, Scale(rest, Dot(forward, rest)));
                        if(Length(ahead) > 0.1f) axis = Add(Scale(rest, 0.94f), Scale(Unit(ahead, forward), 0.34f));
                    }
                    if(Length(Sub(joint.rest, parent.rest)) > 0.03f * scale_)
                        AddCone(joint.parent, i, axis, leg ? 1.1f : 1.75f, upperBody);
                }
                if((joint.role != JointRole::Knee && joint.role != JointRole::Elbow) || joint.child < 0) continue;
                const auto& lower = joints_[joint.child];
                const auto line = Sub(lower.rest, parent.rest);
                const float lineSquared = Dot(line, line);
                if(lineSquared < 1e-4f) continue;
                const auto relative = Sub(joint.rest, parent.rest);
                const auto offset = Sub(relative, Scale(line, Dot(relative, line) / lineSquared));
                // Trust the death pose when it is visibly bent; otherwise a
                // knee points the way the trooper faced, an elbow behind him.
                Vector side;
                if(Length(offset) > 0.015f * scale_) side = Unit(offset, forward);
                else if(facingKnown) side = joint.role == JointRole::Knee ? forward : Scale(forward, -1);
                else continue;
                const bool upperBody = joint.role == JointRole::Elbow && upper_ >= 0 && upperB_ >= 0;
                const auto bendFrame = upperBody ? ChestFrame(true) : frame;
                bends_.push_back({joint.parent, i, joint.child, wreck::Unrotate(bendFrame, side), upperBody});
                if(joint.role == JointRole::Knee) {
                    // A dead trooper's knees give way instead of locking.
                    auto& knee = joints_[i];
                    knee.velocity = Add(knee.velocity, Scale(side, 0.6f * scale_));
                }
            }
        }
        if(hasChassis) {
            for(int i : simulated_) {
                if(static_cast<size_t>(i) >= native_.size()) continue;
                const auto& joint = joints_[i];
                if(joint.parent < 0 || joint.child < 0) continue;
                const auto& rest = joint.start;
                const auto upper = Sub(joint.rest, joints_[joint.parent].rest);
                const auto lower = Sub(joints_[joint.child].rest, joint.rest);
                const auto axis = Unit(Cross(upper, lower), Unit(rest.right, Vector(1, 0, 0)));
                native_[i].hinge = Vector(Dot(axis, Unit(rest.right, axis)), Dot(axis, Unit(rest.up, axis)),
                    Dot(axis, Unit(rest.front, axis)));
            }
        }
        UpdatePoses();
        return movingLinks >= 3;
    }

    // T-960: a shot or blast hits the chest; the feet stay planted by their
    // friction, so the body pitches over them instead of sliding upright.
    void HitUpper(Vector direction, float speed) {
        if(!pilot_ || !(speed > 0) || !Finite(direction)) return;
        const auto push = Unit(Vector(direction.x, 0, direction.z), Vector(0, 0, 0));
        const auto& body = joints_[core_];
        for(int i : simulated_) {
            auto& joint = joints_[i];
            const float height = (joint.point.y - body.point.y) / scale_;
            const float share = (std::clamp)(height * 1.6f, -0.25f, 1.0f);
            joint.velocity = Limit(Add(joint.velocity, Scale(push, speed * share)), 34.0f);
        }
        quietSteps_ = 0;
        supportedAt_ = -1.0f;
        stuckAt_ = -1.0f;
    }

    void Impulse(Vector center, Vector direction, float speed, float radius) {
        if(!(speed > 0 && radius > 0) || !Finite(center) || !Finite(direction)) return;
        for(int i : simulated_) {
            auto& joint = joints_[i];
            const auto offset = Sub(joint.point, center);
            const float falloff = (std::max)(0.0f, 1.0f - Length(offset) / radius);
            if(falloff == 0.0f) continue;
            const auto away = Unit(Add(offset, Scale(direction, 0.35f)), direction);
            auto kick = Scale(away, speed * falloff);
            kick.y = (std::min)(kick.y, 2.5f);
            joint.velocity = Limit(Add(joint.velocity, kick), walker_ ? 20.0f : 34.0f);
            quietSteps_ = 0;
            supportedAt_ = -1.0f;
            stuckAt_ = -1.0f;
        }
    }

    template<class Floor>
    void Advance(float now, float gravity, Floor floor) {
        constexpr float step = 1.0f / 120.0f;
        if(now < time_) return;
        if(quietSteps_ == SettleSteps) {
            time_ = now;
            return;
        }
        time_ = (std::max)(time_, now - 0.25f);
        if(now - time_ < step) return;
        constexpr float burialDepth = 0.3f;
        constexpr float recovery = 2.5f * step;
        constexpr float contactSlop = 0.001f;
        const float maxSpeed = walker_ ? 20.0f : 34.0f;
        while(now - time_ >= step) {
            Vector before[MaxJoints];
            Vector momentum[MaxJoints];
            float ground[MaxJoints];
            Vector slopeNormal(0, 1, 0);
            if(pilot_ && core_ >= 0) {
                const Vector cp = joints_[core_].point;
                constexpr float d = 0.25f;
                const float hx1 = floor(cp.x + d, cp.z), hx0 = floor(cp.x - d, cp.z);
                const float hz1 = floor(cp.x, cp.z + d), hz0 = floor(cp.x, cp.z - d);
                if(std::isfinite(hx1) && std::isfinite(hx0) && std::isfinite(hz1) && std::isfinite(hz0)) {
                    const float gx = (hx1 - hx0) / (2.0f * d);
                    const float gz = (hz1 - hz0) / (2.0f * d);
                    slopeNormal = Unit(Vector(-gx, 1.0f, -gz), Vector(0, 1, 0));
                }
            }
            const float radiusScale = pilot_ ? 1.0f / (std::max)(0.65f, slopeNormal.y) : 1.0f;
            for(int i : simulated_) {
                auto& joint = joints_[i];
                before[i] = joint.point;
                joint.velocity.y -= gravity * step;
                joint.velocity = Limit(joint.velocity, maxSpeed);
                momentum[i] = joint.velocity;
                joint.point = Add(joint.point, Scale(joint.velocity, step));
            }
            for(int pass = 0; pass < 12; ++pass) {
                for(const Link& link : links_) SolveLength(link);
                if(pilot_) {
                    const auto pelvisFrame = PelvisFrame();
                    const auto chestFrame = ChestFrame();
                    for(const Cone& cone : cones_) SolveCone(cone, cone.upper ? chestFrame : pelvisFrame);
                    for(const Bend& bend : bends_) SolveBend(bend, bend.upperFrame ? chestFrame : pelvisFrame);
                }
                // Link projections also move joints horizontally. Sample the
                // floor at each corrected position, including on a ridge.
                for(int i : simulated_) {
                    auto& point = joints_[i].point;
                    ground[i] = floor(point.x, point.z) + joints_[i].radius * radiusScale;
                    if(!std::isfinite(ground[i])) continue;
                    const float depth = ground[i] - before[i].y;
                    const float support = (joints_[i].recovering || depth > burialDepth) && depth > recovery
                        ? before[i].y + recovery : ground[i];
                    if(point.y < support) point.y = support;
                }
            }
            bool supported = false, quiet = true;
            std::array<bool, MaxJoints> planted{};
            for(int i : simulated_) {
                auto& joint = joints_[i];
                const auto displacement = Sub(joint.point, before[i]);
                const bool contact = std::isfinite(ground[i]) && joint.point.y <= ground[i] + contactSlop;
                const bool buried = contact && joint.point.y < ground[i] - contactSlop;
                joint.recovering = buried;
                const float incoming = joint.velocity.y;
                joint.velocity = Scale(displacement, 1 / step);
                if(contact) {
                    supported = true;
                    if(joint.leg >= 0 && joint.role != JointRole::Limb) planted[joint.leg] = true;
                    const float planar2 = joint.velocity.x * joint.velocity.x + joint.velocity.z * joint.velocity.z;
                    // Real static/Coulomb friction on terrain: once a limp corpse slows down,
                    // dirt/rock grips joints instead of letting 35-45 deg slopes ratchet forever.
                    const float friction = !limp_ ? 0.68f : planar2 < 0.04f ? 0.12f : planar2 < 0.36f ? 0.35f : 0.62f;
                    joint.velocity.x *= friction;
                    joint.velocity.z *= friction;
                    if(limp_ && planar2 < 0.0025f) { joint.velocity.x = 0.0f; joint.velocity.z = 0.0f; }
                    // Only impact speed can cause a rebound. Constraint
                    // projection and burial recovery carry no impact energy.
                    joint.velocity.y = !buried && incoming < -1.6f ? -incoming * 0.03f : 0.0f;
                } else {
                    joint.velocity = Scale(joint.velocity, 0.997f);
                }
                joint.velocity = Limit(joint.velocity, maxSpeed);
                // T-966: constraint solving may not create speed. Ground
                // clamping and link projection used to turn a body sliding on
                // flat ground into a pole-vault: the core gained 8 m/s upward
                // while the corpse had already stopped.
                const float gained = Length(joint.velocity);
                const float budget = Length(momentum[i]);
                if(gained > budget) joint.velocity = Scale(joint.velocity, budget / gained);
                if(buried || Dot(displacement, displacement) > 0.0005f * 0.0005f) quiet = false;
            }
            for(int leg : legs_) {
                const float next = (std::min)(1.0f, flex_[leg] + (planted[leg] ? 2.8f : 0.4f) * step);
                if(next != flex_[leg]) quiet = false;
                flex_[leg] = next;
            }
            // T-966: a corpse may only be put to sleep lying down. An upright
            // or kneeling pose had been frozen just because its centre was
            // slow: the pilot corpse stopped mid-fall, balanced on its head.
            // Measure spine alignment and pelvis clearance against the local
            // terrain normal so a corpse lying flat along a steep 35-45 deg
            // hillside settles cleanly instead of sliding forever.
            float trunkNormal = 0;
            bool hasTrunk = false;
            if(pilot_ && upper_ >= 0 && core_ >= 0) {
                const Vector trunk = Sub(joints_[upper_].point, joints_[core_].point);
                const float reach = Length(trunk);
                if(reach > 0.08f) {
                    trunkNormal = std::fabs(Dot(trunk, slopeNormal)) / reach;
                    hasTrunk = true;
                }
            }
            const bool coreDown = core_ < 0 || !std::isfinite(ground[core_]) ||
                (joints_[core_].point.y - ground[core_]) * slopeNormal.y <= 0.32f * scale_;
            const bool lying = !hasTrunk || (coreDown && trunkNormal < 0.45f);
            quietSteps_ = supported && quiet && lying ? quietSteps_ + 1 : 0;
            const float coreSpeed = Length(joints_[core_ >= 0 ? core_ : 0].velocity);
            const float upperSpeed = pilot_ && upper_ >= 0 ? Length(joints_[upper_].velocity) : 0.0f;
            const float trunkSpeed = (std::max)(coreSpeed, upperSpeed);
            if(supported && pilot_ && coreSpeed < 0.8f) limp_ = true;
            // T-1026: if a limp corpse stalls propped/balanced upright, tip its
            // chest gently downhill (or forward on flat ground) instead of
            // letting it freeze balanced on its head or heels.
            if(limp_ && supported && hasTrunk && trunkNormal >= 0.45f && trunkSpeed < 0.25f) {
                Vector tipDir(slopeNormal.x, 0.0f, slopeNormal.z);
                if(Length(tipDir) < 0.05f) {
                    const auto pf = PelvisFrame();
                    tipDir = Vector(pf.front.x, 0.0f, pf.front.z);
                }
                tipDir = Unit(tipDir, Vector(1, 0, 0));
                joints_[upper_].velocity = Limit(Add(joints_[upper_].velocity, Scale(tipDir, 2.2f * step)), maxSpeed);
            }
            if(supported && lying && trunkSpeed < (limp_ ? 0.45f : 0.25f)) {
                if(supportedAt_ < 0.0f) supportedAt_ = time_;
                if(time_ - supportedAt_ > 2.0f) quietSteps_ = SettleSteps;
            } else {
                supportedAt_ = -1.0f;
            }
            if(limp_ && supported && (!hasTrunk || trunkNormal < 0.65f) && trunkSpeed < 0.10f) {
                if(stuckAt_ < 0.0f) stuckAt_ = time_;
                if(time_ - stuckAt_ > 4.0f) quietSteps_ = SettleSteps;
            } else {
                stuckAt_ = -1.0f;
            }
            if(quietSteps_ == SettleSteps) {
                for(int i : simulated_) joints_[i].velocity = Vector(0, 0, 0);
                time_ = now;
                break;
            }
            time_ += step;
        }
        UpdatePoses();
    }

    Matrix Pose(size_t index) const { return poses_[index]; }
    size_t Size() const { return poses_.size(); }
    bool Asleep() const { return quietSteps_ >= SettleSteps; }
    Vector Center() const { return joints_[core_ >= 0 ? core_ : 0].point; }
    // Diagnostic: the vertical share of the spine axis (1 upright, 0 lying).
    float Upright() const {
        if(upper_ < 0 || core_ < 0) return 0;
        const Vector trunk = Sub(joints_[upper_].point, joints_[core_].point);
        const float length = Length(trunk);
        return length > 0.0001f ? trunk.y / length : 0;
    }

};

// Keep the native hierarchy as the chassis rolls and the walker legs fold.
class WalkerFall {
public:
    struct Contact { float clearance = -1e30f; Vector point{0, 0, 0}; };

private:
    struct Fold { Vector axis{1, 0, 0}; float angle = 0; };
    struct Leg {
        size_t hip;
        float flex = 0, twist = 0, twistSpeed = 0, twistTorque = 0;
        float twistDirection = 0, restTwist = 0;
        // SRC-843: a dead hip actuator lets the leg hang to the ground once
        // the hull has stopped rolling; sag is the eased share of that swing.
        float sag = 0;
        Vector hang{0, -1, 0};
        Contact ground;
    };
    std::vector<Matrix> local_;
    std::vector<Fold> folds_;
    std::vector<int> boneLegs_;
    std::vector<Leg> legs_;
    Vector position_, velocity_, rollAxis_;
    Vector supportArm_{0, 0, 0};
    Vector chassisLocal_{0, 0, 0};
    // T-960: the hull turns in 3D. A one-axis roll froze walkers propped on
    // a gun pod, claw or head; the full gravity lever pitches them off it.
    Vector rx_{1, 0, 0}, ry_{0, 1, 0}, rz_{0, 0, 1};
    Vector omega_{0, 0, 0}, supportTorque_{0, 0, 0};
    float time_ = 0;
    unsigned stillFrames_ = 0;
    // Dead manipulators, necks and heads hang under their own weight and
    // lift off the terrain again instead of propping up the hull.
    struct Limp { float limit = 0; Vector direction{0, -1, 0}; };
    std::vector<Limp> limp_;
    std::vector<int> chainOf_;
    std::vector<float> droop_, chainContact_;
    std::vector<bool> lifting_;
    float chassisClearance_ = 1e30f;
    size_t center_ = 0;
    // T-960: a corpse that has finished settling is frozen outright. The
    // leg settle and droop loops kept nudging a resting hull every frame,
    // which read in game as twitching.
    bool frozen_ = false;
    unsigned settleQuiet_ = 0;
    float restAt_ = -1.0f;
    float stuckAt_ = -1.0f;
    Vector settlePosition_{0, 0, 0};
    float settleSag_ = 0, settleTwist_ = 0, settleDroop_ = 0, settleFlex_ = 0;
    // SRC-843: the resting angle is measured against the ground the corpse
    // lies on. A fixed world angle left walkers hovering at one end on a
    // grade; the sampled terrain normal lets the hull follow the slope.
    Vector normal_{0, 1, 0};
    bool grounded_ = false, legSupport_ = false, rollResting_ = false, measuredRest_ = false;
    static constexpr float SideAngle = 1.570796327f;

    Vector Orient(Vector v) const { return Add(Add(Scale(rx_, v.x), Scale(ry_, v.y)), Scale(rz_, v.z)); }
    float Tilt() const { return std::acos((std::clamp)(Dot(ry_, normal_), -1.0f, 1.0f)); }
    void TurnHull(Vector turn) {
        rx_ = Unit(wreck::Turn(rx_, turn, 1), Vector(1, 0, 0));
        ry_ = wreck::Turn(ry_, turn, 1);
        ry_ = Unit(Sub(ry_, Scale(rx_, Dot(rx_, ry_))), Vector(0, 1, 0));
        rz_ = Cross(rx_, ry_);
    }

public:
    bool Start(const std::vector<Matrix>& pose, const std::vector<int>& parents,
               const std::vector<JointRole>& roles, Vector velocity, Vector rollAxis, float now,
               std::optional<Vector> meshCenter = {}) {
        if(pose.empty() || pose.size() != parents.size() || pose.size() != roles.size()) return false;
        const auto core = std::find(roles.begin(), roles.end(), JointRole::Core);
        center_ = core == roles.end() ? 0 : static_cast<size_t>(std::distance(roles.begin(), core));
        for(const auto& joint : pose)
            if(!Finite(joint.posit) || Dot(joint.right, joint.right) < 1e-5f ||
               Dot(joint.up, joint.up) < 1e-5f || Dot(joint.front, joint.front) < 1e-5f) return false;
        if(!Finite(velocity)) velocity = Vector(0, 0, 0);
        const auto chassis = meshCenter.value_or(pose[center_].posit);
        auto centerPose = pose[center_];
        centerPose.posit = chassis;
        chassisLocal_ = ParentLocal(centerPose, pose[center_]).posit;
        local_.resize(pose.size());
        folds_.assign(pose.size(), {});
        boneLegs_.assign(pose.size(), -1);
        legs_.clear();
        local_[0] = pose[0];
        rollAxis_ = Unit(rollAxis, Vector(0, 0, 1));
        const auto towardFall = Cross(rollAxis_, Vector(0, 1, 0));
        for(size_t i = 1; i < pose.size(); ++i) {
            const int parent = parents[i];
            if(parent < 0 || static_cast<size_t>(parent) >= i) return false;
            local_[i] = ParentLocal(pose[i], pose[parent]);
            boneLegs_[i] = boneLegs_[parent];
            if(roles[i] == JointRole::Limb) {
                boneLegs_[i] = static_cast<int>(legs_.size());
                legs_.push_back({i});
            }
        }
        // SRC-843: remember where each leg points in its hip's own frame, so
        // the settle swing knows which way the foot hangs.
        for(auto& leg : legs_) {
            Vector reach(0, 0, 0);
            float longest = 0;
            for(size_t j = leg.hip + 1; j < pose.size(); ++j) {
                int ancestor = parents[j];
                while(ancestor > static_cast<int>(leg.hip)) ancestor = parents[ancestor];
                if(ancestor != static_cast<int>(leg.hip)) continue;
                const auto offset = Sub(pose[j].posit, pose[leg.hip].posit);
                if(Dot(offset, offset) > longest) { longest = Dot(offset, offset); reach = offset; }
            }
            if(longest > 0.0004f) leg.hang = Unit(wreck::Unrotate(pose[leg.hip], reach), Vector(0, -1, 0));
        }
        const auto storeFold = [&](size_t index, Vector axis, float angle) {
            const auto& bone = pose[index];
            folds_[index] = {Vector(Dot(axis, Unit(bone.right, axis)), Dot(axis, Unit(bone.up, axis)),
                Dot(axis, Unit(bone.front, axis))), angle};
        };
        const auto bendJoint = [](Vector upper, Vector lower, Vector fallback, float travel) {
            const auto a = Unit(upper, Vector(0, -1, 0));
            const auto b = Unit(lower, a);
            const auto axis = Unit(Cross(a, b), fallback);
            const float rest = std::acos((std::clamp)(Dot(a, b), -1.0f, 1.0f));
            return Fold{axis, (std::min)(travel, (std::max)(0.0f, 2.35f - rest))};
        };
        for(size_t i = 1; i < pose.size(); ++i) {
            const auto parent = static_cast<size_t>(parents[i]);
            if(roles[i] != JointRole::Hinge || roles[parent] != JointRole::Limb) continue;
            const auto upper = Sub(pose[i].posit, pose[parent].posit);
            Vector lower(0, 0, 0);
            float reach = 0;
            size_t foot = i, ankle = i;
            for(size_t j = i + 1; j < pose.size(); ++j) {
                if(roles[j] != JointRole::Hinge && roles[j] != JointRole::End && roles[j] != JointRole::Ankle) continue;
                auto ancestor = static_cast<size_t>(parents[j]);
                while(ancestor > i) ancestor = static_cast<size_t>(parents[ancestor]);
                if(ancestor != i) continue;
                if(roles[j] == JointRole::Ankle && ankle == i) ankle = j;
                const auto offset = Sub(pose[j].posit, pose[i].posit);
                const float distance = Dot(offset, offset);
                if(distance > reach) { lower = offset; reach = distance; foot = j; }
            }
            if(reach < 0.000625f || Dot(upper, upper) < 0.000625f) continue;
            const auto hipOffset = Sub(pose[parent].posit, chassis);
            const float load = Dot(hipOffset, towardFall) < 0 ? 0.62f : 1.0f;
            size_t secondary = i;
            for(auto joint = static_cast<size_t>(parents[foot]); joint > i; joint = static_cast<size_t>(parents[joint]))
                if(roles[joint] == JointRole::Hinge) secondary = joint;
            const auto fallback = Unit(pose[i].right, pose[0].right);
            auto belowKnee = lower;
            auto knee = bendJoint(upper, lower, fallback, 1.2f * load);
            float secondaryTravel = 0;
            if(secondary != i) {
                // The double-knee rigs have a second load-bearing hinge in
                // the foot chain. A decorative knee node is off that path.
                const auto middle = Sub(pose[secondary].posit, pose[i].posit);
                const auto shank = Sub(lower, middle);
                if(Dot(middle, middle) > 0.000625f && Dot(shank, shank) > 0.000625f) {
                    knee = bendJoint(upper, middle, fallback, 0.92f * load);
                    const auto second = bendJoint(middle, shank, knee.axis, 0.65f * load);
                    belowKnee = Add(middle, wreck::Turn(shank, Scale(second.axis, second.angle), 1));
                    storeFold(secondary, second.axis, second.angle);
                    secondaryTravel = second.angle * Dot(second.axis, knee.axis);
                }
            }
            const auto axis = knee.axis;
            const auto restReach = Add(upper, lower);
            const auto bentReach = Add(upper, wreck::Turn(belowKnee, Scale(axis, knee.angle), 1));
            // Keep the shorter leg pointing toward its native footprint.
            // The hip compensates for the knee folding in its own plane.
            const float hip = (std::clamp)(std::atan2(Dot(axis, Cross(bentReach, restReach)),
                Dot(bentReach, restReach) - Dot(axis, bentReach) * Dot(axis, restReach)), -0.75f, 0.75f);
            storeFold(i, axis, knee.angle);
            storeFold(parent, axis, hip);
            // Let the foot yield independently. A sole carried along with
            // the knee rotation can prop the hull up on an extended toe.
            storeFold(ankle == i ? foot : ankle, axis, (std::clamp)(-hip - knee.angle - secondaryTravel, -1.1f, 1.1f));
        }
        limp_.assign(pose.size(), {});
        chainOf_.assign(pose.size(), -1);
        droop_.clear();
        for(size_t i = 1; i < pose.size(); ++i) {
            if(boneLegs_[i] >= 0) continue;
            const int above = parents[i];
            const auto role = roles[i];
            const float limit = role == JointRole::Arm ? 0.85f : role == JointRole::ArmHinge ? 0.6f :
                role == JointRole::ArmEnd ? 0.35f : role == JointRole::Neck ? 0.25f : 0.0f;
            chainOf_[i] = chainOf_[above];
            if(limit == 0) continue;
            Vector reach(0, 0, 0);
            float longest = 0;
            for(size_t j = i + 1; j < pose.size(); ++j) {
                int ancestor = parents[j];
                while(ancestor > static_cast<int>(i)) ancestor = parents[ancestor];
                if(ancestor != static_cast<int>(i)) continue;
                const auto offset = Sub(pose[j].posit, pose[i].posit);
                if(Dot(offset, offset) > longest) { longest = Dot(offset, offset); reach = offset; }
            }
            if(longest < 0.01f) continue;
            const auto& bone = pose[i];
            const auto along = Unit(reach, Vector(0, -1, 0));
            limp_[i] = {limit, Vector(Dot(along, bone.right) / Dot(bone.right, bone.right),
                Dot(along, bone.up) / Dot(bone.up, bone.up), Dot(along, bone.front) / Dot(bone.front, bone.front))};
            if(chainOf_[i] < 0) {
                chainOf_[i] = static_cast<int>(droop_.size());
                droop_.push_back(0);
            }
        }
        chainContact_.assign(droop_.size(), -1e30f);
        lifting_.assign(droop_.size(), false);
        position_ = pose[0].posit;
        velocity_ = Limit(velocity, 12.0f);
        time_ = now;
        rx_ = Vector(1, 0, 0);
        ry_ = Vector(0, 1, 0);
        rz_ = Vector(0, 0, 1);
        omega_ = Scale(rollAxis_, 0.48f);
        supportTorque_ = Vector(0, 0, 0);
        stillFrames_ = 0;
        chassisClearance_ = 1e30f;
        frozen_ = false;
        settleQuiet_ = 0;
        settleSag_ = settleTwist_ = settleDroop_ = settleFlex_ = 0;
        grounded_ = legSupport_ = rollResting_ = measuredRest_ = false;
        restAt_ = -1.0f;
        stuckAt_ = -1.0f;
        return true;
    }

    void Impulse(Vector center, float speed, float radius) {
        if(!(speed > 0 && radius > 0) || !Finite(center)) return;
        const auto delta = Sub(position_, center);
        const float strength = speed * (std::max)(0.0f, 1 - Length(delta) / radius);
        if(!(strength > 0)) return;
        const auto away = Unit(Vector(delta.x, grounded_ ? 0.0f : 0.12f * Length(delta), delta.z), Vector(0, 0, 0));
        velocity_ = Limit(Add(velocity_, Scale(away, strength)), 12.0f);
        rollResting_ = false;
        frozen_ = false;
        settleQuiet_ = 0;
        stillFrames_ = 0;
        restAt_ = -1.0f;
        stuckAt_ = -1.0f;
        // The blast tips the hull away from itself.
        const auto tip = Unit(Cross(Vector(0, 1, 0), Vector(delta.x, 0, delta.z)), rollAxis_);
        omega_ = Limit(Add(omega_, Scale(tip, 0.12f * strength)), 1.4f);
    }

    void Advance(float now, float gravity) {
        constexpr float step = 1.0f / 120.0f;
        if(frozen_) { time_ = now; return; }
        time_ = (std::max)(time_, now - 0.25f);
        while(now - time_ >= step) {
            // A leg touching the ground cannot hold the chassis frozen in
            // mid-air; the dead actuator lets the hull sink along its own
            // weight.  Only stop falling when the hull itself (or a fully
            // folded leg) is near the terrain.
            const bool supported = grounded_ && velocity_.y <= 0
                && (!legSupport_ || chassisClearance_ < 1.5f);
            if(supported) velocity_.y = 0;
            else velocity_.y -= gravity * step;
            position_ = Add(position_, Scale(velocity_, step));
            const float drag = supported ? 0.92f : 0.999f;
            velocity_.x *= drag;
            velocity_.z *= drag;
            // The loaded leg buckles first. As the legs lose their travel,
            // only gravity about the current support drives the chassis.
            float yielding = 0;
            for(auto& leg : legs_) {
                const bool loaded = grounded_ && leg.ground.clearance >= -0.14f;
                if(loaded) yielding = (std::max)(yielding, 1 - leg.flex);
                const float rate = loaded ? 2.4f : 0.75f;
                leg.flex = (std::min)(leg.flex + rate * step, 1.0f);
                if(rollResting_) {
                    // A hanging leg settles smoothly until it meets the terrain;
                    // proportional damping near the deadband [-0.06, 0.02] stops 20Hz jitter.
                    const float settle = leg.ground.clearance < -0.06f ?
                        (std::min)(0.85f, (-0.06f - leg.ground.clearance) * 3.0f) :
                        leg.ground.clearance > 0.02f ?
                        -(std::min)(1.2f, (leg.ground.clearance - 0.02f) * 4.0f) : 0.0f;
                    if(settle != 0.0f) leg.sag = (std::clamp)(leg.sag + settle * step, 0.0f, 1.0f);
                }
                if(measuredRest_) {
                    if(loaded || Tilt() > 0.55f || rollResting_) {
                        const float travel = (loaded || rollResting_ ? 1.65f : 1.1f) * step;
                        leg.twist += (std::clamp)(leg.restTwist - leg.twist, -travel, travel);
                    }
                    continue;
                }
                if(rollResting_) {
                    leg.twistSpeed *= 0.85f;
                    continue;
                }
                if(loaded && leg.twistDirection == 0 && std::fabs(leg.twistTorque) > 0.02f)
                    leg.twistDirection = std::copysign(1.0f, leg.twistTorque);
                const float acceleration = loaded && leg.twistTorque * leg.twistDirection > 0 ? gravity * leg.twistTorque : 0;
                leg.twistSpeed = (std::clamp)((leg.twistSpeed + acceleration * step) * 0.95f, -1.7f, 1.7f);
                const float turn = leg.twist + leg.twistSpeed * step;
                leg.twist = (std::clamp)(turn, -1.2f, 1.2f);
                if(turn != leg.twist) leg.twistSpeed = 0;
            }
            for(size_t c = 0; c < droop_.size(); ++c) {
                // Deadband [-0.08, 0.02]: hanging manipulators/heads droop until
                // just clear of terrain, penetrating ones lift gently, resting ones hold still.
                if(chainContact_[c] > 0.02f) {
                    lifting_[c] = true;
                    const float rate = (std::min)(1.8f, (chainContact_[c] - 0.02f) * 5.0f + 0.35f);
                    droop_[c] = (std::max)(0.0f, droop_[c] - rate * step);
                } else if(chainContact_[c] < -0.08f) {
                    lifting_[c] = false;
                    droop_[c] = (std::min)(1.0f, droop_[c] + 0.9f * step);
                } else {
                    lifting_[c] = false;
                }
            }
            if(grounded_ && !rollResting_) {
                // A dead actuator cannot catch the chassis and push it
                // upright. On a foot, let the leg give way in the direction
                // the chassis was already falling. Once the hull hits, its
                // contact lever turns it about the support in any direction.
                Vector torque = supportTorque_;
                const float tilt = Tilt();
                if(legSupport_) {
                    const float along = Dot(torque, rollAxis_);
                    torque = Add(torque, Scale(rollAxis_, (std::max)(0.14f - along, 0.0f) + 0.45f * yielding));
                } else if(tilt > 0.12f) {
                    // T-960: armour balancing on one corner or its chin has
                    // no stable middle angle; gravity keeps tipping it until
                    // it lies on its flank.
                    const float along = Dot(torque, rollAxis_);
                    torque = Add(torque, Scale(rollAxis_, (std::max)(0.22f - along, 0.0f) * std::sin(tilt)));
                }
                omega_ = Limit(Scale(Add(omega_, Scale(torque, gravity * step)), 0.978f), 1.75f);
            }
            Vector turn = Scale(omega_, step);
            if(Dot(turn, turn) > 0) {
                const float before = Tilt();
                const Vector x = rx_, y = ry_, z = rz_;
                TurnHull(turn);
                const float after = Tilt();
                if(after > SideAngle && after > before) {
                    rx_ = x;
                    ry_ = y;
                    rz_ = z;
                    turn = Scale(turn, (std::clamp)((SideAngle - before) / (after - before), 0.0f, 1.0f));
                    TurnHull(turn);
                    omega_ = Vector(0, 0, 0);
                }
                if(supported) {
                    // Apply the rotation around the planted support, with any
                    // residual slide coming from the chassis velocity above.
                    // The armour can pivot, not glide: the contact point jumps
                    // between legs and vertices, and an unclamped pivot dragged
                    // a dying walker seventeen metres across flat ground.
                    const auto turnedArm = wreck::Turn(supportArm_, turn, 1);
                    position_ = Add(position_, Limit(Sub(supportArm_, turnedArm), 0.02f));
                    supportArm_ = turnedArm;
                }
            }
            time_ += step;
        }
        // T-1026: a walker wedged at an intermediate tilt on terrain/slopes
        // with near-zero linear & angular velocity cannot oscillate forever;
        // once held still for 3.5 s with its hull down, let it settle & freeze.
        if(grounded_ && !rollResting_ && chassisClearance_ < 1.5f &&
           Length(velocity_) < 0.08f && Length(omega_) < 0.06f) {
            if(stuckAt_ < 0.0f) stuckAt_ = now;
            if(now - stuckAt_ > 3.5f) {
                omega_ = Vector(0, 0, 0);
                rollResting_ = true;
            }
        } else {
            stuckAt_ = -1.0f;
        }
        // T-960 / T-1026: once the hull rests, let passive joints finish easing
        // smoothly (no discontinuous flex/twist/droop snaps) and then freeze.
        if(rollResting_) {
            float sag = 0, twist = 0, droop = 0, flex = 0;
            for(const auto& leg : legs_) { sag += leg.sag; twist += leg.twist; flex += leg.flex; }
            for(float value : droop_) droop += value;
            const Vector move = Sub(position_, settlePosition_);
            const bool quiet = Dot(move, move) < 1e-8f && std::fabs(sag - settleSag_) < 1e-3f &&
                std::fabs(twist - settleTwist_) < 1e-3f && std::fabs(droop - settleDroop_) < 1e-3f &&
                std::fabs(flex - settleFlex_) < 1e-3f;
            settleQuiet_ = quiet ? settleQuiet_ + 1 : 0;
            settlePosition_ = position_;
            settleSag_ = sag;
            settleTwist_ = twist;
            settleDroop_ = droop;
            settleFlex_ = flex;
            // The contact lift can keep nudging the hull by a fraction of a
            // millimetre forever; the corpse still has to stop cleanly once
            // limbs finish settling (or after 1.8 s resting).
            if(restAt_ < 0.0f) restAt_ = now;
            if(settleQuiet_ >= 30 || now - restAt_ > 1.8f) frozen_ = true;
        } else {
            restAt_ = -1.0f;
        }
    }

    bool Frozen() const { return frozen_; }

    void Solve(const std::vector<int>& parents, Matrix* out, bool collapsed = false) const {
        const auto& root = local_[0];
        if(collapsed) {
            const auto roll = Scale(rollAxis_, SideAngle);
            out[0] = Matrix(wreck::Turn(root.right, roll, 1), wreck::Turn(root.up, roll, 1),
                wreck::Turn(root.front, roll, 1), position_);
        } else {
            out[0] = Matrix(Orient(root.right), Orient(root.up), Orient(root.front), position_);
        }
        for(size_t i = 1; i < local_.size(); ++i) {
            const auto& parent = out[parents[i]];
            const auto& local = local_[i];
            auto right = wreck::Rotate(parent, local.right);
            auto up = wreck::Rotate(parent, local.up);
            auto front = wreck::Rotate(parent, local.front);
            if(folds_[i].angle != 0 && boneLegs_[i] >= 0) {
                const auto axes = Matrix(right, up, front, Vector(0, 0, 0));
                const auto axis = Unit(wreck::Rotate(axes, folds_[i].axis), right);
                const auto fold = Scale(axis, folds_[i].angle * (collapsed ? 1.0f : legs_[boneLegs_[i]].flex));
                right = wreck::Turn(right, fold, 1);
                up = wreck::Turn(up, fold, 1);
                front = wreck::Turn(front, fold, 1);
            }
            if(boneLegs_[i] >= 0 && legs_[boneLegs_[i]].hip == i) {
                const auto& leg = legs_[boneLegs_[i]];
                const auto twist = Scale(rollAxis_, collapsed ? leg.restTwist : leg.twist);
                right = wreck::Turn(right, twist, 1);
                up = wreck::Turn(up, twist, 1);
                front = wreck::Turn(front, twist, 1);
                if(!collapsed && leg.sag > 0) {
                    // Dead actuators: the whole leg swings toward the ground
                    // about its hip, never past vertical or the joint travel.
                    const auto axes = Matrix(right, up, front, Vector(0, 0, 0));
                    const auto hang = Unit(wreck::Rotate(axes, leg.hang), Vector(0, -1, 0));
                    const auto axis = Cross(hang, Vector(0, -1, 0));
                    if(Dot(axis, axis) > 1e-6f) {
                        const float eased = leg.sag * leg.sag * (3 - 2 * leg.sag);
                        const float down = std::acos((std::clamp)(-hang.y, -1.0f, 1.0f));
                        const auto settle = Scale(Unit(axis, right), (std::min)(down, 1.3f) * eased);
                        right = wreck::Turn(right, settle, 1);
                        up = wreck::Turn(up, settle, 1);
                        front = wreck::Turn(front, settle, 1);
                    }
                }
            }
            if(!collapsed && limp_[i].limit > 0 && chainOf_[i] >= 0) {
                const float droop = droop_[chainOf_[i]];
                if(droop > 0) {
                    const auto axes = Matrix(right, up, front, Vector(0, 0, 0));
                    const auto along = Unit(wreck::Rotate(axes, limp_[i].direction), Vector(0, -1, 0));
                    const auto axis = Cross(along, Vector(0, -1, 0));
                    if(Dot(axis, axis) > 1e-8f) {
                        const float eased = droop * droop * (3 - 2 * droop);
                        const float angle = (std::min)(std::acos((std::clamp)(-along.y, -1.0f, 1.0f)), limp_[i].limit) * eased;
                        const auto sag = Scale(Unit(axis, right), angle);
                        right = wreck::Turn(right, sag, 1);
                        up = wreck::Turn(up, sag, 1);
                        front = wreck::Turn(front, sag, 1);
                    }
                }
            }
            out[i] = Matrix(right, up, front, Add(parent.posit, wreck::Rotate(parent, local.posit)));
        }
    }

    template<class Surface>
    void MeasureRest(const std::vector<int>& parents, Surface surface) {
        // At a fixed chassis angle, each limb can take up its own slack.
        // Compare the surface beneath that limb as it swings about the hip.
        std::vector<float> depth(legs_.size()), bestDepth(legs_.size(), 1e30f), bestTwist(legs_.size());
        std::array<Matrix, Body::MaxJoints> rest;
        for(const float twist : {0.0f, -0.6f, 0.6f, -1.2f, 1.2f}) {
            for(auto& leg : legs_) leg.restTwist = twist;
            Solve(parents, rest.data(), true);
            const auto contacts = surface(rest.data());
            std::fill(depth.begin(), depth.end(), -1e30f);
            for(size_t i = 0; i < boneLegs_.size(); ++i) if(boneLegs_[i] >= 0) {
                auto& worst = depth[boneLegs_[i]];
                worst = (std::max)(worst, contacts[i].clearance);
            }
            for(size_t i = 0; i < legs_.size(); ++i) {
                const float weight = depth[i] + 0.18f * std::fabs(twist);
                if(weight < bestDepth[i]) {
                    bestDepth[i] = weight;
                    bestTwist[i] = twist;
                }
            }
        }
        for(size_t i = 0; i < legs_.size(); ++i) legs_[i].restTwist = bestTwist[i];
        measuredRest_ = true;
    }

    // SRC-843: the corpse lies on the ground under it, so the ground normal
    // (sampled by the host from the terrain around the support point) sets
    // the resting angle instead of world up.
    void GroundNormal(Vector normal) { normal_ = Unit(normal, Vector(0, 1, 0)); }

    void GroundContacts(const std::array<Contact, Body::MaxJoints>& contacts, const Matrix* pose, unsigned lowestBone) {
        legSupport_ = lowestBone < boneLegs_.size() && boneLegs_[lowestBone] >= 0;
        std::fill(chainContact_.begin(), chainContact_.end(), -1e30f);
        for(size_t i = 0; i < chainOf_.size(); ++i)
            if(chainOf_[i] >= 0) chainContact_[chainOf_[i]] = (std::max)(chainContact_[chainOf_[i]], contacts[i].clearance);
        for(auto& leg : legs_) leg.ground = {};
        for(size_t i = 0; i < boneLegs_.size(); ++i)
            if(boneLegs_[i] >= 0) {
                auto& leg = legs_[boneLegs_[i]];
                if(contacts[i].clearance > leg.ground.clearance) leg.ground = contacts[i];
            }
        for(auto& leg : legs_) {
            leg.twistTorque = 0;
            if(leg.ground.clearance >= -0.14f) {
                const auto arm = Sub(leg.ground.point, pose[leg.hip].posit);
                const float length = Dot(arm, arm);
                // The ground pushes on the toe or elbow. Let the passive
                // joint swing away from that force so it cannot prop up the hull.
                leg.twistTorque = 2.5f * Dot(Cross(arm, Vector(0, 1, 0)), rollAxis_) / (std::max)(0.5f, length);
            }
        }
    }

    float GroundContact(float height, const Matrix* solved, Vector support) {
        grounded_ = height >= (grounded_ ? -0.10f : -0.025f);
        if(grounded_) {
            supportArm_ = Sub(support, position_);
            const auto chassis = ChassisCenter(solved);
            const auto lever = Sub(chassis, support);
            supportTorque_ = Scale(Cross(lever, Vector(0, -1, 0)), 1 / (std::max)(0.5f, Dot(lever, lever)));
            // Track how far the hull center is above the support point.
            // A dead leg's toe on the ground does not mean the hull arrived.
            chassisClearance_ = chassis.y - support.y;
            const bool side = Tilt() >= SideAngle - 0.025f;
            const float spin = Length(omega_);
            // T-960: a hull balanced between upright and its side is still
            // falling. Freezing it there left the walker hovering at 45
            // degrees on a corner of its own chassis.
            const bool settled = side || Tilt() < 0.12f;
            stillFrames_ = spin < 0.05f && settled ? stillFrames_ + 1 : 0;
            if((side && spin < 0.04f) || (stillFrames_ >= 24 && settled)) {
                omega_ = Vector(0, 0, 0);
                rollResting_ = true;
            }
        } else {
            rollResting_ = false;
            stillFrames_ = 0;
            stuckAt_ = -1.0f;
            normal_ = Vector(0, 1, 0);
        }
        // Only stop falling when the hull is close to the ground, not
        // when a distant limb touches first.
        if(grounded_ && velocity_.y < 0 && (!legSupport_ || chassisClearance_ < 1.5f))
            velocity_.y = 0;
        if(!(height > 0)) return 0;
        position_.y += height;
        return height;
    }

    size_t Size() const { return local_.size(); }
    // Diagnostic: the share of the passive hip swing applied to a leg (0..1).
    float LegSag(size_t index) const { return index < legs_.size() ? legs_[index].sag : 0.0f; }
    float HullTilt() const { return Tilt(); }
    bool HullResting() const { return rollResting_; }
    Vector ChassisCenter(const Matrix* solved) const {
        return Add(solved[center_].posit, wreck::Rotate(solved[center_], chassisLocal_));
    }
};
} }
