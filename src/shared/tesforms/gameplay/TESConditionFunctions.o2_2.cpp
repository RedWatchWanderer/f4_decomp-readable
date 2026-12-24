// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1404de1a0
namespace ns_BSScript_TypeInfo_GetRawType {
struct vc0 {
    virtual void s0();
    virtual int s1(__int64, int);
};

static __forceinline bool Cond_1(unsigned int v1003)
{
    return v1003 > (unsigned int)6u;
}

static __forceinline void Help_1(unsigned char& v1023, int& v1008, int& v1025, unsigned int& v1014)
{
    v1023 = (unsigned char)(-(unsigned char)(v1008));
    v1025 = (unsigned int)(v1014);
}

static __forceinline void Help_2(unsigned int& v1026, int v1008, unsigned int& v1027, unsigned int& v1028, int v1025)
{
    v1026 = (unsigned int)(((unsigned char)(v1008) != (unsigned char)0) ? (unsigned int)(-1) : (unsigned int)0);
    v1027 = (unsigned int)(v1026 & (int)10);
    v1028 = (int)(v1027 + v1025);
}

static __forceinline bool Cond_2(unsigned int v1007)
{
    return v1007 > (unsigned int)6u;
}

unsigned int BSScript_TypeInfo_GetRawType(__int64 a0)
{
    unsigned int v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    int v1008;
    __int64 v1009;
    unsigned int v1007;
    unsigned int v1014;
    unsigned char v1023;
    unsigned int v1026;
    int v1025;
    unsigned int v1028;
    unsigned char t6;
    unsigned int v1029;
    unsigned int v1002 = (int)(*(int*)((char*)((__int64)(a0))));
    unsigned char t3;
    if (v1002 >= (unsigned int)18) {
        unsigned int v1027;
        v1003 = (unsigned int)(v1002 + (int)(-11));
        if (Cond_1(v1003)) {
            v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
            t3 = (unsigned char)((unsigned char)(v1004) & (unsigned char)1);
            if (t3 == (unsigned char)0) {
                v1005 = (__int64)(v1004);
                goto L1404de1d2;
            }
        }
        v1004 = (*(__int64*)((char*)((__int64)(a0))));
        v1006 = (__int64)(v1004);
        v1005 = (__int64)(v1006 & (__int64)(-2));
        L1404de1d2:;
        v1007 = (unsigned int)(*(int*)((char*)((__int64)(a0))) + (int)(-11));
        if (Cond_2(v1007)) {
            t6 = (unsigned char)((unsigned char)(v1004) & (bool)1u);
            if (t6 == (unsigned char)0) {
                v1008 = (unsigned int)((unsigned int)0);
                goto L1404de1e9;
            }
        }
        v1008 = (unsigned int)((int)1);
        L1404de1e9:;
        v1009 = (__int64)(*(__int64*)((char*)(v1005)));
        v1014 = (int)((vc0*)(v1005))->s1((__int64)(v1004), (int)((unsigned int)(v1002)));
        {
            unsigned char& v1023_in1 = v1023;
            int& v1008_in1 = v1008;
            int& v1025_in1 = v1025;
            unsigned int& v1014_in1 = v1014;
            v1023_in1 = (unsigned char)(-(unsigned char)(v1008_in1));
            v1025_in1 = (unsigned int)(v1014_in1);
            Help_2(v1026, v1008, v1027, v1028, v1025);
        }
        return ((int)(v1028));
    } else {
        v1029 = (unsigned int)(v1002);
        return (int)((int)(v1029));
    }
}
}   // namespace ns_BSScript_TypeInfo_GetRawType

// @f4 0x1404de270
namespace ns_PlayerCharacter_GetTotalPlayingTime {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct Cls {
    uint8_t unk00[0xc08];
    uint64_t f0c08;
    uint64_t f0c10;
    uint8_t unk0c18[0x1ea];
    uint8_t f0e02;
};

extern "C" uint64_t PlayerCharacter_GetTotalPlayingTime(Cls* self)
{
    if ((self->f0e02 & 0x20) == 0) {
        uint64_t now = GetTickCount64();
        self->f0c10 += now - self->f0c08;
    }
    if ((self->f0e02 & 0x20) == 0) {
        self->f0c08 = GetTickCount64();
    }
    return self->f0c10;
}
}   // namespace ns_PlayerCharacter_GetTotalPlayingTime

// @f4 0x1404de2c0
namespace ns_PlayerCamera_GetVATSReturnsTo1stPerson {
unsigned char PlayerCamera_QCameraEquals(void*, int);
void* PlayerCamera_QCameraState_PlayerCamera(void*, int);

unsigned char PlayerCamera_GetVATSReturnsTo1stPerson(void* self)
{
    uint32_t ret_p2;
    if (PlayerCamera_QCameraEquals(self, 2) != 0)
    {
        void* state = PlayerCamera_QCameraState_PlayerCamera(self, 0);
        uint32_t count = *(uint32_t*)((uint8_t*)self + 0xd8);
        int32_t found = -1;
        uint32_t index = 0;
        if (count != 0)
        {
            uint64_t offset = 0;
            do
            {
                if (((found) != -0x1))
                    break;
                uint64_t* base;
                if ((*(uint32_t*)((uint8_t*)self + 0x68) & 0x80000000u) != 0)
                    base = (uint64_t*)((uint8_t*)self + 0x70);
                else
                    base = *(uint64_t**)((uint8_t*)self + 0x70);
                if (*(base + offset) == (uint64_t)state)
                    found = (int32_t)index;
                ++offset;
                ++index;

            } while (index < count);
        }
        if (found != -1)
            { ret_p2 = 1; goto exit_p2;
    }

}
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_PlayerCamera_GetVATSReturnsTo1stPerson

// @f4 0x1404de4b0
namespace ns_TESObjectREFR_IsInWater {
extern "C" {
    float TESObjectREFR_GetRelevantWaterHeight(void* self);
}

struct TargetObject {
    uint8_t unk00[0xd8];
    float threshold;
};

bool TESObjectREFR_IsInWater(void* self) {
    float val = TESObjectREFR_GetRelevantWaterHeight(self);
    return val > ((TargetObject*)self)->threshold;
}
}   // namespace ns_TESObjectREFR_IsInWater

// @f4 0x1404de5d0
namespace ns_ActorState_IsRecoiling {
// src: REASONED tests whether any selected bits of the field are set.
bool ByteAtCHasMaskBitsWithC0(const uint8_t* fields) {
    return (fields[12] & 0xc0) != 0;
}
}   // namespace ns_ActorState_IsRecoiling

// @f4 0x1404de5e0
namespace ns_Actor_IsSeatedOnMount {
// The object owning the block pointer at +0x100.  src: reasoned name
struct Owner {
    char pad00[0x100];
    void* block;        // +0x100
    char pad108[0x2c];
    uint32_t flags;     // +0x134
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
bool BaseExtraList_HasExtra(void* table, uint8_t type);

// Holds a lock that is acquired on construction.  src: reasoned name
struct LockGuard {
    void* lock;

    explicit LockGuard(void* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    void Release()
    {
        if (lock != NULL)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// Checks the flag and runs the guarded lookup.  src: reasoned name
bool Actor_IsSeatedOnMount(Owner* self)
{
    if ((self->flags & 0xc0000) == 0x80000) {
        char* block = (char*)self->block;
        LockGuard guard(block + 0x20);

        bool found = BaseExtraList_HasExtra(block + 8, 0xa9);
        guard.Release();

        if (found)
            return true;
    }

    return false;
}
}   // namespace ns_Actor_IsSeatedOnMount

// @f4 0x1404de6f0
namespace ns_ActorState_IsStaggered {
struct Object
{
    uint32_t ActorState_IsStaggered() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 9; // 0x0C
    uint32_t flag : 1;    // bit 9
};

// Returns flag bit 9.
uint32_t Object::ActorState_IsStaggered() const
{
    return flag;
}
}   // namespace ns_ActorState_IsStaggered

// @f4 0x1404de700
namespace ns_TESObjectWEAP_IsTwoHandedWeapon_void {
// The object whose signed state byte sits at +0x2cf.  src: reasoned name
struct StateOwner {
    char unknown000[0x2cf];
    signed char state;

    bool TESObjectWEAP_IsTwoHandedWeapon_void();
};

// True while the state is 5, 6 or 7.
bool StateOwner::TESObjectWEAP_IsTwoHandedWeapon_void()
{
    int s = state;
    bool result = false;
    switch (s) {
    case 5: case 6: case 7:
        result = true;
        break;
    }
    return result;
}
}   // namespace ns_TESObjectWEAP_IsTwoHandedWeapon_void

// @f4 0x1404de720
namespace ns_TESObjectWEAP_IsTwoHandedWeapon_WEAPON_TYPE {
// Reasoned: whether a value is in 5..7.
bool TESObjectWEAP_IsTwoHandedWeapon_WEAPON_TYPE(int32_t value)
{
    bool result = false;
    if (value >= 5 && value <= 7)
        result = true;
    return result;
}
}   // namespace ns_TESObjectWEAP_IsTwoHandedWeapon_WEAPON_TYPE

// @f4 0x1404de740
namespace ns_BSScript_TypeInfo_MakeNone {
// 8-byte zero-initializer: two stores of the same zero to the same offset,
// one 64-bit wide and one 32-bit wide.
void BSScript_TypeInfo_MakeNone(uint64_t* p)
{
    *p = 0;
    *(uint32_t*)p = 0;
}
}   // namespace ns_BSScript_TypeInfo_MakeNone

// @f4 0x1404de780
namespace ns_ActionInput_QActionData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

void* ActionInput_QActionData(UnkObject* self) {
    return &self->unk24;
}
}   // namespace ns_ActionInput_QActionData

// @f4 0x1404de790
namespace ns_BGSRelationship_QAssociationType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BGSRelationship_QAssociationType(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_BGSRelationship_QAssociationType

// @f4 0x1404de7a0
namespace ns_BGSAttackData_QAttackType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* BGSAttackData_QAttackType(UnkObject* self) {
    return self->unk38;
}
}   // namespace ns_BGSAttackData_QAttackType

// @f4 0x1404de7b0
namespace ns_FixedStrings_QBip01Spine {
// src: reasoned name

extern unsigned char FixedStrings_strBip01Spine[];

void* FixedStrings_QBip01Spine()
{
    return FixedStrings_strBip01Spine;
}
}   // namespace ns_FixedStrings_QBip01Spine

// @f4 0x1404de7c0
namespace ns_BSTSmallArrayHeapAllocator_104_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_104_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_104_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_104_QBuffer

// @f4 0x1404de7e0
namespace ns_Actor_QCheckAddEffectDualCast {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char Actor_QCheckAddEffectDualCast(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 30);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QCheckAddEffectDualCast

// @f4 0x1404de7f0
namespace ns_PlayerCharacter_QCommandWaitMarker {
// PlayerCharacter_QCommandWaitMarker: returns the 32-bit handle at +0x6C4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint32_t unk6C0;  // 6C0
    uint32_t handle;  // 6C4

    Handle PlayerCharacter_QCommandWaitMarker();
};

Handle Object::PlayerCharacter_QCommandWaitMarker()
{
    return Handle(handle);
}
}   // namespace ns_PlayerCharacter_QCommandWaitMarker

// @f4 0x1404de800
namespace ns_BSScript_TypeInfo_QComplexTypePtr {
// BSScript::TypeInfo::QComplexTypePtr  // src: PDB 1.10.155

namespace BSScript
{
	class IComplexType;

	// Array type codes; ARRAY_TYPE_MAX is the first code that stores a complex type pointer.  // src: PDB 1.10.155
	enum
	{
		ARRAY_TYPE_FIRST = 11,
		ARRAY_TYPE_LAST = 17,
		ARRAY_TYPE_MAX = 18,
	};

	// A type code below ARRAY_TYPE_MAX names a plain value type, which has no complex type behind it.
	class TypeInfo
	{
	public:
		union TypeData
		{
			uint32_t eRawType;
			uintptr_t pComplexTypeInfo;
		};

		IComplexType* QComplexTypePtr();  // src: PDB 1.10.155

		TypeData uData;
	};

	IComplexType* TypeInfo::QComplexTypePtr()
	{
		if (uData.eRawType >= ARRAY_TYPE_MAX)
		{
			// An array code, or a pointer whose low bit marks it as a value type to be cleared.
			if (uData.eRawType - ARRAY_TYPE_FIRST <= ARRAY_TYPE_LAST - ARRAY_TYPE_FIRST ||
			    (uData.pComplexTypeInfo & 1) != 0)
				return (IComplexType*)(uData.pComplexTypeInfo & ~(uintptr_t)1);

			return (IComplexType*)uData.pComplexTypeInfo;
		}
		return nullptr;
	}
}
}   // namespace ns_BSScript_TypeInfo_QComplexTypePtr

// @f4 0x1404de830
namespace ns_GetItemCountFunctor_QCount {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int GetItemCountFunctor_QCount(Owner* p) { return p->value; }
}   // namespace ns_GetItemCountFunctor_QCount

// @f4 0x1404de840
namespace ns_TESIdleManager_QCurrentActionData {
// The per-thread pointer at .tls offset 0x8a0.  src: reasoned name
extern "C" __declspec(thread) void* TESIdleManager_pCurrentActionData;

// Returns the thread's current value.
// src: reasoned name
void* TESIdleManager_QCurrentActionData()
{
    return TESIdleManager_pCurrentActionData;
}
}   // namespace ns_TESIdleManager_QCurrentActionData

// @f4 0x1404de860
namespace ns_PlayerCharacter_QCurrentAlchemyEffect {
struct Obj {
    char m_pad_0x0[0xd18];
    void* m_value;
};

void* PlayerCharacter_QCurrentAlchemyEffect(Obj* self) { return self->m_value; }
}   // namespace ns_PlayerCharacter_QCurrentAlchemyEffect

// @f4 0x1404de870
namespace ns_PlayerCharacter_QCurrentAlchemyIsPoison {
struct Flags
{
	char pad00[0xdff];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool PlayerCharacter_QCurrentAlchemyIsPoison(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_PlayerCharacter_QCurrentAlchemyIsPoison

// @f4 0x1404de880
namespace ns_HitData_QDamageLimb {
struct Obj {
    char m_pad[0xd0];
    int m_value;
};

int HitData_QDamageLimb(Obj* self) { return self->m_value; }
}   // namespace ns_HitData_QDamageLimb

// @f4 0x1404de890
namespace ns_ActorState_QGunSighted {
// Reasoned: whether the 4-bit mode in bits 14-17 of the flags at 0x0c is 6 or 8.
struct ActorState_QGunSighted_Object
{
    bool ActorState_QGunSighted() const;

    uint8_t  unk00[0xc];
    uint32_t unkLow : 14; // 0x0c
    uint32_t mode : 4;    // bits 14-17
    uint32_t unkHigh : 14;
};

bool ActorState_QGunSighted_Object::ActorState_QGunSighted() const
{
    return mode == 6 || mode == 8;
}
}   // namespace ns_ActorState_QGunSighted

// @f4 0x1404de8b0
namespace ns_ActorState_QGunState {
// An object with packed flags at +0xc.  src: reasoned name
struct Flags {
    char unknown000[0xc];
    uint32_t bits;

    uint32_t ActorState_QGunState() const;
};

// The 4-bit field at bit 14.
uint32_t Flags::ActorState_QGunState() const
{
    return (bits >> 14) & 15;
}
}   // namespace ns_ActorState_QGunState

// @f4 0x1404de8c0
namespace ns_TESObjectWEAP_QHoldInputToPower {
struct TESObjectWEAP_QHoldInputToPower_Other
{
    bool IsSet() const { return flag ? true : false; }
    uint8_t  unk00[0x110];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

// Reasoned: the flag of the given object (bit 11 at 0x110), or this object's own (bit 11 at 0x2a8).
struct TESObjectWEAP_QHoldInputToPower_Object
{
    bool TESObjectWEAP_QHoldInputToPower(const TESObjectWEAP_QHoldInputToPower_Other* other) const;
    bool IsSet() const { return flag ? true : false; }

    uint8_t  unk00[0x2a8];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

bool TESObjectWEAP_QHoldInputToPower_Object::TESObjectWEAP_QHoldInputToPower(const TESObjectWEAP_QHoldInputToPower_Other* other) const
{
    if (other)
        return other->IsSet();
    return IsSet();
}
}   // namespace ns_TESObjectWEAP_QHoldInputToPower

// @f4 0x1404de8e0
namespace ns_TESCameraState_QID {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int TESCameraState_QID(Owner* p) { return p->value; }
}   // namespace ns_TESCameraState_QID

// @f4 0x1404de8f0
namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_75;

void* BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_75;
}
}   // namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1404de900
namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_76;

void* BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_76;
}
}   // namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1404de910
namespace ns_BSTSingletonSDMBase_QInstance_TESConditionFunctions {
extern void* BSTSingletonSDMBase_pinstanceS_75;

void* BSTSingletonSDMBase_QInstance_TESConditionFunctions()
{
    return BSTSingletonSDMBase_pinstanceS_75;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_TESConditionFunctions

// @f4 0x1404de920
namespace ns_BSTSingletonSDMBase_QInstance_TESConditionFunctions_2 {
extern void* BSTSingletonSDMBase_pinstanceS_76;

void* BSTSingletonSDMBase_QInstance_TESConditionFunctions_2()
{
    return BSTSingletonSDMBase_pinstanceS_76;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_TESConditionFunctions_2

// @f4 0x1404de930
namespace ns_BSTSingletonSDMBase_QInstancePtr_TESConditionFunctions {
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_75[];

void* BSTSingletonSDMBase_QInstancePtr_TESConditionFunctions()
{
    return BSTSingletonSDMBase_pinstanceS_75;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_TESConditionFunctions

// @f4 0x1404de940
namespace ns_BSTSingletonSDMBase_QInstancePtr_TESConditionFunctions_2 {
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_76[];

void* BSTSingletonSDMBase_QInstancePtr_TESConditionFunctions_2()
{
    return BSTSingletonSDMBase_pinstanceS_76;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_TESConditionFunctions_2

// @f4 0x1404de950
namespace ns_BSScript_TypeInfo_QIsArrayType {
// Reasoned: whether a kind is 11-17, or an odd kind from 18 on.
struct BSScript_TypeInfo_QIsArrayType_Object
{
    bool BSScript_TypeInfo_QIsArrayType() const;
    uint32_t kind; // 0x00
};

bool BSScript_TypeInfo_QIsArrayType_Object::BSScript_TypeInfo_QIsArrayType() const
{
    uint32_t k = kind;
    if (k - 11 <= 6 || (k >= 18 && (k & 1)))
        return true;
    return false;
}
}   // namespace ns_BSScript_TypeInfo_QIsArrayType

// @f4 0x1404de970
namespace ns_BSScript_TypeInfo_QIsTypePtr {
bool BSScript_TypeInfo_QIsTypePtr(const unsigned int* value)
{
    return *value >= 0x12u;
}
}   // namespace ns_BSScript_TypeInfo_QIsTypePtr

// @f4 0x1404de980
namespace ns_BGSMod_Template_Item_QKeywordCount {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34;
};

unsigned int BGSMod_Template_Item_QKeywordCount(UnkObject* self) {
    return self->unk34;
}
}   // namespace ns_BGSMod_Template_Item_QKeywordCount

// @f4 0x1404de990
namespace ns_BGSLocation_QLoaded {
// Reasoned: whether the count at 0x108 is positive.
struct BGSLocation_QLoaded_Object
{
    bool BGSLocation_QLoaded() const;

    uint8_t          unk000[0x108];
    volatile int32_t count; // 0x108, updated by other threads
};

bool BGSLocation_QLoaded_Object::BGSLocation_QLoaded() const
{
    return count > 0;
}
}   // namespace ns_BGSLocation_QLoaded

// @f4 0x1404de9a0
namespace ns_BSScript_ObjectTypeInfo_QName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSScript_ObjectTypeInfo_QName(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSScript_ObjectTypeInfo_QName

// @f4 0x1404de9b0
namespace ns_Actor_QNoBleedoutRecovery {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char Actor_QNoBleedoutRecovery(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QNoBleedoutRecovery

// @f4 0x1404de9c0
namespace ns_BSScript_Object_QObjectType {
class NiRefObject {
public:
  virtual ~NiRefObject();
  long refCount;
};
struct CapturedNiPointer {
  uint64_t unknown00;
  NiRefObject *value;
};
// src: reasoned assignment of a captured intrusive reference.
void AssignCapturedNiPointer(const CapturedNiPointer *capture,
                             NiRefObject **destination) {
  NiRefObject *value = capture->value;
  NiRefObject *previous = *destination;
  if (value != previous) {
    if (value)
      _InterlockedIncrement(&value->refCount);
    *destination = value;
    if (previous && !_InterlockedDecrement(&previous->refCount))
      delete previous;
  }
}
}   // namespace ns_BSScript_Object_QObjectType

// @f4 0x1404de9f0
namespace ns_bhkCharacterController_QOutVelocity {
void* bhkCharacterController_QOutVelocity(void* a)
{
    return (uint8_t*)a + 0x160;
}
}   // namespace ns_bhkCharacterController_QOutVelocity

// @f4 0x1404dea00
namespace ns_BSScript_ObjectTypeInfo_QParent {
struct RefObject {
    virtual void* Destroy(unsigned int flags);

    volatile long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            Destroy(1);
    }
};

struct Source {
    char pad[0x18];
    RefObject* target;
};

void BSScript_ObjectTypeInfo_QParent(Source* self, RefObject** slot) {
    RefObject* incoming = self->target;
    RefObject* old = *slot;
    if (incoming != old) {
        if (incoming)
            incoming->IncRef();
        *slot = incoming;
        if (old)
            old->DecRef();
    }
}

float GetValue(Source* self) {
    return *(float*)((char*)self + 0xc0);
}
}   // namespace ns_BSScript_ObjectTypeInfo_QParent

// @f4 0x1404dea30
namespace ns_VATS_QPlaybackTimer {
struct Obj {
    char m_pad_0x0[0xc0];
    float m_value;
};

float VATS_QPlaybackTimer(Obj* self) { return self->m_value; }
}   // namespace ns_VATS_QPlaybackTimer

// @f4 0x1404dea40
namespace ns_Actor_QProtected {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char Actor_QProtected(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 19);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QProtected

// @f4 0x1404dea50
namespace ns_PipboyManager_QRadioController {
struct Obj { char m_pad[1]; };
Obj* PipboyManager_QRadioController(Obj* self) { return (Obj*)((char*)self + 0x1ac); }
}   // namespace ns_PipboyManager_QRadioController

// @f4 0x1404dea60
namespace ns_PipboyRadioController_QRadioTargetFreq {
struct UnkObject {
    float unk00;
};

float PipboyRadioController_QRadioTargetFreq(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_PipboyRadioController_QRadioTargetFreq

// @f4 0x1404dea70
namespace ns_BGSVisitProceduresCheckGuardWarnTarget_QResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int BGSVisitProceduresCheckGuardWarnTarget_QResult(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_BGSVisitProceduresCheckGuardWarnTarget_QResult

// @f4 0x1404dea80
namespace ns_MiscStatManager_FindStatByCRC_QResult {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* MiscStatManager_FindStatByCRC_QResult(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_MiscStatManager_FindStatByCRC_QResult

// @f4 0x1404dea90
namespace ns_Actor_QRunningScenePackage {
struct Object
{
    bool Actor_QRunningScenePackage() const;

    uint8_t unk00[0x43C];
    bool flag : 1; // 0x43C, bit 0
};

// Whether flag bit 0 is set.
bool Object::Actor_QRunningScenePackage() const
{
    return flag;
}
}   // namespace ns_Actor_QRunningScenePackage

// @f4 0x1404deaa0
namespace ns_DetectionLevels_QSoundDetectionLevel {
struct UnkObject {
    uint16_t unk00;
    int16_t unk02;
};

int DetectionLevels_QSoundDetectionLevel(UnkObject* self) {
    return self->unk02;
}
}   // namespace ns_DetectionLevels_QSoundDetectionLevel

// @f4 0x1404deab0
namespace ns_DetectionState_QSoundDetectionLevel {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint16_t unk4C;
    int16_t unk4E;
};

int DetectionState_QSoundDetectionLevel(UnkObject* self) {
    return self->unk4E;
}
}   // namespace ns_DetectionState_QSoundDetectionLevel

// @f4 0x1404deac0
namespace ns_TESCustomPackageData_QTemplateParent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* TESCustomPackageData_QTemplateParent(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_TESCustomPackageData_QTemplateParent

// @f4 0x1404dead0
namespace ns_BSScript_Variable_QType {
// Returns the object itself.
void* BSScript_Variable_QType(void* self) { return self; }
}   // namespace ns_BSScript_Variable_QType

// @f4 0x1404deae0
namespace ns_Actor_QUnderWater {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned int unk438;
    unsigned int flags;
};
unsigned char Actor_QUnderWater(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 31);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_Actor_QUnderWater

// @f4 0x1404deaf0
namespace ns_TESActorBaseData_QUnique {
struct Record
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char TESActorBaseData_QUnique(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESActorBaseData_QUnique

// @f4 0x1404deb00
namespace ns_DetectionLevels_QVisualDetectionLevel {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    int16_t value;
};

// Reads the object's signed 16-bit field.
int DetectionLevels_QVisualDetectionLevel(Owner* p)
{
    return p->value;
}
}   // namespace ns_DetectionLevels_QVisualDetectionLevel

// @f4 0x1404deb10
namespace ns_DetectionState_QVisualDetectionLevel {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    int16_t unk4C;
};

int DetectionState_QVisualDetectionLevel(UnkObject* self) {
    return self->unk4C;
}
}   // namespace ns_DetectionState_QVisualDetectionLevel

// @f4 0x1404deb20
namespace ns_Actor_QVoiceTimer {
float Actor_QVoiceTimer(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x38c);
}
}   // namespace ns_Actor_QVoiceTimer

// @f4 0x1404deb30
namespace ns_ActorValue_QWORKSHOP_PLAYER_OWNED {
// ActorValue_QWORKSHOP_PLAYER_OWNED: the pointer at +0x3A0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    void*    value;  // 3A0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_PLAYER_OWNED()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_PLAYER_OWNED

// @f4 0x1404deb70
namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Object_Release {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*);
uint32_t BSScript_Object_DecRef(void*);

void BSTSmartPointerIntrusiveRefCount_BSScript_Object_Release(void* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Object_Release

// @f4 0x1404debf0
namespace ns_PlayerCharacter_ResetLastPlayingTimeUpdate {
void PlayerCharacter_ResetLastPlayingTimeUpdate(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if ((value1 & 0x20) != 0) {
        return;
    }
    const uint64_t callResult1 = GetTickCount64();
    *reinterpret_cast<uint64_t*>(arg1 + 0xc08) = callResult1;
    return;
}
}   // namespace ns_PlayerCharacter_ResetLastPlayingTimeUpdate

// @f4 0x1404dec20
namespace ns_PlayerCharacter_UpdateTotalPlayingTime {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64(void);

struct PlayerCharacter_UpdateTotalPlayingTime_Struct {
    uint8_t unk0000[0xc08];
    uint64_t unk0c08;
    uint64_t unk0c10;
    uint8_t unk0c18[0x1ea];
    uint8_t unk0e02;
};

extern "C" void PlayerCharacter_UpdateTotalPlayingTime(PlayerCharacter_UpdateTotalPlayingTime_Struct* self)
{
    if ((self->unk0e02 & 0x20) == 0) {
        unsigned long long now = GetTickCount64();
        self->unk0c10 += now - self->unk0c08;
    }
    if ((self->unk0e02 & 0x20) == 0) {
        self->unk0c08 = GetTickCount64();
    }
}
}   // namespace ns_PlayerCharacter_UpdateTotalPlayingTime

// @f4 0x1404dec70
namespace ns_std_Func_impl_Copy_TESConditionFunctions {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_14;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f95be250e8271d8ad375030edbfb2dd7>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_f95be250_Copy(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_14;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_TESConditionFunctions

// @f4 0x1404ded10
namespace ns_std_Func_impl_Delete_this_TESConditionFunctions {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f95be250...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaf95be250FuncImpl
{
    virtual Lambdaf95be250FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf95be250FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf95be250FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaf95be250FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TESConditionFunctions

// @f4 0x1404ded70
namespace ns_std_Func_impl_Do_call_TESConditionFunctions {
void lambda_f95be250_operator_call(void*, void*);

void std_Func_impl_Do_call_TESConditionFunctions(void* rcx, void* rdx)
{
    rdx = *(void**)rdx;
    rcx = (void*)((uintptr_t)rcx + 8);
    lambda_f95be250_operator_call(rcx, rdx);
}
}   // namespace ns_std_Func_impl_Do_call_TESConditionFunctions

// @f4 0x1404ded80
namespace ns_std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions {
// Returns the object itself.
void* std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions

// @f4 0x1404ded90
namespace ns_std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions_2 {
// Returns the object itself.
void* std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions_2(void* self) { return self; }
}   // namespace ns_std_Callable_base_lambda_f95be250_0_Get_TESConditionFunctions_2

// @f4 0x1404deda0
namespace ns_std_Func_impl_Get_TESConditionFunctions {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TESConditionFunctions(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TESConditionFunctions

// @f4 0x1404dedb0
namespace ns_std_Func_class_Local_TESConditionFunctions {
struct ObjectWithPointer18 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *pointer18;
};

bool std_Func_class_Local_TESConditionFunctions(ObjectWithPointer18 *object) {
  return object->pointer18 == static_cast<void *>(object);
}
}   // namespace ns_std_Func_class_Local_TESConditionFunctions

// @f4 0x1404dedc0
namespace ns_std_Func_impl_Move_TESConditionFunctions {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_14;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f95be250e8271d8ad375030edbfb2dd7>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_f95be250_Move(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_14;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_TESConditionFunctions

// @f4 0x1404dee70
namespace ns_std_Func_impl_Target_type_TESConditionFunctions {
// src: reasoned name

extern unsigned char lambda_f95be250_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_TESConditionFunctions()
{
    return lambda_f95be250_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_TESConditionFunctions

// @f4 0x1404dee80
namespace ns_std_Func_class_Tidy_TESConditionFunctions {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_TESConditionFunctions(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_TESConditionFunctions

// @f4 0x1404deec0
namespace ns_BSTThreadScrapSTLAllocator_allocate_TESConditionFunctions {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
class ScrapHeap;
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, size_t alignment);

// src: thread scrap heap allocation with a 56-byte element stride and 8-byte alignment.
void* AllocateScrapRecords(void*, size_t count)
{
    const size_t recordSize = 56;
    const size_t bytes = count * recordSize;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TESConditionFunctions

// @f4 0x1404def10
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESConditionFunctions {
class MemoryManager;
class ScrapHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* allocation);

// src: thread scrap heap lookup followed by deallocation through the returned heap.
void FreeScrapRecords(void*, void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, allocation);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TESConditionFunctions
