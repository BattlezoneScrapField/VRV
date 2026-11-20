inline void __cdecl LegacyDraw() {
    if(!image || !started || !marker::markerImage || !marker::cameraPosition || !thirdperson::viewTransform)return;
    const auto began=std::chrono::steady_clock::now();
    const int sprites=*reinterpret_cast<const int*>(image+0xa8b2ecc);
    if(marker::whiteSprite<0)marker::whiteSprite=reinterpret_cast<int(__fastcall*)(const char*)>(marker::backend.findSprite)("square.1");
    if(marker::whiteSprite<0 || marker::whiteSprite>=sprites)return;
    const auto* sprite=image+0xa8b5ed0+marker::whiteSprite*48;if(!messages::Readable(sprite,48))return;
    Batch batch{*reinterpret_cast<const int*>(sprite),*reinterpret_cast<const unsigned*>(sprite+44),
        (*reinterpret_cast<const float*>(sprite+4)+*reinterpret_cast<const float*>(sprite+20))*.5f,
        (*reinterpret_cast<const float*>(sprite+12)+*reinterpret_cast<const float*>(sprite+28))*.5f};
    // The surface-coloured part of every hole (T-827), drawn before the plain one.
    Batch multiply{batch.texture,MultiplyFlags(batch.flags),batch.u,batch.v};
    // T-826: textured holes from VRV's atlas, the same two passes; without
    // it the flat holes above.
    const int atlas=atlasState>0?AtlasTexture():0;
    Batch atlasMultiply{atlas,MultiplyFlags(batch.flags),0,0},atlasPlain{atlas,batch.flags,0,0};
    if(atlas)++atlasFrames;
    // T-833: metal holes, in the blend the player is trying; T-842: each
    // category's metal holes may have a blend of their own, one pass each.
    const Settings looks=Current();
    const int metalOne=metalState>0 && looks.metal?AtlasTexture("vrv_mhole1.tga"):0,metalTwo=metalOne?AtlasTexture("vrv_mhole2.tga"):0;
    const bool metal=metalOne && metalTwo;
    Batch metalMultiply{metalOne,MultiplyFlags(batch.flags),0,0},metalPlain{metalOne,batch.flags,0,0};
    Batch metalPasses[]={{metalOne,0,0,0},{metalOne,0,0,0},{metalOne,0,0,0},{metalOne,0,0,0}};
    static_assert(kMETAL_BLENDS-1==4,"one pass for each metal blend");
    for(int mode=1;mode<kMETAL_BLENDS;++mode){metalPasses[mode-1].texture=MetalAtlas(mode)==2?metalTwo:metalOne;metalPasses[mode-1].flags=MetalFlags(batch.flags,mode);}
    if(metal)++metalFrames;
    // T-832: ground decals, before the holes so a hole lies on its scorch.
    const int decals=decalState>0 && (looks.scorch || looks.blood || looks.bloodDrops)?AtlasTexture("vrv_decals.tga"):0;
    Batch decalPass{decals,batch.flags,0,0};
    if(decals)++decalFrames;
    Point camera{};marker::cameraPosition(camera);const double now=GetTime();
    std::lock_guard<std::mutex> lock(stateMutex);const auto& s=state.settings;
    std::map<unsigned,Handle> parents;unsigned visited=0,shown=0;
    // One readable check of the view camera per frame, not one per mark.
    auto* view=thirdperson::ViewCamera();
    const DecalClip decalClip=view?DecalClip(reinterpret_cast<const float*>(view+0x1a0),reinterpret_cast<const float*>(view+0x160)):DecalClip{};
    if(s.holes && state.marks.Count() && view) {
#ifdef VRV_TEST_HOOKS
        const bool clipDecals=!testDrawAllDecals;
#else
        constexpr bool clipDecals=true;
#endif
        // A hole under a pixel across cannot be seen; it would still cost a
        // projection and four quads (T-787). 0 = unknown: no such cut.
        const float focal=Focal(view,camera);
        if(state.marks.HasAttachments()) {
            size_t count=0;GetAllGameObjectHandles(count,nullptr);
            if(count && count<=4096){std::vector<Handle> handles(count);if(GetAllGameObjectHandles(count,handles.data()))for(Handle h:handles)parents[static_cast<unsigned>(h)&0xfffff]=h;}
        }
        std::map<unsigned,Matrix> poses;std::map<unsigned,SkinFrame> skinFrames;int total=0;
        // T-831: from the cockpit the player's own hull is not drawn, so its
        // holes would hang before the eye.
        const unsigned own=thirdperson::Current()<0?static_cast<unsigned>(GetPlayerHandle())&0xfffff:0;
        state.marks.Nearby(camera,s.decalRange,[&](int,const Mark& mark){
            ++visited;
            if(own && mark.parent==own){++eyeCuts;return true;}
            Point point=mark.point,normal=mark.normal;
            if(mark.parent) {
                if(mark.skinTriangle>=0) {
                    auto frame=skinFrames.find(mark.parent);
                    if(frame==skinFrames.end()) {
                        const auto at=parents.find(mark.parent);
                        if(at==parents.end() || !HoleSurface(at->second) || !IsAlive(at->second))return true;
                        frame=skinFrames.emplace(mark.parent,ReadSkinFrame(at->second)).first;
                    }
                    if(!SkinPoint(mark,frame->second,point,normal)){++skinUnposed;return true;}
                } else {
                auto pose=poses.find(mark.parent);
                if(pose==poses.end()) {
                    const auto at=parents.find(mark.parent);if(at==parents.end() || !HoleSurface(at->second) || !IsAlive(at->second))return true;
                    Matrix body;GetPosition(at->second,body);
                    const auto* object=Entity(at->second);float rendered[16];
                    if(messages::Readable(object,0x148) && thirdperson::RenderedBody(object,*reinterpret_cast<const float*>(image+0x48c8dc),rendered))std::memcpy(&body,rendered,64);
                    pose=poses.emplace(mark.parent,body).first;
                }
                point=World(mark.localPoint,pose->second);normal=World(mark.localNormal,pose->second,true);
                }
            }
            const Point delta=Add(point,Scale(camera,-1));Point pixel{};const float distance=Dot(delta,delta);
            if(mark.decal) {
                // A ground decal: not cut at the eye (a pilot stands in his
                // blood) nor by its centre's projection: a wide one shows in part.
                // T-842: its category's settings; its size was applied when made.
                const bool isPilotBlood=mark.decal==kBLOOD_MARK,isHitBlood=mark.decal==kHIT_BLOOD_MARK;
                const auto& look=ProfileOf(s,mark.profile);
                if(!decals || (isPilotBlood?!s.blood:isHitBlood?!s.bloodDrops:(!look.on || !s.scorch)))return true;
                const float decalLife=isPilotBlood?s.pilotLife:isHitBlood?s.holeLife:look.life;
                const float decalFade=isPilotBlood?s.pilotFade:isHitBlood?s.holeFade:look.fade;
                const float decalRange=isPilotBlood?s.pilotRange:isHitBlood?s.holeRange:look.range;
                const float baseAlpha=isPilotBlood?s.pilotAlpha:isHitBlood?s.bloodAlpha:look.alpha;
                const float wide=2*mark.radius*focal;
                if(distance>decalRange*decalRange || (focal>0 && wide*wide<distance))return true;
                const float alpha=Fade(now-mark.born,decalLife,decalFade)*baseAlpha;
                if(alpha<=.005f || Dot(normal,delta)>=0)return true;
                if(clipDecals && decalClip.Outside(point,DecalBound(mark.radius,mark.grid))) {
                    ++clippedDecals;
                    // Retain the old draw-budget walk and ordering: invisible
                    // work must not change which later visible marks get drawn.
                    return ++total<s.holeDraw;
                }
                float colour[4];DecalColour(mark.decal,alpha,colour,isPilotBlood?s.pilotColorMode:s.bloodColorMode,mark.team,mark.teamRgb,isPilotBlood?s.pilotBrightness:s.bloodBrightness,isPilotBlood?s.pilotColor:s.bloodColor,mark.race);
                Decal(decalPass,point,normal,mark.radius,colour,mark.seed,mark.decal,mark.grid?mark.lift:nullptr);
                ++decalPass.marks;++decalShown;++shown;return ++total<s.holeDraw;
            }
            // T-842: its category's plain or metal holes' settings, live.
            const bool asMetal=metal && mark.metal;
            const auto& look=ProfileOf(s,asMetal?mark.profile:PlainOf(mark.profile));
            if(!look.on)return true;
            const float radius=mark.radius*look.size,across=2*radius*focal;
            if(distance>look.range*look.range || (focal>0 && across*across<distance))return true;
            if(AtEye(distance,radius)){++eyeCuts;return true;}
            const float alpha=Fade(now-mark.born,look.life,look.fade)*look.alpha;
            if(alpha<=.005f || Dot(normal,delta)>=0 || !thirdperson::ProjectWith(view,point,pixel))return true;
            if(asMetal) {
                ++metalShown;
                const int metalMode=MetalMode(ProfileBlend(look,looks.metalBlend));
                if(metalMode==kMETAL_MULTIPLY) {
                    const HoleShade shade=AtlasShade(alpha,look.tint);
                    if(shade.multiply[3]>.001f){AtlasHole(metalMultiply,point,normal,radius,shade.multiply,mark.seed,kMETAL_CELLS);++metalMultiply.marks;}
                    if(shade.plain[3]>.001f){AtlasHole(metalPlain,point,normal,radius,shade.plain,mark.seed,kMETAL_CELLS);if(shade.multiply[3]<=.001f)++metalPlain.marks;}
                } else {
                    float colour[4];MetalColour(metalMode,alpha,colour);
                    AtlasHole(metalPasses[metalMode-1],point,normal,radius,colour,mark.seed,kMETAL_CELLS);++metalPasses[metalMode-1].marks;
                }
            } else if(atlas) {
                const HoleShade shade=AtlasShade(alpha,look.tint);
                if(shade.multiply[3]>.001f){AtlasHole(atlasMultiply,point,normal,radius,shade.multiply,mark.seed);++atlasMultiply.marks;}
                if(shade.plain[3]>.001f){AtlasHole(atlasPlain,point,normal,radius,shade.plain,mark.seed);if(shade.multiply[3]<=.001f)++atlasPlain.marks;}
            } else {
                const HoleShade shade=Shade(alpha,look.tint);
                if(shade.multiply[3]>.001f){Hole(multiply,point,normal,radius,shade.multiply,mark.seed);++multiply.marks;}
                if(shade.plain[3]>.001f){Hole(batch,point,normal,radius,shade.plain,mark.seed);if(shade.multiply[3]<=.001f)++batch.marks;}
            }
            ++shown;return ++total<s.holeDraw;
        });
    }
    if(s.numbers)for(const auto& number:state.numbers.Visible()) {
        const Point point=Animated(number,now,s),delta=Add(point,Scale(camera,-1));
        if(Dot(delta,delta)>s.numberRange*s.numberRange)continue;
        const float alpha=Fade(now-number.born,s.numberLife,s.numberLife*s.fade)*s.alpha;if(alpha<=0)continue;
        Point right{},up{};float cell=0;if(!Billboard(view,point,right,up,cell,s))continue;
        char text[32];sprintf_s(text,"%c%ld",number.healing?'+':'-',number.amount);
        const float* rgb=number.healing?s.healColor:s.damageColor;const float color[]={rgb[0],rgb[1],rgb[2],alpha},black[]={0,0,0,alpha};
        // Glyph() draws down from the pen: keep its bottom above the model roof.
        Point pen=Add(Add(point,Scale(up,7*cell)),Scale(right,-static_cast<float>(strlen(text)*6-1)*cell*.5f));
        for(const char* ch=text;*ch;++ch) {
            if(s.outline)for(Point offset:{Scale(right,-cell*.25f),Scale(right,cell*.25f),Scale(up,-cell*.25f),Scale(up,cell*.25f)})Glyph(batch,*ch,Add(pen,offset),right,up,cell,black);
            Glyph(batch,*ch,pen,right,up,cell,color);pen=Add(pen,Scale(right,6*cell));
        }
        ++batch.numbers;
    }
    decalPass.Flush();atlasMultiply.Flush();atlasPlain.Flush();metalMultiply.Flush();metalPlain.Flush();
    for(auto& pass:metalPasses)pass.Flush();
    multiply.Flush();batch.Flush();FlushCombined();
    const double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-began).count();
    ++drawFrames;drawMs+=ms;if(ms>drawMaxMs)drawMaxMs=ms;
    if(ms>=20 && (slowDrawAt<0 || now<slowDrawAt || now-slowDrawAt>=10)) {
        slowDrawAt=now;
        VrvLog("Combat visuals: slow frame, drawing took %.1f ms (%d holes stored, %d on hulls, %u visited, %u drawn, %zu numbers)",
            ms,state.marks.Count(),state.marks.Attached(),visited,shown,state.numbers.Visible().size());
    }
}