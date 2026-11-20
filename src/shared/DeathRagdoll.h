#pragma once
#include "WreckBox.h"
#include <algorithm>
#include <array>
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

enum class JointRole { Attachment, Core, Brace, Limb, Hinge, End };

inline JointRole BoneRole(std::string_view name, bool walker) {
    if(walker) {
        if(name == "main_body") return JointRole::Core;
        if(name == "lquad" || name == "rquad" || name.find("_thigh") != name.npos) return JointRole::Limb;
        if(name == "lcalf" || name == "rcalf" || name.find("_knee") != name.npos ||
           name.find("_ankle") != name.npos) return JointRole::Hinge;
        if(name == "lfoot" || name == "rfoot" || (name.find("leg_") == 0 && name.find("_tip") != name.npos))
            return JointRole::End;
    } else {
        if(name == "hip" || name == "pelvis") return JointRole::Core;
        if(name == "torso" || name == "head") return JointRole::Brace;
        if(name == "larm" || name == "rarm" || name == "lthigh" || name == "rthigh") return JointRole::Limb;
        if(name == "lfarm" || name == "rfarm" || name == "lknee" || name == "rknee" ||
           name == "lankle" || name == "rnkle" || name == "rankle") return JointRole::Hinge;
        if(name == "lwrist" || name == "rwrist" || name == "lfoot" || name == "rfoot") return JointRole::End;
    }
    return JointRole::Attachment;
}

class Body {
    struct Joint {
        Matrix start;
        Vector point, velocity;
        int parent, child = -1;
        float radius, inverseMass;
        JointRole role;
    };
    struct Link { int a, b; float minimum, maximum; };
    std::vector<Joint> joints_;
    std::vector<Link> links_;
    std::vector<Matrix> poses_;
    std::vector<int> simulated_;
    int core_ = -1, axisX_ = -1, axisY_ = -1;
    bool walker_ = false;
    float time_ = 0;

    void SolveLength(const Link& link) {
        auto& a = joints_[link.a];
        auto& b = joints_[link.b];
        const Vector delta = Sub(b.point, a.point);
        const float length = Length(delta);
        if(length < 0.0001f) {
            if(link.minimum > 0.0f) b.point = Add(a.point, Sub(b.start.posit, a.start.posit));
            return;
        }
        const float target = (std::clamp)(length, link.minimum, link.maximum);
        const auto correction = Scale(delta, (length - target) / (length * (a.inverseMass + b.inverseMass)));
        a.point = Add(a.point, Scale(correction, a.inverseMass));
        b.point = Sub(b.point, Scale(correction, b.inverseMass));
    }

    void LinkLength(int a, int b) {
        const float length = Length(Sub(joints_[a].point, joints_[b].point));
        links_.push_back({a, b, length, length});
    }

    static Matrix Frame(Vector a, Vector b) {
        const Vector right = Unit(a, Vector(1, 0, 0));
        const Vector up = Unit(Sub(b, Scale(right, Dot(right, b))), Vector(0, 1, 0));
        return Matrix(right, up, Cross(right, up), Vector(0, 0, 0));
    }

    static Vector Remap(const Matrix& from, const Matrix& to, Vector value) {
        return Add(Add(Scale(to.right, Dot(value, from.right)), Scale(to.up, Dot(value, from.up))),
            Scale(to.front, Dot(value, from.front)));
    }

    static Matrix Follow(const Matrix& rest, const Matrix& basis, const Matrix& moved) {
        const auto local = ParentLocal(rest, basis);
        const auto rotate = [&moved](Vector v) {
            return Add(Add(Scale(moved.right, v.x), Scale(moved.up, v.y)), Scale(moved.front, v.z));
        };
        return Matrix(rotate(local.right), rotate(local.up), rotate(local.front), Add(moved.posit, rotate(local.posit)));
    }

    void UpdatePoses() {
        if(core_ >= 0) {
            const auto& body = joints_[core_];
            const auto& x = joints_[axisX_];
            const auto& y = joints_[axisY_];
            const auto before = Frame(Sub(x.start.posit, body.start.posit), Sub(y.start.posit, body.start.posit));
            const auto current = Frame(Sub(x.point, body.point), Sub(y.point, body.point));
            poses_[core_] = Matrix(Remap(before, current, body.start.right), Remap(before, current, body.start.up),
                Remap(before, current, body.start.front), body.point);
        }
        for(size_t i = 0; i < poses_.size(); ++i) {
            if(static_cast<int>(i) == core_) continue;
            const auto& joint = joints_[i];
            if(joint.parent < 0) poses_[i] = joint.start;
            else poses_[i] = Follow(joint.start, joints_[joint.parent].start, poses_[joint.parent]);
            if(joint.role == JointRole::Attachment) continue;
            auto& pose = poses_[i];
            pose.posit = joint.point;
            if(joint.child < 0 || joint.role == JointRole::Brace) continue;
            const auto& other = joints_[joint.child];
            const auto initial = Sub(other.start.posit, joint.start.posit);
            const auto current = Sub(other.point, joint.point);
            if(Length(initial) < 0.025f || Length(current) < 0.025f) continue;
            const auto tip = Follow(other.start, joint.start, pose);
            const Vector from = Unit(Sub(tip.posit, pose.posit), pose.up);
            const Vector to = Unit(current, from);
            const float cosine = (std::clamp)(Dot(from, to), -1.0f, 1.0f);
            Vector axis = Cross(from, to);
            if(cosine < -0.999f) axis = Cross(from, std::fabs(from.y) < 0.9f ? Vector(0, 1, 0) : Vector(1, 0, 0));
            const auto turn = Scale(Unit(axis, Vector(0, 1, 0)), std::acos(cosine));
            pose.right = wreck::Turn(pose.right, turn, 1);
            pose.up = wreck::Turn(pose.up, turn, 1);
            pose.front = wreck::Turn(pose.front, turn, 1);
        }
    }

public:
    static constexpr size_t MaxJoints = 128;

    bool Start(const std::vector<Matrix>& pose, const std::vector<int>& parents,
               Vector velocity, Vector spin, bool walker, float now, const std::vector<JointRole>& roles = {}) {
        if(pose.size() < 4 || pose.size() > MaxJoints || pose.size() != parents.size()) return false;
        if(!roles.empty() && (roles.size() != pose.size() || pose.size() + 2 > MaxJoints)) return false;
        joints_.clear();
        links_.clear();
        simulated_.clear();
        poses_ = pose;
        const auto core = std::find(roles.begin(), roles.end(), JointRole::Core);
        if(!roles.empty() && core == roles.end()) return false;
        core_ = roles.empty() ? -1 : static_cast<int>(std::distance(roles.begin(), core));
        walker_ = walker;
        const Vector origin = pose[core_ >= 0 ? core_ : 0].posit;
        time_ = now;
        velocity = Limit(velocity, walker ? 18.0f : 30.0f);
        spin = Limit(spin, walker ? 0.5f : 3.5f);
        std::vector<int> braces;
        for(size_t i = 0; i < pose.size(); ++i) {
            int parent = parents[i];
            if((i == 0 && parent != -1) || (i && (parent < 0 || parent >= static_cast<int>(i)))) return false;
            const auto offset = Sub(pose[i].posit, origin);
            if(!Finite(offset) || Length(offset) > 30 ||
               Dot(pose[i].right, pose[i].right) < 1e-5f || Dot(pose[i].up, pose[i].up) < 1e-5f ||
               Dot(pose[i].front, pose[i].front) < 1e-5f) return false;
            const auto role = roles.empty() ? JointRole::Hinge : roles[i];
            if(core_ >= 0) {
                while(parent >= 0 && roles[parent] == JointRole::Attachment) parent = parents[parent];
                if(parent < 0 || role == JointRole::Brace || role == JointRole::Limb) parent = core_;
                if(role == JointRole::Core) parent = -1;
            }
            const bool anchored = role == JointRole::Core || role == JointRole::Brace || role == JointRole::Limb;
            const float radius = walker ? (role == JointRole::End ? 1.5f : 0.43f) : (anchored ? 0.14f : 0.075f);
            joints_.push_back({pose[i], pose[i].posit, Add(velocity, Cross(spin, offset)), parent, -1, radius,
                role == JointRole::Core ? 0.25f : anchored ? 0.5f : 1.0f, role});
            if(anchored) braces.push_back(static_cast<int>(i));
            if(role != JointRole::Attachment) simulated_.push_back(static_cast<int>(i));
        }
        if(core_ >= 0) {
            const auto probe = [&](Vector offset) {
                const int id = static_cast<int>(joints_.size());
                auto rest = pose[core_];
                rest.posit = Add(origin, offset);
                joints_.push_back({rest, rest.posit, Add(velocity, Cross(spin, offset)), core_, -1,
                    walker ? 0.55f : 0.13f, 0.7f, JointRole::Brace});
                braces.push_back(id);
                simulated_.push_back(id);
                return id;
            };
            const Vector right = Unit(Vector(pose.front().right.x, 0, pose.front().right.z), Vector(1, 0, 0));
            axisX_ = probe(Scale(right, walker ? 2.0f : 0.25f));
            axisY_ = probe(Vector(0, walker ? 1.7f : 0.32f, 0));
            for(size_t i = 0; i < braces.size(); ++i)
                for(size_t j = i + 1; j < braces.size(); ++j) LinkLength(braces[i], braces[j]);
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
                const float limit = std::sqrt(upper * upper + span * span - (walker ? 0.0f : 0.64f) * upper * span);
                links_.push_back({parent.parent, i, (std::min)(across, limit), upper + span});
            }
        }
        UpdatePoses();
        return movingLinks >= 3;
    }

    void Impulse(Vector center, Vector direction, float speed, float radius) {
        if(speed <= 0 || radius <= 0) return;
        for(int i : simulated_) {
            auto& joint = joints_[i];
            const auto offset = Sub(joint.point, center);
            const float falloff = (std::max)(0.0f, 1.0f - Length(offset) / radius);
            const auto away = Unit(Add(offset, Scale(direction, 0.35f)), direction);
            joint.velocity = Limit(Add(joint.velocity, Scale(away, speed * falloff)), walker_ ? 20.0f : 34.0f);
        }
    }

    template<class Floor>
    void Advance(float now, float gravity, Floor floor) {
        constexpr float step = 1.0f / 120.0f;
        if(now < time_) return;
        time_ = (std::max)(time_, now - 0.25f);
        if(now - time_ < step) return;
        while(now - time_ >= step) {
            Vector before[MaxJoints];
            float ground[MaxJoints];
            for(int i : simulated_) {
                auto& joint = joints_[i];
                before[i] = joint.point;
                joint.velocity.y -= gravity * step;
                joint.point = Add(joint.point, Scale(joint.velocity, step));
                ground[i] = floor(joint.point.x, joint.point.z) + joint.radius;
            }
            for(int pass = 0; pass < 9; ++pass) {
                for(const Link& link : links_) SolveLength(link);
                for(int i : simulated_)
                    if(std::isfinite(ground[i])) joints_[i].point.y = (std::max)(joints_[i].point.y, ground[i]);
            }
            for(int i : simulated_) {
                auto& joint = joints_[i];
                const bool contact = joint.point.y <= ground[i] + 0.001f;
                const float rebound = contact && joint.velocity.y < -1.2f ? -joint.velocity.y * (walker_ ? 0.08f : 0.17f) : 0.0f;
                joint.velocity = Limit(Scale(Sub(joint.point, before[i]), 1 / step), walker_ ? 20.0f : 34.0f);
                if(contact) {
                    joint.velocity.x *= 0.78f;
                    joint.velocity.z *= 0.78f;
                    joint.velocity.y = rebound;
                } else {
                    joint.velocity = Scale(joint.velocity, 0.997f);
                }
            }
            time_ += step;
        }
        UpdatePoses();
    }

    Matrix Pose(size_t index) const { return poses_[index]; }
    size_t Size() const { return poses_.size(); }
};

// A mechanical walker has one heavy chassis and constrained knee joints.
// Keep the native rig hierarchy while the chassis rolls and the knees fold.
class WalkerFall {
    std::vector<Matrix> local_;
    std::vector<float> knee_;
    Vector position_, velocity_, rollAxis_;
    float time_ = 0, angle_ = 0, angularSpeed_ = 0;
    bool grounded_ = false;

public:
    bool Start(const std::vector<Matrix>& pose, const std::vector<int>& parents,
               const std::vector<JointRole>& roles, Vector velocity, Vector rollAxis, float now) {
        if(pose.empty() || pose.size() != parents.size() || pose.size() != roles.size()) return false;
        for(const auto& joint : pose)
            if(Dot(joint.right, joint.right) < 1e-5f || Dot(joint.up, joint.up) < 1e-5f ||
               Dot(joint.front, joint.front) < 1e-5f) return false;
        local_.resize(pose.size());
        knee_.assign(pose.size(), 0);
        local_[0] = pose[0];
        for(size_t i = 1; i < pose.size(); ++i) {
            const int parent = parents[i];
            if(parent < 0 || static_cast<size_t>(parent) >= i) return false;
            local_[i] = ParentLocal(pose[i], pose[parent]);
            if(roles[i] == JointRole::Hinge && roles[parent] == JointRole::Limb) {
                const float direction = Dot(Cross(pose[i].right, pose[0].up), pose[0].front);
                knee_[i] = direction < 0 ? -0.22f : 0.22f;
            }
        }
        position_ = pose[0].posit;
        velocity_ = Limit(velocity, 12.0f);
        rollAxis_ = rollAxis;
        time_ = now;
        angle_ = 0;
        angularSpeed_ = 0.32f;
        grounded_ = false;
        return true;
    }

    void Impulse(Vector center, float speed, float radius) {
        const auto delta = Sub(position_, center);
        const float strength = speed * (std::max)(0.0f, 1 - Length(delta) / radius);
        if(!(strength > 0)) return;
        const auto away = Unit(Vector(delta.x, 0.12f * Length(delta), delta.z), Vector(0, 1, 0));
        velocity_ = Limit(Add(velocity_, Scale(away, strength)), 12.0f);
        angularSpeed_ = (std::min)(angularSpeed_ + 0.12f * strength, 1.4f);
    }

    void Advance(float now, float gravity) {
        constexpr float step = 1.0f / 120.0f;
        time_ = (std::max)(time_, now - 0.25f);
        while(now - time_ >= step) {
            velocity_.y -= gravity * step;
            position_ = Add(position_, Scale(velocity_, step));
            const float drag = grounded_ ? 0.98f : 0.999f;
            velocity_.x *= drag;
            velocity_.z *= drag;
            angularSpeed_ = (std::min)(angularSpeed_ + gravity * std::sin(angle_) * step / 5.0f, 1.4f);
            angle_ = (std::min)(angle_ + angularSpeed_ * step, 1.570796327f);
            time_ += step;
        }
    }

    void Solve(const std::vector<int>& parents, Matrix* out) const {
        const auto roll = Scale(rollAxis_, angle_);
        const auto& root = local_[0];
        out[0] = Matrix(wreck::Turn(root.right, roll, 1), wreck::Turn(root.up, roll, 1),
            wreck::Turn(root.front, roll, 1), position_);
        for(size_t i = 1; i < local_.size(); ++i) {
            const auto& parent = out[parents[i]];
            const auto& local = local_[i];
            auto right = wreck::Rotate(parent, local.right);
            auto up = wreck::Rotate(parent, local.up);
            auto front = wreck::Rotate(parent, local.front);
            if(knee_[i] != 0) {
                const auto fold = Scale(Unit(right, Vector(1, 0, 0)), knee_[i] * std::sin(angle_));
                up = wreck::Turn(up, fold, 1);
                front = wreck::Turn(front, fold, 1);
            }
            out[i] = Matrix(right, up, front, Add(parent.posit, wreck::Rotate(parent, local.posit)));
        }
    }

    float GroundContact(float height) {
        grounded_ = height >= -0.025f;
        if(!(height > 0)) return 0;
        position_.y += height;
        velocity_.y = (std::max)(velocity_.y, 0.0f);
        return height;
    }

    size_t Size() const { return local_.size(); }
};
} }
