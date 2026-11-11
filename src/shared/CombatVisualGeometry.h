#pragma once
#include "CombatVisuals.h"
namespace vrv { namespace combatvisuals {
template<class Sink> inline void Hole(Sink& batch,Point point,Point normal,float radius,float alpha,unsigned seed) {
    Point right=Cross(normal,std::fabs(normal.y)<.9f?Point{0,1,0}:Point{1,0,0});if(!Unit(right))return;
    const Point up=Cross(normal,right);const float color[]={.025f,.02f,.018f,alpha};
    Point corners[8];
    for(int n=0;n<8;++n) {
        const float angle=6.2831853f*static_cast<float>(n)/8;
        const float r=radius*(.8f+static_cast<float>((seed>>(n%4)*3)&7)*.04f);
        corners[n]=Add(point,Add(Scale(right,std::cos(angle)*r),Scale(up,std::sin(angle)*r)));
    }
    // Two triangles per quad, all on the measured collision plane.
    for(int n=0;n<8;n+=2)batch.Quad(point,corners[n],corners[(n+1)%8],corners[(n+2)%8],color);
}
template<class Sink> inline void Glyph(Sink& batch,char glyph,Point point,Point right,Point up,float cell,const float* color) {
    for(int row=0;row<7;++row)for(int column=0;column<5;++column) {
        const bool lit=glyph=='+'?(row==3 || column==2):glyph=='-'?row==3:
            glyph>='0' && glyph<='9' && (marker::digits[glyph-'0'][row]&(1u<<(4-column)));
        if(!lit)continue;
        const Point a=Add(point,Add(Scale(right,column*cell),Scale(up,-row*cell)));
        batch.Quad(a,Add(a,Scale(right,cell)),Add(a,Add(Scale(right,cell),Scale(up,-cell))),Add(a,Scale(up,-cell)),color);
    }
}
} }
