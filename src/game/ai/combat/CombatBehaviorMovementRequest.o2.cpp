// Functions of game/ai/combat/CombatBehaviorMovementRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140886010
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorMovementRequest {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorMovementRequest();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorMovementRequest()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorMovementRequest);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorMovementRequest

// @f4 0x140886070
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_23;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_17[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_23 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_23 = CombatBehaviorTreeNodeObjectBase_local_static_guard_23 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_17, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest);
    }
    return CombatBehaviorTreeNodeObjectBase_type_17;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest

// @f4 0x1408860d0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_24;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_18[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_24 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_24 = CombatBehaviorTreeNodeObjectBase_local_static_guard_24 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_18, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest_2

// @f4 0x140886130
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest_3 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_22;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_16[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest_3()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_22 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_22 = CombatBehaviorTreeNodeObjectBase_local_static_guard_22 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_16, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_16;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest_3

// @f4 0x140886190
namespace ns_CombatMovementRequestFollowActor_GetClassType {
extern uint32_t CombatMovementRequestFollowActor_GetClassType_local_static_guard;
extern const char string_527[];
extern uint32_t CombatMovementRequestFollowActor_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMovementRequestFollowActor_GetClassType()
{
    if ((CombatMovementRequestFollowActor_GetClassType_local_static_guard & 1) == 0) {
        CombatMovementRequestFollowActor_GetClassType_local_static_guard |= 1;
        CombatMovementRequestFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_527);
    }
    return CombatMovementRequestFollowActor_GetClassType_uiclassType;
}
}   // namespace ns_CombatMovementRequestFollowActor_GetClassType

// @f4 0x140886270
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorMovementRequest {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContextChild_GetContext_CombatBehaviorMovementRequest()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorMovementRequest

// @f4 0x1408862c0
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorMovementRequest {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorMovementRequest()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorMovementRequest

// @f4 0x1408862e0
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorMovementRequest {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorMovementRequest(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(source)->size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorMovementRequest

// @f4 0x140886300
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMovementRequest {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_5;
extern unsigned char CombatBehaviorTreeConditionalNode_type_5[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMovementRequest();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMovementRequest()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_5 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_5 = CombatBehaviorTreeConditionalNode_local_static_guard_5 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_5, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMovementRequest);
    }
    return CombatBehaviorTreeConditionalNode_type_5;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMovementRequest

// @f4 0x140886360
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorMovementRequest {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorMovementRequest();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorMovementRequest()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorMovementRequest);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorMovementRequest

// @f4 0x1408863c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_23;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_17[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_23 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_23 = CombatBehaviorTreeNodeObjectBase_local_static_guard_23 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_17, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest);
    }
    return CombatBehaviorTreeNodeObjectBase_type_17;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_GetType

// @f4 0x140886420
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_24;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_18[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_2();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_24 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_24 = CombatBehaviorTreeNodeObjectBase_local_static_guard_24 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_18, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_GetType

// @f4 0x140886480
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMovementRequest {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_22;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_16[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_3();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMovementRequest()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_22 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_22 = CombatBehaviorTreeNodeObjectBase_local_static_guard_22 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_16, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_16;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMovementRequest

// @f4 0x1408865f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorAcquireResource_ctor_void(void* ptr);
extern "C" void CombatBehaviorAcquireResource_LoadGame(void* ptr, void* src);

struct Target {
    uint8_t* base;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_LoadGame(Target* self, Target* other, void* src)
{
    uint32_t newSize = other->size + 0x18;
    CombatBehaviorStack_CheckBuffer(other, newSize);
    uint32_t oldSize = other->size;
    other->size = newSize;
    void* dst = other->base + oldSize;
    if (dst != nullptr) {
        CombatBehaviorAcquireResource_ctor_void(dst);
    }
    void* dst2 = other->base + other->offset120;
    CombatBehaviorAcquireResource_LoadGame(dst2, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_LoadGame

// @f4 0x140886700
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMovementRequest {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(uint8_t* field);
void CombatFlagsT_int_LoadGame(void* destination, void* source);

struct Element
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002[2];
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMovementRequest(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        CombatBehaviorEventSink_ctor_CombatBehaviorMovementRequest(&element->unknown001);
        element->unknown004 = 3;
    }
    CombatFlagsT_int_LoadGame(object->base + object->unknown120 + 4, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMovementRequest

// @f4 0x140886780
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorMovementRequest {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(void*);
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
    void CombatStaticBlackboard_LoadGame_CombatBehaviorMovementRequest(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorMovementRequest(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(arg1);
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
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorMovementRequest

// @f4 0x140886900
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorMovementRequest();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_20;
extern uint32_t BSTSingletonImplicit_local_static_guard_24;
extern SingletonArray BSTSingletonImplicit_instance_20;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_20;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_20, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_20;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_24 & 1)) {
        BSTSingletonImplicit_local_static_guard_24 |= 1;
        BSTSingletonImplicit_instance_20.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorMovementRequest);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_20 = 2;
    }
    return &BSTSingletonImplicit_instance_20;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest

// @f4 0x140886a40
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorMovementRequest {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorMovementRequest(void* entry, void* argument);  // works on the entry
void CombatObjectT_Save_BGSSaveGameBuffer_CombatSharedObject(void* argument, void* value);  // the follow-up

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Works on the marked
// entry with the argument, then passes the argument and the entry's first word to 0x14108bd10.
void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorMovementRequest(void* owner, EntryByteStack* stack, void* argument)
{
    void** entry = reinterpret_cast<void**>(stack->data + stack->markOffset);
    CombatStaticBlackboard_SaveGame_CombatBehaviorMovementRequest(entry, argument);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatSharedObject(argument, *entry);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorMovementRequest

// @f4 0x140886a80
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_SaveGame {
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
void CombatBehaviorAcquireResource_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorAcquireResource_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_SaveGame

// @f4 0x140886aa0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_SaveGame {
void CombatObjectT_Save_BGSSaveGameBuffer_CombatSharedObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save_BGSSaveGameBuffer_CombatSharedObject(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_SaveGame

// @f4 0x140886ac0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMovementRequest {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatFlagsT_int_SaveGame(void* entry, void* argument);  // works on the entry with the argument

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Passes the 4 bytes
// after the marked entry's start and the argument to 0x1408ab100.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMovementRequest(void* owner, EntryByteStack* stack, void* argument)
{
    CombatFlagsT_int_SaveGame(stack->data + (static_cast<uint64_t>(stack->markOffset) + 4), argument);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMovementRequest

// @f4 0x140886ae0
namespace ns_CombatBehaviorWaitForEventBase_SaveGame_CombatBehaviorMovementRequest {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

void CombatFlagsT_int_SaveGame(void*);

void CombatBehaviorWaitForEventBase_SaveGame_CombatBehaviorMovementRequest(Object* apArg1)
{
    CombatFlagsT_int_SaveGame(&apArg1->m4);
}
}   // namespace ns_CombatBehaviorWaitForEventBase_SaveGame_CombatBehaviorMovementRequest

// @f4 0x140886af0
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorMovementRequest {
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

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorMovementRequest(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorMovementRequest(owner);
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
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorMovementRequest

// @f4 0x140886c00
namespace ns_CombatMovementRequest_Start {
// Does nothing (an empty override or callback).
void CombatMovementRequest_Start()
{
}
}   // namespace ns_CombatMovementRequest_Start

// @f4 0x140886c10
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Update {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Update()
{
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Update

// @f4 0x140886c20
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorMovementRequest {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x140886c20
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread_global;

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// The context the expression evaluates: an empty base is enough, the code only calls a stored member function on it.
class CombatBehaviorContextFlee {
public:
    bool IsFleeing() const;
};

// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x20];
};

template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(CombatBehaviorController_pCurrentThread_global);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorMovementRequest

// @f4 0x140886cb0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireResource_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Update(BehaviorThread* thread)
{
    CombatBehaviorAcquireResource_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Update

// @f4 0x140886cc0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorMovementRequest_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Update(BehaviorThread* thread)
{
    CombatBehaviorMovementRequest_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Update

// @f4 0x140886cd0
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMovementRequest {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWaitForEventBase_Update_CombatBehaviorMovementRequest(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMovementRequest(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMovementRequest(BehaviorThread* thread)
{
    CombatBehaviorWaitForEventBase_Update_CombatBehaviorMovementRequest(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMovementRequest

// @f4 0x140886ce0
namespace ns_CombatBehaviorWaitForEventBase_Update_CombatBehaviorMovementRequest {
class CombatMovementRequestEvent;
class CombatBehaviorWaitForMovementRequest;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int iStatus;
    uint32_t unk14c;
    uint32_t uiFlags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return iStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

class CombatBehaviorBranch {
public:
    uint32_t unk00;
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x140886ce0
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    if (pThread->GetAscendingUpdate()) {
        const bool bSucc = CombatBehaviorController_pCurrentThread->IsSucceeded(); if ((bSucc && Flags.Get1()) || (!bSucc && Flags.Get0())) {
            CombatBehaviorController_pCurrentThread->SetFailed(false);
            Flags.flags |= 4;
            pThread->uiFlags |= 1;
        } else {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    } else {
        CombatBehaviorController_pCurrentThread->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::Update();
}   // namespace ns_CombatBehaviorWaitForEventBase_Update_CombatBehaviorMovementRequest

// @f4 0x140886d90
namespace ns_CombatMovementRequest_Update {
// Does nothing (an empty override or callback).
void CombatMovementRequest_Update()
{
}
}   // namespace ns_CombatMovementRequest_Update

// @f4 0x140886da0
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorMovementRequest {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_MovementRequest_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorMovementRequest

// @f4 0x140886dd0
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMovementRequest {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMovementRequest(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMovementRequest(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMovementRequest

// @f4 0x140886de0
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorMovementRequest {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorMovementRequest(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorMovementRequest(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorMovementRequest

// @f4 0x140886df0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Validate {
extern void CombatBehaviorBranch_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Validate(void*, void* value)
{
    CombatBehaviorBranch_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Validate

// @f4 0x140886e00
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Validate

// @f4 0x140886e10
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMovementRequest {
extern void CombatBehaviorBranch_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMovementRequest(void*, void* value)
{
    CombatBehaviorBranch_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMovementRequest
