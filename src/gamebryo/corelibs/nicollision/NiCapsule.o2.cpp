// Functions of gamebryo/corelibs/nicollision/NiCapsule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bfe3b0
// Stand-in for the accumulator object reached through parameter 2 at offset 0x398.
// Only vtable slot 5 (byte 0x28) and the 64-bit running total at +0x08 are used;
// the class is never constructed, so no vftable is emitted.
class NiBinaryStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual __int64 DoRead(void* data, unsigned int size);
    __int64 m_uiAbsoluteCurrentPos;   // 0x08
};

// Stand-in for the object in parameter 1. NiSegment_LoadBinary consumes the six 4-byte
// fields at +0x00..+0x14; this function hands the 4-byte field at +0x18 to the
// accumulator.
struct State {
    int field00;   // 0x00
    int field04;   // 0x04
    int field08;   // 0x08
    int field0c;   // 0x0C
    int field10;   // 0x10
    int field14;   // 0x14
    int field18;   // 0x18
};

// Stand-in for parameter 2: only the pointer at +0x398 is read.
class NiSearchPath;
class BSFixedString;
struct NiStream {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* m_kGroups_ExtendedBuffer_Core_Buffer;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    NiSearchPath* m_pkSearchPath;
    void* unk318;
    void* m_kObjects_m_pBase;
    void* unk328;
    void* unk330;
    void* unk338;
    void* m_kObjectSizes_m_pBase;
    void* unk348;
    void* unk350;
    void* unk358;
    void* m_kTopObjects_m_pBase;
    void* unk368;
    void* unk370;
    void* unk378;
    BSFixedString* m_kFixedStrings_m_pBase;
    void* unk388;
    void* unk390;
    NiBinaryStream* m_pkIstr;   // 0x398
};

void NiSegment_LoadBinary(State* self, NiStream* arg);

// Registers the argument with the two sub-objects of the state, then accumulates the
// state's field at +0x18 into the object held at arg+0x398.
void NiCapsule_LoadBinary(State* self, NiStream* arg)
{
    NiSegment_LoadBinary(self, arg);
    NiBinaryStream* acc = arg->m_pkIstr;
    acc->m_uiAbsoluteCurrentPos += acc->DoRead(&self->field18, 4);
}

// @f4 0x141bfe400
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x18.  src: reasoned name
struct NiCapsule {
    char unknown000[0x18];
    uint32_t m_fRadius;

    void NiCapsule_SaveBinary(File* file);
};

void NiSegment_SaveBinary(NiCapsule* record, File* file);

// Reads the field from the file after the shared setup.
void NiCapsule::NiCapsule_SaveBinary(File* file)
{
    NiSegment_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&m_fRadius, 4);
}
