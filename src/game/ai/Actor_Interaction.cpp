// Functions of game/ai/Actor_Interaction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x140e0ea00
namespace ns_Actor_Interaction_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Actor_Interaction_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Actor_Interaction_lambda_3917b636_operator_call

// @f4 0x140e0ea50
namespace ns_Actor_Interaction_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Interaction_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_Actor_Interaction_lambda_4b841932_operator_call

// @f4 0x140e0f6f0
namespace ns_Actor_IsMountable {
extern float fAIHorseSearchDistance_uValue_str;  // maximum mount distance

class TESObjectREFR
{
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
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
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
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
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
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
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
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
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
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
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
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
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
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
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
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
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
	virtual void Unk08A();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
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
	virtual void Unk09A();
	virtual void Unk09B();
	virtual void Unk09C();
	virtual void Unk09D();
	virtual void Unk09E();
	virtual void Unk09F();
	virtual void Unk0A0();
	virtual void Unk0A1();
	virtual void Unk0A2();
	virtual void Unk0A3();
	virtual void Unk0A4();
	virtual void Unk0A5();
	virtual void Unk0A6();
	virtual void Unk0A7();
	virtual void Unk0A8();
	virtual void Unk0A9();
	virtual void Unk0AA();
	virtual void Unk0AB();
	virtual void Unk0AC();
	virtual void Unk0AD();
	virtual void Unk0AE();
	virtual void Unk0AF();
	virtual void Unk0B0();
	virtual void Unk0B1();
	virtual void Unk0B2();
	virtual void Unk0B3();
	virtual void Unk0B4();
	virtual void Unk0B5();
	virtual void Unk0B6();
	virtual void Unk0B7();
	virtual void Unk0B8();
	virtual void Unk0B9();
	virtual void Unk0BA();
	virtual void Unk0BB();
	virtual void Unk0BC();
	virtual void Unk0BD();
	virtual void Unk0BE();
	virtual void Unk0BF();
	float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabledRefs, bool abIgnoreWorldspace, bool abIgnoreZ) const;
};

class Actor : public TESObjectREFR
{
public:
	virtual bool IsDead(bool abNotEssential) const;  // 600

	bool IsMountable(const Actor* apMount, bool abInstant);
	bool SeatAvailableOnMount(const Actor* apMount) const;

	bool CanBeMounted() const { return ((uiBoolBits >> 1) & 1) != 0; }
	bool IsOnMount() const { return ((uiBoolBits >> 3) & 1) != 0; }
	uint32_t GetSitSleepState() const { return (uiFlags130 >> 14) & 7; }

	uint8_t unk008[0x128];
	uint32_t uiFlags130;   // 130
	uint8_t unk134[0x308];
	uint32_t uiBoolBits;   // 43C
};

// src: PC_PDB_2019 0x140e0f6f0
bool Actor::IsMountable(const Actor* apMount, bool abInstant)
{
	if (apMount && apMount->CanBeMounted() && !apMount->IsDead(false)) {
		const uint32_t uiState = apMount->GetSitSleepState();
		if ((uiState == 0 || uiState == 5 || abInstant) && SeatAvailableOnMount(apMount) && !IsOnMount()) {
			if (!abInstant) {
				const float fMax = fAIHorseSearchDistance_uValue_str;
				if (apMount->GetDistanceSqFromReference(this, false, false, true) > fMax * fMax)
					return false;
			}
			return true;
		}
	}
	return false;
}
}   // namespace ns_Actor_IsMountable

// @f4 0x140e0f7d0
namespace ns_Actor_IsDismountable {
// src: PC_PDB_2019 0x140e0f7d0
struct ActorFlags
{
    unsigned : 14;
    unsigned mode : 3;
    unsigned : 15;
};
struct Actor
{
    unsigned char unknown[0x130];
    union { ActorFlags bits; volatile unsigned raw; } flags;
};

bool IsDismountable(Actor* self)
{
    unsigned mode = self->flags.bits.mode;
    bool yes = false;
    if (mode == 0 || mode == 5) yes = true;
    else if ((self->flags.raw & 0x1c000) == 0xc000) yes = true;
    return yes;
}
}   // namespace ns_Actor_IsDismountable

// @f4 0x140e0f8e0
namespace ns_Actor_GetControllingActor_Actor_Interaction {
// addr: 0x140e0f8e0
// src: reasoned, PC_PDB_2019 0x140e0f8e0

struct BSHandleRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct Actor;

struct RefrInteraction
{
    virtual void Destroy(unsigned int flags) throw();
    virtual void V01() throw();
    virtual void V02() throw();
    virtual int GetType() const throw();
    volatile long m_refCount;

};

struct NiPointer
{
    Actor* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw();
    operator Actor*() const throw() { return m_pObject; }
};

struct BSTSmartPointer
{
    RefrInteraction* m_ptr;
    BSTSmartPointer() throw() : m_ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        RefrInteraction* released = m_ptr;
        if (released && _InterlockedDecrement(&released->m_refCount) == 0)
            released->Destroy(1);
    }
    operator bool() const throw() { return m_ptr != 0; }
    RefrInteraction* operator->() const throw() { return m_ptr; }
};

struct Actor
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }

    Actor* Actor_GetControllingActor_Actor_Interaction() throw();
};

bool TESObjectREFR_GetInteraction(const Actor* refr, BSTSmartPointer& interaction) throw();
bool RefrInteraction_GetTargetAsActor(const RefrInteraction* interaction, NiPointer& actor) throw();

inline NiPointer::~NiPointer() throw()
{
    if (m_pObject)
        m_pObject->DecRefCount();
}

Actor* Actor::Actor_GetControllingActor_Actor_Interaction() throw()
{
    NiPointer spmount;
    BSTSmartPointer spinteraction;
    if (TESObjectREFR_GetInteraction(this, spinteraction) && spinteraction && spinteraction->GetType() != 1)
        RefrInteraction_GetTargetAsActor(spinteraction.m_ptr, spmount);
    return spmount ? (Actor*)spmount : this;
}
}   // namespace ns_Actor_GetControllingActor_Actor_Interaction

// @f4 0x140e0f990
namespace ns_Actor_GetInteractionHandle {
// src: Bethesda's BSPointerHandle (a 32-bit handle; copying is not trivial, so it is returned through memory)
struct ObjectRefHandle
{
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& other) { handle = other.handle; return *this; }
    uint32_t handle;
};

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull; // the null handle

// A reference-counted object (count at 0x08, deleting destructor first in the vtable).
class Actor_GetInteractionHandle_RefObject
{
public:
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount; // 0x08
    uint32_t      unk0C;
};

// src: Gamebryo NiPointer
template <class T>
struct LocalNiPointer
{
    LocalNiPointer() : object(NULL) {}
    ~LocalNiPointer()
    {
        T* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->DeleteThis(1);
    }
    T* object;
};

struct Actor_GetInteractionHandle_Process
{
    ObjectRefHandle AIProcess_GetOccupiedFurniture() throw(); // the handle of the current target
};

class Actor_GetInteractionHandle_Target : public Actor_GetInteractionHandle_RefObject
{
public:
    uint32_t                  unk10;
    ObjectRefHandle handle; // 0x14
};

// Reasoned: the actor's target handle, or the handle held by its fallback object.
struct Actor_GetInteractionHandle_Actor
{
    bool Actor_IsOnMount() throw();
    bool TESObjectREFR_GetInteraction(LocalNiPointer<Actor_GetInteractionHandle_Target>& out) throw();
    ObjectRefHandle Actor_GetInteractionHandle();

    uint8_t                unk000[0x300];
    Actor_GetInteractionHandle_Process* process; // 0x300
};

ObjectRefHandle Actor_GetInteractionHandle_Actor::Actor_GetInteractionHandle()
{
    ObjectRefHandle result(process ? ObjectRefHandle(process->AIProcess_GetOccupiedFurniture()) : ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull));
    if (!result.handle && Actor_IsOnMount())
    {
        LocalNiPointer<Actor_GetInteractionHandle_Target> target;
        if (TESObjectREFR_GetInteraction(target))
            result = target.object->handle;
    }
    return result;
}
}   // namespace ns_Actor_GetInteractionHandle

// @f4 0x140e0fa30
namespace ns_Actor_SeatAvailableOnMount {
struct Condition {
    virtual void Vfunc0();
    virtual bool Evaluate(void* subject, void* extra);
};

struct Ref {
    char pad[0x50];
    Condition condition;
};

struct Handler;

bool Actor_IsBeingRidden(Ref* ref);
void* InteractionUtils_GetPassengerMountKeyword();
bool PassengerInteraction_SeatIsAvailable(Handler* handler, Ref* ref, int flags);

bool Actor_SeatAvailableOnMount(Handler* handler, Ref* ref)
{
    if (Actor_IsBeingRidden(ref)) {
        void* subject = InteractionUtils_GetPassengerMountKeyword();
        if (!ref->condition.Evaluate(subject, 0) || !PassengerInteraction_SeatIsAvailable(handler, ref, 0))
            return false;
    }
    return true;
}
}   // namespace ns_Actor_SeatAvailableOnMount

// @f4 0x140e0fd50
namespace ns_Actor_IsSeatOccupied {
extern BSSpinLock ExtraInteraction_Lock;

struct Provider {
    virtual void Dummy0();
    virtual bool Query(void* key, uint32_t flags);      // slot 1
};

struct Node {
    char pad00[0x18];
    char list[8];               // 0x18
};

struct Capture {
    void** argp;
    bool* resultp;
};

struct Owner {
    char pad00[0x50];
    Provider provider;    // 0x50

    bool Actor_IsSeatOccupied(void* arg);
};

void* InteractionUtils_GetPassengerMountKeyword(Owner* self);
Node* PassengerInteraction_GetInteractionExtra(Owner* self);
void BSTArray_ForEach_lambda_7d285814(void* list, Capture** fn);

bool Owner::Actor_IsSeatOccupied(void* arg) {
    bool result = false;
    if (arg) {
        void* key = InteractionUtils_GetPassengerMountKeyword(this);
        if (provider.Query(key, 0)) {
            Capture capture = { &arg, &result };
            Node* node = PassengerInteraction_GetInteractionExtra(this);
            if (node) {
                Capture* fn = &capture;
                ExtraInteraction_Lock.Lock();
                BSTArray_ForEach_lambda_7d285814(node->list, &fn);
                ExtraInteraction_Lock.Unlock();
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_IsSeatOccupied

// @f4 0x140e0fef0
namespace ns_Actor_Interaction_lambda_734ed0b0_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_Interaction_lambda_734ed0b0_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_Actor_Interaction_lambda_734ed0b0_operator_call

// @f4 0x140e0ff20
namespace ns_Actor_Interaction_lambda_349d272e_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Actor_Interaction_lambda_349d272e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_Actor_Interaction_lambda_349d272e_operator_call

// @f4 0x140e0ff60
namespace ns_Actor_Interaction_lambda_1947092a_operator_call {
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject refObj;
    uint8_t pad30[0x104];
    uint32_t flags134;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(nullptr) {}
    ~NiPointer() {
        if (ptr) {
            ptr->refObj.DecRef();
        }
    }
};

class RefrInteraction {
public:
    uint8_t pad00[0x20];
    void* target20;
    bool GetActor(NiPointer<Actor>& out) const;
};

struct Functor {
    void** targetPtr;
    bool* found;
};

extern "C" uint32_t Actor_Interaction_lambda_1947092a_operator_call(Functor* fn, const RefrInteraction* interaction) {
    NiPointer<Actor> actor;
    if (interaction->target20 == *fn->targetPtr) {
        if (interaction->GetActor(actor) && actor.ptr) {
            if ((actor.ptr->flags134 & 0xC0000) == 0x80000) {
                *fn->found = true;
            }
        }
    }
    return (*fn->found == false) ? 1 : 0;
}
}   // namespace ns_Actor_Interaction_lambda_1947092a_operator_call

// @f4 0x140e10010
namespace ns_Actor_Interaction_lambda_48d4baaa_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Actor_Interaction_lambda_48d4baaa_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Actor_Interaction_lambda_48d4baaa_operator_call

// @f4 0x140e10090
namespace ns_Actor_Interaction_lambda_fba2d57f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Actor_Interaction_lambda_fba2d57f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_Actor_Interaction_lambda_fba2d57f_operator_call

// @f4 0x140e10120
namespace ns_Actor_Interaction_lambda_4e7817fc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Actor_Interaction_lambda_4e7817fc_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_Actor_Interaction_lambda_4e7817fc_operator_call

// @f4 0x140e10140
namespace ns_Actor_Interaction_lambda_4e7817fc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool Actor_Interaction_lambda_4e7817fc_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_Actor_Interaction_lambda_4e7817fc_helper_func_cdecl

// @f4 0x140e10190
namespace ns_Actor_Interaction_lambda_849df976_operator_call {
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
bool Actor_Interaction_lambda_849df976_operator_call(void* context, Entry** item)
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
}   // namespace ns_Actor_Interaction_lambda_849df976_operator_call

// @f4 0x140e101e0
namespace ns_Actor_Interaction_lambda_849df976_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Actor_Interaction_lambda_849df976_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_Actor_Interaction_lambda_849df976_helper_func_cdecl

// @f4 0x140e102c0
namespace ns_Actor_Interaction_lambda_0be0a69a_operator_call {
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
int Actor_Interaction_lambda_0be0a69a_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_Actor_Interaction_lambda_0be0a69a_operator_call

// @f4 0x140e10300
namespace ns_Actor_Interaction_lambda_b5edd4a0_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Actor_Interaction_lambda_b5edd4a0_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_Actor_Interaction_lambda_b5edd4a0_operator_call

// @f4 0x140e10330
namespace ns_Actor_Interaction_lambda_7d285814_operator_call {
extern "C" int Actor_Interaction_lambda_1947092a_operator_call(void* self, void* other);

struct Cls {
    void* unk00;
};

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" int Actor_Interaction_lambda_7d285814_operator_call(Cls* self, void** other)
{
    void* rcx = *other;
    int result = 1;
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        int r = reinterpret_cast<int(*)(void*)>(vtbl[3])(rcx);
        if (r == result) {
            void* rdx = *other;
            if (rdx != nullptr) {
                result = Actor_Interaction_lambda_1947092a_operator_call(self->unk00, rdx);
            }
        }
    }
    RefCounted* rc = static_cast<RefCounted*>(*other);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace ns_Actor_Interaction_lambda_7d285814_operator_call

// @f4 0x140e103c0
namespace ns_Actor_Interaction_lambda_dfaec0af_operator_call {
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

uint32_t Actor_Interaction_lambda_dfaec0af_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_Actor_Interaction_lambda_dfaec0af_operator_call

// @f4 0x140e104c0
namespace ns_ExtraInteraction_ForEach_lambda_7d285814 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach_lambda_7d285814(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach_lambda_7d285814(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_7d285814(owner->part, argument);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_7d285814

// @f4 0x140e10530
namespace ns_PassengerInteraction_ForEachPassengerInteraction_lambda_1947092a {
extern "C" {
extern BSSpinLock ExtraInteraction_Lock;
void* __fastcall PassengerInteraction_GetInteractionExtra(const void* mount);
void __fastcall BSTArray_ForEach_lambda_7d285814(void* list, const void** fn);
}

// src: PC_PDB_2019 0x140e10530
void __fastcall ForEachPassengerInteraction(const void* arMount, const void* arFunctor) {
    void* mgr = PassengerInteraction_GetInteractionExtra(arMount);
    if (mgr) {
        const void* fn = arFunctor;
        BSAutoLock<BSSpinLock> guard(ExtraInteraction_Lock);
        BSTArray_ForEach_lambda_7d285814((char*)mgr + 0x18, &fn);
    }
}
}   // namespace ns_PassengerInteraction_ForEachPassengerInteraction_lambda_1947092a

// @f4 0x140e105b0
namespace ns_BSTSmartPointer_operator_assign_Actor_Interaction {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_Actor_Interaction(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_Actor_Interaction(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_Actor_Interaction

// @f4 0x140e105f0
namespace ns_PlayerCamera_ReturnToLastTempState {
extern "C" void* PlayerCamera_PopState(void* param);
extern "C" void TESCamera_SetState(void* param, void* param2);

void PlayerCamera_ReturnToLastTempState(void* param)
{
    void* result = PlayerCamera_PopState(param);
    TESCamera_SetState(param, result);
}
}   // namespace ns_PlayerCamera_ReturnToLastTempState

// @f4 0x142aa6f90
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction

// @f4 0x142aa6fc0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_Interaction {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_Interaction()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor_Interaction

// @f4 0x142aa6fd0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Actor_Interaction {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Actor_Interaction

// @f4 0x142aa7020
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction

// @f4 0x142aa7030
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction

// @f4 0x142aa7040
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction

// @f4 0x142aa7050
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction

// @f4 0x142aa7060
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction

// @f4 0x142aa7070
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction

// @f4 0x142aa7080
namespace ns_init_DEG_15_Actor_Interaction {
extern float DEG_1_Actor_Interaction;
extern float real_41700000;
extern float DEG_15_Actor_Interaction;

void init_DEG_15_Actor_Interaction()
{
	DEG_15_Actor_Interaction = real_41700000 * DEG_1_Actor_Interaction;
}
}   // namespace ns_init_DEG_15_Actor_Interaction

// @f4 0x142aa70a0
namespace ns_init_DEG_1_Actor_Interaction {
extern float DEG_TO_RAD_Actor_Interaction;
extern float DEG_1_Actor_Interaction;

void init_DEG_1_Actor_Interaction()
{
    DEG_1_Actor_Interaction = DEG_TO_RAD_Actor_Interaction;
}
}   // namespace ns_init_DEG_1_Actor_Interaction

// @f4 0x142aa70c0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Actor_Interaction {
extern unsigned char EmptyIdentifierSC_Actor_Interaction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Actor_Interaction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Actor_Interaction, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Actor_Interaction

// @f4 0x142aa70d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_Interaction {
extern float fHk2BSScaleSC_Actor_Interaction;
extern float fBS2HkScaleSC_Actor_Interaction;

float init_bhkConvert_fBS2HkScaleSC_Actor_Interaction()
{
    fBS2HkScaleSC_Actor_Interaction = 1.0f / fHk2BSScaleSC_Actor_Interaction;
    return 1.0f / fHk2BSScaleSC_Actor_Interaction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Actor_Interaction

// @f4 0x142aa70f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_Interaction {
extern float DEG_15_Actor_Interaction;
extern float fMaxAngleToConsiderForwardC_Actor_Interaction;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_Interaction()
{
    fMaxAngleToConsiderForwardC_Actor_Interaction = DEG_15_Actor_Interaction;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor_Interaction

// @f4 0x142aa7110
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Interaction {
extern float DEG_15_Actor_Interaction;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Interaction;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Interaction()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Interaction = DEG_15_Actor_Interaction;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor_Interaction

// @f4 0x142aa7130
namespace ns_init_Movement_Constants_fSmallAngleS_Actor_Interaction {
extern float DEG_1_Actor_Interaction;
extern float fSmallAngleS_Actor_Interaction;

void init_Movement_Constants_fSmallAngleS_Actor_Interaction()
{
    fSmallAngleS_Actor_Interaction = DEG_1_Actor_Interaction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Actor_Interaction

// @f4 0x142aa7150
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_Interaction {
extern float DEG_1_Actor_Interaction;
extern float fSmallAngleSpeedS_Actor_Interaction;

void init_Movement_Constants_fSmallAngleSpeedS_Actor_Interaction()
{
    fSmallAngleSpeedS_Actor_Interaction = DEG_1_Actor_Interaction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor_Interaction

// @f4 0x142aa7170
namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor_Interaction {
extern float fBS2HkScaleSC_Actor_Interaction;
extern float vBS2HkScaleSC_Actor_Interaction;
extern float vBS2HkScaleSC_m128_f32_1_Actor_Interaction;
extern float vBS2HkScaleSC_m128_f32_2_Actor_Interaction;

void init_bhkConvert_vBS2HkScaleSC_Actor_Interaction()
{
	vBS2HkScaleSC_Actor_Interaction = fBS2HkScaleSC_Actor_Interaction;
	vBS2HkScaleSC_m128_f32_1_Actor_Interaction = fBS2HkScaleSC_Actor_Interaction;
	vBS2HkScaleSC_m128_f32_2_Actor_Interaction = fBS2HkScaleSC_Actor_Interaction;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor_Interaction

// @f4 0x142aa71a0
namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor_Interaction {
extern float fHk2BSScaleSC_Actor_Interaction;
extern float vHk2BSScaleSC_Actor_Interaction;
extern float vHk2BSScaleSC_m128_f32_1_Actor_Interaction;
extern float vHk2BSScaleSC_m128_f32_2_Actor_Interaction;

void init_bhkConvert_vHk2BSScaleSC_Actor_Interaction()
{
	vHk2BSScaleSC_Actor_Interaction = fHk2BSScaleSC_Actor_Interaction;
	vHk2BSScaleSC_m128_f32_1_Actor_Interaction = fHk2BSScaleSC_Actor_Interaction;
	vHk2BSScaleSC_m128_f32_2_Actor_Interaction = fHk2BSScaleSC_Actor_Interaction;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor_Interaction

// @f4 0x142bdecc0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor_Interaction

// @f4 0x142bded20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor_Interaction

// @f4 0x142bded30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor_Interaction

// @f4 0x142bded40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor_Interaction

// @f4 0x142bded50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor_Interaction

// @f4 0x142bded60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor_Interaction

// @f4 0x142bded70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Actor_Interaction
