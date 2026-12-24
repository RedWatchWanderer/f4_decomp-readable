// Functions of game/ai/combat/MissileProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include <memory>
#include "MemoryManager.h"
#include <new>

// @f4 0x140fc4320
namespace ns_MissileProjectile_InitHavok {
// src: PC_PDB_2019 0x140fc4320

class NiAVObject;

class bhkNPCollisionObject
{
public:
	void** __vtbl;
	volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

namespace bhkUtilFunctions
{
	bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

class Projectile
{
public:
	virtual void InitHavok();

	char pad0[0x270 - 8];
};
static_assert(sizeof(Projectile) == 0x270, "Projectile size");

class MissileProjectile : public Projectile
{
public:
	char pad270[0x2B0 - 0x270];
	NiPointer<bhkNPCollisionObject> spModelCollision; // 0x2B0
	uint32_t eImpactResult;                             // 0x2B8
	bool bWaitingToInitialize3D;                        // 0x2BC
	bool bDeferProcessImpale;                           // 0x2BD
	char pad2BE[0x2C0 - 0x2BE];

protected:
	virtual void InitHavok();
};
static_assert(sizeof(MissileProjectile) == 0x2C0, "MissileProjectile size");

// src: PC_PDB_2019 0x140fc4320
void MissileProjectile::InitHavok()
{
	NiAVObject* pNode = ((NiAVObject* (*)(MissileProjectile*))(*(void***)this)[0x460 / 8])(this);
	if (pNode && !spModelCollision.m_pObject)
	{
		bhkNPCollisionObject* pCollision =
			bhkUtilFunctions::FindFirstCollisionObject(pNode);

		bhkNPCollisionObject* pOld = spModelCollision.m_pObject;
		if (pOld != pCollision)
		{
			if (pCollision)
				_InterlockedIncrement(&pCollision->m_uiRefCount);
			spModelCollision.m_pObject = pCollision;
			if (pOld)
			{
				if (!_InterlockedDecrement(&pOld->m_uiRefCount))
					((void (*)(bhkNPCollisionObject*))(*(void***)pOld)[1])(pOld);
			}
		}
	}

	Projectile::InitHavok();
}
}   // namespace ns_MissileProjectile_InitHavok

// @f4 0x140fc4390
namespace ns_MissileProjectile_DetachHavok {
void Projectile_DetachHavok();

void MissileProjectile_DetachHavok(void)
{
    Projectile_DetachHavok();
    return;
}
}   // namespace ns_MissileProjectile_DetachHavok

// @f4 0x140fc43a0
namespace ns_MissileProjectile_InitializeImpl {
class ArrowProjectile;

// src: RTTI (slot 226 of ArrowProjectile's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MissileProjectile_InitializeImpl(ArrowProjectile* object)
{
}
}   // namespace ns_MissileProjectile_InitializeImpl

// @f4 0x140fc43b0
namespace ns_MissileProjectile_GetKillOnCollision {
struct Object;

struct Object
{
	char pad00[0x120];
	unsigned int u120;
	char pad124[0x13c];
	unsigned __int64 u260;
	char pad268[0x50];
	unsigned int u2b8;
};

unsigned char MissileProjectile_GetKillOnCollision(Object* apThis)
{
	if (apThis->u2b8 == 1)
	{
	unsigned __int64 v0 = apThis->u260 >> 0x26;
	if (!((unsigned char)(v0) & 1) || apThis->u120 >= 3)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_MissileProjectile_GetKillOnCollision

// @f4 0x140fc43e0
namespace ns_MissileProjectile_GetAllowMovement {
struct Object;

struct Object
{
	char pad00[0x2b8];
	unsigned int u2b8;
};

unsigned char Projectile_GetAllowMovement();

unsigned char MissileProjectile_GetAllowMovement(Object* apThis)
{
	unsigned char r0 = Projectile_GetAllowMovement();
	if (!(unsigned char)r0)
	{
	if (apThis->u2b8 != 3)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace ns_MissileProjectile_GetAllowMovement

// @f4 0x140fc46c0
namespace ns_MissileProjectile_Handle3DLoaded {
uint64_t MissileProjectile_Handle3DLoaded(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x260);
    *reinterpret_cast<uint64_t*>(arg1 + 0x260) = ((value1 & 0xffffffffffffdfd4ULL) | 0x8040);
    return ((value1 & 0xffffffffffffdfd4ULL) | 0x8040);
}
}   // namespace ns_MissileProjectile_Handle3DLoaded

// @f4 0x140fc46f0
namespace ns_MissileProjectile_SaveGame {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x270];
    unsigned char m270;
    uint8_t pad271[0x2f];
    float m2a0;
    float m2a4;
    float m2a8;
    uint8_t pad2ac[0xc];
    unsigned char m2b8;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned int m10;
    int m14;
};

struct Object3
{
    float m0;
    float m4;
    float m8;
};

extern "C" void Projectile_SaveGame(void*, void*);
extern "C" void BGSSaveGameBuffer_SaveData_NiMatrix3_u_int_u_int(void*, void*, unsigned int, unsigned int);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void*, unsigned int);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void*, void*, unsigned int, unsigned int, unsigned int);

void MissileProjectile_SaveGame(Object* apArg1, Object2* apArg2)
{
    Projectile_SaveGame(apArg1, apArg2);
    BGSSaveGameBuffer_SaveData_NiMatrix3_u_int_u_int(apArg2, &apArg1->m270, 0x30, 0);
    unsigned int newSize = apArg2->m14 + 0xc;
    float x = apArg1->m2a0;
    float y = apArg1->m2a4;
    float z = apArg1->m2a8;
    if (newSize > apArg2->m10)
    {
        BGSSaveGameBuffer_ExpandBuffer(apArg2, newSize);
    }
    unsigned int oldSize = apArg2->m14;
    Object3* dst = (Object3*)((uint8_t*)apArg2->m8 + oldSize);
    (&dst->m0)[0] = x;
    (&dst->m4)[0] = y;
    (&dst->m8)[0] = z;
    (&apArg2->m14)[0] = newSize;
    BGSSaveGameBuffer_SaveDataEndian(apArg2, &apArg1->m2b8, 4, 4, 0);
}
}   // namespace ns_MissileProjectile_SaveGame

// @f4 0x140fc47c0
namespace ns_MissileProjectile_LoadGame {
struct SaveStream;
struct Projectile;

struct ProjectileLoadState
{
    uint8_t stateBlock[48];
    float position[3];
    float velocity[3];
    uint32_t stateFlags;
};

void Projectile_LoadGame(Projectile* projectile, SaveStream* stream);
void BGSLoadGameBuffer_LoadData_NiMatrix3_u_int(SaveStream* stream, void* destination, uint32_t size);
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* destination, uint32_t size, uint32_t alignment);

struct Projectile
{
    ProjectileLoadState& LoadState()
    {
        const size_t stateOffset = 0x270;
        return *reinterpret_cast<ProjectileLoadState*>(reinterpret_cast<char*>(this) + stateOffset);
    }

    void MissileProjectile_LoadGame(SaveStream* stream);
};

void Projectile::MissileProjectile_LoadGame(SaveStream* stream)
{
    Projectile_LoadGame(this, stream);
    ProjectileLoadState& state = LoadState();
    BGSLoadGameBuffer_LoadData_NiMatrix3_u_int(stream, state.stateBlock, sizeof(state.stateBlock));
    BGSLoadGameBuffer_LoadDataEndian(stream, state.position, sizeof(state.position), sizeof(state.position[0]));
    BGSLoadGameBuffer_LoadDataEndian(stream, &state.stateFlags, sizeof(state.stateFlags), sizeof(state.stateFlags));
}
}   // namespace ns_MissileProjectile_LoadGame

// @f4 0x140fc4830
namespace ns_MissileProjectile_InitLoadGame {
void Projectile_InitLoadGame();

void MissileProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}
}   // namespace ns_MissileProjectile_InitLoadGame

// @f4 0x140fc4840
namespace ns_MissileProjectile_FinishLoadGame {
// Finishes loading a missile from a save: the projectile's own part, then either continues once its 3D exists or
// marks it as waiting for its 3D.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadFormBuffer;
class NiAVObject;

// src: RTTI (Projectile); slots 0x10-0x458 are not used here and are named by their offsets.
class Projectile
{
public:
    virtual ~Projectile();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual NiAVObject* Get3D() const;                   // src: CommonLibF4 TESObjectREFRs.h, slot 8C

    void FinishLoadGame(BGSLoadFormBuffer* buffer);       // Projectile::FinishLoadGame, the base class's own

    unsigned char unknown008[0x2B4];
    bool waitingToInitialize3D;                          // src: CommonLibF4 Projectiles.h
};

// src: RTTI (MissileProjectile)
class MissileProjectile : public Projectile
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* buffer);
    void Initialize3D();
};

void MissileProjectile::FinishLoadGame(BGSLoadFormBuffer* buffer)
{
    Projectile::FinishLoadGame(buffer);
    if (Get3D())
        Initialize3D();
    else
        waitingToInitialize3D = true;
}
}   // namespace ns_MissileProjectile_FinishLoadGame

// @f4 0x140fc4880
namespace ns_MissileProjectile_Revert {
// src: PC_PDB_2019 0x140fc4880 (declaration types; members are read and written at byte offsets)

extern uint8_t FixedStrings_strPinnedLimb[];
uint8_t* BSUtilities_GetObjectByName(uint8_t*, uint8_t*, bool, bool);
void Projectile_Revert(uint8_t*, uint8_t*);

void MissileProjectile_Revert(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t r3;
    uint8_t* t4;
    uint64_t t5;
    uint64_t r6;
    uint8_t* t7;
    uint8_t* r8;
    Projectile_Revert(self, a1);
    t0 = *(uint64_t*)(self);
    *(uint32_t*)(self + 0x2b8) = 0;
    r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x460))(self);
    if ((r1 != (uint64_t)0)) {
        t2 = *(uint64_t*)(self);
        r3 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t2 + 0x460))(self);
        t4 = *(uint8_t**)((uint8_t*)(uint8_t*)t2 + 0x460);
        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)r3);
        r6 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x20))(r3);
        t7 = *(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x20);
        if ((r6 != (uint64_t)0)) {
            r8 = BSUtilities_GetObjectByName((uint8_t*)r6, FixedStrings_strPinnedLimb, true, true);
            if (((uint64_t)r8 != (uint64_t)0)) {
                ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r6) + 0x1e8))(r6, r8);
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_MissileProjectile_Revert

// @f4 0x140fc4910
namespace ns_MissileProjectile_ShouldReorient {
// The object reached through the projectile's slot at +0xe0.  src: reasoned name
struct Node
{
    uint8_t  pad000[0xc0];
    uint32_t fieldc0;   // +0xc0
};

// Returns the object that holds the flags.  src: reasoned name
extern "C" Node* Projectile_GetProjectileBase(void* self);

// Tests the flag at bit 13.  src: reasoned name
bool MissileProjectile_ShouldReorient(void* self)
{
    return ((Projectile_GetProjectileBase(self)->fieldc0 & 0x2000) >> 13) ? true : false;
}
}   // namespace ns_MissileProjectile_ShouldReorient

// @f4 0x140fc4a80
namespace ns_MissileProjectile_Initialize3D {
class BGSProjectile
{
public:
    uint64_t unk00[24];
    uint32_t flags; // 0xc0
};

class bhkNPCollisionObject;

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR
{
public:
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
    uint8_t pad1b[5];
    BSHandleRefObject handleRef; // 0x20
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        ptr->handleRef.DecRefCount();
    }
};

struct ImpactData
{
    uint8_t unk00[0x20];
    uint32_t collideeHandle; // 0x20
};

struct GlobalState
{
    uint8_t unk00[0x360];
    uint32_t flags; // 0x360
};

extern GlobalState* pSaveLoadGame_2;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t& handle, TESObjectREFR*& outRef);

class Projectile
{
public:
    BGSProjectile* GetProjectileBase() const;

    uint8_t unk00[0x110];
    ImpactData* impactsData; // 0x110
    uint32_t impactsCapacity; // 0x118
    uint32_t pad11c;
    uint32_t impactsSize; // 0x120
    uint8_t unk124[0x2b8 - 0x124];
};

class MissileProjectile : public Projectile
{
public:
    int32_t eImpactResult; // 0x2b8
    bool bWaitingToInitialize3D; // 0x2bc
    bool bDeferProcessImpale; // 0x2bd

protected:
    void MakeClutter(bhkNPCollisionObject* collision);
    void ProcessImpale();
    void ProcessStick();
    void Initialize3D();
};

// src: PC_PDB_2019 0x140fc4a80
void MissileProjectile::Initialize3D()
{
    BGSProjectile* base = GetProjectileBase();
    if ((static_cast<uint8_t>(base->flags >> 8) & 1) != 0 && impactsSize != 0)
    {
        if (eImpactResult == 3 || eImpactResult == 4)
        {
            TESObjectREFR* spcollidee = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(impactsData->collideeHandle, spcollidee);
            NiPointerHolder<TESObjectREFR> collidee = { spcollidee };
            if (collidee.ptr)
            {
                TESObjectREFR* actor = (collidee.ptr->formType == 0x41) ? collidee.ptr : 0;
                if (actor)
                {
                    ProcessImpale();
                }
                collidee.Release();
            }
        }
    }

    if (eImpactResult == 4)
    {
        ProcessStick();
    }

    if (eImpactResult == 2 || eImpactResult == 4)
    {
        if (bWaitingToInitialize3D || (static_cast<uint8_t>(pSaveLoadGame_2->flags >> 1) & 1) != 0)
        {
            MakeClutter(0);
        }
    }
}
}   // namespace ns_MissileProjectile_Initialize3D

// @f4 0x140fc6250
namespace ns_lambda_1b581aab_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_1b581aab_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_1b581aab_operator_call

// @f4 0x140fc6280
namespace ns_lambda_f64e8a9a_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f64e8a9a_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_f64e8a9a_operator_call

// @f4 0x140fc6440
namespace ns_lambda_818033a2_operator_call {
// src: reasoned (a save stream with a 32-bit writer in slot 48)
class Stream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void WriteUInt32(uint32_t value); // slot 48
};

void bhkNPCollisionObject_GetCollisionFilterInfo(Stream* stream, uint16_t* version); // reads the stream's version

// src: reasoned
struct Record
{
    int32_t lambda_818033a2_operator_call(Stream* stream);

    uint32_t id; // 0x00
};

// Writes the id in the high half and the stream version in the low half.
int32_t Record::lambda_818033a2_operator_call(Stream* stream)
{
    uint32_t value;
    bhkNPCollisionObject_GetCollisionFilterInfo(stream, reinterpret_cast<uint16_t*>(&value));
    value = (uint16_t)value | (id << 16);
    stream->WriteUInt32(value);
    return 0;
}
}   // namespace ns_lambda_818033a2_operator_call

// @f4 0x140fc64a0
namespace ns_lambda_bb802312_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bb802312_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_bb802312_operator_call

// @f4 0x140fc6520
namespace ns_lambda_8f4f55ed_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8f4f55ed_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_8f4f55ed_operator_call

// @f4 0x140fc65b0
namespace ns_lambda_4e089376_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4e089376_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4e089376_operator_call

// @f4 0x140fc6600
namespace ns_lambda_4e089376_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4e089376_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4e089376_helper_func_cdecl

// @f4 0x140fc6680
namespace ns_lambda_08daad81_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_08daad81_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_08daad81_operator_call

// @f4 0x140fc66a0
namespace ns_lambda_08daad81_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_08daad81_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_08daad81_helper_func_cdecl

// @f4 0x140fc6750
namespace ns_lambda_1bb93d4b_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_1bb93d4b_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_1bb93d4b_operator_call

// @f4 0x140fc6790
namespace ns_lambda_3550a7cf_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_3550a7cf_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_3550a7cf_operator_call

// @f4 0x140fc67d0
namespace ns_lambda_ef89354e_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_ef89354e_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_ef89354e_operator_call

// @f4 0x140fc6800
namespace ns_Find_MissileProjectile {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt20Stride60FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 24 + 8] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_MissileProjectile

// @f4 0x140fc6a20
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_818033a2 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_818033a2_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_818033a2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_818033a2_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_818033a2(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_818033a2

// @f4 0x140fc6b88
namespace ns_MissileProjectile_vector_deleting_dtor {
struct MissileProjectilePrimaryBase {
    virtual ~MissileProjectilePrimaryBase();
    char pad[0x18];
};

struct MissileProjectileSecondaryBase {
    virtual ~MissileProjectileSecondaryBase();
};

class MissileProjectile : public MissileProjectilePrimaryBase, public MissileProjectileSecondaryBase {
public:
    // src: RTTI 0x140fc6b88
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MissileProjectile>();
}   // namespace ns_MissileProjectile_vector_deleting_dtor

// @f4 0x140fc6b94
namespace ns_MissileProjectile_vector_deleting_dtor_2 {
struct BSActiveGraphIfInactiveEvent;

// src: RTTI MissileProjectile, reference layout before the active graph event sink
class ProjectileReferencePrefix : public TESForm
{
public:
    BSHandleRefObject handle;
};

// src: RTTI MissileProjectile, active graph event sink destructor
class MissileProjectile : public ProjectileReferencePrefix, public BSTEventSink<BSActiveGraphIfInactiveEvent>
{
public:
    virtual ~MissileProjectile();
};

MissileProjectile::~MissileProjectile()
{
}
}   // namespace ns_MissileProjectile_vector_deleting_dtor_2

// @f4 0x140fc6ba0
namespace ns_MissileProjectile_vector_deleting_dtor_3 {
struct MissileProjectilePrimaryBase {
    virtual ~MissileProjectilePrimaryBase();
    char pad[0x30];
};

struct MissileProjectileSecondaryBase {
    virtual ~MissileProjectileSecondaryBase();
};

class MissileProjectile : public MissileProjectilePrimaryBase, public MissileProjectileSecondaryBase {
public:
    // src: RTTI 0x140fc6ba0
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MissileProjectile>();
}   // namespace ns_MissileProjectile_vector_deleting_dtor_3

// @f4 0x140fc6bac
namespace ns_MissileProjectile_vector_deleting_dtor_4 {
struct MissileProjectilePrimaryBase {
    virtual ~MissileProjectilePrimaryBase();
    char pad[0x38];
};

struct MissileProjectileSecondaryBase {
    virtual ~MissileProjectileSecondaryBase();
};

class MissileProjectile : public MissileProjectilePrimaryBase, public MissileProjectileSecondaryBase {
public:
    // src: RTTI 0x140fc6bac
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MissileProjectile>();
}   // namespace ns_MissileProjectile_vector_deleting_dtor_4

// @f4 0x140fc6bb8
namespace ns_MissileProjectile_vector_deleting_dtor_5 {
// src: TESObjectREFR base order. Model the subobjects preceding the graph holder.
struct ProjectileReferencePrefix : TESForm
{
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
};

// src: RTTI MissileProjectile, IAnimationGraphManagerHolder destructor override
class MissileProjectile : public ProjectileReferencePrefix, public IAnimationGraphManagerHolder
{
public:
    virtual ~MissileProjectile();
};

// Q14: Instantiate construction so the secondary destructor thunk is emitted.
template class std::allocator<MissileProjectile>;
}   // namespace ns_MissileProjectile_vector_deleting_dtor_5

// @f4 0x140fc6bc4
namespace ns_MissileProjectile_vector_deleting_dtor_6 {
struct MissileProjectilePrimaryBase {
    virtual ~MissileProjectilePrimaryBase();
    char pad[0x48];
};

struct MissileProjectileSecondaryBase {
    virtual ~MissileProjectileSecondaryBase();
};

class MissileProjectile : public MissileProjectilePrimaryBase, public MissileProjectileSecondaryBase {
public:
    // src: RTTI 0x140fc6bc4
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MissileProjectile>();
}   // namespace ns_MissileProjectile_vector_deleting_dtor_6

// @f4 0x140fc6bd0
namespace ns_MissileProjectile_vector_deleting_dtor_7 {
struct MissileProjectilePrimaryBase {
    virtual ~MissileProjectilePrimaryBase();
    char pad[0x50];
};

struct MissileProjectileSecondaryBase {
    virtual ~MissileProjectileSecondaryBase();
};

class MissileProjectile : public MissileProjectilePrimaryBase, public MissileProjectileSecondaryBase {
public:
    // src: RTTI 0x140fc6bd0
    virtual ~MissileProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MissileProjectile>();
}   // namespace ns_MissileProjectile_vector_deleting_dtor_7

// @f4 0x140fc6be0
namespace ns_MissileProjectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MissileProjectile;

void MissileProjectile_dtor(MissileProjectile* object);  // MissileProjectile's destructor

// src: RTTI (slot 0 of MissileProjectile's vtable, .?AVMissileProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MissileProjectile* object, unsigned int flags)
{
    MissileProjectile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_MissileProjectile_scalar_deleting_dtor

// @f4 0x142ab5780
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MissileProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MissileProjectile();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MissileProjectile() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MissileProjectile);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MissileProjectile

// @f4 0x142ab57b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MissileProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MissileProjectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MissileProjectile

// @f4 0x142ab57c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile

// @f4 0x142ab57d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_2();

void init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_2

// @f4 0x142ab57e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_3();

void init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_3

// @f4 0x142ab57f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_4();

void init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_4

// @f4 0x142ab5800
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_5();

void init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_5

// @f4 0x142ab5810
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_6 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_6();

void init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_6

// @f4 0x142ab5820
namespace ns_init_DEG_15_MissileProjectile {
extern float DEG_1_MissileProjectile;
extern float DEG_15_MissileProjectile;

// Derives one global setting from another at startup.
void init_DEG_15_MissileProjectile()
{
    DEG_15_MissileProjectile = DEG_1_MissileProjectile * 15.0f;
}
}   // namespace ns_init_DEG_15_MissileProjectile

// @f4 0x142ab5840
namespace ns_init_DEG_1_MissileProjectile {
extern float DEG_TO_RAD_MissileProjectile;
extern float DEG_1_MissileProjectile;

void init_DEG_1_MissileProjectile()
{
    DEG_1_MissileProjectile = DEG_TO_RAD_MissileProjectile;
}
}   // namespace ns_init_DEG_1_MissileProjectile

// @f4 0x142ab5860
namespace ns_init_DEG_45_MissileProjectile {
extern float DEG_1_MissileProjectile;
extern float DEG_45_MissileProjectile;

// Derives one global setting from another at startup.
void init_DEG_45_MissileProjectile()
{
    DEG_45_MissileProjectile = DEG_1_MissileProjectile * 45.0f;
}
}   // namespace ns_init_DEG_45_MissileProjectile

// @f4 0x142ab5880
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MissileProjectile {
extern unsigned char EmptyIdentifierSC_MissileProjectile[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MissileProjectile()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_MissileProjectile, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MissileProjectile

// @f4 0x142ab5890
namespace ns_init_bhkConvert_fBS2HkScaleSC_MissileProjectile {
extern float fHk2BSScaleSC_MissileProjectile;
extern float fBS2HkScaleSC_MissileProjectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_MissileProjectile()
{
    fBS2HkScaleSC_MissileProjectile = 1.0f / fHk2BSScaleSC_MissileProjectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MissileProjectile

// @f4 0x142ab58b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MissileProjectile {
extern float DEG_15_MissileProjectile;
extern float fMaxAngleToConsiderForwardC_MissileProjectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MissileProjectile()
{
    fMaxAngleToConsiderForwardC_MissileProjectile = DEG_15_MissileProjectile;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MissileProjectile

// @f4 0x142ab58d0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MissileProjectile {
extern float DEG_15_MissileProjectile;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_MissileProjectile;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MissileProjectile()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_MissileProjectile = DEG_15_MissileProjectile;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MissileProjectile

// @f4 0x142ab58f0
namespace ns_init_Movement_Constants_fSmallAngleS_MissileProjectile {
extern float DEG_1_MissileProjectile;
extern float fSmallAngleS_MissileProjectile;

void init_Movement_Constants_fSmallAngleS_MissileProjectile()
{
    fSmallAngleS_MissileProjectile = DEG_1_MissileProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MissileProjectile

// @f4 0x142ab5910
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MissileProjectile {
extern float DEG_1_MissileProjectile;
extern float fSmallAngleSpeedS_MissileProjectile;

void init_Movement_Constants_fSmallAngleSpeedS_MissileProjectile()
{
    fSmallAngleSpeedS_MissileProjectile = DEG_1_MissileProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MissileProjectile

// @f4 0x142ab5930
namespace ns_init_bhkConvert_vBS2HkScaleSC_MissileProjectile {
extern float fBS2HkScaleSC_MissileProjectile;
extern float vBS2HkScaleSC_MissileProjectile;
extern float vBS2HkScaleSC_m128_f32_1_MissileProjectile;
extern float vBS2HkScaleSC_m128_f32_2_MissileProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_MissileProjectile()
{
    vBS2HkScaleSC_MissileProjectile = fBS2HkScaleSC_MissileProjectile;
    vBS2HkScaleSC_m128_f32_1_MissileProjectile = fBS2HkScaleSC_MissileProjectile;
    vBS2HkScaleSC_m128_f32_2_MissileProjectile = fBS2HkScaleSC_MissileProjectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MissileProjectile

// @f4 0x142ab5960
namespace ns_init_bhkConvert_vHk2BSScaleSC_MissileProjectile {
extern float fHk2BSScaleSC_MissileProjectile;
extern float vHk2BSScaleSC_MissileProjectile;
extern float vHk2BSScaleSC_m128_f32_1_MissileProjectile;
extern float vHk2BSScaleSC_m128_f32_2_MissileProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_MissileProjectile()
{
    vHk2BSScaleSC_MissileProjectile = fHk2BSScaleSC_MissileProjectile;
    vHk2BSScaleSC_m128_f32_1_MissileProjectile = fHk2BSScaleSC_MissileProjectile;
    vHk2BSScaleSC_m128_f32_2_MissileProjectile = fHk2BSScaleSC_MissileProjectile;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MissileProjectile

// @f4 0x142be8a30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MissileProjectile {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MissileProjectile()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MissileProjectile

// @f4 0x142be8a90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile

// @f4 0x142be8aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_2

// @f4 0x142be8ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_3

// @f4 0x142be8ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_4

// @f4 0x142be8ad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_5

// @f4 0x142be8ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MissileProjectile_6
