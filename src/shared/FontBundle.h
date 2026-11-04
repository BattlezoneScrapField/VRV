#pragma once
#include <Windows.h>
#include <bcrypt.h>
#include <compressapi.h>
#include "BitmapFont.h"
#include <cstring>
#pragma comment(lib,"cabinet.lib")
#pragma comment(lib,"bcrypt.lib")

namespace vrv { namespace bitmapfont {
constexpr size_t BundleHeaderBytes=48,MaxBundleBytes=MaxFontBytes+MetricsBytes+1024*1024;
inline unsigned ReadWord(const char* at){unsigned value=0;std::memcpy(&value,at,4);return value;}
inline bool Hash(const std::string& bytes,std::array<unsigned char,32>& output) {
    BCRYPT_ALG_HANDLE algorithm=nullptr;BCRYPT_HASH_HANDLE hash=nullptr;
    if(bytes.size()>MaxBundleBytes||BCryptOpenAlgorithmProvider(&algorithm,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0)return false;
    DWORD objectBytes=0,used=0;
    bool ok=BCryptGetProperty(algorithm,BCRYPT_OBJECT_LENGTH,reinterpret_cast<PUCHAR>(&objectBytes),sizeof(objectBytes),&used,0)>=0&&
        used==sizeof(objectBytes)&&objectBytes>0&&objectBytes<=65536;
    std::vector<unsigned char> object(ok?objectBytes:0);
    if(ok)ok=BCryptCreateHash(algorithm,&hash,object.data(),objectBytes,nullptr,0,0)>=0;
    if(ok)ok=BCryptHashData(hash,reinterpret_cast<PUCHAR>(const_cast<char*>(bytes.data())),static_cast<ULONG>(bytes.size()),0)>=0&&
        BCryptFinishHash(hash,output.data(),static_cast<ULONG>(output.size()),0)>=0;
    if(hash)BCryptDestroyHash(hash);
    BCryptCloseAlgorithmProvider(algorithm,0);return ok;
}
struct Bundle {
    std::string font,metrics;
    Face face;
};
inline bool Unpack(const std::string& bytes,Bundle& output) {
    if(bytes.size()<BundleHeaderBytes||bytes.size()>MaxBundleBytes||bytes.compare(0,4,"VFZ1"))return false;
    const unsigned fontBytes=ReadWord(bytes.data()+4),metricsBytes=ReadWord(bytes.data()+8),compressedBytes=ReadWord(bytes.data()+12);
    if(fontBytes<8||fontBytes>MaxFontBytes||metricsBytes!=MetricsBytes||compressedBytes!=bytes.size()-BundleHeaderBytes)return false;
    const size_t total=static_cast<size_t>(fontBytes)+metricsBytes;
    DECOMPRESSOR_HANDLE codec=nullptr;
    if(!CreateDecompressor(COMPRESS_ALGORITHM_XPRESS_HUFF,nullptr,&codec))return false;
    std::string raw(total,'\0');SIZE_T actual=0;
    const bool decompressed=Decompress(codec,bytes.data()+BundleHeaderBytes,compressedBytes,&raw[0],raw.size(),&actual)!=FALSE;
    CloseDecompressor(codec);
    if(!decompressed||actual!=total)return false;
    std::array<unsigned char,32> digest={};
    if(!Hash(raw,digest)||std::memcmp(digest.data(),bytes.data()+16,digest.size()))return false;
    Bundle next;next.font=raw.substr(0,fontBytes);next.metrics=raw.substr(fontBytes);
    if(!Parse(next.font,next.metrics,next.face))return false;
    output=std::move(next);return true;
}
} }
