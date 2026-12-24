// Functions of game/ai/combat/MissileProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include <memory>
#include "MemoryManager.h"
#include <new>

// @f4 0x140fc3090
namespace ns_MissileProjectile_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MissileProjectile_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MissileProjectile_lambda_3917b636_operator_call

// @f4 0x140fc30e0
namespace ns_MissileProjectile_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MissileProjectile_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_MissileProjectile_lambda_4b841932_operator_call

// @f4 0x140fc3130
namespace ns_MissileProjectile_ctor {
// src: PC_PDB_2019 0x140fc3130

class BSHandleRefObject : public NiRefObject {};
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); virtual int ProcessEvent(const Event&, void*); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    char pad_0060[0x110 - 0x60];
};

class Projectile : public TESObjectREFR
{
public:
    Projectile();
    char pad_0110[0x270 - 0x110];
};

class NiMatrix3 { public: NiMatrix3(const NiMatrix3& m) { _mm_store_ps(entry[0], _mm_load_ps(m.entry[0])); _mm_store_ps(entry[1], _mm_load_ps(m.entry[1])); _mm_store_ps(entry[2], _mm_load_ps(m.entry[2])); } __declspec(align(16)) float entry[3][4]; };
class bhkNPCollisionObject;
template<class T> class NiPointer { public: NiPointer() {} NiPointer& operator=(T* p) { m_pObject = p; return *this; } T* m_pObject; };
enum ImpactResult { IR_NONE = 0 };

extern NiMatrix3 NiMatrix3_IDENTITY;
extern NiPoint3 NiPoint3_ZERO;

inline void Assign(NiPoint3& d, const NiPoint3& s) { d.x = s.x; d.y = s.y; d.z = s.z; }
class MissileProjectile : public Projectile
{
public:
    MissileProjectile();
    NiMatrix3 DismemberedLimbRotation;      // 0x270
    NiPoint3 DismemberedLimbOffset;         // 0x2a0
    NiPointer<bhkNPCollisionObject> spModelCollision; // 0x2b0
    ImpactResult eImpactResult;             // 0x2b8
    bool bWaitingToInitialize3D;            // 0x2bc
    bool bDeferProcessImpale;               // 0x2bd
};

MissileProjectile::MissileProjectile()
    : DismemberedLimbRotation(NiMatrix3_IDENTITY)
{
    Assign(DismemberedLimbOffset, NiPoint3_ZERO);
    spModelCollision = 0; eImpactResult = IR_NONE; bWaitingToInitialize3D = false; bDeferProcessImpale = false;
    cFormType = 0x42;
}
}   // namespace ns_MissileProjectile_ctor

// @f4 0x140fc33a0
namespace ns_MissileProjectile_dtor {
// src: RTTI (FlameProjectile vtables: TESForm, BSHandleRefObject, event sinks, IAnimationGraphManagerHolder,
// IKeywordFormBase, ActorValueOwner)
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent { struct Event; };

class TESForm
{
public:
    virtual void FormSlot0() = 0;
    char pad08[0x1a - 8];
    uint8_t formType;                   // 0x1a
    char pad1b[0x20 - 0x1b];
};

class BSHandleRefObject
{
public:
    virtual void RefSlot0() = 0;
    uint32_t refCount;                  // 0x28
    uint32_t pad2c;
};

template <class Event>
class BSTEventSink
{
public:
    virtual void SinkSlot0() = 0;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void HolderSlot0() = 0;
};

class IKeywordFormBase
{
public:
    virtual void KeywordSlot0() = 0;
};

class ActorValueOwner
{
public:
    virtual void ValueSlot0() = 0;
};

class Projectile_dtor_ : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    ~Projectile_dtor_() throw();
    char pad60[0xe0 - 0x60];
    void* data0e0;                      // 0xe0
    char pade8[0x2b0 - 0xe8];
};

struct Counted
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;             // 0x08
};

struct Settings
{
    char pad00[0xc0];
    uint32_t flags;                     // 0xc0
    bool IsBit8() const { return (flags >> 8) & 1; }
};

struct Owner
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Notify(void* item);    // 0x1e8
};

struct Item
{
    char pad00[0x28];
    Owner* owner;             // 0x28
};

class MissileProjectile;
extern const char FixedStrings_strPinnedLimb[];
Settings* Projectile_GetProjectileBase(Projectile_dtor_* self) throw();
void* TESObjectREFR_Get3D(Projectile_dtor_* self) throw();
Item* BSUtilities_GetObjectByName(void* owner, const char* name, bool a, bool b) throw();
void TESObjectREFR_Predestroy(Projectile_dtor_* self) throw();

class MissileProjectile : public Projectile_dtor_
{
public:
    virtual ~MissileProjectile() throw();
    Counted* held;            // 0x2b0
};

MissileProjectile::~MissileProjectile() throw()
{
    Settings* settings = Projectile_GetProjectileBase(this);
    if (settings->IsBit8())
    {
        if (TESObjectREFR_Get3D(this))
        {
            bool one = true;
            Item* item = BSUtilities_GetObjectByName(TESObjectREFR_Get3D(this), FixedStrings_strPinnedLimb, one, one);
            if (item)
                item->owner->Notify(item);
        }
    }
    TESObjectREFR_Predestroy(this);
    Counted* p = held;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy();
}
}   // namespace ns_MissileProjectile_dtor

// @f4 0x140fc3490
namespace ns_MissileProjectile_IsMissileProjectile {
class ArrowProjectile;

bool MissileProjectile_IsMissileProjectile(const ArrowProjectile*)
{
    return true;
}
}   // namespace ns_MissileProjectile_IsMissileProjectile

// @f4 0x140fc34a0
namespace ns_MissileProjectile_Process3D {
// src: RTTI (NiRTTI: a name and the parent class's RTTI)
struct LocalNiRTTI
{
    const char*             name;   // 0x00
    const LocalNiRTTI* parent; // 0x08
};

extern const LocalNiRTTI NiNode_ms_RTTI; // the RTTI the object must derive from

// src: modding community (NiObject: GetRTTI is virtual slot 2)
struct LocalNiObject
{
    virtual void unk00();
    virtual void unk01();
    virtual const LocalNiRTTI* GetRTTI() const; // slot 2
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void Update(uint32_t flags); // slot 45
};

// The reference whose 3D is checked.
struct Reference
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk3A();
    virtual void unk3B();
    virtual void unk3C();
    virtual void unk3D();
    virtual void unk3E();
    virtual void unk3F();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk4A();
    virtual void unk4B();
    virtual void unk4C();
    virtual void unk4D();
    virtual void unk4E();
    virtual void unk4F();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk5A();
    virtual void unk5B();
    virtual void unk5C();
    virtual void unk5D();
    virtual void unk5E();
    virtual void unk5F();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk6A();
    virtual void unk6B();
    virtual void unk6C();
    virtual void unk6D();
    virtual void unk6E();
    virtual void unk6F();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk7A();
    virtual void unk7B();
    virtual void unk7C();
    virtual void unk7D();
    virtual void unk7E();
    virtual void unk7F();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void unk86();
    virtual void unk87();
    virtual void unk88();
    virtual void unk89();
    virtual void unk8A();
    virtual void unk8B();
    virtual LocalNiObject* Get3D() const; // slot 140

    void MissileProjectile_Process3D();
};

// Updates the reference's 3D when it derives from the wanted class.
void Reference::MissileProjectile_Process3D()
{
    LocalNiObject* object = Get3D();
    if (object)
    {
        for (const LocalNiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->parent)
        {
            if (rtti == &NiNode_ms_RTTI)
            {
                object->Update(0);
                return;
            }
        }
    }
}
}   // namespace ns_MissileProjectile_Process3D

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
extern "C" void BGSSaveGameBuffer_SaveData_NiMatrix3(void*, void*, unsigned int, unsigned int);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void*, unsigned int);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void*, void*, unsigned int, unsigned int, unsigned int);

void MissileProjectile_SaveGame(Object* apArg1, Object2* apArg2)
{
    Projectile_SaveGame(apArg1, apArg2);
    BGSSaveGameBuffer_SaveData_NiMatrix3(apArg2, &apArg1->m270, 0x30, 0);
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
void BGSLoadGameBuffer_LoadData_NiMatrix3(SaveStream* stream, void* destination, uint32_t size);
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
    BGSLoadGameBuffer_LoadData_NiMatrix3(stream, state.stateBlock, sizeof(state.stateBlock));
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

extern GlobalState* pSaveLoadGame;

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
        if (bWaitingToInitialize3D || (static_cast<uint8_t>(pSaveLoadGame->flags >> 1) & 1) != 0)
        {
            MakeClutter(0);
        }
    }
}
}   // namespace ns_MissileProjectile_Initialize3D

// @f4 0x140fc6250
namespace ns_MissileProjectile_lambda_1b581aab_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MissileProjectile_lambda_1b581aab_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_MissileProjectile_lambda_1b581aab_operator_call

// @f4 0x140fc6280
namespace ns_MissileProjectile_lambda_f64e8a9a_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MissileProjectile_lambda_f64e8a9a_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_MissileProjectile_lambda_f64e8a9a_operator_call

// @f4 0x140fc6440
namespace ns_MissileProjectile_lambda_818033a2_operator_call {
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
    int32_t MissileProjectile_lambda_818033a2_operator_call(Stream* stream);

    uint32_t id; // 0x00
};

// Writes the id in the high half and the stream version in the low half.
int32_t Record::MissileProjectile_lambda_818033a2_operator_call(Stream* stream)
{
    uint32_t value;
    bhkNPCollisionObject_GetCollisionFilterInfo(stream, reinterpret_cast<uint16_t*>(&value));
    value = (uint16_t)value | (id << 16);
    stream->WriteUInt32(value);
    return 0;
}
}   // namespace ns_MissileProjectile_lambda_818033a2_operator_call

// @f4 0x140fc64a0
namespace ns_MissileProjectile_lambda_bb802312_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MissileProjectile_lambda_bb802312_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MissileProjectile_lambda_bb802312_operator_call

// @f4 0x140fc6520
namespace ns_MissileProjectile_lambda_8f4f55ed_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MissileProjectile_lambda_8f4f55ed_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MissileProjectile_lambda_8f4f55ed_operator_call

// @f4 0x140fc65b0
namespace ns_MissileProjectile_lambda_4e089376_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MissileProjectile_lambda_4e089376_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_MissileProjectile_lambda_4e089376_operator_call

// @f4 0x140fc6600
namespace ns_MissileProjectile_lambda_4e089376_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MissileProjectile_lambda_4e089376_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_MissileProjectile_lambda_4e089376_helper_func_cdecl

// @f4 0x140fc6680
namespace ns_MissileProjectile_lambda_08daad81_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MissileProjectile_lambda_08daad81_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_MissileProjectile_lambda_08daad81_operator_call

// @f4 0x140fc66a0
namespace ns_MissileProjectile_lambda_08daad81_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool MissileProjectile_lambda_08daad81_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_MissileProjectile_lambda_08daad81_helper_func_cdecl

// @f4 0x140fc6750
namespace ns_MissileProjectile_lambda_1bb93d4b_operator_call {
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
int MissileProjectile_lambda_1bb93d4b_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_MissileProjectile_lambda_1bb93d4b_operator_call

// @f4 0x140fc6790
namespace ns_MissileProjectile_lambda_3550a7cf_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int MissileProjectile_lambda_3550a7cf_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_MissileProjectile_lambda_3550a7cf_operator_call

// @f4 0x140fc67d0
namespace ns_MissileProjectile_lambda_ef89354e_operator_call {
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

uint32_t MissileProjectile_lambda_ef89354e_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_MissileProjectile_lambda_ef89354e_operator_call

// @f4 0x140fc6800
namespace ns_Find_lambda_cad4cac8 {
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
}   // namespace ns_Find_lambda_cad4cac8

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

int MissileProjectile_lambda_818033a2_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_818033a2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = MissileProjectile_lambda_818033a2_operator_call(context, child);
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
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MissileProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MissileProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MissileProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MissileProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MissileProjectile

// @f4 0x142ab57d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MissileProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MissileProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MissileProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MissileProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MissileProjectile

// @f4 0x142ab57e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MissileProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MissileProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MissileProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MissileProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MissileProjectile

// @f4 0x142ab57f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MissileProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MissileProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MissileProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MissileProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MissileProjectile

// @f4 0x142ab5800
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MissileProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MissileProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MissileProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MissileProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MissileProjectile

// @f4 0x142ab5810
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MissileProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MissileProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MissileProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MissileProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MissileProjectile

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
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MissileProjectile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MissileProjectile, 0);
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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MissileProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MissileProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MissileProjectile

// @f4 0x142be8aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MissileProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MissileProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MissileProjectile

// @f4 0x142be8ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MissileProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MissileProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MissileProjectile

// @f4 0x142be8ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MissileProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MissileProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MissileProjectile

// @f4 0x142be8ad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MissileProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MissileProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MissileProjectile

// @f4 0x142be8ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MissileProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MissileProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MissileProjectile
