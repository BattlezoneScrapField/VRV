#include "MapCompatibility.h"
#include <cstdio>
#include <cstdlib>
using namespace vrv::maps;
static int checks=0;
static void Check(bool ok,const char* reason) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",reason);std::exit(1);}}
static std::string RecordBytes(unsigned kind,const std::string& payload) {
    return std::string(1,static_cast<char>(kind))+std::string(1,static_cast<char>(payload.size()&255))+
        std::string(1,static_cast<char>(payload.size()>>8))+payload;
}
static std::string Int(std::uint32_t value) {std::string out(4,0);for(int i=0;i<4;++i)out[i]=static_cast<char>(value>>(8*i));return RecordBytes(4,out);}
static std::string Float(float value) {std::string bytes(4,0);std::memcpy(bytes.data(),&value,4);return RecordBytes(5,bytes);}
static std::string Text(const std::string& value) {return RecordBytes(2,std::string(1,static_cast<char>(value.size())))+RecordBytes(2,value);}
static std::string Binary(bool ratio=true,bool damping=false) {
    std::string bytes="version [1] =\r\n1196\r\nsaveType [1] =\r\n0\r\nbinarySave [1] =\r\ntrue\r\n";
    bytes+=Text("source.bzn")+Int(1)+Int(0)+RecordBytes(2,std::string("terrain\0",8))+Int(1);
    bytes+=Text("craft")+Int(0x800001)+RecordBytes(2,"\x11")+RecordBytes(1,"\x01")+RecordBytes(8,std::string(4,0))+RecordBytes(12,std::string(64,'x'));
    bytes+=Int(0)+Float(10)+Float(100)+Float(1)+Text("pilot");
    if(ratio) bytes+=Float(0.3f);
    for(int i=0;i<7;++i)bytes+=Float(static_cast<float>(i+1));
    for(int i=0;i<3;++i)bytes+=RecordBytes(9,std::string(12,static_cast<char>(i+1)));
    bytes+=Text("Craft name")+RecordBytes(2,"\x24")+RecordBytes(3,"\xff\xff");
    if(damping)bytes+=RecordBytes(3,"\x12\x34");
    bytes+=Int(65535)+RecordBytes(3,std::string("\x02\0",2))+RecordBytes(0,"opaque tail");
    return bytes;
}
static bool Refuses(const std::string& bytes) {try{Convert(bytes);return false;}catch(const std::exception&){return true;}}
int main() {
    const auto original=Binary();const auto converted=Convert(original);
    Check(converted.version==1196 && converted.objects==1 && converted.embedded=="source.bzn","identify version, declared object and embedded filename");
    Check(converted.changes.size()==1 && converted.changes[0].field=="ejectRatio","only the reviewed Craft extension changes");
    const auto& change=converted.changes[0];
    Check(converted.bytes==original.substr(0,change.offset)+original.substr(change.offset+change.size),"every unrelated byte remains exact");
    Check(converted.bytes==Binary(false),"conversion agrees with separately constructed legacy wire format");
    Check(Convert(converted.bytes).bytes==converted.bytes && Convert(converted.bytes).changes.empty(),"conversion is idempotent");
    auto later=Binary(true,true);later.replace(later.find("1196"),4,"1197");
    const auto legacy=Convert(later);
    auto expected=Binary(false,false);expected.replace(expected.find("1196"),4,"1197");
    Check(legacy.bytes==expected && legacy.changes.size()==2,"newer damping mask is removed at its typed boundary");
    const auto opaque=RecordBytes(0,later);
    Check(Convert(later+opaque).bytes==expected+opaque,"object-like bytes inside opaque records are never patched");
    auto bad=original;bad.replace(bad.find("1196"),4,"1201");Check(Refuses(bad),"unreviewed future format is rejected");
    bad=original;bad.replace(bad.find("saveType [1] =\r\n0"),18,"saveType [1] =\r\n1");Check(Refuses(bad),"saved-game input is rejected");
    Check(Refuses(original.substr(0,original.size()-1)),"truncated binary record is rejected");
    bad=original;bad+=std::string(1,'\x05');Check(Refuses(bad),"incomplete binary header is rejected");
    bad=original;const auto vector=RecordBytes(9,std::string(12,1));bad.insert(bad.find(vector),Float(5));
    Check(Refuses(bad),"unrecognized Craft sequence is rejected");
    // A turret's own fields before abandoned (T-493): its ratio goes too.
    const auto matrix=RecordBytes(12,std::string(64,'x'));const auto own=RecordBytes(1,std::string(1,0))+RecordBytes(0,std::string("\x02\0\0\0",4));
    auto turret=original;turret.insert(turret.find(matrix)+matrix.size(),own);
    auto turretLegacy=Binary(false);turretLegacy.insert(turretLegacy.find(matrix)+matrix.size(),own);
    const auto prefixed=Convert(turret);
    Check(prefixed.changes.size()==1 && prefixed.bytes==turretLegacy,"a craft with its own fields first loses its ratio");
    const auto marker=Convert("// VRV catalogue marker.\r\n");Check(marker.bytes=="// VRV catalogue marker.\r\n" && marker.version==0,"catalogue marker remains distinct from geometry");
    auto terminated=original+std::string("\x0d\x80\0name\0",8);
    Check(!Refuses(terminated),"string capacity is not mistaken for stored string length");
    const std::string ascii="version [1] =\n1200\nsaveType [1] =\n0\nbinarySave [1] =\nfalse\nmsn_filename = text.bzn\nsize [1] =\n1\n[GameObject]\nobjClass = craft\nseqno [1] =\n800001\ncurPilot = pilot\nejectRatio [1] =\n3.0e-1\nillumination [1] =\n1\nisVisible [1] =\n65535\nisDamped [1] =\n65535\nEffectsMask [1] =\n65535\n";
    const auto text=Convert(ascii);Check(text.objects==1 && text.changes.size()==2 && text.embedded=="text.bzn","text conversion identifies both extensions");
    Check(text.bytes.find("ejectRatio")==std::string::npos && text.bytes.find("isDamped")==std::string::npos,"text extension fields are removed");
    Check(Convert(text.bytes).bytes==text.bytes,"text conversion is idempotent");
    bad=ascii;bad.replace(bad.find("isVisible"),9,"unknown__");Check(Refuses(bad),"unrecognized text mask prefix is rejected");
    bad=ascii;bad.replace(bad.find("illumination"),12,"unknownField");Check(Refuses(bad),"unrecognized text Craft continuation is rejected");
    std::printf("PASS: %d native BZN wire-format and preservation checks.\n",checks);return 0;
}
