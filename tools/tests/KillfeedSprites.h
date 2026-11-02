#pragma once
#include <cstring>
#include <string>
inline std::string TestSprite(const char*name,const char*sheet,unsigned short u,unsigned short v,unsigned short w,unsigned short h){
    std::string bytes(56,'\0');std::memcpy(&bytes[0],name,std::strlen(name));std::memcpy(&bytes[32],sheet,std::strlen(sheet));
    const unsigned short coordinates[]={u,v,w,h,128,128};std::memcpy(&bytes[40],coordinates,sizeof(coordinates));return bytes;
}
inline std::string TestSprites(){
    return TestSprite("gatstab","ir_cann",0,0,32,32)+TestSprite("gplstab","ir_cann",32,0,32,32)+
        TestSprite("gminigun","ir_cann",32,32,32,32)+TestSprite("gmaggun.0","ir_mag",0,0,64,32);
}
