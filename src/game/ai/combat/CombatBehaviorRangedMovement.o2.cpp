// Functions of game/ai/combat/CombatBehaviorRangedMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "ActorState.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiObject.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x141195030
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_120;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedMovement_7();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_120 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_120 = CombatBehaviorTreeNodeObjectBase_local_static_guard_120 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedMovement_7);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetType

// @f4 0x141195090
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorRangedMovement {
// The first part of the actor.
class ActorFirstPart {
public:
    virtual ~ActorFirstPart();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
};

// The state part of the actor.  src: RTTI (the member-function type in the owning node's name)
class ActorState {
public:
    virtual ~ActorState();
};

class Actor : public ActorFirstPart, public ActorState {};

// The actor the behavior tree is running for.
Actor* CombatBehaviorController_GetCurrentAttacker();

// A behavior tree node whose value is the opposite of what a state question answers.
// src: RTTI (CombatBehaviorTreeValueNodeT over a negated ActorState member function)
struct NegatedStateNode {
    typedef bool (ActorState::*StateQuestion)() const;

    uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorRangedMovement();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    StateQuestion question;
};

// Asks the running actor's state the question and answers 1 when it says no, 0 when it says yes.
uint32_t NegatedStateNode::CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorRangedMovement()
{
    return !(CombatBehaviorController_GetCurrentAttacker()->*question)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorRangedMovement

// @f4 0x1411950d0
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorRangedMovement_2 {
uint64_t CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(uint64_t);
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(uint64_t);
typedef uint64_t (*HelperCallback_36)(uint64_t, uint64_t);

void CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorRangedMovement_2(uint64_t arg1)
{
    const uint64_t callResult1 = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor((arg1 + 0x39));
    const uint64_t callResult2 = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(arg1 + 0x38);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    reinterpret_cast<HelperCallback_36>(value3)(callResult2, callResult1);
    return;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorRangedMovement_2

// @f4 0x141195110
namespace ns_ActorState_IsDrawingWeapon {
// Selector of the "Wait To Draw Weapon" node: the weapon state is 1 or 2 (the weapon is not drawn yet).
bool ActorState_IsDrawingWeapon(const ActorState* actorState)
{
    return actorState->nWeaponState == 1 || actorState->nWeaponState == 2;
}
}   // namespace ns_ActorState_IsDrawingWeapon

// @f4 0x141195130
namespace ns_CombatBehaviorComposite_LoadGame_CombatBehaviorRangedMovement {
void AITimer_LoadGame(NiObject* object, void* arg);

void CombatBehaviorComposite_LoadGame_CombatBehaviorRangedMovement(NiObject* object, void* arg)
{
    AITimer_LoadGame(object, arg);
    AITimer_LoadGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace ns_CombatBehaviorComposite_LoadGame_CombatBehaviorRangedMovement

// @f4 0x141195160
namespace ns_CombatBehaviorComposite_LoadGame_CombatBehaviorRangedMovement_2 {
extern "C" {
    void CombatBehaviorIdle_LoadGame(void* param);
    void AITimer_LoadGame(void* param1, void* param2);
}

void CombatBehaviorComposite_LoadGame_CombatBehaviorRangedMovement_2(void* param, void* param2) {
    CombatBehaviorIdle_LoadGame(param);
    AITimer_LoadGame((uint8_t*)param + 8, param2);
}
}   // namespace ns_CombatBehaviorComposite_LoadGame_CombatBehaviorRangedMovement_2

// @f4 0x1411952a0
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedMovement {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void AITimer_LoadGame(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedMovement(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = object->unknown120;
    uint8_t* destination = object->base + finalOffset;
    AITimer_LoadGame(destination, source);
    AITimer_LoadGame(destination + 8, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedMovement

// @f4 0x1411953a0
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedMovement_3 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject(void* self);
extern "C" void AITimer_LoadGame(void* self, void* other);

struct Cls {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedMovement_3(Cls* self, void* a2, void* a3)
{
    uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a2) + 0xc);
    void* rdi = a2;
    void* rsi = a3;
    ebx += 0x10;
    CombatBehaviorStack_CheckBuffer(rdi, ebx);
    uint32_t ecx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0xc);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0xc) = ebx;
    uint8_t* rcx = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rdi)) + ecx;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
        *reinterpret_cast<uint32_t*>(rcx + 8) = 0xff7fffffU;
        *reinterpret_cast<uint32_t*>(rcx + 0xc) = 0xff7fffffU;
    }
    uint32_t ebx2 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x120);
    void* rbx = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rdi)) + ebx2;
    void* rax = CombatObjectT_Load_CombatObject(rsi);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
    AITimer_LoadGame(reinterpret_cast<uint8_t*>(rbx) + 8, rsi);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedMovement_3

// @f4 0x141195440
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_LoadGame(Cls* self, Cls* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_LoadGame

// @f4 0x141195520
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedMovement_5 {
struct CountedObject
{
    virtual void Slot00();
    virtual void Destroy();
    uint32_t refCount;
};

// Record appended to the block's data area.
struct Record
{
    void* link;
    float low;
    float high;
};

// Entry reached through an offset held in the block.
struct Entry
{
    CountedObject* object;
    uint64_t unk08;
    uint64_t unk10;
};

struct Block
{
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t entryOffset;
};

struct Source;

void CombatBehaviorStack_CheckBuffer(Block* block, uint32_t size);
void AITimer_LoadGame(void* target, Source* source);
CountedObject* CombatObjectT_Load_CombatObject(Source* source);
void BGSLoadGameBuffer_LoadDataEndian(Source* source, void* target, uint32_t size, uint32_t count);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedMovement_4(void* unused, Block* block, Source* source)
{
    uint32_t newSize = block->size + 0x20;
    CombatBehaviorStack_CheckBuffer(block, newSize);
    uint32_t oldSize = block->size;
    block->size = newSize;
    Record* record = (Record*)(block->data + oldSize);
    if (record)
    {
        record->link = 0;
        record->low = -3.402823466e+38f;
        record->high = -3.402823466e+38f;
    }
    Entry* entry = (Entry*)(block->data + block->entryOffset);
    AITimer_LoadGame(&entry->unk08, source);
    CountedObject* object = CombatObjectT_Load_CombatObject(source);
    CountedObject* old = entry->object;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement((long*)&object->refCount);
        entry->object = object;
        if (old)
        {
            uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
            if (remaining == 0)
                old->Destroy();
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(source, &entry->unk10, 12, 4);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorRangedMovement_5

// @f4 0x1411955d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_LoadGame(Cls* self, Cls* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_LoadGame

// @f4 0x141195650
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorRangedMovement {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorRangedMovement(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_void(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorRangedMovement(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorRangedMovement(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorRangedMovement(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_void(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorRangedMovement

// @f4 0x141195790
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorRangedMovement {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedMovement();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_39;
extern uint32_t BSTSingletonImplicit_local_static_guard_45;
extern SingletonArray BSTSingletonImplicit_instance_39;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_39;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_39, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_39;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_45 & 1)) {
        BSTSingletonImplicit_local_static_guard_45 |= 1;
        BSTSingletonImplicit_instance_39.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedMovement);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_39 = 2;
    }
    return &BSTSingletonImplicit_instance_39;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorRangedMovement

// @f4 0x1411958c0
namespace ns_BSTSmallArrayHeapAllocator_80_Reallocate {
// Forwards to BSTSmallArrayHeapAllocatorCore_Reallocate with the fixed size 0x50 as the last argument.

void* BSTSmallArrayHeapAllocatorCore_Reallocate(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, uint32_t a_arg5, uint32_t a_arg6,
                    uint32_t a_size);

void* BSTSmallArrayHeapAllocator_80_Reallocate(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, uint32_t a_arg5, uint32_t a_arg6)
{
	return BSTSmallArrayHeapAllocatorCore_Reallocate(a_arg1, a_arg2, a_arg3, a_arg4, a_arg5, a_arg6, 0x50);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_80_Reallocate

// @f4 0x1411958f0
namespace ns_CombatBehaviorComposite_SaveGame_CombatBehaviorRangedMovement {
struct BGSSaveFormBuffer;

// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

// The two timers a combat behavior composite saves.  // src: PDB 1.10.155
struct CombatBehaviorTimers
{
    AITimer CrouchTimer;
    AITimer UpdateTimer;
};

void AITimer_SaveGame(AITimer* apTimer, BGSSaveFormBuffer* apSaveGameBuffer);

// SaveGame of CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>.  // src: PDB 1.10.155
void CombatBehaviorComposite_SaveGame_CombatBehaviorRangedMovement(CombatBehaviorTimers* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    AITimer_SaveGame(&apThis->CrouchTimer, apSaveGameBuffer);
    AITimer_SaveGame(&apThis->UpdateTimer, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorComposite_SaveGame_CombatBehaviorRangedMovement

// @f4 0x141195920
namespace ns_CombatBehaviorComposite_SaveGame_CombatBehaviorRangedMovement_2 {
extern "C" {
    void CombatBehaviorIdle_SaveGame(void* param);
    void AITimer_SaveGame(void* param1, void* param2);
}

void CombatBehaviorComposite_SaveGame_CombatBehaviorRangedMovement_2(void* param, void* param2) {
    CombatBehaviorIdle_SaveGame(param);
    AITimer_SaveGame((uint8_t*)param + 8, param2);
}
}   // namespace ns_CombatBehaviorComposite_SaveGame_CombatBehaviorRangedMovement_2

// @f4 0x141195960
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorRangedMovement {
struct CombatObject;
struct ArchiveWriter;
struct ObjectSerializer;

struct SerializedEntry
{
    CombatObject* object;
};

struct SerializationContext
{
    unsigned char* objectData;
    unsigned char contextState[0x118];
    uint32_t entryOffset;
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorRangedMovement(SerializedEntry* entry, ArchiveWriter* archive);
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(ArchiveWriter* archive, CombatObject* object);

void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorRangedMovement(ObjectSerializer*, const SerializationContext* context, ArchiveWriter* archive)
{
    SerializedEntry* entry = reinterpret_cast<SerializedEntry*>(context->objectData + context->entryOffset);
    CombatStaticBlackboard_SaveGame_CombatBehaviorRangedMovement(entry, archive);
    return CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(archive, entry->object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorRangedMovement

// @f4 0x1411959a0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement {
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	AITimer_SaveGame(pValue, apArg);
	AITimer_SaveGame(pValue + 8, apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement

// @f4 0x1411959e0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_2 {
uint64_t CombatBehaviorIdle_SaveGame(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    CombatBehaviorIdle_SaveGame((static_cast<uint64_t>(value1) + value2), arg3);
    return AITimer_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x8, arg3);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_2

// @f4 0x141195a20
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_3 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorAcquireOptimalRange {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorAcquireOptimalRange's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorAcquireOptimalRange* object = thread->GetObject<CombatBehaviorAcquireOptimalRange>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_3

// @f4 0x141195a60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_SaveGame {
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_SaveGame

// @f4 0x141195a80
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_4 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorChangeResourcePriority_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_3(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorChangeResourcePriority_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_4

// @f4 0x141195aa0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_5 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorMaintainOptimalRange_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_4(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorMaintainOptimalRange_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorRangedMovement_5

// @f4 0x141195ac0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_SaveGame {
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_SaveGame

// @f4 0x141195ae0
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorRangedMovement {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorRangedMovement(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorRangedMovement(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorRangedMovement(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(stream, stream->position - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorRangedMovement

// @f4 0x141195ba0
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Swap {
// 16-byte element of the small array.
struct PairEntry {
    void* first;
    void* second;
};

void BSTArrayInternal_SwapElements(void* a, void* b, void* temp, uint32_t size);

// Small array whose first element lives inline while bit 31 of capacity is set.
struct SmallPairArray {
    uint32_t capacity;   // 0x00
    uint32_t pad04;
    union {
        PairEntry* heap;
        PairEntry local[1];
    };   // 0x08

    uint32_t IsLocal() const { return capacity >> 31; }
    PairEntry* GetData() { return IsLocal() ? local : heap; }

    void BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Swap(uint32_t a, uint32_t b);
};

// Swaps two elements through a temporary.
void SmallPairArray::BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Swap(uint32_t a, uint32_t b)
{
    PairEntry temp;
    BSTArrayInternal_SwapElements(&GetData()[a], &GetData()[b], &temp, sizeof(PairEntry));
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Swap

// @f4 0x141195bf0
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_NiPoint3_float_16_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_BSTTuple_NiPoint3_float_16_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_NiPoint3_float_16_Swap

// @f4 0x141195c10
namespace ns_CombatBehaviorComposite_Update_CombatBehaviorRangedMovement {
extern "C" float AITimer_fTimer; // AITimer::fTimer // src: PDB 1.10.155

struct CombatBehaviorCheckRangedTarget // src: PDB 1.10.155
{
    char _data; // incomplete type, at least 1 byte
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x14C];
    unsigned int stateFlag; // offset 0x14C
};

// The per-thread combat behavior thread pointer.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern "C" void __fastcall CombatBehaviorThread_Ascend_void(CombatBehaviorThread* pThread); // Ascend // src: PDB 1.10.155
extern "C" void __fastcall CombatBehaviorCheckRangedTarget_Update(CombatBehaviorCheckRangedTarget* pCheckRangedTarget); // Update // src: PDB 1.10.155

// CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> // src: PDB 1.10.155
struct CombatBehaviorComposite_Crouch_CheckRangedTarget
{
    float fStartTime; // offset 0x0 // src: PDB 1.10.155 (CrouchTimer.fStartTime)
    float fTargetTime; // offset 0x4 // src: PDB 1.10.155 (CrouchTimer.fTargetTime)
    CombatBehaviorCheckRangedTarget CombatBehaviorCheckRangedTarget; // offset 0x8 // src: PDB 1.10.155
};

void __fastcall CombatBehaviorComposite_Update_CombatBehaviorRangedMovement(CombatBehaviorComposite_Crouch_CheckRangedTarget* pComposite) // src: PDB 1.10.155
{
    if ((AITimer_fTimer - pComposite->fStartTime) >= pComposite->fTargetTime)
    {
        CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
    }
    if (CombatBehaviorController_pCurrentThread->stateFlag == 1)
    {
        CombatBehaviorCheckRangedTarget_Update(&pComposite->CombatBehaviorCheckRangedTarget);
    }
}
}   // namespace ns_CombatBehaviorComposite_Update_CombatBehaviorRangedMovement

// @f4 0x141195c90
namespace ns_CombatBehaviorComposite_Update_CombatBehaviorRangedMovement_2 {
extern __declspec(thread) uint32_t CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorIdle_Update(void);
extern void CombatBehaviorCheckRangedTarget_Update(uint64_t);

void CombatBehaviorComposite_Update_CombatBehaviorRangedMovement_2(int64_t argument1)
{

  CombatBehaviorIdle_Update();
  if (*(int *)(*(int64_t *)
                &CombatBehaviorController_pCurrentThread + 0x14c) == 1) {
    CombatBehaviorCheckRangedTarget_Update((uint64_t)(argument1 + 8));
    return;
  }
  return;
}
}   // namespace ns_CombatBehaviorComposite_Update_CombatBehaviorRangedMovement_2

// @f4 0x141195cf0
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorComposite_Update_CombatBehaviorRangedMovement(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement(int, Ptr* p) { CombatBehaviorComposite_Update_CombatBehaviorRangedMovement(p->m_off + p->m_base, p); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement

// @f4 0x141195d00
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_2 {
// CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_2: 80 bytes, ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorComposite@VCombatBehaviorMovementIdle@@VCombatBehaviorCheckRangedTarget@@, virtual function slot 4.
// src: RTTI

// Stand-in for the combat behavior context passed in the second argument.
// Its fields are only known by offset here; the shared headers do not define it yet.
struct CombatBehaviorContext
{
    char* nodeBase;                 // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    __int64 field110;               // +0x110
    __int64 field118;               // +0x118
    unsigned int nodeOffset;        // +0x120
};

// Stand-in for the thread-local combat data referenced by this node.
struct CombatThreadData
{
    __int64 field000;               // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    __int64 field110;               // +0x110
    __int64 field118;               // +0x118
    __int64 field120;               // +0x120
    __int64 field128;               // +0x128
    __int64 field130;               // +0x130
    __int64 field138;               // +0x138
    __int64 field140;               // +0x140
    unsigned int field148;          // +0x148
    unsigned int combatPhase;       // +0x14c
};

void CombatBehaviorIdle_Update(char* node);
void CombatBehaviorCheckRangedTarget_Update(char* child);

extern __declspec(thread) CombatThreadData* CombatBehaviorController_pCurrentThread;

void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_2(void* /* self */, CombatBehaviorContext* context)
{
    char* node = context->nodeBase + context->nodeOffset;
    CombatBehaviorIdle_Update(node);
    if (CombatBehaviorController_pCurrentThread->combatPhase == 1)
        CombatBehaviorCheckRangedTarget_Update(node + 8);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_2

// @f4 0x141195d50
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_3 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireOptimalRange_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_3(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_3(BehaviorThread* thread)
{
    CombatBehaviorAcquireOptimalRange_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_3

// @f4 0x141195d60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Update {
struct CombatBehaviorThread;

// The behavior thread that is running on this system thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// What the range behavior drives.
class RangeTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Update();

    uint64_t unk08;
    uint32_t unk10;
    int32_t state;
};

// The state of the adjust-range behavior on a thread's stack.  src: RTTI (name of the owning node's object)
struct CombatBehaviorAdjustRange {
    bool CombatBehavior_CheckTargetChanged();

    // Updates the target; the behavior ends once the target has left its four working states or the check passes.
    void Update()
    {
        target->Update();
        switch (target->state) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (!CombatBehavior_CheckTargetChanged()) {
                return;
            }
            break;
        }
        CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
    }

    RangeTarget* target;
};

// A behavior thread: a byte stack of behavior objects and the offset of the current one.
struct CombatBehaviorThread {
    template <class Type>
    Type* GetCurrentObject()
    {
        return reinterpret_cast<Type*>(buffer + current);
    }

    char* buffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t current;
};

// The tree node that runs the adjust-range behavior.
struct CombatBehaviorTreeNodeObjectBase {
    void Update(CombatBehaviorThread* thread);
};

// Updates the behavior object that is current on the thread.
void CombatBehaviorTreeNodeObjectBase::Update(CombatBehaviorThread* thread)
{
    thread->GetCurrentObject<CombatBehaviorAdjustRange>()->Update();
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Update

// @f4 0x141195dc0
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_4 {
struct CombatBehaviorThread;

class CombatBehaviorSequenceNode;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_4(CombatBehaviorSequenceNode* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_4

// @f4 0x141195df0
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_5 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorMaintainOptimalRange_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_5(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_5(BehaviorThread* thread)
{
    CombatBehaviorMaintainOptimalRange_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorRangedMovement_5

// @f4 0x141195e00
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Update {
// src: PC_PDB_2019 0x141195e00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Update: runs the strafe behaviour that sits on top of the
// thread's object stack. The behaviour updates its movement request and ascends the current thread when the request
// is no longer in one of its running states (1-4) or the combat target changed.

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// the movement request a strafe behaviour drives (reasoned name; only what this function needs)
class CombatMovementRequest
{
public:
    virtual ~CombatMovementRequest();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Update();   // 28

    char unk08[0x14 - 0x08];
    int eStatus;   // 14
};

class CombatBehavior
{
protected:
    bool CheckTargetChanged();
};

class CombatBehaviorStrafe : public CombatBehavior
{
public:
    void Update();

    CombatMovementRequest* pRequest;   // 00
};

class CombatBehaviorStack
{
public:
    char* pBuffer;   // 00
    char unk08[0x10 - 0x08];
};

class CombatBehaviorThread
{
public:
    void Ascend();

    template <class T>
    T* GetCurrentObject() { return (T*)(Stack.pBuffer + uiStackPosition); }

    CombatBehaviorStack Stack;   // 000
    char unk010[0x120 - 0x10];
    unsigned int uiStackPosition;   // 120
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread being run

inline void CombatBehaviorStrafe::Update()
{
    pRequest->Update();
    int status = pRequest->eStatus;
    if (status < 1 || status > 4 || CheckTargetChanged()) {
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}

class CombatBehaviorTreeNode
{
public:
    char unk00[0x28];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    virtual void Update(CombatBehaviorThread* apThread) const;
};

template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::Update(CombatBehaviorThread* apThread) const
{
    apThread->GetCurrentObject<T>()->Update();
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>;
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Update

// @f4 0x141195e60
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorRangedMovement {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_RangedMovement_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorRangedMovement

// @f4 0x141195e90
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorRangedMovement {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorRangedMovement: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorRangedMovement(const Other* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorRangedMovement(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorRangedMovement

// @f4 0x141195ea0
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorRangedMovement {
// CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorRangedMovement: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorRangedMovement(const Other* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorRangedMovement(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorRangedMovement

// @f4 0x141195eb0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement {
class CombatBehaviorCheckRangedTarget;

class CombatBehaviorCrouch;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement

// @f4 0x141195ec0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_2 {
class CombatBehaviorCheckRangedTarget;

class CombatBehaviorMovementIdle;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_2

// @f4 0x141195ed0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_3 {
class CombatBehaviorAcquireOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_3

// @f4 0x141195ee0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Validate {
class CombatBehaviorAdjustRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Validate

// @f4 0x141195ef0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_4 {
class CombatBehaviorChangeResourcePriority;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_4

// @f4 0x141195f00
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_5 {
class CombatBehaviorMaintainOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorRangedMovement_5

// @f4 0x141195f10
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Validate {
class CombatBehaviorStrafe;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Validate
