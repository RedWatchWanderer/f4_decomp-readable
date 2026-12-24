// Functions of game/magic/TelekinesisEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x140c8a220
namespace ns_TelekinesisEffect_Finish {
void TelekinesisEffect_RemoveSpring();

void TelekinesisEffect_Finish(void)
{
    TelekinesisEffect_RemoveSpring();
    return;
}
}   // namespace ns_TelekinesisEffect_Finish

// @f4 0x140c8a240
namespace ns_bhkCharacterController_GetMinHurtfulMass {
extern float bhkCharacterController_fMinHurtfulMass;

float bhkCharacterController_GetMinHurtfulMass()
{
    return bhkCharacterController_fMinHurtfulMass;
}
}   // namespace ns_bhkCharacterController_GetMinHurtfulMass

// @f4 0x140c8a250
namespace ns_TelekinesisEffect_GetNoRecastString {
extern void* sMagicTelekinesisNoRecast_uValue_str;

void* TelekinesisEffect_GetNoRecastString()
{
    return sMagicTelekinesisNoRecast_uValue_str;
}
}   // namespace ns_TelekinesisEffect_GetNoRecastString

// @f4 0x140c8a260
namespace ns_PlayerCharacter_HasMouseSprings {
// PlayerCharacter_HasMouseSprings: whether the 32-bit value at +0xB48 is not zero.
// src: reasoned (name unknown)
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
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint32_t value;  // B48

    bool PlayerCharacter_HasMouseSprings();
};

bool Object::PlayerCharacter_HasMouseSprings()
{
    return value != 0;
}
}   // namespace ns_PlayerCharacter_HasMouseSprings

// @f4 0x140c8a370
namespace ns_TelekinesisEffect_RemoveSpring {
extern void* __restrict pPlayer_2;
uint64_t TelekinesisEffect_RemoveSpringFunctor_operator_call(int64_t * a1, int64_t * __restrict a2) throw();
void PlayerCharacter_DestroyMouseSprings(void*) throw();
struct Spring;

struct SpringArray
{
    Spring** __restrict data; // +0x0
    uint32_t capacity; // +0x8
    uint32_t reserved; // +0xc
    uint32_t size; // +0x10
    bool empty() const { return !size; }
    Spring** begin() const { return empty() ? 0 : data; }
    Spring** end() const { return empty() ? 0 : data + size; }
};

struct Manager
{
    uint8_t pad0[2872];
    SpringArray springs; // +0xb38
    __forceinline Manager(const Manager& rhs_) { springs = (&rhs_.springs)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Manager() {}
};

static __forceinline void Help_1(Spring**& end, Manager*& manager)
{
    end = (&manager->springs)[0].end();
}

inline char Cond_1(int64_t& self, Spring** current)
{
    return (uint32_t)TelekinesisEffect_RemoveSpringFunctor_operator_call((int64_t*)&self, (((int64_t*)current))) != 1;
}
__forceinline bool Cond_2(Spring** current, Spring** end)
{
    return current != end;
}

void TelekinesisEffect_RemoveSpring(uint64_t a1)
{
    {

        Spring** end;
        int64_t self = a1;
        union { Manager* manager; unsigned char pad_1[4]; }; manager = (Manager*)pPlayer_2;

        Spring** current = (&manager->springs)[0].begin();


        Help_1(end, manager);

        if (current != end)
        {
            do
            {
                if (Cond_1(self, current))
                    break;
                ++current;
            } while (current != end);
        }
    }
    return PlayerCharacter_DestroyMouseSprings(pPlayer_2);
}
}   // namespace ns_TelekinesisEffect_RemoveSpring

// @f4 0x140c8a400
namespace ns_TelekinesisEffect_Start {
class TelekinesisSource;
class PlayerCharacter;
extern TelekinesisSource* BSTSingletonSDMBase_pinstanceS_58;     // the source the handle comes from
extern PlayerCharacter* pPlayer_2;       // the player character (modding community: PlayerCharacter singleton)

// src: reasoned layout from this function: the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance gives (a pointer at +0x728)
struct TelekinesisState {
    uint8_t unk000[0x728];
    void* unk728;   // 728
};

// src: RTTI (.?AVTelekinesisEffect@@, an ActiveEffect); fields from this function
struct TelekinesisEffectView {
    uint8_t unk00[0xa0];
    uint32_t handle;   // A0
    uint8_t unkA4[5];
    bool unkA9;        // A9
};

uint32_t* ViewCasterBase_QTelekinesisPickRef(TelekinesisSource* source, uint32_t* handle);                          // gives a handle
bool TelekinesisEffect_CreateSpring(TelekinesisEffectView* effect);                                            // a state test
TelekinesisState* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();                                                           // the state object
void Actor_PlayASound(PlayerCharacter* player, uint32_t* handle, void* value, bool flag);       // hands it to the player
void ActiveEffect_Dispel(TelekinesisEffectView* effect, uint32_t value);                           // an effect update

// src: RTTI (slot 22 of TelekinesisEffect's vtable); the function's name is not known. Takes a handle from
// BSTSingletonSDMBase_pinstanceS_58 into +0xA0; when the test passes, hands the state's +0x728 value to the player and clears +0xA9,
// otherwise updates the effect.
void TelekinesisEffect_Start(TelekinesisEffectView* effect)
{
    {
        uint32_t handle;
        effect->handle = *ViewCasterBase_QTelekinesisPickRef(BSTSingletonSDMBase_pinstanceS_58, &handle);
        if (TelekinesisEffect_CreateSpring(effect)) {
            TelekinesisState* state = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
            if (state->unk728) {
                Actor_PlayASound(pPlayer_2, &handle, state->unk728, true);
            }
            effect->unkA9 = false;
            return;
        }
    }
    ActiveEffect_Dispel(effect, 0);
}
}   // namespace ns_TelekinesisEffect_Start

// @f4 0x142a99200
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TelekinesisEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TelekinesisEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TelekinesisEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TelekinesisEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TelekinesisEffect

// @f4 0x142a99230
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TelekinesisEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TelekinesisEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TelekinesisEffect

// @f4 0x142a99240
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect

// @f4 0x142a99250
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_2

// @f4 0x142a99260
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_3

// @f4 0x142a99270
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_4

// @f4 0x142a99280
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_5

// @f4 0x142a99290
namespace ns_init_DEG_15_TelekinesisEffect {
extern float DEG_1_TelekinesisEffect;
extern float real_41700000;
extern float DEG_15_TelekinesisEffect;

void init_DEG_15_TelekinesisEffect()
{
	DEG_15_TelekinesisEffect = real_41700000 * DEG_1_TelekinesisEffect;
}
}   // namespace ns_init_DEG_15_TelekinesisEffect

// @f4 0x142a992b0
namespace ns_init_DEG_1_TelekinesisEffect {
extern float DEG_TO_RAD_TelekinesisEffect;
extern float DEG_1_TelekinesisEffect;

void init_DEG_1_TelekinesisEffect()
{
    DEG_1_TelekinesisEffect = DEG_TO_RAD_TelekinesisEffect;
}
}   // namespace ns_init_DEG_1_TelekinesisEffect

// @f4 0x142a992d0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TelekinesisEffect {
extern unsigned char EmptyIdentifierSC_TelekinesisEffect[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TelekinesisEffect()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TelekinesisEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TelekinesisEffect

// @f4 0x142a992e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TelekinesisEffect {
extern float fHk2BSScaleSC_TelekinesisEffect;
extern float fBS2HkScaleSC_TelekinesisEffect;

float init_bhkConvert_fBS2HkScaleSC_TelekinesisEffect()
{
    fBS2HkScaleSC_TelekinesisEffect = 1.0f / fHk2BSScaleSC_TelekinesisEffect;
    return 1.0f / fHk2BSScaleSC_TelekinesisEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TelekinesisEffect

// @f4 0x142a99300
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TelekinesisEffect {
extern float DEG_15_TelekinesisEffect;
extern float fMaxAngleToConsiderForwardC_TelekinesisEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TelekinesisEffect()
{
    fMaxAngleToConsiderForwardC_TelekinesisEffect = DEG_15_TelekinesisEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TelekinesisEffect

// @f4 0x142a99320
namespace ns_init_Movement_Constants_fSmallAngleS_TelekinesisEffect {
extern float DEG_1_TelekinesisEffect;
extern float fSmallAngleS_TelekinesisEffect;

void init_Movement_Constants_fSmallAngleS_TelekinesisEffect()
{
    fSmallAngleS_TelekinesisEffect = DEG_1_TelekinesisEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TelekinesisEffect

// @f4 0x142a99340
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TelekinesisEffect {
extern float DEG_1_TelekinesisEffect;
extern float fSmallAngleSpeedS_TelekinesisEffect;

void init_Movement_Constants_fSmallAngleSpeedS_TelekinesisEffect()
{
    fSmallAngleSpeedS_TelekinesisEffect = DEG_1_TelekinesisEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TelekinesisEffect

// @f4 0x142a99360
namespace ns_init_telekinesisRegistrar {
extern unsigned char telekinesisRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), void (*)(), int64_t);
void TelekinesisEffect_CheckCastFunction();
void TelekinesisEffect_Instantiate();

void init_telekinesisRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(telekinesisRegistrar, 20, TelekinesisEffect_Instantiate, TelekinesisEffect_CheckCastFunction, 0);
}
}   // namespace ns_init_telekinesisRegistrar

// @f4 0x142a993a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_TelekinesisEffect {
extern float fBS2HkScaleSC_TelekinesisEffect;
extern float vBS2HkScaleSC_TelekinesisEffect;
extern float vBS2HkScaleSC_m128_f32_1_TelekinesisEffect;
extern float vBS2HkScaleSC_m128_f32_2_TelekinesisEffect;

void init_bhkConvert_vBS2HkScaleSC_TelekinesisEffect()
{
	vBS2HkScaleSC_TelekinesisEffect = fBS2HkScaleSC_TelekinesisEffect;
	vBS2HkScaleSC_m128_f32_1_TelekinesisEffect = fBS2HkScaleSC_TelekinesisEffect;
	vBS2HkScaleSC_m128_f32_2_TelekinesisEffect = fBS2HkScaleSC_TelekinesisEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TelekinesisEffect

// @f4 0x142a993d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TelekinesisEffect {
extern float fHk2BSScaleSC_TelekinesisEffect;
extern float vHk2BSScaleSC_TelekinesisEffect;
extern float vHk2BSScaleSC_m128_f32_1_TelekinesisEffect;
extern float vHk2BSScaleSC_m128_f32_2_TelekinesisEffect;

void init_bhkConvert_vHk2BSScaleSC_TelekinesisEffect()
{
	vHk2BSScaleSC_TelekinesisEffect = fHk2BSScaleSC_TelekinesisEffect;
	vHk2BSScaleSC_m128_f32_1_TelekinesisEffect = fHk2BSScaleSC_TelekinesisEffect;
	vHk2BSScaleSC_m128_f32_2_TelekinesisEffect = fHk2BSScaleSC_TelekinesisEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TelekinesisEffect

// @f4 0x142bd63d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TelekinesisEffect {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TelekinesisEffect()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TelekinesisEffect

// @f4 0x142bd6430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect

// @f4 0x142bd6440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_2

// @f4 0x142bd6450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_3

// @f4 0x142bd6460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_4

// @f4 0x142bd6470
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TelekinesisEffect_5
