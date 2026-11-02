// Native hosts include Windows before GamePrefs, with its min/max macros live.
#include <Windows.h>
#include "GamePrefs.h"
#include <cstdio>
int main(){
    const vrv::gameprefs::Rgba white={255,255,255,255},black={0,0,0,255};
    if(vrv::gameprefs::TextContrast(white,black)<20.9)return 1;
    std::puts("PASS: native Windows include order preserves palette contrast helpers");
}
