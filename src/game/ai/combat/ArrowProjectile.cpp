// Functions of game/ai/combat/ArrowProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <cstdlib>
#include <cstring>
#include <new>

// @f4 0x140fa1f90
namespace ns_ArrowProjectile_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ArrowProjectile_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ArrowProjectile_lambda_3917b636_operator_call

// @f4 0x140fa1fe0
namespace ns_ArrowProjectile_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ArrowProjectile_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ArrowProjectile_lambda_4b841932_operator_call

// @f4 0x140fa2030
namespace ns_ArrowProjectile_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	void** pVtable20;
	char pad28[0x8];
	void** pVtable30;
	void** pVtable38;
	void** pVtable40;
	void** pVtable48;
	void** pVtable50;
	void** pVtable58;
	char pad60[0x260];
	unsigned __int64 u2c0;
};
extern void* ArrowProjectile_vftable_TESForm[];
void MissileProjectile_ctor(Object* apThis);
extern void* ArrowProjectile_vftable_BSHandleRefObject[];
extern void* ArrowProjectile_vftable_BSActiveGraphIfInactiveEvent[];
extern void* ArrowProjectile_vftable_BSAnimationGraphEvent[];
extern void* ArrowProjectile_vftable_BGSInventoryListEvent[];
extern void* ArrowProjectile_vftable_IAnimationGraphManagerHolder[];
extern void* ArrowProjectile_vftable_IKeywordFormBase[];
extern void* ArrowProjectile_vftable_ActorValueOwner[];

Object* ArrowProjectile_ctor(Object* apThis)
{
	MissileProjectile_ctor(apThis);
	apThis->pVtable = ArrowProjectile_vftable_TESForm;
	apThis->u2c0 = 0;
	apThis->pVtable20 = ArrowProjectile_vftable_BSHandleRefObject;
	apThis->u1a = 0x43;
	apThis->pVtable30 = ArrowProjectile_vftable_BSActiveGraphIfInactiveEvent;
	apThis->pVtable38 = ArrowProjectile_vftable_BSAnimationGraphEvent;
	apThis->pVtable40 = ArrowProjectile_vftable_BGSInventoryListEvent;
	apThis->pVtable48 = ArrowProjectile_vftable_IAnimationGraphManagerHolder;
	apThis->pVtable50 = ArrowProjectile_vftable_IKeywordFormBase;
	apThis->pVtable58 = ArrowProjectile_vftable_ActorValueOwner;
	return apThis;
}
}   // namespace ns_ArrowProjectile_ctor

// @f4 0x140fa20c0
namespace ns_ArrowProjectile_ctor_ProjectileLaunchData {
class ProjectileLaunchData {
public:
    char pad0[0x20];        // 0x00
    void* pShooter;         // 0x20
    char pad1[0x18];        // 0x28
    void* pFromAmmo;        // 0x40
    char pad2[0x30];        // 0x48
    void* pPoison;          // 0x78
};

class TESBoundObject {
public:
    char pad0[0x1a];        // 0x00
    unsigned char formType; // 0x1a
};

class AlchemyItem;
class MissileProjectile;
struct GlobalSettings {
    char pad0[0x360];       // 0x000
    uint32_t flags;         // 0x360
};

extern "C" {
    TESBoundObject* Projectile_HandleAmmoRefLaunch(void* self, const ProjectileLaunchData& data);
    bool TESForm_IsCreated(const void* form);
    void BGSCreatedObjectManager_IncrementRef(void* mgr, AlchemyItem* item);

    extern void* TESObjectREFR_pPlayerRefr;
    extern void* AmmoSyringer_DO_pForm;
    extern GlobalSettings* pSaveLoadGame;
    extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

    extern char ArrowProjectile_vftable_TESForm[1];
    extern char ArrowProjectile_vftable_BSHandleRefObject[1];
    extern char ArrowProjectile_vftable_BSActiveGraphIfInactiveEvent[1];
    extern char ArrowProjectile_vftable_BSAnimationGraphEvent[1];
    extern char ArrowProjectile_vftable_BGSInventoryListEvent[1];
    extern char ArrowProjectile_vftable_IAnimationGraphManagerHolder[1];
    extern char ArrowProjectile_vftable_IKeywordFormBase[1];
    extern char ArrowProjectile_vftable_ActorValueOwner[1];
}

class MissileProjectile {
public:
    MissileProjectile(const ProjectileLaunchData& data);
};

class ArrowProjectile : public MissileProjectile {
public:
    ArrowProjectile(const ProjectileLaunchData& arLaunchData); // src: PC_PDB_2019 0x140fa20c0
private:
    void* vtable0;          // 0x000
    char pad0[0x12];        // 0x008
    unsigned char formType; // 0x01a
    char pad1[0x5];         // 0x01b
    void* vtable1;          // 0x020
    char pad2[0x8];         // 0x028
    void* vtable2;          // 0x030
    void* vtable3;          // 0x038
    void* vtable4;          // 0x040
    void* vtable5;          // 0x048
    void* vtable6;          // 0x050
    void* vtable7;          // 0x058
    char pad3[0x260];       // 0x060
    AlchemyItem* pPoison;   // 0x2c0
};

ArrowProjectile::ArrowProjectile(const ProjectileLaunchData& arLaunchData)
    : MissileProjectile(arLaunchData)
{
    vtable0 = ArrowProjectile_vftable_TESForm;
    formType = 0x43;
    vtable1 = ArrowProjectile_vftable_BSHandleRefObject;
    vtable2 = ArrowProjectile_vftable_BSActiveGraphIfInactiveEvent;
    vtable3 = ArrowProjectile_vftable_BSAnimationGraphEvent;
    vtable4 = ArrowProjectile_vftable_BGSInventoryListEvent;
    vtable5 = ArrowProjectile_vftable_IAnimationGraphManagerHolder;
    vtable6 = ArrowProjectile_vftable_IKeywordFormBase;
    vtable7 = ArrowProjectile_vftable_ActorValueOwner;

    void* shooter = arLaunchData.pShooter;
    if (shooter && shooter == TESObjectREFR_pPlayerRefr) {
        void* ammo = arLaunchData.pFromAmmo;
        if (ammo && ammo == AmmoSyringer_DO_pForm) {
            TESBoundObject* obj = Projectile_HandleAmmoRefLaunch(this, arLaunchData);
            pPoison = (obj && obj->formType == 0x30) ? (AlchemyItem*)obj : nullptr;
        } else {
            pPoison = (AlchemyItem*)arLaunchData.pPoison;
        }
    } else {
        pPoison = (AlchemyItem*)arLaunchData.pPoison;
    }

    if (pPoison && TESForm_IsCreated(pPoison)) {
        GlobalSettings* gs = pSaveLoadGame;
        if (!gs || (((uint8_t)(gs->flags >> 1)) & 1) == 0)
            BGSCreatedObjectManager_IncrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, pPoison);
    }
}
}   // namespace ns_ArrowProjectile_ctor_ProjectileLaunchData

// @f4 0x140fa21d0
namespace ns_ArrowProjectile_dtor {
uint64_t MissileProjectile_dtor(uint64_t);
uint64_t TESForm_IsCreated(uint64_t);
uint64_t BGSCreatedObjectManager_DecrementRef(uint64_t, uint64_t);

extern unsigned char ArrowProjectile_vftable_TESForm[];
extern unsigned char ArrowProjectile_vftable_BSHandleRefObject[];
extern unsigned char ArrowProjectile_vftable_BSActiveGraphIfInactiveEvent[];
extern unsigned char ArrowProjectile_vftable_BSAnimationGraphEvent[];
extern unsigned char ArrowProjectile_vftable_BGSInventoryListEvent[];
extern unsigned char ArrowProjectile_vftable_IAnimationGraphManagerHolder[];
extern unsigned char ArrowProjectile_vftable_IKeywordFormBase[];
extern unsigned char ArrowProjectile_vftable_ActorValueOwner[];
extern uint64_t pSaveLoadGame;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

uint64_t ArrowProjectile_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ArrowProjectile_vftable_TESForm);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(ArrowProjectile_vftable_BSHandleRefObject);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(ArrowProjectile_vftable_BSActiveGraphIfInactiveEvent);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = reinterpret_cast<uintptr_t>(ArrowProjectile_vftable_BSAnimationGraphEvent);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = reinterpret_cast<uintptr_t>(ArrowProjectile_vftable_BGSInventoryListEvent);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = reinterpret_cast<uintptr_t>(ArrowProjectile_vftable_IAnimationGraphManagerHolder);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(ArrowProjectile_vftable_IKeywordFormBase);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = reinterpret_cast<uintptr_t>(ArrowProjectile_vftable_ActorValueOwner);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2c0);
    if (value9 == 0) {
        return MissileProjectile_dtor(arg1);
    }
    const uint64_t callResult1 = TESForm_IsCreated(value9);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return MissileProjectile_dtor(arg1);
    }
    const uint64_t value11 = pSaveLoadGame;
    if (value11 == 0) {
        const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2c0);
        const uint64_t value13 = BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
        const uint64_t callResult2 = BGSCreatedObjectManager_DecrementRef(value13, value12);
        return MissileProjectile_dtor(arg1);
    }
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(value11 + 0x360);
    if ((static_cast<uint8_t>((value12 >> 1)) & 1) != 0) {
        return MissileProjectile_dtor(arg1);
    }
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2c0);
    const uint64_t value14 = BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
    const uint64_t callResult2 = BGSCreatedObjectManager_DecrementRef(value14, value13);
    return MissileProjectile_dtor(arg1);
}
}   // namespace ns_ArrowProjectile_dtor

// @f4 0x140fa2290
namespace ns_ArrowProjectile_ProcessImpacts {
// src: RTTI (.?AVArrowProjectile@@, a Projectile); fields from this function
struct ArrowProjectileImpactView {
    uint8_t unk000[0x120];
    uint32_t unk120;     // 120
    uint8_t unk124[0x13c];
    uint64_t flags;      // 260 (bit 22 skips the impact work, bit 25 skips the notification)
    uint8_t unk268[0x50];
    uint32_t unk2B8;     // 2B8 (4 notifies)

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

class ProjectileManager;
class ProjectileImpactManager;
extern ProjectileManager* BSTSingletonSDMBase_pinstanceS_Projectile;         // notified for state 4
extern ProjectileImpactManager* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;   // told about every handled impact
void Projectile_TurnOffParticles(ArrowProjectileImpactView* arrow, bool flag);                       // the projectile's impact step
void Projectile_Manager_AddWobbleControl(ProjectileManager* manager, ArrowProjectileImpactView* arrow);       // the state-4 notification
void CombatThreatMap_RemoveThreat(ProjectileImpactManager* manager, ArrowProjectileImpactView* arrow);  // the impact notification
void MissileProjectile_ProcessImpacts(ArrowProjectileImpactView* arrow);                                  // the base projectile's step

// src: RTTI (slot 208 of ArrowProjectile's vtable); the function's name is not known. Unless flag bit 22 is set or
// +0x120 is clear, runs the impact step and the notifications, then the base step.
void ArrowProjectile_ProcessImpacts(ArrowProjectileImpactView* arrow)
{
    if (!arrow->TestFlag(22) && arrow->unk120) {
        Projectile_TurnOffParticles(arrow, true);
        if (arrow->unk2B8 == 4 && !arrow->TestFlag(25)) {
            Projectile_Manager_AddWobbleControl(BSTSingletonSDMBase_pinstanceS_Projectile, arrow);
        }
        CombatThreatMap_RemoveThreat(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, arrow);
    }
    MissileProjectile_ProcessImpacts(arrow);
}
}   // namespace ns_ArrowProjectile_ProcessImpacts

// @f4 0x140fa2300
namespace ns_ArrowProjectile_GetGravity {
// The gravity to fly under: the base gravity, scaled towards the unit gravity by the power (full power keeps
// the base gravity, none gives the unit value).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

extern float fArrowWeakGravity_uValue_str;   // the unit gravity the arrow's power scales from

// Private stand-ins until include/ has the types; power after CommonLibF4 Projectiles.h.
// src: RTTI (Projectile)
class Projectile
{
public:
    virtual ~Projectile();
    float Projectile_GetGravity();   // the projectile's own gravity

    unsigned char unknown008[0x210];
    float power;
};

// src: RTTI (ArrowProjectile)
class ArrowProjectile : public Projectile
{
public:
    float ArrowProjectile_GetGravity();
};

float ArrowProjectile::ArrowProjectile_GetGravity()
{
    float gravity = Projectile_GetGravity();
    float unit = fArrowWeakGravity_uValue_str;
    return unit - (unit - gravity) * power;
}
}   // namespace ns_ArrowProjectile_GetGravity

// @f4 0x140fa2340
namespace ns_ArrowProjectile_GetPowerSpeedMult {
// src: reasoned name

void Projectile_GetPowerSpeedMult();
void* CombatFormulas_GetArrowPowerSpeedMult();

void* ArrowProjectile_GetPowerSpeedMult()
{
    Projectile_GetPowerSpeedMult();
    return CombatFormulas_GetArrowPowerSpeedMult();
}
}   // namespace ns_ArrowProjectile_GetPowerSpeedMult

// @f4 0x140fa2360
namespace ns_ArrowProjectile_GetWeaponSpeedMult {
struct Source_140fa2360
{
    char pad[0xc8];
    float ratio;          // 0xc8
};

struct Weapon_140fa2360
{
    char pad[0x260];
    float value;          // 0x260
};

float CombatFormulas_GetArrowWeaponSpeedMult(float value, void* arg);

class ArrowProjectile
{
public:
    float ArrowProjectile_GetWeaponSpeedMult();

    char pad[0x238];
    Weapon_140fa2360* weapon;   // 0x238
    Source_140fa2360* source;   // 0x240
};

float ArrowProjectile::ArrowProjectile_GetWeaponSpeedMult()
{
    Weapon_140fa2360* w = weapon;
    if (w) {
        float value = source ? source->ratio : w->value;
        return CombatFormulas_GetArrowWeaponSpeedMult(value, w);
    }
    return 1.0f;
}
}   // namespace ns_ArrowProjectile_GetWeaponSpeedMult

// @f4 0x140fa23b0
namespace ns_ArrowProjectile_ShouldReorient {
class ArrowProjectile;

bool ArrowProjectile_ShouldReorient(const ArrowProjectile*)
{
    return true;
}
}   // namespace ns_ArrowProjectile_ShouldReorient

// @f4 0x140fa23c0
namespace ns_ArrowProjectile_ShouldBeLimited {
// Whether the projectile counts against the limit: bit 22 of its flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (Projectile); flags after CommonLibF4 Projectiles.h, with a bit test of our own
class Projectile
{
public:
    virtual ~Projectile();

    bool IsFlagSet(uint32_t bit) const { return static_cast<bool>((flags >> bit) & 1); }

    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (ArrowProjectile)
class ArrowProjectile : public Projectile
{
public:
    bool ArrowProjectile_ShouldBeLimited() const;   // ArrowProjectile's ShouldBeLimited (src: CommonLibF4 Projectiles.h, slot DD)
};

bool ArrowProjectile::ArrowProjectile_ShouldBeLimited() const
{
    return IsFlagSet(22);
}
}   // namespace ns_ArrowProjectile_ShouldBeLimited

// @f4 0x140fa23e0
namespace ns_ArrowProjectile_PostLoad3D {
// src: RTTI (.?AVArrowProjectile@@, a Projectile); fields from this function
struct ArrowProjectileHitView {
    uint8_t unk000[0x260];
    uint64_t flags;      // 260 (bit 22 skips the check, bit 18 is set by it)

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

// src: reasoned layout from this function: the object hit (slot 4 gives the value passed on)
class ArrowHitObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void* v04();
};

extern float fArrowMinSpeedForTrails_uValue_str;  // the threshold
void Projectile_PostLoad3D(ArrowProjectileHitView* arrow, ArrowHitObject* object);  // the base projectile's step
void TESObjectREFR_CullAddonNodes(void* value, bool flag);                                 // applied to the hit object's value
float Projectile_GetSpeed(ArrowProjectileHitView* arrow);                          // the value compared with the threshold

// src: RTTI (slot 206 of ArrowProjectile's vtable); the function's name is not known. Runs the base step; for a hit
// object, applies TESObjectREFR_CullAddonNodes to its slot-4 value and, unless flag bit 22 is set, sets bit 18 when Projectile_GetSpeed
// reaches the threshold.
void ArrowProjectile_PostLoad3D(ArrowProjectileHitView* arrow, ArrowHitObject* object)
{
    Projectile_PostLoad3D(arrow, object);
    if (object) {
        TESObjectREFR_CullAddonNodes(object->v04(), true);
        if (!arrow->TestFlag(22)) {
            float threshold = fArrowMinSpeedForTrails_uValue_str;
            if (Projectile_GetSpeed(arrow) >= threshold) {
                arrow->flags |= 0x40000;
            }
        }
    }
}
}   // namespace ns_ArrowProjectile_PostLoad3D

// @f4 0x140fa2460
#pragma push_macro("V8")
namespace ns_ArrowProjectile_UpdateImpl {
extern float fArrowMinDistanceForTrails_uValue_str;

struct Handle_140fa2460
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Handle_140fa2460* v4();   // 0x20
};

void TESObjectREFR_CullAddonNodes(Handle_140fa2460* h, int arg) throw();

class ArrowProjectile
{
public:
    virtual void d0();
#define V8(n) virtual void n##_a(); virtual void n##_b(); virtual void n##_c(); virtual void n##_d(); virtual void n##_e(); virtual void n##_f(); virtual void n##_g(); virtual void n##_h();
    V8(za) V8(zb) V8(zc) V8(zd) V8(ze) V8(zf) V8(zg) V8(zh) V8(zi) V8(zj) V8(zk) V8(zl) V8(zm) V8(zn) V8(zo) V8(zp) V8(zq)
    // 1 + 17*8 = 137 so far
    virtual void x0(); virtual void x1(); virtual void x2();
    virtual Handle_140fa2460* GetHandle();  // slot 140 (0x460)
    void ArrowProjectile_UpdateImpl();
    void MissileProjectile_UpdateImpl() throw();

    char pad[0x254 - 8];
    float timer;      // 0x254
    char pad2[8];
    uint64_t flags;   // 0x260
};

void ArrowProjectile::ArrowProjectile_UpdateImpl()
{
    MissileProjectile_UpdateImpl();
    bool set = (flags >> 18) & 1;
    if (set && !(fArrowMinDistanceForTrails_uValue_str > timer)) {
        Handle_140fa2460* h = GetHandle();
        if (h) {
            Handle_140fa2460* r = h->v4();
            TESObjectREFR_CullAddonNodes(r, 0);
        }
        flags &= ~0x40000ull;
    }
}
}   // namespace ns_ArrowProjectile_UpdateImpl
#pragma pop_macro("V8")

// @f4 0x140fa24d0
namespace ns_ArrowProjectile_GetStopMainSoundAfterImpact {
class ArrowProjectile;

bool ArrowProjectile_GetStopMainSoundAfterImpact(const ArrowProjectile*)
{
    return true;
}
}   // namespace ns_ArrowProjectile_GetStopMainSoundAfterImpact

// @f4 0x140fa24e0
namespace ns_ArrowProjectile_SaveGame {
extern "C" void MissileProjectile_SaveGame(void* self);
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* self, void* a, uint32_t b);

extern "C" void ArrowProjectile_SaveGame(void* self, void* arg)
{
    MissileProjectile_SaveGame(self);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x2C0);
    if (p != nullptr) {
        if (TESForm_IsCreated(p)) {
            p = nullptr;
        }
    }
    BGSSaveGameBuffer_SaveFormID_TESForm(arg, p, 0);
}
}   // namespace ns_ArrowProjectile_SaveGame

// @f4 0x140fa2530
namespace ns_ArrowProjectile_LoadGame {
class AlchemyItem : public TESForm
{
};

struct RecordReader;
struct AlchemyRecord;

struct AlchemyReference
{
    AlchemyItem* item;
};

void MissileProjectile_LoadGame(AlchemyRecord* record, RecordReader* reader);
void BGSLoadGameBuffer_LoadFormID(RecordReader* reader, uint32_t* formId);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
bool TESForm_IsCreated(AlchemyItem* item);

void ArrowProjectile_LoadGame(AlchemyRecord* record, RecordReader* reader)
{
    MissileProjectile_LoadGame(record, reader);
    uint32_t formId = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formId);

    AlchemyReference& reference = *reinterpret_cast<AlchemyReference*>(
        reinterpret_cast<unsigned char*>(record) + 0x2c0);
    AlchemyItem* resolved = dynamic_cast<AlchemyItem*>(TESForm_GetFormByNumericID(formId));
    reference.item = resolved;
    if (resolved && TESForm_IsCreated(resolved))
        reference.item = 0;
}
}   // namespace ns_ArrowProjectile_LoadGame

// @f4 0x140fa25c0
namespace ns_ArrowProjectile_Handle3DLoaded {
class BSFixedString;

class NiAVObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void SetAppCulled(bool abCulled);
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryShortcut, bool abSearchCollision);
};

extern BSFixedString FixedStrings_strArrowQuiver;

class MissileProjectile
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* Get3D();
protected:
    virtual void Handle3DLoaded();
public:
    char pad8[0x260 - 8];
    uint64_t uiFlags;
};

class ArrowProjectile : public MissileProjectile
{
protected:
    virtual void Handle3DLoaded();
};

// src: PC_PDB_2019 0x140fa25c0
void ArrowProjectile::Handle3DLoaded()
{
    MissileProjectile::Handle3DLoaded();
    NiAVObject* p3D = Get3D();
    if (p3D)
    {
        NiAVObject* pObj = BSUtilities::GetObjectByName(p3D, FixedStrings_strArrowQuiver, true, true);
        if (pObj)
            pObj->SetAppCulled(true);
    }
    uiFlags |= 0x4000000;
}
}   // namespace ns_ArrowProjectile_Handle3DLoaded

// @f4 0x140fa28f0
namespace ns_ArrowProjectile_lambda_a12294b9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ArrowProjectile_lambda_a12294b9_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ArrowProjectile_lambda_a12294b9_operator_call

// @f4 0x140fa2970
namespace ns_ArrowProjectile_lambda_999347d0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ArrowProjectile_lambda_999347d0_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ArrowProjectile_lambda_999347d0_operator_call

// @f4 0x140fa29f0
namespace ns_ArrowProjectile_lambda_7c703644_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ArrowProjectile_lambda_7c703644_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ArrowProjectile_lambda_7c703644_operator_call

// @f4 0x140fa2a80
namespace ns_ArrowProjectile_lambda_1b961a4c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ArrowProjectile_lambda_1b961a4c_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ArrowProjectile_lambda_1b961a4c_operator_call

// @f4 0x140fa2ad0
namespace ns_ArrowProjectile_lambda_1b961a4c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ArrowProjectile_lambda_1b961a4c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ArrowProjectile_lambda_1b961a4c_helper_func_cdecl

// @f4 0x140fa2b50
namespace ns_ArrowProjectile_lambda_57e6d097_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ArrowProjectile_lambda_57e6d097_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ArrowProjectile_lambda_57e6d097_operator_call

// @f4 0x140fa2b70
namespace ns_ArrowProjectile_lambda_57e6d097_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool ArrowProjectile_lambda_57e6d097_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_ArrowProjectile_lambda_57e6d097_helper_func_cdecl

// @f4 0x140fa2ba0
namespace ns_ArrowProjectile_lambda_787385b6_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ArrowProjectile_lambda_787385b6_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ArrowProjectile_lambda_787385b6_operator_call

// @f4 0x140fa2bf0
namespace ns_ArrowProjectile_lambda_787385b6_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ArrowProjectile_lambda_787385b6_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ArrowProjectile_lambda_787385b6_helper_func_cdecl

// @f4 0x140fa2c60
namespace ns_ArrowProjectile_vector_deleting_dtor {
struct ArrowProjectilePrimaryBase_140fa2c60 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c60();
    char pad[0x18];
};

struct ArrowProjectileSecondaryBase_140fa2c60 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c60();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c60, public ArrowProjectileSecondaryBase_140fa2c60 {
public:
    // src: RTTI 0x140fa2c60
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c60() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c60<ArrowProjectile>();
}   // namespace ns_ArrowProjectile_vector_deleting_dtor

// @f4 0x140fa2c6c
namespace ns_ArrowProjectile_vector_deleting_dtor_2 {
struct BSActiveGraphIfInactiveEvent;

// src: RTTI ArrowProjectile, primary form and graph event sink
// Only the reference prefix preceding the graph event sink is needed here.
class ProjectileForm : public TESForm
{
public:
    BSHandleRefObject handle;
};

class Projectile : public ProjectileForm, public BSTEventSink<BSActiveGraphIfInactiveEvent>
{
public:
    Projectile();
    virtual ~Projectile();
};

class ArrowProjectile : public Projectile
{
public:
    ArrowProjectile();
    virtual ~ArrowProjectile();
};

ArrowProjectile::ArrowProjectile()
{
}
}   // namespace ns_ArrowProjectile_vector_deleting_dtor_2

// @f4 0x140fa2c78
namespace ns_ArrowProjectile_vector_deleting_dtor_3 {
struct ArrowProjectilePrimaryBase_140fa2c78 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c78();
    char pad[0x30];
};

struct ArrowProjectileSecondaryBase_140fa2c78 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c78();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c78, public ArrowProjectileSecondaryBase_140fa2c78 {
public:
    // src: RTTI 0x140fa2c78
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c78() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c78<ArrowProjectile>();
}   // namespace ns_ArrowProjectile_vector_deleting_dtor_3

// @f4 0x140fa2c84
namespace ns_ArrowProjectile_vector_deleting_dtor_4 {
struct ArrowProjectilePrimaryBase_140fa2c84 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c84();
    char pad[0x38];
};

struct ArrowProjectileSecondaryBase_140fa2c84 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c84();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c84, public ArrowProjectileSecondaryBase_140fa2c84 {
public:
    // src: RTTI 0x140fa2c84
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c84() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c84<ArrowProjectile>();
}   // namespace ns_ArrowProjectile_vector_deleting_dtor_4

// @f4 0x140fa2c90
namespace ns_ArrowProjectile_vector_deleting_dtor_5 {
struct ArrowProjectilePrimaryBase_140fa2c90 {
    virtual ~ArrowProjectilePrimaryBase_140fa2c90();
    char pad[0x40];
};

struct ArrowProjectileSecondaryBase_140fa2c90 {
    virtual ~ArrowProjectileSecondaryBase_140fa2c90();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c90, public ArrowProjectileSecondaryBase_140fa2c90 {
public:
    // src: RTTI 0x140fa2c90
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c90() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c90<ArrowProjectile>();
}   // namespace ns_ArrowProjectile_vector_deleting_dtor_5

// @f4 0x140fa2c9c
namespace ns_ArrowProjectile_vector_deleting_dtor_6 {
struct ArrowProjectilePrimaryBase_140fa2c9c {
    virtual ~ArrowProjectilePrimaryBase_140fa2c9c();
    char pad[0x48];
};

struct ArrowProjectileSecondaryBase_140fa2c9c {
    virtual ~ArrowProjectileSecondaryBase_140fa2c9c();
};

class ArrowProjectile : public ArrowProjectilePrimaryBase_140fa2c9c, public ArrowProjectileSecondaryBase_140fa2c9c {
public:
    // src: RTTI 0x140fa2c9c
    virtual ~ArrowProjectile();
};


template <class T>
void InstantiateVtable_140fa2c9c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fa2c9c<ArrowProjectile>();
}   // namespace ns_ArrowProjectile_vector_deleting_dtor_6

// @f4 0x140fa2ca8
namespace ns_ArrowProjectile_vector_deleting_dtor_7 {
// src: RTTI and TESObjectREFR layout. Only the primary and ActorValueOwner
// vtables participate in this destructor adjustment. Keep the intervening
// subobjects in their original order.
class ProjectileForm : public TESForm
{
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
    IAnimationGraphManagerHolder graphHolder;
    IKeywordFormBase keywordForm;
};

static_assert(sizeof(ProjectileForm) == 0x58, "ActorValueOwner base offset");

// src: RTTI, ArrowProjectile scalar deleting destructor for ActorValueOwner.
class ArrowProjectile : public ProjectileForm, public ActorValueOwner
{
public:
    ArrowProjectile();
    virtual ~ArrowProjectile();
};

// The constructor installs the secondary vtable with its adjusting destructor.
ArrowProjectile::ArrowProjectile()
{}
}   // namespace ns_ArrowProjectile_vector_deleting_dtor_7

// @f4 0x140fa2cc0
namespace ns_ArrowProjectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ArrowProjectile;

void ArrowProjectile_dtor(ArrowProjectile* object);  // ArrowProjectile's destructor

// src: RTTI (slot 0 of ArrowProjectile's vtable, .?AVArrowProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ArrowProjectile* object, unsigned int flags)
{
    ArrowProjectile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_ArrowProjectile_scalar_deleting_dtor

// @f4 0x142ab45b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ArrowProjectile {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ArrowProjectile();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ArrowProjectile()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ArrowProjectile);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ArrowProjectile

// @f4 0x142ab45e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ArrowProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ArrowProjectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ArrowProjectile

// @f4 0x142ab45f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ArrowProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ArrowProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ArrowProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ArrowProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ArrowProjectile

// @f4 0x142ab4600
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ArrowProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ArrowProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ArrowProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ArrowProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ArrowProjectile

// @f4 0x142ab4610
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ArrowProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ArrowProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ArrowProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ArrowProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ArrowProjectile

// @f4 0x142ab4620
namespace ns_init_DEG_15_ArrowProjectile {
extern float DEG_1_ArrowProjectile;
extern float DEG_15_ArrowProjectile;

// Derives one global setting from another at startup.
void init_DEG_15_ArrowProjectile()
{
    DEG_15_ArrowProjectile = DEG_1_ArrowProjectile * 15.0f;
}
}   // namespace ns_init_DEG_15_ArrowProjectile

// @f4 0x142ab4640
namespace ns_init_DEG_1_ArrowProjectile {
extern float DEG_TO_RAD_ArrowProjectile;
extern float DEG_1_ArrowProjectile;

void init_DEG_1_ArrowProjectile()
{
    DEG_1_ArrowProjectile = DEG_TO_RAD_ArrowProjectile;
}
}   // namespace ns_init_DEG_1_ArrowProjectile

// @f4 0x142ab4660
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ArrowProjectile {
extern unsigned char EmptyIdentifierSC_ArrowProjectile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ArrowProjectile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ArrowProjectile, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ArrowProjectile

// @f4 0x142ab4670
namespace ns_init_bhkConvert_fBS2HkScaleSC_ArrowProjectile {
extern float fHk2BSScaleSC_ArrowProjectile;
extern float fBS2HkScaleSC_ArrowProjectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ArrowProjectile()
{
    fBS2HkScaleSC_ArrowProjectile = 1.0f / fHk2BSScaleSC_ArrowProjectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ArrowProjectile

// @f4 0x142ab4690
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ArrowProjectile {
extern float DEG_15_ArrowProjectile;
extern float fMaxAngleToConsiderForwardC_ArrowProjectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ArrowProjectile()
{
    fMaxAngleToConsiderForwardC_ArrowProjectile = DEG_15_ArrowProjectile;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ArrowProjectile

// @f4 0x142ab46b0
namespace ns_init_Movement_Constants_fSmallAngleS_ArrowProjectile {
extern float DEG_1_ArrowProjectile;
extern float fSmallAngleS_ArrowProjectile;

void init_Movement_Constants_fSmallAngleS_ArrowProjectile()
{
    fSmallAngleS_ArrowProjectile = DEG_1_ArrowProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ArrowProjectile

// @f4 0x142ab46d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ArrowProjectile {
extern float DEG_1_ArrowProjectile;
extern float fSmallAngleSpeedS_ArrowProjectile;

void init_Movement_Constants_fSmallAngleSpeedS_ArrowProjectile()
{
    fSmallAngleSpeedS_ArrowProjectile = DEG_1_ArrowProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ArrowProjectile

// @f4 0x142ab46f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_ArrowProjectile {
extern float fBS2HkScaleSC_ArrowProjectile;
extern float vBS2HkScaleSC_ArrowProjectile;
extern float vBS2HkScaleSC_m128_f32_1_ArrowProjectile;
extern float vBS2HkScaleSC_m128_f32_2_ArrowProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_ArrowProjectile()
{
    vBS2HkScaleSC_ArrowProjectile = fBS2HkScaleSC_ArrowProjectile;
    vBS2HkScaleSC_m128_f32_1_ArrowProjectile = fBS2HkScaleSC_ArrowProjectile;
    vBS2HkScaleSC_m128_f32_2_ArrowProjectile = fBS2HkScaleSC_ArrowProjectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ArrowProjectile

// @f4 0x142ab4720
namespace ns_init_bhkConvert_vHk2BSScaleSC_ArrowProjectile {
extern float fHk2BSScaleSC_ArrowProjectile;
extern float vHk2BSScaleSC_ArrowProjectile;
extern float vHk2BSScaleSC_m128_f32_1_ArrowProjectile;
extern float vHk2BSScaleSC_m128_f32_2_ArrowProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_ArrowProjectile()
{
    vHk2BSScaleSC_ArrowProjectile = fHk2BSScaleSC_ArrowProjectile;
    vHk2BSScaleSC_m128_f32_1_ArrowProjectile = fHk2BSScaleSC_ArrowProjectile;
    vHk2BSScaleSC_m128_f32_2_ArrowProjectile = fHk2BSScaleSC_ArrowProjectile;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ArrowProjectile

// @f4 0x142be8270
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ArrowProjectile {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ArrowProjectile

// @f4 0x142be82d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ArrowProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ArrowProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ArrowProjectile

// @f4 0x142be82e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ArrowProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ArrowProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ArrowProjectile

// @f4 0x142be82f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ArrowProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ArrowProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ArrowProjectile
