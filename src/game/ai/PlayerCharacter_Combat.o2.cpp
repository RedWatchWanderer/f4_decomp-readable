// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include <stdint.h>
#include <emmintrin.h>
#include <type_traits>

// @f4 0x140efaff0
namespace ns_lambda_3763db3e_ctor_PlayerCharacter_Combat {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor_PlayerCharacter_Combat(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace ns_lambda_3763db3e_ctor_PlayerCharacter_Combat

// @f4 0x140efb010
namespace ns_lambda_3763db3e_operator_call_PlayerCharacter_Combat {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_PlayerCharacter_Combat(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_PlayerCharacter_Combat(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_PlayerCharacter_Combat

// @f4 0x140efb050
namespace ns_hkMath_quadReciprocal_PlayerCharacter_Combat {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_PlayerCharacter_Combat(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_PlayerCharacter_Combat

// @f4 0x140efb070
namespace ns_lambda_3917b636_ctor_PlayerCharacter_Combat {
struct Pair { int value; };

Pair* lambda_3917b636_ctor_PlayerCharacter_Combat(Pair* self, Pair* other)
{
    self->value = other->value;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_PlayerCharacter_Combat

// @f4 0x140efb080
namespace ns_lambda_3917b636_operator_call_PlayerCharacter_Combat {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_operator_call_PlayerCharacter_Combat(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper((char*)BSTSingletonSDMBase_pinstanceS_4 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PlayerCharacter_Combat

// @f4 0x140efb0d0
namespace ns_lambda_4b841932_operator_call_PlayerCharacter_Combat {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_PlayerCharacter_Combat(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_PlayerCharacter_Combat

// @f4 0x140efbc20
namespace ns_PlayerCharacter_RemoveActorFromPlayercombatList {
// Forwards to the attached component at offset 0xC78, when there is one.

struct Component
{
	void CombatGroup_RemoveTarget_Actor();

	uint64_t unk00;  // 00
};

struct Owner
{
	void PlayerCharacter_RemoveActorFromPlayercombatList();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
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
	uint64_t unkB48;  // B48
	uint64_t unkB50;  // B50
	uint64_t unkB58;  // B58
	uint64_t unkB60;  // B60
	uint64_t unkB68;  // B68
	uint64_t unkB70;  // B70
	uint64_t unkB78;  // B78
	uint64_t unkB80;  // B80
	uint64_t unkB88;  // B88
	uint64_t unkB90;  // B90
	uint64_t unkB98;  // B98
	uint64_t unkBA0;  // BA0
	uint64_t unkBA8;  // BA8
	uint64_t unkBB0;  // BB0
	uint64_t unkBB8;  // BB8
	uint64_t unkBC0;  // BC0
	uint64_t unkBC8;  // BC8
	uint64_t unkBD0;  // BD0
	uint64_t unkBD8;  // BD8
	uint64_t unkBE0;  // BE0
	uint64_t unkBE8;  // BE8
	uint64_t unkBF0;  // BF0
	uint64_t unkBF8;  // BF8
	uint64_t unkC00;  // C00
	uint64_t unkC08;  // C08
	uint64_t unkC10;  // C10
	uint64_t unkC18;  // C18
	uint64_t unkC20;  // C20
	uint64_t unkC28;  // C28
	uint64_t unkC30;  // C30
	uint64_t unkC38;  // C38
	uint64_t unkC40;  // C40
	uint64_t unkC48;  // C48
	uint64_t unkC50;  // C50
	uint64_t unkC58;  // C58
	uint64_t unkC60;  // C60
	uint64_t unkC68;  // C68
	uint64_t unkC70;  // C70
	Component* component;  // C78
};

void Owner::PlayerCharacter_RemoveActorFromPlayercombatList()
{
	if (component)
		component->CombatGroup_RemoveTarget_Actor();
}
}   // namespace ns_PlayerCharacter_RemoveActorFromPlayercombatList

// @f4 0x140efbc40
namespace ns_PlayerCharacter_AddActorToPlayerCombatList {
extern "C" void* CombatManager_CreateCombatGroup(void* self);
extern "C" void CombatGroup_AddMember(void* self, void* obj);
extern "C" void CombatGroup_AddTarget(void* self, void* arg);
extern "C" void Actor_NotifyCombatStateChanged(void* self, int flag);
extern "C" void* BSTSingletonSDMBase_pinstanceS_75;

struct Cls {
    uint8_t unk00[0xc78];
    void* unk_c78;
};

extern "C" void PlayerCharacter_AddActorToPlayerCombatList(Cls* self, void* arg)
{
    bool created = (self->unk_c78 == nullptr);
    if (created) {
        void* obj = CombatManager_CreateCombatGroup(BSTSingletonSDMBase_pinstanceS_75);
        self->unk_c78 = obj;
        CombatGroup_AddMember(obj, self);
    }
    CombatGroup_AddTarget(self->unk_c78, arg);
    if (created) {
        Actor_NotifyCombatStateChanged(self, 1);
    }
}
}   // namespace ns_PlayerCharacter_AddActorToPlayerCombatList

// @f4 0x140efbcc0
namespace ns_PlayerCharacter_UpdatePlayerCombat {
class ActorValueInfo;
class ActorValue {
public:
  char pad[0xd8];
  ActorValueInfo *pInfo;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
class AIProcess {
public:
  void SetRegenDelay(const ActorValueInfo &arInfo, float afValue);
  void SetNumberGuardsArresting(bool abValue);
};
class Actor;
class CombatGroup {
public:
  char pad[0x18];
  unsigned uiTargetCount;
  void RemoveMember(Actor *apActor);
};
template <int INDEX_BITS, int AGE_BITS> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
  Untyped kHandle;
  BSPointerHandle(const BSPointerHandle &arHandle) : kHandle(arHandle.kHandle) {}
};
enum ACTOR_COMBAT_STATE { ACTOR_COMBAT_STATE_NONE };
class CombatPositionMap {
public:
  enum POSITION { POSITION_0, POSITION_1, POSITION_2 };
  void UnreservePosition(BSPointerHandle<Actor> ahActor, POSITION aePosition);
  void ReservePosition(Actor *apActor, const NiPoint3 &arLocation, POSITION aePosition);
};
class PlayerEvaluateCombatFunctor {
public:
  PlayerEvaluateCombatFunctor() : uiCount(0), uiCombatCount(0) {}
  unsigned uiCount;
  unsigned uiCombatCount;
};
class CombatManager {
public:
  template <class T> void ForEachCombatGroupMember(T &arFunctor) const;
};
struct PickRefStateChangedEvent {
  bool bA;
  bool bB;
};
template <class T> class BSTEventSource {
public:
  void Notify(const T &arEvent);
};
struct PickRefEventSource {
  char pad[0x10];
  BSTEventSource<PickRefStateChangedEvent> kSource;
};
extern PickRefEventSource *BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(void *apStorage, void *apArg);
extern PickRefEventSource *BSTSingletonSDMBase_pinstanceS_47;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_5[];
extern char *BSTSingletonSDMBase_pinstanceS_8;
inline PickRefEventSource *GetPickRefEventSource() {
  if (!BSTSingletonSDMBase_pinstanceS_47)
    BSTSingletonSDMBase_pinstanceS_47 = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_5, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
  return BSTSingletonSDMBase_pinstanceS_47;
}
extern CombatManager *BSTSingletonSDMBase_pinstanceS_75;
extern CombatPositionMap *BSTSingletonSDMBase_pinstanceS_114;
extern BSPointerHandle<Actor> hPlayer_2;
class Actor {
public:
  char pad0[0xd0];
  NiPoint3 location;
  char pad1[0x300 - 0xdc];
  AIProcess *currentProcess;
  void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState);
  float GetDamagedActorValueRegenDelay(const ActorValueInfo &arInfo) const;
  void ResetRegenDelay(const ActorValueInfo &arInfo,
                       const ActorValueInfo &arDamagedInfo) {
    currentProcess->SetRegenDelay(
        arInfo, GetDamagedActorValueRegenDelay(arDamagedInfo));
  }
};
class PlayerCharacter : public Actor {
public:
  char pad2[0xc78 - 0x308];
  CombatGroup *pCombatGroup;
  char pad3[0xcb4 - 0xc80];
  float fCombatTimer;
  char pad4[0xcc4 - 0xcb8];
  unsigned uiNumberOfCombatTargets;
  char pad5[0xdff - 0xcc8];
  unsigned char bInCombat : 1;
  unsigned char bPositionReserved : 1;
  void UpdatePlayerCombat(float afDelta);
  bool EvaluateCombat() {
    PlayerEvaluateCombatFunctor functor;
    BSTSingletonSDMBase_pinstanceS_75->ForEachCombatGroupMember(functor);
    uiNumberOfCombatTargets = functor.uiCount;
    return functor.uiCombatCount != 0;
  }
};
// src: PC_PDB_2019 0x140efbcc0
void PlayerCharacter::UpdatePlayerCombat(float afDelta) {
  if (pCombatGroup && !pCombatGroup->uiTargetCount) {
    pCombatGroup->RemoveMember(this);
    pCombatGroup = 0;
    NotifyCombatStateChanged(ACTOR_COMBAT_STATE_NONE);
  }
  if (pCombatGroup)
    fCombatTimer += afDelta;
  else
    fCombatTimer = 0;
  if (EvaluateCombat() || (pCombatGroup && pCombatGroup->uiTargetCount)) {
    if (!bPositionReserved) {
      PickRefStateChangedEvent event = {true, true};
      GetPickRefEventSource()->kSource.Notify(event);
    }
    BSTSingletonSDMBase_pinstanceS_114->ReservePosition(this, location, CombatPositionMap::POSITION_0);
    bPositionReserved = true;
  } else {
    if (bPositionReserved && currentProcess) {
      BSTSingletonSDMBase_pinstanceS_114->UnreservePosition(hPlayer_2, CombatPositionMap::POSITION_2);
      ResetRegenDelay(*BSTSingletonImplicit_ActorValue_QInstance().pInfo, *BSTSingletonImplicit_ActorValue_QInstance().pInfo);
    }
    bPositionReserved = false;
    if (currentProcess)
      currentProcess->SetNumberGuardsArresting(false);
  }
}
}   // namespace ns_PlayerCharacter_UpdatePlayerCombat

// @f4 0x140efbe80
namespace ns_PlayerCharacter_StopPlayerCombat {
extern "C" void CombatGroup_RemoveMember_Actor(void* a, void* b);
extern "C" void Actor_NotifyCombatStateChanged(void* self, int flag);

extern "C" void PlayerCharacter_StopPlayerCombat(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0xC78);
    if (ptr != nullptr) {
        CombatGroup_RemoveMember_Actor(ptr, self);
        *reinterpret_cast<void**>(p + 0xC78) = nullptr;
        Actor_NotifyCombatStateChanged(self, 0);
    }
}
}   // namespace ns_PlayerCharacter_StopPlayerCombat

// @f4 0x140efbff0
namespace ns_PlayerCharacter_CheckValidTarget {
class PlayerCharacter;

// src: RTTI (slot 244 of PlayerCharacter's vtable); the function's name is not known. It returns true.
bool PlayerCharacter_CheckValidTarget(PlayerCharacter* object)
{
    return true;
}
}   // namespace ns_PlayerCharacter_CheckValidTarget

// @f4 0x140efc000
namespace ns_PlayerCharacter_CanUseCover {
struct PlayerCharacter;

struct PlayerCharacterVtbl
{
    char pad[0x470];
    bool (__fastcall *Is3rdPersonVisible)(PlayerCharacter*);
};

struct PlayerCharacter  // src: PC_PDB_2019 0x140efc000
{
    PlayerCharacterVtbl* vtbl;  // 0x000
    char pad1[0x12c];           // 0x008
    unsigned int weaponStateBits;  // 0x134
};

struct TESObjectWEAP
{
    char pad[0x2cf];
    char eType;  // src: PDB 1.10.155
};

struct TBO_InstanceData  // src: PDB 1.10.155
{
    virtual ~TBO_InstanceData();
    volatile long refCount;  // BSIntrusiveRefCounted
};

struct BGSObjectInstanceT_TESObjectWEAP
{
    TESObjectWEAP* pObject;           // 0x00
    TBO_InstanceData* pInstanceData;  // 0x08
};

extern unsigned BGSEquipIndex_DEFAULT;

void Actor_GetCurrentWeapon(PlayerCharacter*, BGSObjectInstanceT_TESObjectWEAP*, int);  // Actor::GetCurrentWeapon

// PlayerCharacter::CanUseCover  // src: PC_PDB_2019 0x140efc000
extern "C" bool PlayerCharacter_CanUseCover(PlayerCharacter* player)
{
    BGSObjectInstanceT_TESObjectWEAP weapon;
    Actor_GetCurrentWeapon(player, &weapon, BGSEquipIndex_DEFAULT);

    bool canUse = !player->vtbl->Is3rdPersonVisible(player)
        && weapon.pObject != nullptr
        && (weapon.pObject->eType == 7 || weapon.pObject->eType == 9)
        && (((int)(player->weaponStateBits >> 1)) & 7) >= 3;

    TBO_InstanceData* instanceData = weapon.pInstanceData;
    if (instanceData != nullptr && _InterlockedDecrement(&instanceData->refCount) == 0)
        delete instanceData;

    return canUse;
}
}   // namespace ns_PlayerCharacter_CanUseCover

// @f4 0x140efc080
namespace ns_PlayerCharacter_UpdateCover {
extern float fPlayerCoverUpdateGunBlockedTime_uValue_str;
extern float fPlayerCoverPeekTime_uValue_str;

struct PlayerCoverData  // src: PDB 1.10.155
{
    enum PEEK_STATE
    {
        PEEK_UP = 0,
        PEEK_DOWN
    };

    NiPoint3 CoverLocation;  // 0x00
    NiPoint3 PeekLocation;   // 0x0C
    float fPeekTimer;        // 0x18
    float fUpdateTimer;      // 0x1C
    float fBlockedTimer;     // 0x20
    int ePeekState;          // 0x24
    bool bGunBlocked;        // 0x28
};

struct PlayerCharacter;

struct PlayerCharacterVtbl
{
    char pad[0x638];
    float (__fastcall *GetHeading)(PlayerCharacter*);
};

struct PlayerCharacter  // src: PC_PDB_2019 0x140efc080
{
    PlayerCharacterVtbl* vtbl;  // 0x000
    char pad1[0xc8];            // 0x008
    NiPoint3 Location;          // 0x0d0
    char pad2[0x5bc];           // 0x0dc
    PlayerCoverData CoverData;  // 0x698
};

extern "C" {
bool PlayerCharacter_CanUseCover(PlayerCharacter*);
void PlayerCharacter_UpdateGunBlocked(PlayerCharacter*, float);
void Actor_ChangeGunState(PlayerCharacter*, int);
void BSUtilities_RotateVector_NiPoint3_float_u_int(NiPoint3*, float, unsigned int);
void Actor_Move(PlayerCharacter*, float, const NiPoint3*, bool);
}

// PlayerCharacter::UpdateCover  // src: PC_PDB_2019 0x140efc080
extern "C" void PlayerCharacter_UpdateCover(PlayerCharacter* player, float afDelta)
{
    if (PlayerCharacter_CanUseCover(player))
    {
        float updateTimer = afDelta + player->CoverData.fUpdateTimer;
        player->CoverData.fUpdateTimer = updateTimer;
        if (updateTimer >= fPlayerCoverUpdateGunBlockedTime_uValue_str)
        {
            PlayerCharacter_UpdateGunBlocked(player, updateTimer);
            player->CoverData.fUpdateTimer = 0.0f;
        }

        float peekTimer = player->CoverData.fPeekTimer;
        if (peekTimer >= 0.0f)
        {
            if (peekTimer >= fPlayerCoverPeekTime_uValue_str)
            {
                player->CoverData.fPeekTimer = -FLT_MAX;
                return;
            }

            bool peekUp = player->CoverData.ePeekState == PlayerCoverData::PEEK_UP;
            float newTimer = peekTimer + afDelta;
            player->CoverData.fPeekTimer = newTimer;
            NiPoint3* source = &player->CoverData.PeekLocation;
            if (peekUp)
                source = &player->CoverData.CoverLocation;

            float ratio = newTimer / fPlayerCoverPeekTime_uValue_str;
            if (ratio >= 1.0f)
                ratio = 1.0f;
            __m128 scale = _mm_set1_ps(ratio);

            __declspec(align(16)) NiPoint3 vec;
            vec.x = source->x - player->Location.x;
            vec.y = source->y - player->Location.y;
            vec.z = source->z - player->Location.z;
            __m128 v = _mm_mul_ps(_mm_load_ps(&vec.x), scale);
            _mm_store_ss(&vec.x, v);
            _mm_store_ss(&vec.y, _mm_shuffle_ps(v, v, 0x55));
            _mm_store_ss(&vec.z, _mm_shuffle_ps(v, v, 0xAA));

            float heading = player->vtbl->GetHeading(player);
            BSUtilities_RotateVector_NiPoint3_float_u_int(&vec, heading, 2);
            Actor_Move(player, afDelta, &vec, false);
        }
    }
    else
    {
        if (player->CoverData.bGunBlocked)
        {
            Actor_ChangeGunState(player, 0);
            player->CoverData.bGunBlocked = false;
        }
        else
        {
            player->CoverData.fPeekTimer = -FLT_MAX;
        }
    }
}
}   // namespace ns_PlayerCharacter_UpdateCover

// @f4 0x140efcc20
namespace ns_PlayerCharacter_EnterIronSights {
class RefCounted
{
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

class KeywordList
{
public:
    virtual void Slot00();
    virtual bool HasKeyword(void* keyword, RefCounted* instance);
};

struct ActorData
{
    uint8_t unk000[0x158];
    KeywordList keywords;
};

struct LookupResult
{
    ActorData* actor;
    RefCounted* instance;

    void Release()
    {
        RefCounted* current = instance;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->Destroy(1);
    }
};

struct ActorManager
{
    LookupResult Actor_GetCurrentWeapon(uint32_t handle);
};

struct SoundGroup
{
    uint8_t unk00[0x20];
    void* sound;
};

struct TaskQueue;

extern ActorManager* pPlayer_2;
extern uint32_t BGSEquipIndex_DEFAULT;
extern TaskQueue* BSTSingletonSDMBase_pinstanceS_85;
extern void* PlayerCoverSoundWeaponAKeyword_pForm;
extern SoundGroup PlayerCoverSoundWeaponAIn_2;
extern SoundGroup PlayerCoverSoundWeaponDefaultIn_2;

void PlayerControls_DoAction(TaskQueue* queue, uint32_t id, uint32_t priority);
void UIUtils_PlayMenuSound_BGSSoundDescriptorForm_bool(void* sound, bool play);

struct MenuState
{
    uint8_t unk000[0x6b0];
    uint32_t unk6B0;
    uint8_t unk6B4[8];
    uint32_t mode;
    bool ready;

    bool PlayerCharacter_CanUseCover();
    bool PlayerCharacter_CanEnterIronSights();
    void PlayerCharacter_EnterIronSights();
};

void MenuState::PlayerCharacter_EnterIronSights()
{
    if (!PlayerCharacter_CanUseCover())
        return;
    if (mode == 0 && (!PlayerCharacter_CanEnterIronSights() || !ready))
        return;
    if (mode == 1)
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_85, 0x30, 2);
    else
        unk6B0 = 0;
    LookupResult result = pPlayer_2->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    if (result.actor)
    {
        SoundGroup* group = !result.actor->keywords.HasKeyword(PlayerCoverSoundWeaponAKeyword_pForm, result.instance) ? &PlayerCoverSoundWeaponDefaultIn_2 : &PlayerCoverSoundWeaponAIn_2;
        UIUtils_PlayMenuSound_BGSSoundDescriptorForm_bool(group->sound, true);
    }
    result.Release();
}
}   // namespace ns_PlayerCharacter_EnterIronSights

// @f4 0x140efcd10
namespace ns_PlayerCharacter_ExitIronSights {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

enum ACTOR_STANCE { kCrouchedStance = 1 };
enum ACTOR_STANCE_MODIFIER { kUnmodifiedStance = 0 };

class ActorStance {
public:
    ActorStance(ACTOR_STANCE stance, ACTOR_STANCE_MODIFIER modifier, bool graphStance)
        : stance(static_cast<uint8_t>(stance)), modifier(static_cast<uint8_t>(modifier)), graphStance(graphStance)
    {}

private:
    uint8_t stance;
    uint8_t modifier;
    bool graphStance;
};

enum DEFAULT_OBJECT { kActionSneak = 0x30 };
class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };
};

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

extern "C" PlayerControls* BSTSingletonSDMBase_pinstanceS_85;
extern "C" const float fPlayerCoverPeekMaxMovementDistance_uValue_str;
extern "C" const float fPlayerCoverGunBlockedDistance_uValue_str;
extern "C" const float real_3f800000;
extern "C" void GetLineOfFireData_float_NiPoint3_NiPoint3(float distance, NiPoint3& origin, NiPoint3& ray);
extern "C" float CalculatePickHitFraction_NiPoint3_NiPoint3_bool(const NiPoint3& origin, const NiPoint3& ray, bool useWeapon);

class Actor {
public:
    float GetStanceEyeLevel(const ActorStance& stance) const;

protected:
    enum { kStanceMask = 0x3800, kSneaking = 0x800 };
    bool IsSneaking() const { return (movementState & kStanceMask) == kSneaking; }

    unsigned char beforePosition[0xd0];
    NiPoint3A position;
    unsigned char beforeMovementState[0x134 - 0xe0];
    unsigned int movementState;
};

class PlayerCharacter : public Actor {
public:
    void ExitIronSights();
    bool CanUseCover() const;
    void UpdateGunBlocked(float amount);

private:
    enum CoverState { kNoCover, kCoverCrouch };
    unsigned char beforePlayerFields[0x6a4 - 0x140];
    NiPoint3 coverPosition;
    float coverOffset;
    unsigned char beforeCoverState[8];
    CoverState coverState;
};

// src: PC_PDB_2019 0x140efcd10
void PlayerCharacter::ExitIronSights()
{
    if (!CanUseCover() || coverState == kNoCover)
        return;
    {
        const float coverX = coverPosition.x;
        const float coverY = coverPosition.y;
        const __m128 playerPosition = _mm_load_ps(&position.x);
        NiPoint3A cover(coverX, coverY, coverPosition.z);
        const __m128 delta = _mm_sub_ps(playerPosition, _mm_load_ps(&cover.x));
        const float radiusSquared = fPlayerCoverPeekMaxMovementDistance_uValue_str * fPlayerCoverPeekMaxMovementDistance_uValue_str;
        const float deltaX = _mm_cvtss_f32(delta);
        const float deltaY = _mm_cvtss_f32(_mm_shuffle_ps(delta, delta, _MM_SHUFFLE(1, 1, 1, 1)));
        const float distanceSquared = deltaY * deltaY + deltaX * deltaX;
        if (!(distanceSquared >= radiusSquared)) {
            if (coverState != kCoverCrouch)
                coverOffset = 0.0f;
            else if (!IsSneaking())
                BSTSingletonSDMBase_pinstanceS_85->DoAction(kActionSneak, ActionInput::kTry);
        } else if (coverState == kCoverCrouch && !IsSneaking()) {
            NiPoint3 rayOrigin;
            GetLineOfFireData_float_NiPoint3_NiPoint3(fPlayerCoverGunBlockedDistance_uValue_str, rayOrigin, cover);
            const ActorStance crouch(kCrouchedStance, kUnmodifiedStance, false);
            const float eyeHeight = GetStanceEyeLevel(crouch);
            const NiPoint3 crouchedOrigin = { rayOrigin.x, rayOrigin.y, eyeHeight + position.z };
            if (!(CalculatePickHitFraction_NiPoint3_NiPoint3_bool(crouchedOrigin, cover, true) >= real_3f800000))
                BSTSingletonSDMBase_pinstanceS_85->DoAction(kActionSneak, ActionInput::kTry);
        }
    }
    coverState = kNoCover;
    return UpdateGunBlocked(0.0f);
}
}   // namespace ns_PlayerCharacter_ExitIronSights

// @f4 0x140eff6c0
namespace ns_PlayerCharacter_GetAutoAimDistance {
extern __m128 DirectX_g_XMInfinity;

struct Object
{
    uint8_t unknown000[0xd0];
    float positionX;
    float positionY;
    float positionZ;
    uint8_t unknown0dc[0x644];
    float targetX;
    float targetY;
    float targetZ;
};

float PlayerCharacter_GetAutoAimDistance(Object* object)
{
    __m128 values;
    float dx = object->targetX - object->positionX;
    float dy = object->targetY - object->positionY;
    values.m128_f32[0] = dx;
    float dz = object->targetZ - object->positionZ;
    values.m128_f32[1] = dy;
    values.m128_f32[2] = dz;

    __m128 squared = _mm_mul_ps(values, values);
    __m128 paired = _mm_shuffle_ps(squared, squared, 0x66);
    squared = _mm_add_ss(squared, paired);
    paired = _mm_shuffle_ps(paired, paired, 0x55);
    squared = _mm_add_ss(squared, paired);

    __m128 mask = DirectX_g_XMInfinity;
    squared = _mm_shuffle_ps(squared, squared, 0);
    squared = _mm_sqrt_ps(squared);
    mask = _mm_cmpneq_ps(mask, squared);
    mask = _mm_and_ps(mask, squared);
    return _mm_cvtss_f32(mask);
}
}   // namespace ns_PlayerCharacter_GetAutoAimDistance

// @f4 0x140eff8c0
namespace ns_PlayerCharacter_StopIronSightsImageSpace {
extern "C" void ImageSpaceModifierInstance_Stop(void* self);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Obj {
    uint8_t unk00[0xA20];
    RefCounted* ptr;
};

extern "C" void PlayerCharacter_StopIronSightsImageSpace(Obj* self)
{
    RefCounted* p = self->ptr;
    if (p != nullptr) {
        ImageSpaceModifierInstance_Stop(p);
        p = self->ptr;
        if (p != nullptr) {
            self->ptr = nullptr;
            if (_InterlockedDecrement(&p->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(p);
                reinterpret_cast<void(*)(RefCounted*)>(vt[1])(p);
            }
        }
    }
}
}   // namespace ns_PlayerCharacter_StopIronSightsImageSpace

// @f4 0x140eff910
namespace ns_PlayerCharacter_AttachArrow {
class PC_140eff910 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void* GetSlot(uint8_t which);
};

struct Opt { int v; };

void Actor_AttachArrow(PC_140eff910* self, void* p, Opt o);

void PlayerCharacter_AttachArrow(PC_140eff910* self, void* unused, Opt value)
{
    Actor_AttachArrow(self, self->GetSlot(0), value);
    Actor_AttachArrow(self, self->GetSlot(1), value);
}
}   // namespace ns_PlayerCharacter_AttachArrow

// @f4 0x140eff970
namespace ns_PlayerCharacter_DetachArrow {
struct BipedAnim;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
struct BSTSmartPointer
{
    T* ptr;
};

struct BGSEquipIndex
{
    uint32_t index;
};

struct PlayerCharacterVTable;

struct PlayerCharacter
{
    PlayerCharacterVTable* vtable;
    virtual void DetachArrow(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const& __formal, BGSEquipIndex aEquipIndex);
};

struct PlayerCharacterVTable
{
    uint8_t pad00[0x508];
    void* (*unk508)(PlayerCharacter* self, bool flag);
};

void Actor_DetachArrow(PlayerCharacter* self, void* anim, BGSEquipIndex aEquipIndex);

// src: PC_PDB_2019 0x140eff970
void PlayerCharacter::DetachArrow(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const& __formal, BGSEquipIndex aEquipIndex)
{
    PlayerCharacterVTable* vtable = *(PlayerCharacterVTable**)this;
    void* anim = vtable->unk508(this, false);
    Actor_DetachArrow(this, anim, aEquipIndex);
    vtable = *(PlayerCharacterVTable**)this;
    anim = vtable->unk508(this, true);
    Actor_DetachArrow(this, anim, aEquipIndex);
}
}   // namespace ns_PlayerCharacter_DetachArrow

// @f4 0x140eff9d0
namespace ns_PlayerCharacter_ClearLastOneHandItems {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0xc98];
    unsigned char mc98; // +0xc98
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object4
{
    Object6* m0; // +0x0
    uint8_t pad8[0x10];
    Object5* m18; // +0x18
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0(int);
    int m8; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object2*);

void PlayerCharacter_ClearLastOneHandItems(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->mc98;
    Object4* value12 = (Object4*)sub->m0;
    if (sub->m0 != 0)
    {
        Object4* value10 = (Object4*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = &sub->m0->m8;
            int value3 = sub->m10;
            Object4* cur = (Object4*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m18 != 0)
                {
                    Object5* value6 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object6* value8 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value8->vf0(1);
                    }
                }
                cur = (Object4*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value12 = value10;
    }
}
}   // namespace ns_PlayerCharacter_ClearLastOneHandItems

// @f4 0x140effa60
namespace ns_PlayerCharacter_AddLastOneHandItem {
extern "C" {
    extern void BSTArray_EquippedItem_BSTArrayHeapAllocator_Add(void* rcx);
}

struct PlayerCharacter_AddLastOneHandItem_Target
{
    uint8_t unk00[0x30];
    uint32_t type;
};

extern "C" void PlayerCharacter_AddLastOneHandItem(void* rcx, void* rdx)
{
    PlayerCharacter_AddLastOneHandItem_Target* rax = *(PlayerCharacter_AddLastOneHandItem_Target**)((uint8_t*)rdx + 0x10);
    if (rax->type < 2)
    {
        void* next_rcx = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rcx) + 0xC98);
        BSTArray_EquippedItem_BSTArrayHeapAllocator_Add(next_rcx);
    }
}
}   // namespace ns_PlayerCharacter_AddLastOneHandItem

// @f4 0x140effa80
namespace ns_PlayerCharacter_GetLastOneHandItem {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAtC98Stride28(const uint64_t* const* fields, uint32_t index) {
    return fields[403] + static_cast<size_t>(index) * 5;
}
}   // namespace ns_PlayerCharacter_GetLastOneHandItem

// @f4 0x140effaa0
namespace ns_lambda_b8c8fbad_ctor {
void* lambda_b8c8fbad_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_b8c8fbad_ctor

// @f4 0x140effab0
namespace ns_lambda_b8c8fbad_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b8c8fbad_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_b8c8fbad_operator_call

// @f4 0x140effae0
namespace ns_lambda_f9dcde78_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f9dcde78_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_f9dcde78_operator_call

// @f4 0x140effca0
namespace ns_lambda_33a1f69a_operator_call {
struct Object {
    uint32_t id;
};

struct Object2 {
    void* handle;
    struct Inner* inner;
    void* owner;
};

struct Inner {
    float value;
};

class Arr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Functor {
    Functor(void* v, void* a) : vt(v), allocator(a) {}
    void* vt;
    void* allocator;
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ShouldDisplayHUDMarker_PlayerCharacter_Combat(void* a, void* b, float c);

unsigned int lambda_33a1f69a_operator_call(Object2* a, Object* b)
{
    uint32_t tmp = b->id;
    if (ShouldDisplayHUDMarker_PlayerCharacter_Combat(&tmp, a->handle, a->inner->value)) {
        Arr* arr = (Arr*)((uint8_t*)a->owner + 0xc80);
        uint32_t index = arr->AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&Functor((void*)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, arr), arr->capacity, 4);
        if (index != (uint32_t)-1) {
            uint32_t* slot = (uint32_t*)arr->data + index;
            if (slot) {
                *slot = b->id;
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_33a1f69a_operator_call

// @f4 0x140effd30
namespace ns_GetLineOfFireData {
struct VATSData {
    char unknown00[0x40];
    int32_t eMode;
};

struct VATS {
    VATSData* pData;
};

struct PlayerCharacter;
typedef float (*GetEyeLevelFn)(PlayerCharacter*);

struct PlayerCharacter {
    void** vtable;
    char unknown08[0xd0 - 8];
    NiPoint3 location;  // +0xd0

    float GetEyeLevel() { return ((GetEyeLevelFn)vtable[0x6e8 / 8])(this); }
};

struct NiCamera;

struct WorldRoot {
    char unknown00[0x140];
    NiCamera* spCamera;
};

extern "C" VATS BSTSingletonSDMBase_pinstanceS_57;
extern "C" WorldRoot* Main_spWorldRoot;
extern "C" PlayerCharacter* pPlayer_2;

extern "C" void Actor_GetAimVector(PlayerCharacter* pActor, NiPoint3& arAimVector);
extern "C" void NiCamera_ViewPointToRay(NiCamera* pCamera, float fX, float fY, NiPoint3& arOrigin, NiPoint3& arDirection);

// GetLineOfFireData
void GetLineOfFireData_float_NiPoint3_NiPoint3(float afDistance, NiPoint3& arLocation, NiPoint3& arVector)
{
    if (BSTSingletonSDMBase_pinstanceS_57.pData->eMode != 0) {
        Actor_GetAimVector(pPlayer_2, arVector);
        arLocation = pPlayer_2->location;
        arLocation.z = pPlayer_2->GetEyeLevel() + arLocation.z;
    } else {
        NiCamera_ViewPointToRay(Main_spWorldRoot->spCamera, 0.0f, 0.0f, arLocation, arVector);
        PlayerCharacter* pPlayer = pPlayer_2;
        arLocation.z = pPlayer->GetEyeLevel() + pPlayer->location.z;
    }
    arVector.x = afDistance * arVector.x;
    arVector.y = afDistance * arVector.y;
    arVector.z = afDistance * arVector.z;
}
}   // namespace ns_GetLineOfFireData

// @f4 0x140effe20
namespace ns_CalculatePickHitFraction {
class BGSProjectile;
class TESAmmo;
class TESFile;
class Actor;
class BGSEquipIndex;
template <class T> class BGSObjectInstanceT;

// src: PC_PDB_2019 0x140effe20
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        NiPoint3 sum = {x + rhs.x, y + rhs.y, z + rhs.z};
        return sum;
    }
};

// src: reasoned from form layout and the actor form ID
enum ENUM_FORM_ID : uint8_t {
    kActorReference = 0x41
};

class TESForm {
public:
    void** virtualFunctions;
    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

// src: PC_PDB_2019 0x14040f520
class TESObjectREFR : public TESForm {
};

// src: reasoned from intrusive reference release
class TBO_InstanceData {
public:
    __declspec(nothrow) virtual ~TBO_InstanceData() throw();

    volatile long refCount;
};

// src: PC_PDB_2019 0x14034c870
class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : public TBO_InstanceData {
        std::aligned_storage<0x58, 8>::type weaponAttributes;
        TESAmmo* ammo;
    };

    std::aligned_storage<0x178, 8>::type weaponFormComponents;
    InstanceData weaponData;

    __declspec(nothrow) BGSProjectile* GetProjectile(const TESAmmo* ammo, const InstanceData* instanceData) const throw();

    __declspec(nothrow) BGSProjectile* GetProjectile(const InstanceData* instanceData) const
    {
        return GetProjectile(instanceData ? instanceData->ammo : weaponData.ammo, instanceData);
    }
};

// src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance {
public:
    __declspec(nothrow) BGSObjectInstance(TESForm* form, TBO_InstanceData* instanceData) throw();
    __declspec(nothrow) BGSObjectInstance(const BGSObjectInstance& other) throw();

    __declspec(nothrow) ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            delete data;
        }
    }

    TESForm* object;
    TBO_InstanceData* instanceData;

protected:
    BGSObjectInstance() {}
};

// src: PC_PDB_2019 0x140dffd00
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    __declspec(nothrow) BGSObjectInstanceT(T* form, TBO_InstanceData* instanceData)
        throw() : BGSObjectInstance(form, instanceData)
    {
    }

    BGSObjectInstanceT(const Actor* actor, BGSEquipIndex equipIndex);

    T* GetObject() const { return static_cast<T*>(object); }
};

// src: PC_PDB_2019 0x140dffd00
class BGSEquipIndex {
public:
    unsigned int index;
};

class Actor : public TESObjectREFR {
public:
    __declspec(nothrow) bool GetHostileToActor(Actor* actor) throw();

    // src: PC_PDB_2019 0x14040f520
    __declspec(nothrow) bool IsDead(bool checkDying) const throw()
    {
        typedef bool (*IsDeadFunction)(const Actor*, bool);
        const unsigned int isDeadSlot = 192;
        return reinterpret_cast<IsDeadFunction>(virtualFunctions[isDeadSlot])(this, checkDying);
    }
};

// src: PC_PDB_2019 0x1410b0dc0 and 0x1410b16a0
class CombatUtilities {
public:
    static __declspec(nothrow) bool CalculateProjectileLOS(Actor* actor, BGSProjectile* projectile, float maxDistance,
                                       const NiPoint3& start, const NiPoint3& end, NiPoint3* hitLocation,
                                       TESObjectREFR** hitRef, float* hitFraction) throw();
    static __declspec(nothrow) bool CalculateMovementLOS(Actor& actor, const NiPoint3& start, const NiPoint3& end,
                                     NiPoint3* hitLocation, TESObjectREFR** hitRef, float* hitFraction) throw();
};

// src: PC_PDB_2019 0x140dffd00
__declspec(nothrow) void Actor_GetCurrentWeapon(const Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* weapon,
                                    BGSEquipIndex equipIndex);

template <>
__declspec(nothrow) inline BGSObjectInstanceT<TESObjectWEAP>::BGSObjectInstanceT(
    const Actor* actor, BGSEquipIndex equipIndex)
{
    Actor_GetCurrentWeapon(actor, this, equipIndex);
}

extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern Actor* pPlayer_2;

namespace {

// src: PC_PDB_2019 0x140effe20
float CalculatePickHitFraction(const NiPoint3& arLocation, const NiPoint3& arVector, bool abProjectileLOS) throw()
{
    typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;
    WeaponInstance weapon =
        abProjectileLOS ? WeaponInstance(pPlayer_2, BGSEquipIndex_DEFAULT)
                        : WeaponInstance(nullptr, nullptr);
    BGSProjectile* projectile =
        weapon.GetObject() ? weapon.GetObject()->GetProjectile(
                                 static_cast<const TESObjectWEAP::InstanceData*>(weapon.instanceData))
                           : nullptr;

    TESObjectREFR* phitRef = nullptr;
    float result = 1.0f;
    float fhitFraction = result;
    bool clearLOS;
    if (abProjectileLOS) {
        clearLOS = CombatUtilities::CalculateProjectileLOS(pPlayer_2, projectile, FLT_MAX,
                                                           arLocation, arLocation + arVector,
                                                           nullptr, &phitRef, &fhitFraction);
    } else {
        clearLOS = CombatUtilities::CalculateMovementLOS(*pPlayer_2, arLocation,
                                                         arLocation + arVector, nullptr, &phitRef,
                                                         &fhitFraction);
    }

    Actor* hitActor = nullptr;
    if (phitRef && phitRef->formType == kActorReference) {
        hitActor = static_cast<Actor*>(phitRef);
    }
    if (clearLOS || !hitActor || (!hitActor->IsDead(false) && !hitActor->GetHostileToActor(pPlayer_2))) {
        result = fhitFraction;
    }
    return result;
}

}
}   // namespace ns_CalculatePickHitFraction
