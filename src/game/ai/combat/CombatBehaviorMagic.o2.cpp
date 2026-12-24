// Functions of game/ai/combat/CombatBehaviorMagic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141164010
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMagic_2 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMagic(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMagic_2

// @f4 0x141164020
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_LoadGame {
void CombatStaticBlackboard_LoadGame_CombatBehaviorMagic();

void CombatBehaviorContext_CombatBehaviorContextMagic_LoadGame(void)
{
    CombatStaticBlackboard_LoadGame_CombatBehaviorMagic();
    return;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_LoadGame

// @f4 0x141164100
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMagic {
struct CombatController;

// The state of the concentration-spell behavior on a thread's stack.  src: RTTI (name of the owning node's object)
struct CombatBehaviorCastConcentrationSpell {
    CombatBehaviorCastConcentrationSpell() : unk00(-FLT_MAX), unk04(-FLT_MAX), unk08(false) {}

    void AITimer_LoadGame(CombatController* controller);

    float unk00;
    float unk04;
    bool unk08;
};

void BGSLoadGameBuffer_LoadDataEndian(CombatController* controller, bool* flag, uint32_t unknown1, uint32_t unknown2);

// A behavior thread: a byte stack of behavior objects and the offset of the current one.
struct CombatBehaviorThread {
    void CombatBehaviorStack_CheckBuffer(uint32_t size);

    // Makes room for one more object on the stack and returns where it goes.
    template <class Type>
    Type* Push()
    {
        uint32_t newSize = size + sizeof(Type);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return reinterpret_cast<Type*>(buffer + offset);
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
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

struct CombatBehaviorTreeNodeObject {
    void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMagic(CombatBehaviorThread* thread, CombatController* controller);
};

// Enters the node: builds the behavior object on the thread's stack, then starts the current object and reports
// its flag to the controller.
void CombatBehaviorTreeNodeObject::CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMagic(CombatBehaviorThread* thread, CombatController* controller)
{
    new (thread->Push<CombatBehaviorCastConcentrationSpell>()) CombatBehaviorCastConcentrationSpell;

    CombatBehaviorCastConcentrationSpell* object =
        reinterpret_cast<CombatBehaviorCastConcentrationSpell*>(thread->buffer + thread->current);
    object->AITimer_LoadGame(controller);
    BGSLoadGameBuffer_LoadDataEndian(controller, &object->unk08, 1, 1);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMagic

// @f4 0x141164180
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMagic_2 {
struct ScriptStack;
void CombatBehaviorStack_CheckBuffer(ScriptStack* stack, uint32_t size);

struct StackBounds {
    __forceinline StackBounds() : minimum(-3.402823466e+38f), maximum(-3.402823466e+38f), valid(false) {}

    float minimum;
    float maximum;
    bool valid;
};

struct ScriptStack {
    uint8_t* base;
    uint32_t unk08;
    uint32_t top;
    uint8_t unk10[0x110];
    uint32_t frameOffset;
};

struct StackFrame;
struct ScriptArgs;
void AITimer_LoadGame(StackFrame* frame, ScriptArgs* args);
void BGSLoadGameBuffer_LoadDataEndian(ScriptArgs* args, void* data, uint32_t a, uint32_t b);

struct BoundsPusher {
    void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMagic_2(ScriptStack* stack, ScriptArgs* args);
};

// Pushes empty bounds and binds the arguments to the current frame.
void BoundsPusher::CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMagic_2(ScriptStack* stack, ScriptArgs* args) {
    uint32_t newTop = stack->top + sizeof(StackBounds);
    CombatBehaviorStack_CheckBuffer(stack, newTop);
    uint32_t offset = stack->top;
    stack->top = newTop;
    new (stack->base + offset) StackBounds();
    StackFrame* frame = reinterpret_cast<StackFrame*>(stack->base + stack->frameOffset);
    AITimer_LoadGame(frame, args);
    BGSLoadGameBuffer_LoadDataEndian(args, reinterpret_cast<uint8_t*>(frame) + 8, 1, 1);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMagic_2

// @f4 0x141164200
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_LoadGame

// @f4 0x141164230
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorMagic {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorMagic(void*);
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
    void CombatStaticBlackboard_LoadGame_CombatBehaviorMagic(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorMagic(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorMagic(arg1);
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
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorMagic

// @f4 0x141164350
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorMagic {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorMagic();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_37;
extern uint32_t BSTSingletonImplicit_local_static_guard_43;
extern SingletonArray BSTSingletonImplicit_instance_37;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_37;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_37, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_37;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_43 & 1)) {
        BSTSingletonImplicit_local_static_guard_43 |= 1;
        BSTSingletonImplicit_instance_37.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorMagic);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_37 = 2;
    }
    return &BSTSingletonImplicit_instance_37;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorMagic

// @f4 0x141164460
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_SaveGame {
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
void CombatBehaviorContextMagic_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorContextMagic_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_SaveGame

// @f4 0x141164480
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMagic {
struct ByteBuffer;
void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t size);

struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct SavedField {
    uint64_t unk00;
    uint8_t value;
};

void AITimer_SaveGame(SavedField* field, ByteBuffer* buffer);

struct SavedRecord {
    uint8_t* base;
    uint8_t unk008[0x118];
    uint32_t fieldOffset;
};

// Writes the record's field header, then its one-byte value.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMagic(void* unused, SavedRecord* record, ByteBuffer* buffer) {
    SavedField* field = reinterpret_cast<SavedField*>(record->base + record->fieldOffset);
    AITimer_SaveGame(field, buffer);
    uint8_t value = field->value;
    uint32_t newSize = buffer->size + 1;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    buffer->data[buffer->size] = value;
    buffer->size = newSize;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMagic

// @f4 0x1411644e0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMagic_2 {
uint64_t AITimer_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMagic_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg2);
    AITimer_SaveGame((static_cast<uint64_t>(value151) + value241), arg3);
    const uint8_t value381 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(value151) + value241) + 0x8);
    const uint32_t value421 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(arg3 + 0x10);
    if (!((value421 + 1) <= value471)) {
        BGSSaveGameBuffer_ExpandBuffer(arg3, (value421 + 1));
    }
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(value621) + value651) = static_cast<uint8_t>(static_cast<uint32_t>(value381));
    *reinterpret_cast<uint32_t*>(arg3 + 0x14) = (value421 + 1);
    return value651;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMagic_2

// @f4 0x141164540
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_SaveGame

// @f4 0x141164550
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorMagic {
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

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorMagic(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorMagic(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorMagic(owner);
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
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorMagic

// @f4 0x141164620
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMagic {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCastConcentrationSpell_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMagic(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMagic(BehaviorThread* thread)
{
    CombatBehaviorCastConcentrationSpell_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMagic

// @f4 0x141164630
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCastImmediateSpell_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Update(BehaviorThread* thread)
{
    CombatBehaviorCastImmediateSpell_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Update

// @f4 0x141164640
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorPrepareDualCast_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Update(BehaviorThread* thread)
{
    CombatBehaviorPrepareDualCast_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Update

// @f4 0x141164650
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorMagic {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Magic_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorMagic

// @f4 0x141164680
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMagic {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMagic: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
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

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMagic(const Other* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMagic(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMagic

// @f4 0x141164690
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Validate {
// CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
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

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Validate(const Other* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Validate(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Validate

// @f4 0x1411646a0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMagic {
class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMagic(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMagic

// @f4 0x1411646b0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMagic_2 {
class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMagic_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMagic_2

// @f4 0x1411646c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Validate {
class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Validate
