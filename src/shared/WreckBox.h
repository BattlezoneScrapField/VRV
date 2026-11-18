#ifndef VRV_WRECK_BOX_H
#define VRV_WRECK_BOX_H
#include <ScriptUtils.h>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace vrv { namespace wreck {
inline Vector Add(Vector a, Vector b) { return Vector(a.x+b.x,a.y+b.y,a.z+b.z); }
inline Vector Sub(Vector a, Vector b) { return Vector(a.x-b.x,a.y-b.y,a.z-b.z); }
inline Vector Scale(Vector a, float s) { return Vector(a.x*s,a.y*s,a.z*s); }
inline float Dot(Vector a, Vector b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
inline Vector Cross(Vector a, Vector b) { return Vector(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x); }
inline Vector Rotate(const Matrix& m, Vector p) { return Add(Add(Scale(m.right,p.x),Scale(m.up,p.y)),Scale(m.front,p.z)); }
inline Vector Unrotate(const Matrix& m, Vector p) { return Vector(Dot(m.right,p),Dot(m.up,p),Dot(m.front,p)); }
inline Matrix Identity() {
    return Matrix(Vector(1,0,0),Vector(0,1,0),Vector(0,0,1),Vector(0,0,0));
}
struct Box {
    Matrix frame=Identity();
    Vector half=Vector(2,1,3); // unsupported/missing mesh: conservative fallback, logged by caller
    Vector Corner(int i) const {
        return Add(frame.posit,Rotate(frame,Vector((i&1)?half.x:-half.x,(i&2)?half.y:-half.y,(i&4)?half.z:-half.z)));
    }
};

// BZCC's baked DOCB version-1 root box: length-prefixed root name, sphere
// radius, 4x4 box frame, three half-extents. Read metadata only, never copy
// vertices/materials. Unknown layouts fail closed to the caller's fallback.
// This layout was checked against 83 locally installed vehicle meshes.
inline bool ReadBox(const char* bytes, size_t size, float scale, Box& result) {
    if(!bytes || size<54 || std::memcmp(bytes,"DOCB",4) || !(scale>0 && scale<1000)) return false;
    uint32_t version=0,layout=0;std::memcpy(&version,bytes+4,4);std::memcpy(&layout,bytes+8,4);
    if(version!=1 || layout!=1) return false;
    uint16_t nameLength=0;std::memcpy(&nameLength,bytes+52,2);
    if(!nameLength || nameLength>256 || size<54u+nameLength+80u || bytes[53+nameLength]!=0) return false;
    const size_t at=54u+nameLength;
    float radius=0,values[16],half[3];
    std::memcpy(&radius,bytes+at,4);std::memcpy(values,bytes+at+4,64);std::memcpy(half,bytes+at+68,12);
    for(float v:values) if(!std::isfinite(v)) return false;
    for(int i=12;i<15;++i) if(std::fabs(values[i])*scale>10000) return false;
    for(float v:half) if(!(v>0.001f && v*scale<10000)) return false;
    if(!(radius>0 && radius<20000) || std::fabs(radius-std::sqrt(half[0]*half[0]+half[1]*half[1]+half[2]*half[2]))>0.01f*radius) return false;
    if(std::fabs(values[3])+std::fabs(values[7])+std::fabs(values[11])+std::fabs(values[15]-1)>0.01f) return false;
    Box box;box.frame.right=Vector(values[0],values[1],values[2]);box.frame.up=Vector(values[4],values[5],values[6]);
    box.frame.front=Vector(values[8],values[9],values[10]);box.frame.posit=Scale(Vector(values[12],values[13],values[14]),scale);
    if(std::fabs(Dot(box.frame.right,box.frame.right)-1)>0.01f || std::fabs(Dot(box.frame.up,box.frame.up)-1)>0.01f ||
       std::fabs(Dot(box.frame.front,box.frame.front)-1)>0.01f || std::fabs(Dot(box.frame.right,box.frame.up))>0.01f ||
       std::fabs(Dot(box.frame.right,box.frame.front))>0.01f || std::fabs(Dot(box.frame.up,box.frame.front))>0.01f) return false;
    box.half=Scale(Vector(half[0],half[1],half[2]),scale);result=box;return true;
}

// Unit-mass box inertia, rotated with both the object's pose and the box's
// local frame. Mass cancels in a contact against immovable terrain.
inline Vector InverseInertia(const Box& box, const Matrix& pose, Vector world) {
    Vector local=Unrotate(box.frame,Unrotate(pose,world));
    local.x*=3.0f/(box.half.y*box.half.y+box.half.z*box.half.z);
    local.y*=3.0f/(box.half.x*box.half.x+box.half.z*box.half.z);
    local.z*=3.0f/(box.half.x*box.half.x+box.half.y*box.half.y);
    return Rotate(pose,Rotate(box.frame,local));
}
inline Vector Turn(Vector p, Vector omega, float dt) {
    const float speed=std::sqrt(Dot(omega,omega));if(speed<0.00001f) return p;
    const Vector axis=Scale(omega,1.0f/speed);const float c=std::cos(speed*dt),s=std::sin(speed*dt);
    return Add(Add(Scale(p,c),Scale(Cross(axis,p),s)),Scale(axis,Dot(axis,p)*(1-c)));
}
// T-835: live units knock wrecks about like balls. A wreck weighs nothing to
// a unit: the unit is never touched (its speed stays its own), the wreck
// takes the whole impulse. A unit is its hull box (Box), pose and motion.
struct Hull { Box box; Matrix pose; Vector vel; Vector omega; };
const float kBUMP_MARGIN=0.15f;   // m a box is grown by: a touch, not only an overlap
const float kBUMP_BOUNCE=0.6f;    // how much of the closing speed comes back
const float kBUMP_RESOLVE=4.0f;   // 1/s: an overlap is pushed out in about a quarter second
const float kBUMP_OUT_MAX=6.0f;   // m/s at most for pushing an overlap apart
const float kBUMP_LIFT=0.15f;     // share of a side knock that lifts: knocked off the path, not dragged
const int kBUMP_PASSES=4;
// T-841: a knock never catapults a wreck. The lift used to be added on every
// contact and every pass, so two opposite contacts (a unit in a wreck, a hull
// turning beside it) pumped it up without end: 47 m/s up, 69 m high. Now the
// lift comes once from the net side knock, and every knock is capped.
const float kBUMP_BOUNCE_MAX=5.0f; // m/s at most bounced off on top of the unit's own speed
const float kBUMP_LIFT_MAX=1.5f;   // m/s at most of that lift
const float kBUMP_RISE_MAX=3.0f;   // m/s a knock may make a wreck rise faster than the unit climbs
const float kBUMP_CLIMB_MAX=4.0f;  // m/s of a unit's climb a wreck may take: a jetting unit does not carry it up
const float kBUMP_SPEED_MAX=25.0f; // m/s a knock may throw a wreck at most (or as fast as it already went)
const float kBUMP_SPIN_MAX=6.0f;   // rad/s a knock may spin a wreck at most (or as fast as it already spun)
// The box's centre and axes in the world.
inline Matrix BoxWorld(const Box& box, const Matrix& pose) {
    Matrix m;m.right=Rotate(pose,box.frame.right);m.up=Rotate(pose,box.frame.up);m.front=Rotate(pose,box.frame.front);
    m.posit=Add(pose.posit,Rotate(pose,box.frame.posit));return m;
}
// Is the world point inside the box grown by margin? Then the face it is
// least deep behind: its outward normal (world) and the depth.
inline bool Inside(const Box& box, const Matrix& world, Vector p, float margin, Vector& normal, float& depth) {
    const Vector d=Sub(p,world.posit);
    const Vector axes[3]={world.right,world.up,world.front};
    const float half[3]={box.half.x,box.half.y,box.half.z};
    int best=-1;float bestDepth=0,side=1;
    for(int i=0;i<3;++i) {
        const float at=Dot(d,axes[i]),in=half[i]+margin-std::fabs(at);
        if(in<=0) return false;
        if(best<0 || in<bestDepth) {best=i;bestDepth=in;side=(at<0)?-1.0f:1.0f;}
    }
    normal=Scale(axes[best],side);depth=bestDepth;return true;
}
// The 26 surface points of a box (corners, edge and face middles) in the world.
inline Vector SurfacePoint(const Box& box, const Matrix& world, int index) {
    const float sx=(float)(index%3-1),sy=(float)((index/3)%3-1),sz=(float)(index/9-1);
    return Add(world.posit,Add(Add(Scale(world.right,sx*box.half.x),Scale(world.up,sy*box.half.y)),Scale(world.front,sz*box.half.z)));
}
// One touch: where on the wreck (lever from its box centre), the direction
// the unit pushes the wreck, how deep, and the unit's surface speed there.
struct Touch { Vector lever, normal, surface; float depth; };
inline Vector BodySpeedAt(const Hull& b, Vector p) { return Add(b.vel,Cross(b.omega,Sub(p,b.pose.posit))); }
// Every touch between a wreck (box and pose) and a unit: the wreck's points in
// the unit's box, and the unit's points in the wreck's box. At most 52.
inline int Touches(const Box& wreck, const Matrix& pose, const Hull& b, Touch* out) {
    const Matrix w=BoxWorld(wreck,pose),u=BoxWorld(b.box,b.pose);
    int count=0;
    for(int i=0;i<27;++i) {
        if(i==13) continue;
        Vector n;float depth;
        const Vector p=SurfacePoint(wreck,w,i);
        if(Inside(b.box,u,p,kBUMP_MARGIN,n,depth)) out[count++]={Sub(p,w.posit),n,BodySpeedAt(b,p),depth};
        const Vector q=SurfacePoint(b.box,u,i);
        if(Inside(wreck,w,q,kBUMP_MARGIN,n,depth)) out[count++]={Sub(q,w.posit),Scale(n,-1.0f),BodySpeedAt(b,q),depth};
    }
    return count;
}
// Speed change of the wreck's point at lever along dir per unit impulse.
inline float BumpResponse(const Box& box, const Matrix& pose, Vector lever, Vector dir) {
    return 1.0f+Dot(dir,Cross(InverseInertia(box,pose,Cross(lever,dir)),lever));
}
// Knock the wreck (box velocity vel and world spin omega at its box centre)
// off every unit it touches; only pushes apart, never pulls. Returns the
// number of touches.
inline int Bump(const Box& box, const Matrix& pose, const Hull* bodies, int count, float dt, Vector& vel, Vector& omega) {
    (void)dt;
    int touched=0;
    const float speed0=std::sqrt(Dot(vel,vel)),spin0=std::sqrt(Dot(omega,omega));
    const Vector centre=BoxWorld(box,pose).posit;
    for(int b=0;b<count;++b) {
        Touch touches[52];
        const int n=Touches(box,pose,bodies[b],touches);
        if(!n) continue;
        const Vector before=vel;
        float target[52],pushed[52];
        for(int i=0;i<n;++i) {
            Touch& t=touches[i];
            // A unit over a wreck would press it into the ground: squeeze it
            // out sideways, away from the unit, instead (never straight up).
            if(t.normal.y< -0.3f) {
                Vector away=Sub(Add(centre,t.lever),bodies[b].pose.posit);
                float size=std::sqrt(away.x*away.x+away.z*away.z);
                if(size<=0.01f) {away=Sub(centre,bodies[b].pose.posit);size=std::sqrt(away.x*away.x+away.z*away.z);}
                if(size<=0.01f) {away=bodies[b].pose.right;size=std::sqrt(away.x*away.x+away.z*away.z);}
                t.normal=(size>0.01f)?Vector(away.x/size,0,away.z/size):Vector(1,0,0);
            }
            const float closing=Dot(Sub(Add(vel,Cross(omega,t.lever)),t.surface),t.normal);
            // Bounce off the unit's surface or, at rest in it, slide out.
            float out=t.depth*kBUMP_RESOLVE;if(out>kBUMP_OUT_MAX) out=kBUMP_OUT_MAX;
            float bounce=(closing<0)?-kBUMP_BOUNCE*closing:0.0f;if(bounce>kBUMP_BOUNCE_MAX) bounce=kBUMP_BOUNCE_MAX;
            target[i]=(bounce>out)?bounce:out;pushed[i]=0;
        }
        touched+=n;
        for(int pass=0;pass<kBUMP_PASSES;++pass) for(int i=0;i<n;++i) {
            const Touch& t=touches[i];
            const float closing=Dot(Sub(Add(vel,Cross(omega,t.lever)),t.surface),t.normal);
            float push=pushed[i]+(target[i]-closing)/BumpResponse(box,pose,t.lever,t.normal);
            if(push<0) push=0;
            const float delta=push-pushed[i];pushed[i]=push;
            if(delta==0) continue;
            const Vector j=Scale(t.normal,delta);
            vel=Add(vel,j);
            omega=Add(omega,InverseInertia(box,pose,Cross(t.lever,j)));
        }
        // A side knock also lifts the wreck a little, once, from what the
        // unit did to it in all.
        const Vector knock=Sub(vel,before);
        float lift=std::sqrt(knock.x*knock.x+knock.z*knock.z)*kBUMP_LIFT;if(lift>kBUMP_LIFT_MAX) lift=kBUMP_LIFT_MAX;
        vel.y+=lift;
        // It never rises faster than the unit climbs, plus a little.
        const float climb=(bodies[b].vel.y<=0)?0.0f:(bodies[b].vel.y<kBUMP_CLIMB_MAX)?bodies[b].vel.y:kBUMP_CLIMB_MAX;
        const float rise=(before.y>climb+kBUMP_RISE_MAX)?before.y:climb+kBUMP_RISE_MAX;
        if(vel.y>rise) vel.y=rise;
    }
    if(!touched) return 0;
    // No knock throws it faster, or spins it faster, than a knock may.
    const float speedMax=(speed0>kBUMP_SPEED_MAX)?speed0:kBUMP_SPEED_MAX,speed=std::sqrt(Dot(vel,vel));
    if(speed>speedMax) vel=Scale(vel,speedMax/speed);
    const float spinMax=(spin0>kBUMP_SPIN_MAX)?spin0:kBUMP_SPIN_MAX,spin=std::sqrt(Dot(omega,omega));
    if(spin>spinMax) omega=Scale(omega,spinMax/spin);
    return touched;
}
inline Matrix Predict(Matrix pose, Vector velocity, Vector omega, float dt) {
    pose.posit=Add(pose.posit,Scale(velocity,dt));
    pose.right=Turn(pose.right,omega,dt);pose.up=Turn(pose.up,omega,dt);pose.front=Turn(pose.front,omega,dt);return pose;
}
} }
#endif
