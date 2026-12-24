// Functions of game/magic/StimpakEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x140c846c0
namespace ns_StimpakEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool StimpakEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_StimpakEffect_lambda_3917b636_operator_call

// @f4 0x140c84710
namespace ns_StimpakEffect_lambda_4b841932_operator_call {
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
bool StimpakEffect_lambda_4b841932_operator_call(void* context, Entry** item)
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
}   // namespace ns_StimpakEffect_lambda_4b841932_operator_call

// @f4 0x140c84780
namespace ns_StimpakEffect_lambda_f5375c30_operator_call {
void ValueModifierEffect_ModifyActorValue(void* a, void* b, float value, void* extra);

struct Capture
{
    void* first;       // 0x00
    void** second;     // 0x08
    float* value;       // 0x10
};

int StimpakEffect_lambda_f5375c30_operator_call(Capture* self, void* extra)
{
    ValueModifierEffect_ModifyActorValue(self->first, *self->second, *self->value, extra);
    return 1;
}
}   // namespace ns_StimpakEffect_lambda_f5375c30_operator_call

// @f4 0x140c847c0
namespace ns_StimpakEffect_lambda_7a3db821_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool StimpakEffect_lambda_7a3db821_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_StimpakEffect_lambda_7a3db821_operator_call

// @f4 0x140c84840
namespace ns_StimpakEffect_lambda_bdd7ab89_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool StimpakEffect_lambda_bdd7ab89_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_StimpakEffect_lambda_bdd7ab89_operator_call

// @f4 0x140c848d0
namespace ns_StimpakEffect_lambda_0dfa0d65_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool StimpakEffect_lambda_0dfa0d65_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_StimpakEffect_lambda_0dfa0d65_operator_call

// @f4 0x140c848f0
namespace ns_StimpakEffect_lambda_0dfa0d65_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool StimpakEffect_lambda_0dfa0d65_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_StimpakEffect_lambda_0dfa0d65_helper_func_cdecl

// @f4 0x140c84940
namespace ns_StimpakEffect_lambda_4b888849_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StimpakEffect_lambda_4b888849_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_StimpakEffect_lambda_4b888849_operator_call

// @f4 0x140c84990
namespace ns_StimpakEffect_lambda_4b888849_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StimpakEffect_lambda_4b888849_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_StimpakEffect_lambda_4b888849_helper_func_cdecl

// @f4 0x140c84a10
namespace ns_StimpakEffect_lambda_f958ac1b_operator_call {
uint64_t ValueModifierEffect_ModifyActorValue(uint64_t, uint64_t, float, uint64_t);

uint32_t StimpakEffect_lambda_f958ac1b_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
        if (!(value2 == 10)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x170);
            if (!(value3 != value2)) {
                const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
                if (!((static_cast<uint8_t>((value4 >> 1)) & 1) != 0)) {
                    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x8);
                    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
                    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
                    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value6);
                    const float value10 = *reinterpret_cast<const float*>(value7);
                    const uint64_t callResult1 = ValueModifierEffect_ModifyActorValue(value8, value9, value10, arg2);
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
        if (!((static_cast<uint8_t>((value3 >> 1)) & 1) != 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
            const float value9 = *reinterpret_cast<const float*>(value6);
            const uint64_t callResult1 = ValueModifierEffect_ModifyActorValue(value7, value8, value9, arg2);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_StimpakEffect_lambda_f958ac1b_operator_call

// @f4 0x140c84a70
namespace ns_ActorValue_ForEachActorValue_lambda_f5375c30 {
// A forward iterator over an array.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }

    T* position;
};

template <class T>
struct PointerArray {
    T** data;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<T*> begin() { return ArrayIterator<T*>(!size ? 0 : data); }
    ArrayIterator<T*> end() { return ArrayIterator<T*>(!size ? 0 : data + size); }
};

struct CombatGroup {
    uint8_t unk00[0x16c];
    uint32_t groupFlags;
    int32_t type;

    bool IsInactive() const { return ((groupFlags >> 1) & 1) != 0; }
};

struct GroupSource {
    uint8_t unk00[0x438];
    PointerArray<CombatGroup> groups;
};

struct GroupManager {
    uint8_t unk00[0x998];
    PointerArray<CombatGroup> groups;
};

extern GroupManager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
GroupSource* BSTSingletonImplicit_ActorValue_QInstance();
void ValueModifierEffect_ModifyActorValue(void* target, void* source, float strength, CombatGroup* group);

// The arguments every visited group is updated with.
struct GroupUpdate {
    void* target;
    void** source;
    float* strength;
};

// Updates the groups of the given type (5: the source's own groups; 10: all active groups).
void ActorValue_ForEachActorValue_lambda_f5375c30(GroupUpdate* update, int32_t type) {
    if (type == 5) {
        PointerArray<CombatGroup>& groups = BSTSingletonImplicit_ActorValue_QInstance()->groups;
        for (ArrayIterator<CombatGroup*> it = groups.begin(), end = groups.end(); it != end; ++it) {
            if (*it) {
                ValueModifierEffect_ModifyActorValue(update->target, *update->source, *update->strength, *it);
            }
        }
    } else {
        PointerArray<CombatGroup>& groups = BSTSingletonSDMBase_pinstanceS_TESDataHandler->groups;
        for (ArrayIterator<CombatGroup*> it = groups.begin(), end = groups.end(); it != end; ++it) {
            CombatGroup* group = *it;
            if (group && (type == 10 || group->type == type) && !group->IsInactive()) {
                ValueModifierEffect_ModifyActorValue(update->target, *update->source, *update->strength, group);
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_f5375c30

// @f4 0x140c84b70
namespace ns_TESDataHandler_ForEachFormOfType_lambda_f958ac1b {
// TESDataHandler::ForEachFormOfType<<lambda_f958ac1b9a50e8ca60b992ac0668e1d6> >
// src: PC_PDB_2019 0x140c84b70
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
enum ENUM_FORM_ID { kNONE = 0 };

class Actor;
class ActorValueInfo
{
public:
    char pad[0x16c];
    unsigned int uiFlags;   // +0x16c
    int iType;              // +0x170
    bool IsFlag1() const { return (uiFlags >> 1) & 1; }
};
class TESForm;

class ValueModifierEffect
{
public:
    virtual ~ValueModifierEffect();
protected:
    virtual void ModifyActorValue(Actor* apTarget, float afValue, const ActorValueInfo* apInfo);
    friend struct Lambda;
};

// outer lambda captures [this, &pTarget, &fValue]
struct OuterLambda
{
    ValueModifierEffect* pThis;
    Actor*& rpTarget;
    float& rfValue;
};

// inner lambda captures [&iType, &outer]
struct Lambda
{
    const int& riType;
    const OuterLambda& rOuter;
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        ActorValueInfo* pInfo = (ActorValueInfo*)apForm;
        if (pInfo)
        {
            int iType = riType;
            if ((iType == 10 || pInfo->iType == iType) && !pInfo->IsFlag1())
                rOuter.pThis->ValueModifierEffect::ModifyActorValue(rOuter.rpTarget, rOuter.rfValue, pInfo);
        }
        return BSContainer::kContinue;
    }
};

struct FormArray
{
    TESForm** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    TESForm** begin() { return uiSize == 0 ? NULL : pData; }
    TESForm** end() { return uiSize == 0 ? NULL : pData + uiSize; }
};

class TESDataHandler
{
public:
    char pad[0x68];
    FormArray formArrays[200]; // +0x68

    void ForEachFormOfType(ENUM_FORM_ID aeType, const Lambda& arFunc);
};

void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const Lambda& arFunc)
{
    FormArray& kArray = formArrays[aeType];
    for (TESForm** it = kArray.begin(), **last = kArray.end(); it != last; ++it)
    {
        if (arFunc(*it) == BSContainer::kStop)
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_f958ac1b

// @f4 0x140c84c10
namespace ns_StimpakEffect_ctor {
struct Object;
struct Result1;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned __int64 u98;
	char pada0[0x18];
	unsigned char ub8;
};

struct Result1
{
	char pad00[0xd8];
	unsigned __int64 ud8;
};

extern void* StimpakEffect_vftable[];
void DualValueModifierEffect_ctor();
Result1* BSTSingletonImplicit_ActorValue_QInstance();

Object* StimpakEffect_ctor(Object* apThis)
{
	DualValueModifierEffect_ctor();
	apThis->pVtable = StimpakEffect_vftable;
	apThis->ub8 = 0;
	Result1* r1 = BSTSingletonImplicit_ActorValue_QInstance();
	apThis->u98 = r1->ud8;
	return apThis;
}
}   // namespace ns_StimpakEffect_ctor

// @f4 0x140c84c60
namespace ns_StimpakEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class StimpakEffect;

void ActiveEffect_dtor(StimpakEffect* object);  // StimpakEffect's destructor

// src: RTTI (slot 0 of StimpakEffect's vtable, .?AVStimpakEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StimpakEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_StimpakEffect_scalar_deleting_dtor

// @f4 0x140c84cc0
namespace ns_StimpakEffect_Finish {
// Reasoned: runs the update only while the flag at 0xb8 is clear.
struct StimpakEffect_Finish_Object
{
    void ValueModifierEffect_Finish();
    void StimpakEffect_Finish();

    uint8_t unk00[0xb8];
    bool    disabled; // 0xb8
};

void StimpakEffect_Finish_Object::StimpakEffect_Finish()
{
    if (!disabled)
        ValueModifierEffect_Finish();
}
}   // namespace ns_StimpakEffect_Finish

// @f4 0x140c84cd0
namespace ns_StimpakEffect_GetAdditionalActorValue {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlotD8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[27];
}
}   // namespace ns_StimpakEffect_GetAdditionalActorValue

// @f4 0x140c84cf0
namespace ns_StimpakEffect_Instantiate {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Globals
{
    char pad[0xd8];
    void* value;        // 0xd8
};

Globals* BSTSingletonImplicit_ActorValue_QInstance() throw();

class ActiveEffect_DualValueModifierEffect_ctor
{
public:
    ActiveEffect_DualValueModifierEffect_ctor(void* a, void* b, void* c) throw();
    virtual ~ActiveEffect_DualValueModifierEffect_ctor();
    char pad[0x98 - 8];
    void* value;        // 0x98
    char pad2[0x18];
    bool flag;          // 0xb8
    char pad3[7];
};

class StimpakEffect : public ActiveEffect_DualValueModifierEffect_ctor
{
public:
    StimpakEffect(void* a, void* b, void* c) throw() : ActiveEffect_DualValueModifierEffect_ctor(a, b, c)
    {
        flag = false;
        value = BSTSingletonImplicit_ActorValue_QInstance()->value;
    }
    virtual ~StimpakEffect();
};

StimpakEffect* StimpakEffect_Instantiate(void* a, void* b, void* c)
{
    ScopedMemoryContext memoryContext(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0xc0, 0, false);
    StimpakEffect* effect = memory ? new (memory) StimpakEffect(a, b, c) : 0;
    return effect;
}
}   // namespace ns_StimpakEffect_Instantiate

// @f4 0x140c84dd0
namespace ns_StimpakEffect_LoadGame {
void DualValueModifierEffect_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StimpakEffect_LoadGame(char* arg0, char* arg1)
{
    DualValueModifierEffect_LoadGame();
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(arg1))[1](arg1);
    if (result3 >= 0x1D) {
        BGSLoadGameBuffer_LoadDataEndian(arg1, (arg0 + 0xB8), 1, 1);
    }
}
}   // namespace ns_StimpakEffect_LoadGame

// @f4 0x140c84e20
namespace ns_StimpakEffect_ModifyActorValue {
// addr: 0x140c84e20
// src: PC_PDB_2019 0x140c84e20
// src: public symbol name, PC_PDB_2019 0x140c84e20

class Actor;
class ActorValueInfo;

struct ActorValueInfoArray
{
    const ActorValueInfo** data;     // 0x00
    uint32_t capacity;                         // 0x08
    uint32_t pad0c;
    uint32_t size;                             // 0x10

    const ActorValueInfo** begin() { return size == 0 ? 0 : data; }
    const ActorValueInfo** end() { return size == 0 ? 0 : data + size; }
};

struct SingletonTag
{
};

template <class T>
class BSTSingletonImplicit : public SingletonTag
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    char pad000[0xd8];
    const ActorValueInfo* pHealth;            // 0xd8
    char pad0e0[0x438 - 0xe0];
    ActorValueInfoArray SecondaryValues;      // 0x438
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual float GetSecondaryMagnitude();      // slot 35

    char pad08[0x90];
    const ActorValueInfo* pWhichActorValue;   // 0x98
    char pad0a0[0xb8 - 0xa0];
};

class ValueModifierEffect : public ActiveEffect
{
protected:
    virtual void ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);   // slot 33
};

class DualValueModifierEffect : public ValueModifierEffect
{
protected:
    virtual void ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);
};

class LocalStimpakEffect : public DualValueModifierEffect
{
public:
    bool EssentialTeammate;                     // 0xb8
    friend struct ApplySecondary;
    void StimpakEffect_ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);
};

// Applies the secondary magnitude to one value through the base effect.
struct ApplySecondary
{
    LocalStimpakEffect* pEffect;
    Actor*& rActor;
    float& rMagnitude;
    ApplySecondary(LocalStimpakEffect* e, Actor*& a, float& m) : pEffect(e), rActor(a), rMagnitude(m) {}
    void operator()(const ActorValueInfo* av) const { pEffect->ValueModifierEffect::ModifyActorValue(rActor, rMagnitude, av); }
};

template <class F>
inline void ForEachValue(ActorValueInfoArray& values, F f)
{
    const ActorValueInfo** it = values.begin();
    const ActorValueInfo** last = values.end();
    for (; it != last; ++it)
    {
        if (*it)
            f(*it);
    }
}

// StimpakEffect::ModifyActorValue
void LocalStimpakEffect::StimpakEffect_ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue)
{
    if (!apActor)
        return;
    if (EssentialTeammate)
        return;
    if (pWhichActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pHealth)
    {
        ValueModifierEffect::ModifyActorValue(apActor, afModifier, 0);
        float fsecondaryMagnitude = GetSecondaryMagnitude() * afModifier;
        ForEachValue(BSTSingletonImplicit<ActorValue>::QInstance().SecondaryValues, ApplySecondary(this, apActor, fsecondaryMagnitude));
    }
    else
    {
        DualValueModifierEffect::ModifyActorValue(apActor, afModifier, 0);
    }
}
}   // namespace ns_StimpakEffect_ModifyActorValue

// @f4 0x140c84f10
namespace ns_StimpakEffect_SaveGame {
extern "C" void DualValueModifierEffect_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint8_t unk00[0xb8];
    uint8_t b0b8;
};

struct Vec {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void StimpakEffect_SaveGame(Cls* self, Vec* vec)
{
    DualValueModifierEffect_SaveGame(self);
    uint8_t value = self->b0b8;
    uint32_t newSize = vec->size + 1;
    if (newSize > vec->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(vec, newSize);
    }
    vec->data[vec->size] = value;
    vec->size = newSize;
}
}   // namespace ns_StimpakEffect_SaveGame

// @f4 0x142a98aa0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect

// @f4 0x142a98ad0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StimpakEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StimpakEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StimpakEffect

// @f4 0x142a98ae0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect

// @f4 0x142a98af0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect

// @f4 0x142a98b00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect

// @f4 0x142a98b10
namespace ns_init_StimpakEffect_stimpakRegistrar {
extern unsigned char StimpakEffect_stimpakRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void StimpakEffect_Instantiate();
void ValueModifierEffect_CheckTarget();

void init_StimpakEffect_stimpakRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(StimpakEffect_stimpakRegistrar, 31, StimpakEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_StimpakEffect_stimpakRegistrar

// @f4 0x142a98b40
namespace ns_init_DEG_15_StimpakEffect {
extern float DEG_1_StimpakEffect;
extern float real_41700000;
extern float DEG_15_StimpakEffect;

void init_DEG_15_StimpakEffect()
{
	DEG_15_StimpakEffect = real_41700000 * DEG_1_StimpakEffect;
}
}   // namespace ns_init_DEG_15_StimpakEffect

// @f4 0x142a98b60
namespace ns_init_DEG_1_StimpakEffect {
extern float DEG_TO_RAD_StimpakEffect;
extern float DEG_1_StimpakEffect;

void init_DEG_1_StimpakEffect()
{
    DEG_1_StimpakEffect = DEG_TO_RAD_StimpakEffect;
}
}   // namespace ns_init_DEG_1_StimpakEffect

// @f4 0x142a98b80
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_StimpakEffect {
extern unsigned char EmptyIdentifierSC_StimpakEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_StimpakEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_StimpakEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_StimpakEffect

// @f4 0x142a98b90
namespace ns_init_bhkConvert_fBS2HkScaleSC_StimpakEffect {
extern float fHk2BSScaleSC_StimpakEffect;
extern float fBS2HkScaleSC_StimpakEffect;

float init_bhkConvert_fBS2HkScaleSC_StimpakEffect()
{
    fBS2HkScaleSC_StimpakEffect = 1.0f / fHk2BSScaleSC_StimpakEffect;
    return 1.0f / fHk2BSScaleSC_StimpakEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_StimpakEffect

// @f4 0x142a98bb0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StimpakEffect {
extern float DEG_15_StimpakEffect;
extern float fMaxAngleToConsiderForwardC_StimpakEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_StimpakEffect()
{
    fMaxAngleToConsiderForwardC_StimpakEffect = DEG_15_StimpakEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StimpakEffect

// @f4 0x142a98bd0
namespace ns_init_Movement_Constants_fSmallAngleS_StimpakEffect {
extern float DEG_1_StimpakEffect;
extern float fSmallAngleS_StimpakEffect;

void init_Movement_Constants_fSmallAngleS_StimpakEffect()
{
    fSmallAngleS_StimpakEffect = DEG_1_StimpakEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_StimpakEffect

// @f4 0x142a98bf0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StimpakEffect {
extern float DEG_1_StimpakEffect;
extern float fSmallAngleSpeedS_StimpakEffect;

void init_Movement_Constants_fSmallAngleSpeedS_StimpakEffect()
{
    fSmallAngleSpeedS_StimpakEffect = DEG_1_StimpakEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StimpakEffect

// @f4 0x142a98c10
namespace ns_init_bhkConvert_vBS2HkScaleSC_StimpakEffect {
extern float fBS2HkScaleSC_StimpakEffect;
extern float vBS2HkScaleSC_StimpakEffect;
extern float vBS2HkScaleSC_m128_f32_1_StimpakEffect;
extern float vBS2HkScaleSC_m128_f32_2_StimpakEffect;

void init_bhkConvert_vBS2HkScaleSC_StimpakEffect()
{
	vBS2HkScaleSC_StimpakEffect = fBS2HkScaleSC_StimpakEffect;
	vBS2HkScaleSC_m128_f32_1_StimpakEffect = fBS2HkScaleSC_StimpakEffect;
	vBS2HkScaleSC_m128_f32_2_StimpakEffect = fBS2HkScaleSC_StimpakEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_StimpakEffect

// @f4 0x142a98c40
namespace ns_init_bhkConvert_vHk2BSScaleSC_StimpakEffect {
extern float fHk2BSScaleSC_StimpakEffect;
extern float vHk2BSScaleSC_StimpakEffect;
extern float vHk2BSScaleSC_m128_f32_1_StimpakEffect;
extern float vHk2BSScaleSC_m128_f32_2_StimpakEffect;

void init_bhkConvert_vHk2BSScaleSC_StimpakEffect()
{
	vHk2BSScaleSC_StimpakEffect = fHk2BSScaleSC_StimpakEffect;
	vHk2BSScaleSC_m128_f32_1_StimpakEffect = fHk2BSScaleSC_StimpakEffect;
	vHk2BSScaleSC_m128_f32_2_StimpakEffect = fHk2BSScaleSC_StimpakEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_StimpakEffect

// @f4 0x142bd61a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StimpakEffect

// @f4 0x142bd6200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StimpakEffect

// @f4 0x142bd6210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StimpakEffect

// @f4 0x142bd6220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StimpakEffect
