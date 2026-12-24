// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x14087b280
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorChargingMovement {
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::SaveGame  // src: PDB 1.10.155
// Saves the active movement context on top of the behavior thread's stack.

extern "C" void CombatBehaviorContextChargingMovement_SaveGame(unsigned char* apContext, void* apSaveGameBuffer); // src: PDB 1.10.155 : CombatBehaviorContextChargingMovement::SaveGame

struct CombatBehaviorThread // src: PDB 1.10.155 (private: not in shared headers)
{
    unsigned char* pBuffer;          // +0x000
    unsigned char pad08[0x118];      // +0x008
    unsigned int   uiStackPosition;  // +0x120
};

void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorChargingMovement(void* apThis, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    (void)apThis;
    CombatBehaviorContextChargingMovement_SaveGame(&apThread->pBuffer[apThread->uiStackPosition], apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorChargingMovement

// @f4 0x14087b2a0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void RandomChanceChildSelector_SaveGame(void* entry, void* argument);  // works on the entry with the argument

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Passes the 4 bytes
// after the marked entry's start and the argument to 0x1410c3af0.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement(void* owner, EntryByteStack* stack, void* argument)
{
    RandomChanceChildSelector_SaveGame(stack->data + (static_cast<uint64_t>(stack->markOffset) + 4), argument);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement

// @f4 0x14087b2c0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_2 {
void CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame(uint64_t address, void* context);

struct Data
{
    uint64_t base;
    uint8_t unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_2(void* object, Data* data, void* context)
{
    CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame(data->offset + data->base, context);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_2

// @f4 0x14087b2e0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_3 {
struct RecordInput
{
    const uint8_t* bytes;
    uint8_t readerState[0x118];
    uint32_t offset;
};

struct RecordOutput
{
    void* allocator;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(RecordOutput* output, uint32_t capacity);

struct RecordCopier
{
    void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_3(const RecordInput& input, RecordOutput& output);
};

void RecordCopier::CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_3(const RecordInput& input, RecordOutput& output)
{
    const uint32_t newSize = output.size + sizeof(uint32_t);
    uint32_t value;
    memcpy(&value, input.bytes + input.offset + 4, sizeof(value));
    if (newSize > output.capacity)
    {
        BGSSaveGameBuffer_ExpandBuffer(&output, newSize);
    }
    memcpy(output.bytes + output.size, &value, sizeof(value));
    output.size = newSize;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_3

// @f4 0x14087b340
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_SaveGame {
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
class CombatBehaviorAOEAttack {
public:
    CombatObject* combatObject00;
    CombatObject* combatObject08;
    AITimer aiTimer10;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorAOEAttack's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAOEAttack>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorAOEAttack* object = thread->GetObject<CombatBehaviorAOEAttack>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, object->combatObject00);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, object->combatObject08);
    object->aiTimer10.AITimer_SaveGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_SaveGame

// @f4 0x14087b390
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_SaveGame {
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
void CombatBehaviorAdvance_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorAdvance_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_SaveGame

// @f4 0x14087b3b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_SaveGame {
void CombatBehaviorAnimate_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorAnimate_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_SaveGame

// @f4 0x14087b3d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_SaveGame {
void CombatBehaviorBackoff_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorBackoff_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_SaveGame

// @f4 0x14087b3f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_SaveGame {
void CombatBehaviorChargePast_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorChargePast_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_SaveGame

// @f4 0x14087b410
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_SaveGame {
void CombatBehaviorCircle_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorCircle_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_SaveGame

// @f4 0x14087b430
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_SaveGame {
void CombatBehaviorFallback_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorFallback_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_SaveGame

// @f4 0x14087b450
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_4 {
void CombatBehaviorFlipDynamicObject_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_4(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorFlipDynamicObject_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_4

// @f4 0x14087b470
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_SaveGame

// @f4 0x14087b480
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_SaveGame {
void CombatBehaviorIdle_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorIdle_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_SaveGame

// @f4 0x14087b4a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_SaveGame {
void CombatBehaviorRepeat_SaveGame(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatBehaviorRepeat_SaveGame(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120), apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_SaveGame

// @f4 0x14087b4c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_SaveGame {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorAdvance_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_SaveGame(int, Ptr* p, void* v) { CombatBehaviorAdvance_SaveGame(p->m_off + p->m_base, v); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_SaveGame

// @f4 0x14087b4e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_SaveGame {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorSequence_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_SaveGame(int, Ptr* p, void* v) { CombatBehaviorSequence_SaveGame(p->m_off + p->m_base, v); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_SaveGame

// @f4 0x14087b500
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_5 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_5()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChargingMovement_5

// @f4 0x14087b510
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_SaveGame {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorSideswipe_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_SaveGame(int, Ptr* p, void* v) { CombatBehaviorSideswipe_SaveGame(p->m_off + p->m_base, v); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_SaveGame

// @f4 0x14087b530
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_SaveGame {
class SaveWriter;

// src: reasoned name. The marked entry of the stack: two references at +8 and +0x10.
struct MarkedRefEntry {
    void* unk00;   // 00
    void* first;   // 08
    void* second;  // 10
};

// src: reasoned name. A byte stack of entries with the offset of a marked entry at +0x120.
struct MarkedEntryStack {
    char* data;           // 000
    char pad008[0x118];   // 008
    uint32_t markOffset;  // 120
};

void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(SaveWriter* writer, void* reference);  // writes a reference

// src: reasoned name (one instance of a save template; the first parameter is unused). Writes both references of
// the marked entry.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_SaveGame(void* owner, MarkedEntryStack* stack, SaveWriter* writer)
{
    MarkedRefEntry* entry = reinterpret_cast<MarkedRefEntry*>(stack->data + stack->markOffset);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(writer, entry->first);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(writer, entry->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_SaveGame

// @f4 0x14087b570
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_SaveGame {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorSurround_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_SaveGame(int, Ptr* p, void* v) { CombatBehaviorSurround_SaveGame(p->m_off + p->m_base, v); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_SaveGame

// @f4 0x14087b590
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_SaveGame {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorWithdraw_SaveGame(unsigned __int64, void*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_SaveGame(int, Ptr* p, void* v) { CombatBehaviorWithdraw_SaveGame(p->m_off + p->m_base, v); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_SaveGame

// @f4 0x14087b5b0
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorChargingMovement {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatBehaviorChargingMovement(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorChargingMovement

// @f4 0x14087b610
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorChargingMovement_2 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatBehaviorChargingMovement_2(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorChargingMovement_2

// @f4 0x14087beb0
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorChargingMovement {
struct Stream;
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(Stream* stream, void* value) throw();

class CombatPathingGoalPolicy
{
public:
    void CombatPathingGoalPolicyFindTargetLocation_SaveGame(Stream* stream) throw();
    char data[0x30];
};

class CombatPathingSearchPolicy
{
public:
    void CombatPathingSearchPolicyStandard_SaveGame(Stream* stream) throw();
    char data[0x18];
};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicy
{
public:
    void Save(Stream* stream)
    {
        CombatPathingGoalPolicyFindTargetLocation_SaveGame(stream);
        CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(stream, target);
    }
    void* target;               // +0x30
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicy
{
public:
    void Save(Stream* stream)
    {
        CombatPathingSearchPolicyStandard_SaveGame(stream);
        CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(stream, a);
        CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(stream, b);
    }
    void* a;                    // +0x18
    void* b;                    // +0x20
};

class CombatPathingRequest
{
public:
    void CombatPathingRequest_SaveGame(Stream* stream) throw();
    char pad000[0x168];
};

template <class G, class S>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    void SaveGame(Stream* stream);

    G goalPolicy;       // 0x168
    S searchPolicy;     // 0x1a0
};

template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::SaveGame(Stream* stream)
{
    CombatPathingRequest::CombatPathingRequest_SaveGame(stream);
    goalPolicy.Save(stream);
    searchPolicy.Save(stream);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorChargingMovement

// @f4 0x14087bf30
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorChargingMovement_2 {
uint64_t CombatPathingRequest_SaveGame();
uint64_t CombatPathingGoalPolicyWithdraw_SaveGame(uint64_t, uint64_t);
uint64_t CombatPathingSearchPolicyStandard_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatPathingRequestGeneric_SaveGame_CombatBehaviorChargingMovement_2(uint64_t arg1, uint64_t arg2)
{
    CombatPathingRequest_SaveGame();
    CombatPathingGoalPolicyWithdraw_SaveGame(arg1 + 0x168, arg2);
    CombatPathingSearchPolicyStandard_SaveGame(arg1 + 0x190, arg2);
    const float value561 = *reinterpret_cast<const float*>(arg1 + 0x1a8);
    const uint32_t value641 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value641 + 4) <= value701)) {
        BGSSaveGameBuffer_ExpandBuffer(arg2, (value641 + 4));
    }
    const uint32_t value851 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>(static_cast<uint64_t>(value851) + value881) = value561;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value641 + 4);
    return value881;
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorChargingMovement_2

// @f4 0x14087bfb0
namespace ns_CombatSharedPathT_CombatCoveredPath_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObject
{
};

class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
    static void SavePointer(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;
typedef CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatSharedObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class BSPathingSolution;

// src: PC_PDB_2019 (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    // src: reasoned name (slot 13, writes a pathing solution)
    virtual void WritePathingSolution(const BSTSmartPointer<BSPathingSolution>& arPath);
};

// src: PC_PDB_2019 (PathingStreamSaveGame)
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    // src: symbol map (PathingStreamSaveGame::~PathingStreamSaveGame); out of line, called explicitly
    void PathingStreamSaveGame_dtor();

    BGSSaveGameBuffer* pBuffer;
};

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fStartTime;
    float fTargetTime;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObjectSaved
{
public:
    enum STATE
    {
    };

    uint8_t pad10[0x70 - 0x10];
};

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad70[0x78 - 0x70];
};

class CombatMovementRequest : public CombatSharedObjectSaved
{
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    BSTSmartPointer<BSPathingSolution> spPath;              // 78
    NiPointer<CombatPath> spMeetPartnerPath;                // 80
    NiPointer<CombatPath> spPartnerPath;                    // 88
    NiPointer<CombatPath> spPartnerFollowPath;              // 90
    NiPointer<CombatMovementRequest> spMovementRequest;     // 98
    BSTArray<ActorHandle> PartnerArray;                     // a0
    CombatPath::STATE eInternalState;                       // b8
    CombatFlagsT<int> InternalFlags;                        // bc
    AITimer UpdateTimer;                                    // c0
    float fPathLength;                                      // c8
    float fFollowPathLength;                                // cc
};

// src: PC_PDB_2019 0x14087bfb0
template <>
void CombatSharedPathT<CombatCoveredPath>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatCoveredPath::SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSPathingStreamWrite& writer = stream;
    writer.WritePathingSolution(spPath);
    CombatObjectSaved::Save(apSaveGameBuffer, spMeetPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerFollowPath.m_pObject);
    CombatSharedObjectSaved::SavePointer(apSaveGameBuffer, spMovementRequest.m_pObject);
    const BSTArray<ActorHandle>* partners = &PartnerArray;
    const uint32_t count = partners ? PartnerArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveActor(apSaveGameBuffer, (*partners)[i]);
    apSaveGameBuffer->SaveDataEndian(&eInternalState, 4, 4, 0);
    InternalFlags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fPathLength);
    apSaveGameBuffer->Write(fFollowPathLength);
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_SaveGame

// @f4 0x14087c1b0
namespace ns_CombatSharedPathT_CombatPath_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObject
{
};

class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
    static void SavePointer(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;
typedef CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatSharedObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class BSPathingSolution;

// src: PC_PDB_2019 (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    // src: reasoned name (slot 13, writes a pathing solution)
    virtual void WritePathingSolution(const BSTSmartPointer<BSPathingSolution>& arPath);
};

// src: PC_PDB_2019 (PathingStreamSaveGame)
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    // src: symbol map (PathingStreamSaveGame::~PathingStreamSaveGame); out of line, called explicitly
    void PathingStreamSaveGame_dtor();

    BGSSaveGameBuffer* pBuffer;
};

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fStartTime;
    float fTargetTime;
};

// src: symbol map (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T iFlags;
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObjectSaved
{
public:
    enum STATE
    {
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad10[0x40 - 0x10];
};

class CombatMovementRequest : public CombatSharedObjectSaved
{
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    BSTSmartPointer<BSPathingSolution> spPath;              // 40
    NiPointer<CombatPath> spMeetPartnerPath;                // 48
    NiPointer<CombatPath> spPartnerPath;                    // 50
    NiPointer<CombatPath> spPartnerFollowPath;              // 58
    NiPointer<CombatMovementRequest> spMovementRequest;     // 60
    BSTArray<ActorHandle> PartnerArray;                     // 68
    CombatPath::STATE eInternalState;                       // 80
    CombatFlagsT<int> InternalFlags;                        // 84
    AITimer UpdateTimer;                                    // 88
    float fPathLength;                                      // 90
    float fFollowPathLength;                                // 94
};

// src: PC_PDB_2019 0x14087c1b0
template <>
void CombatSharedPathT<CombatPath>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPath::SaveGame(apSaveGameBuffer);
    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSPathingStreamWrite& writer = stream;
    writer.WritePathingSolution(spPath);
    CombatObjectSaved::Save(apSaveGameBuffer, spMeetPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerPath.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPartnerFollowPath.m_pObject);
    CombatSharedObjectSaved::SavePointer(apSaveGameBuffer, spMovementRequest.m_pObject);
    const BSTArray<ActorHandle>* partners = &PartnerArray;
    const uint32_t count = partners ? PartnerArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveActor(apSaveGameBuffer, (*partners)[i]);
    apSaveGameBuffer->SaveDataEndian(&eInternalState, 4, 4, 0);
    InternalFlags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fPathLength);
    apSaveGameBuffer->Write(fFollowPathLength);
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_CombatSharedPathT_CombatPath_SaveGame

// @f4 0x14087c9b0
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorChargingMovement_3 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14087c9b0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorChargingMovement_3

// @f4 0x14087cb20
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorChargingMovement_4 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14087cb20
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorChargingMovement_4

// @f4 0x14087d190
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetAllocSize {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x28-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetAllocSize(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x28);
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14087d210
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_4 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_4

// @f4 0x14087d360
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_5 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_5

// @f4 0x14087d4b0
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_6 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_6(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_6

// @f4 0x14087d640
namespace ns_BSTBTreePolicy_SetAtImpl_CombatBehaviorChargingMovement_2 {
struct TreeKey {
    uint64_t low;
    uint64_t high;
};

struct TreeNode {
    TreeKey keys[84];
    TreeNode* children[85];
    uint32_t keyCount;
};

struct TreeSplit {
    TreeKey key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct Tree;
void* BSTObjectArenaHeapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_CombatBehaviorChargingMovement(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const TreeKey& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl_CombatBehaviorChargingMovement_2(Tree* tree, const TreeKey& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_CombatBehaviorChargingMovement(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_CombatBehaviorChargingMovement_2

// @f4 0x14087d780
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSTSmallArray_CombatDelegateBase_2 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BSTSmallArray_CombatDelegateBase_2(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSTSmallArray_CombatDelegateBase_2

// @f4 0x14087d810
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase {
struct Cache;
struct Engine;

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t value, uint32_t flags);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Engine* self, Cache* cache, uint32_t key, const uint32_t* id, void* extra, void* result);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Engine* self);

static inline Cache* CacheOf(Engine* self)
{
    return *(Cache**)((uint8_t*)self + 0x3018);
}

void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(Engine* self, const uint32_t* id, void* extra)
{
    uint8_t result;
    uint32_t scratch;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&scratch, *id, 0);
    uint32_t key = scratch;
    if (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(self, CacheOf(self), key, id, extra, &result)) {
        do {
            BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(self);
        } while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(self, CacheOf(self), key, id, extra, &result));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase

// @f4 0x14087d8a0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSTTuple_u_char_bool {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_3(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BSTTuple_u_char_bool(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BSTTuple_u_char_bool

// @f4 0x14087dac0
namespace ns_CombatBehaviorTreeNode_SetName {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

PooledStringHandle* BSFixedString_ctor_char(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_operator_assign_BSFixedString_2(PooledStringHandle* string, const PooledStringHandle* other);  // sets the string from another
void BSFixedString_dtor(PooledStringHandle* string);                                  // BSFixedString's destructor

// src: reasoned name. An object with a name at +8.
struct NamedAt8 {
    void* unk00;               // 00
    PooledStringHandle name;   // 08
};

// src: reasoned name. Sets the name from text, through a temporary BSFixedString.
void CombatBehaviorTreeNode_SetName(NamedAt8* object, const char* text)
{
    PooledStringHandle temporary;
    BSFixedString_operator_assign_BSFixedString_2(&object->name, BSFixedString_ctor_char(&temporary, text));
    BSFixedString_dtor(&temporary);
}
}   // namespace ns_CombatBehaviorTreeNode_SetName

// @f4 0x14087dc00
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_SetSize {
struct CombatProblematicTargets_Target;  // CombatProblematicTargets::Target
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>
struct CombatProblematicTargets_TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_CombatBehaviorChargingMovement(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool CombatProblematicTargets_TargetArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 8  /* sizeof(CombatProblematicTargets::Target) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 8  /* sizeof(CombatProblematicTargets::Target) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_CombatBehaviorChargingMovement(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_CombatBehaviorChargingMovement(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_SetSize

// @f4 0x14087dcb0
namespace ns_CombatSharedPathT_CombatCoveredPath_SetStates {
// src: reasoned name. An object set up by 0x1411dc520 that keeps a 32-bit value at +0xb8.
struct InitWithValueb8 {
    char unk00[0xb8];
    uint32_t value;  // b8
};

void CombatPath_SetState(InitWithValueb8* object, void* argument);  // sets up the object

// src: reasoned name (one instance of an initializer template). Sets the object up with the argument, then stores
// the value at +0xb8.
void CombatSharedPathT_CombatCoveredPath_SetStates(InitWithValueb8* object, void* argument, uint32_t value)
{
    CombatPath_SetState(object, argument);
    object->value = value;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_SetStates

// @f4 0x14087dce0
namespace ns_CombatSharedPathT_CombatPath_SetStates {
// src: reasoned name. An object set up by 0x1411dc520 that keeps a 32-bit value at +0x80.
struct InitWithValue80 {
    char unk00[0x80];
    uint32_t value;  // 80
};

void CombatPath_SetState(InitWithValue80* object, void* argument);  // sets up the object

// src: reasoned name (one instance of an initializer template). Sets the object up with the argument, then stores
// the value at +0x80.
void CombatSharedPathT_CombatPath_SetStates(InitWithValue80* object, void* argument, uint32_t value)
{
    CombatPath_SetState(object, argument);
    object->value = value;
}
}   // namespace ns_CombatSharedPathT_CombatPath_SetStates

// @f4 0x14087ddb0
namespace ns_CombatBehaviorContextChargingMovement_SetTimeUntilChargeRoarAllowed {
struct Record { unsigned char unknown[0x40]; float value; };
extern const float AITimer_fTimer;

void CombatBehaviorContextChargingMovement_SetTimeUntilChargeRoarAllowed(Record* self, float value)
{
    self->value = AITimer_fTimer + value;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_SetTimeUntilChargeRoarAllowed

// @f4 0x14087dec0
namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyCharge_Setup {
void CombatPathingSearchPolicyCharge_Setup();
float CombatTunnelPathController_CalculateTunnelCost(void* object);

struct Nested
{
    uint8_t unknown000[0x170];
    void* unknown170;
};

struct Object
{
    Nested* nested;
    uint8_t unknown008[0x50];
    float value058;
    uint8_t flag05c;
};

void CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyCharge_Setup(Object* object)
{
    CombatPathingSearchPolicyCharge_Setup();
    void* target = object->nested->unknown170;
    float result = CombatTunnelPathController_CalculateTunnelCost(target);
    object->flag05c = 0;
    object->value058 = result;
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyCharge_Setup

// @f4 0x14087def0
namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyWithdraw_Setup {
uint64_t CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch();
float CombatTunnelPathController_CalculateTunnelCost(uint64_t);

float CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyWithdraw_Setup(uint64_t arg1)
{
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x170);
    const float callResult2 = CombatTunnelPathController_CalculateTunnelCost(value3);
    *reinterpret_cast<uint8_t*>(arg1 + 0x24) = 0;
    *reinterpret_cast<float*>(arg1 + 0x20) = callResult2;
    return callResult2;
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyWithdraw_Setup

// @f4 0x14087df30
namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorChargingMovement(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement

// @f4 0x14087df40
namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_2 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorChargingMovement_2(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 288, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_2

// @f4 0x14087df50
namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_3 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorChargingMovement_3(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_3

// @f4 0x14087df60
namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_4 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorChargingMovement_4(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_4

// @f4 0x14087df70
namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_5 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorChargingMovement_5(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_5

// @f4 0x14087df80
namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_6 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorChargingMovement_6(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_6

// @f4 0x14087df90
namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_7 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorChargingMovement_7(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_7

// @f4 0x14087dfa0
namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_8 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorChargingMovement_8(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorChargingMovement_8

// @f4 0x14087dfb0
namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorChargingMovement {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatBehaviorChargingMovement()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorChargingMovement

// @f4 0x14087dfc0
namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorChargingMovement_2 {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatBehaviorChargingMovement_2()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorChargingMovement_2

// @f4 0x14087dfd0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorChargingMovement()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement

// @f4 0x14087dfe0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_2 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorChargingMovement_2()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_2

// @f4 0x14087dff0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_3 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorChargingMovement_3()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_3

// @f4 0x14087e000
namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_4 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorChargingMovement_4()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_4

// @f4 0x14087e010
namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_5 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorChargingMovement_5()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_5

// @f4 0x14087e020
namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_6 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorChargingMovement_6()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_6

// @f4 0x14087e030
namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_7 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorChargingMovement_7()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_7

// @f4 0x14087e040
namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_8 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorChargingMovement_8()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorChargingMovement_8

// @f4 0x14087e050
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorChargingMovement {
// Sets up a combat navmesh search for a charge request: after the base request's setup succeeds, the request's goal
// and search policy data are copied into the search's own policies (each one only when the search has it).
// Names from the PDB (src: PDB 1.10.155): CombatPathingRequestGeneric with SetupSearch, GoalData and SearchData,
// CombatPathingRequest::SetupSearch, CombatNavmeshSearch's GetGoalPolicy and GetSearchPolicy, the two policies'
// assignment operators (the callees in comments; they keep their placeholders); class names also from RTTI. The
// types are private stand-ins until include/ has them, with offset names for the ranges this function does not touch.

// src: PDB 1.10.155 (size)
class CombatPathingGoalPolicyCharge
{
public:
    CombatPathingGoalPolicyCharge& CombatPathingGoalPolicyCharge_operator_assign(const CombatPathingGoalPolicyCharge& other);   // operator=

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (size)
class CombatPathingSearchPolicyCharge
{
public:
    void CombatPathingSearchPolicyCharge_operator_assign(const CombatPathingSearchPolicyCharge& other);   // operator=

    uint8_t unknown000[0x58];
};

// src: RTTI
class CombatNavmeshSearch
{
public:
    CombatPathingGoalPolicyCharge* GetGoalPolicy();     // GetGoalPolicy<CombatPathingGoalPolicyCharge>
    CombatPathingSearchPolicyCharge* GetSearchPolicy();   // GetSearchPolicy<CombatPathingSearchPolicyCharge>
};

// src: RTTI
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    bool SetupSearch(CombatNavmeshSearch* search);   // CombatPathingRequest::SetupSearch

    uint8_t unknown008[0x160];
};

// src: PDB 1.10.155 (class template, members and function)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    virtual bool SetupSearch(CombatNavmeshSearch* search);

    GoalPolicy   GoalData;     // 168
    SearchPolicy SearchData;   // 1A0
};

template <>
bool CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::SetupSearch(
    CombatNavmeshSearch* search)
{
    bool result = CombatPathingRequest::SetupSearch(search);
    if (result)
    {
        CombatPathingGoalPolicyCharge* goalPolicy = search->GetGoalPolicy();
        if (goalPolicy)
            goalPolicy->CombatPathingGoalPolicyCharge_operator_assign(GoalData);
        CombatPathingSearchPolicyCharge* searchPolicy = search->GetSearchPolicy();
        if (searchPolicy)
            searchPolicy->CombatPathingSearchPolicyCharge_operator_assign(SearchData);
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorChargingMovement

// @f4 0x14087e0c0
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorChargingMovement_2 {
struct Vec3 {
    uint32_t x, y, z;
};

struct Quad {
    uint32_t e, f, g, h;
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint64_t a;
    Vec3 pos;
    Quad quad;
    uint32_t pad;
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint64_t a, b, c;
    uint32_t d;
};

class CombatNavmeshSearch {
public:
    template <class T> T* GetGoalPolicy();
    template <class T> T* GetSearchPolicy();
};

class CombatPathingRequest {
public:
    bool SetupSearch(CombatNavmeshSearch* apSearch);
    char pad[0x168];
};

class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    bool CombatPathingRequestGeneric_SetupSearch_CombatBehaviorChargingMovement(CombatNavmeshSearch* apSearch);

    CombatPathingGoalPolicyWithdraw GoalData;       // 0x168
    CombatPathingSearchPolicyWithdraw SearchData;   // 0x190
};

bool CombatPathingRequestGeneric::CombatPathingRequestGeneric_SetupSearch_CombatBehaviorChargingMovement(CombatNavmeshSearch* apSearch)
{
    bool result = SetupSearch(apSearch);
    if (result)
    {
        CombatPathingGoalPolicyWithdraw* goal = apSearch->GetGoalPolicy<CombatPathingGoalPolicyWithdraw>();
        if (goal)
        {
            goal->a = GoalData.a;
            goal->pos = GoalData.pos;
            goal->quad = GoalData.quad;
        }
        CombatPathingSearchPolicyWithdraw* search = apSearch->GetSearchPolicy<CombatPathingSearchPolicyWithdraw>();
        if (search)
        {
            search->a = SearchData.a;
            search->b = SearchData.b;
            search->c = SearchData.c;
            search->d = SearchData.d;
        }
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorChargingMovement_2

// @f4 0x14087e190
namespace ns_BSTBTreePolicy_ShiftRight_CombatBehaviorChargingMovement {
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void BSTBTreePolicy_ShiftRight_CombatBehaviorChargingMovement(void* owner, unsigned int first, unsigned int last)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable* table = static_cast<SlotTable*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_CombatBehaviorChargingMovement

// @f4 0x14087e3e0
namespace ns_CombatSharedPathT_CombatCoveredPath_Start {
struct ProcessOptions
{
    uintptr_t unknown0;
    uintptr_t unknown8;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknowna0;
    uintptr_t unknowna8;
    uintptr_t unknownb0;
    uintptr_t unknownb8;
    uintptr_t unknownc0;
    uintptr_t unknownc8;
    uintptr_t unknownd0;
    uintptr_t unknownd8;
    uintptr_t unknowne0;
    uintptr_t unknowne8;
    uintptr_t unknownf0;
    uintptr_t unknownf8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    uintptr_t unknown138;
    uint32_t unknown140;
    uint32_t flags;

    bool AllowsModeTwo() const
    {
        const uint8_t lowFlags = *reinterpret_cast<const uint8_t*>(&flags);
        return (static_cast<uint8_t>(flags >> 1) & 1) && (lowFlags & 1);
    }
};

struct ProcessController
{
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual ProcessOptions* GetOptions();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Prepare();
    uintptr_t unknown08;
    uint32_t unknown10;
    uint32_t type;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknowna0;
    uintptr_t unknowna8;
    uintptr_t unknownb0;
    uint32_t state;

    void CombatSharedPathT_CombatCoveredPath_Start();
};

void CombatPath_SetState(ProcessController* controller, uint32_t mode);
void CombatCoveredPath_Start(ProcessController* controller);
void CombatSharedPathT_CombatCoveredPath_BeginPath(ProcessController* controller);

void ProcessController::CombatSharedPathT_CombatCoveredPath_Start()
{
    if (state == 0)
    {
        if (type - 5 > 1)
            Prepare();

        CombatPath_SetState(this, type == 2 && GetOptions()->AllowsModeTwo() ? 2 : 1);
        state = 7;
    }
    else if (state == 2)
        CombatCoveredPath_Start(this);
    else
        CombatSharedPathT_CombatCoveredPath_BeginPath(this);
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_Start

// @f4 0x14087e470
namespace ns_CombatSharedPathT_CombatPath_Start {
// addr: 0x14087e470
// src: reasoned, name from PC_PDB_2019 0x14087e470
// CombatSharedPathT<CombatPath>::Start

extern "C" void CombatPath_SetState(void* pPath, int eState);
extern "C" void CombatPath_Start(void* pPath);
extern "C" void CombatSharedPathT_CombatPath_BeginPath(void* pPath);

struct PathingRequest {
    uint8_t m_pad000[0x144];
    uint32_t uiFlags;
};

struct CombatPath_14087e470 {
    virtual void V00() = 0;
    virtual void V01() = 0;
    virtual void V02() = 0;
    virtual void V03() = 0;
    virtual void V04() = 0;
    virtual void V05() = 0;
    virtual void V06() = 0;
    virtual void V07() = 0;
    virtual void V08() = 0;
    virtual void V09() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void V13() = 0;
    virtual void V14() = 0;
    virtual void V15() = 0;
    virtual void V16() = 0;
    virtual PathingRequest* GetPathingRequest() = 0;
    virtual void V18() = 0;
    virtual void V19() = 0;
    virtual void V20() = 0;
    virtual void V21() = 0;
    virtual void V22() = 0;
    virtual void V23() = 0;
    virtual void V24() = 0;
    virtual void V25() = 0;
    virtual void Reset() = 0;

    uint8_t m_pad008[0x0C];
    int32_t eState;
    uint8_t m_pad018[0x68];
    int32_t eInternalState;
    int32_t InternalFlags;
};

void CombatSharedPathT_CombatPath_Start(CombatPath_14087e470* self)
{
    int32_t eInternal = self->eInternalState;
    if (eInternal == 0) {
        if ((uint32_t)(self->eState - 5) > 1) {
            self->Reset();
        }
        PathingRequest* pRequest;
        if (self->eState == 2 && (pRequest = self->GetPathingRequest(), (bool)((pRequest->uiFlags >> 1) & 1)) && (bool)(pRequest->uiFlags & 1)) {
            CombatPath_SetState(self, 2);
        } else {
            CombatPath_SetState(self, 1);
        }
        self->eInternalState = 7;
    } else if (eInternal == 2) {
        CombatPath_Start(self);
    } else {
        CombatSharedPathT_CombatPath_BeginPath(self);
    }
}
}   // namespace ns_CombatSharedPathT_CombatPath_Start

// @f4 0x14087e9e0
namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorChargingMovement(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorChargingMovement(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorChargingMovement(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement

// @f4 0x14087e9f0
namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_2 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorChargingMovement_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorChargingMovement_2(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorChargingMovement_2(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_2

// @f4 0x14087ea00
namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_3 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorChargingMovement(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorChargingMovement_3(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorChargingMovement(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_3

// @f4 0x14087ea10
namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_4 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorChargingMovement_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorChargingMovement_4(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorChargingMovement_2(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_4

// @f4 0x14087ea20
namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_5 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorChargingMovement(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorChargingMovement_5(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorChargingMovement(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_5

// @f4 0x14087ea30
namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_6 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorChargingMovement_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorChargingMovement_6(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorChargingMovement_2(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_6

// @f4 0x14087ea40
namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_7 {
void CombatPathRequest_Start_CombatBehaviorChargingMovement(void* apA, void* apB);

void CombatPathT_StartRequest_CombatBehaviorChargingMovement_7(char* apThis)
{
	CombatPathRequest_Start_CombatBehaviorChargingMovement(apThis + 0x80, apThis);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_7

// @f4 0x14087ea50
namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_8 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorChargingMovement_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorChargingMovement_8(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorChargingMovement_2(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorChargingMovement_8

// @f4 0x14087ea60
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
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
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement

// @f4 0x14087eab0
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement_2 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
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
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement_2(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement_2

// @f4 0x14087eb00
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement_3 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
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
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement_3(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement_3

// @f4 0x14087eb50
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement_4 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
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
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement_4(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorChargingMovement_4

// @f4 0x14087ebc0
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Swap {
// src: reasoned name. One 0x28-byte item of the array.
struct SwappedItem28 {
    char unk[0x28];
};

// src: reasoned name. The array's block of 0x28-byte items.
struct SwappedItemArray {
    SwappedItem28* items;  // 00
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);  // swaps two blocks of the size

// src: reasoned name (one instance of a swap template). Swaps the items at the two indices through a scratch item.
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Swap(SwappedItemArray* array, uint32_t first, uint32_t second)
{
    SwappedItem28 scratch;
    BSTArrayInternal_SwapElements(&array->items[first], &array->items[second], &scratch, sizeof(SwappedItem28));
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Swap

// @f4 0x14087ec00
namespace ns_BSTArrayInternal_SwapItems_CombatNavmeshSearchNode_40_Swap {
void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x28-byte items, using a temporary on the
// stack.
void BSTArrayInternal_SwapItems_CombatNavmeshSearchNode_40_Swap(void* first, void* second)
{
    char temporary[0x28];
    BSTArrayInternal_SwapElements(first, second, temporary, 0x28);
}
}   // namespace ns_BSTArrayInternal_SwapItems_CombatNavmeshSearchNode_40_Swap

// @f4 0x14087ec70
namespace ns_CombatAutoSwapSpinlocks_Unlock {
// A pair of spin locks to swap.  src: PC_PDB_2019
class CombatAutoSwapSpinlocks
{
public:
    BSSpinLock* pSpinLock1;   // 0x00
    BSSpinLock* pSpinLock2;   // 0x08

    void Unlock();
};

// src: PC_PDB_2019 0x14087ec70
void CombatAutoSwapSpinlocks::Unlock()
{
    if (pSpinLock1 != NULL && pSpinLock2 != NULL)
    {
        pSpinLock2->Unlock();
        pSpinLock1->Lock();
        pSpinLock1 = NULL;
        pSpinLock2 = NULL;
    }
}
}   // namespace ns_CombatAutoSwapSpinlocks_Unlock

// @f4 0x14087eef0
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Update {
#pragma warning(disable:4800)

// src: PC_PDB_2019 0x14087eef0
// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Update

class CombatBehaviorTreeNode;
class CombatBehaviorThread;

class CombatBehavior {
protected:
    void StartChildThread(CombatBehaviorThread* thread, unsigned int childIndex, bool force) const;
};

class CombatBehaviorNode : public CombatBehavior {
};

class ConditionalChildSelector {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode* node, unsigned int index) const;
};

class CombatBehaviorThread {
public:
    void Ascend();
    void Abort();
    void SetFailed(bool failed);

    char reserved0[0x138];
    CombatBehaviorTreeNode* pActiveChild;
    char reserved1[8];
    unsigned int uiStatus;
    char reserved2[4];
    unsigned int uiFlags;
};

struct AITimer {
    float fTime;
    float fInterval;

    void Set(float time, float interval) { fTime = time; fInterval = interval; }
};

extern float AITimer_fTimer;
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector {
public:
    CombatBehaviorThread* pChildThread;
    unsigned int uiCurrentChild;
    float fInterval;
    AITimer UpdateTimer;

    void Update();
};

// src: PC_PDB_2019 0x14087eef0
void CombatBehaviorDynamicSelector<ConditionalChildSelector>::Update()
{
    CombatBehaviorThread* current = CombatBehaviorController_pCurrentThread;
    if (pChildThread->pActiveChild == 0) {
        unsigned int status = pChildThread->uiStatus;
        if (status == 2) {
            if (uiCurrentChild != (unsigned int)-1) {
                StartChildThread(pChildThread, uiCurrentChild, true);
                UpdateTimer.Set(AITimer_fTimer, fInterval);
            } else {
                current->SetFailed(true);
                current->Ascend();
            }
            return;
        }
        if (status == 1) {
            current->SetFailed(static_cast<bool>(status));
        }
        CombatBehaviorController_pCurrentThread->Ascend();
        return;
    }

    if (AITimer_fTimer - UpdateTimer.fTime >= UpdateTimer.fInterval) {
        if (pChildThread->uiStatus == 2) {
            return;
        }
        unsigned int selected = ConditionalChildSelector::SelectChild(current->pActiveChild, (unsigned int)-1);
        if (selected != uiCurrentChild) {
            uiCurrentChild = selected;
            pChildThread->Abort();
            CombatBehaviorController_pCurrentThread->uiFlags |= 1u;
        } else {
            UpdateTimer.Set(AITimer_fTimer, fInterval);
        }
    }
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Update

// @f4 0x14087f010
namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_Update {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend_void(ThreadState* state);  // the second step
void CombatBehaviorFallbackSelector_NextChildSelector_Enter(void* object);  // the follow-up in mode 1

// src: reasoned name (one instance of a template). In mode 1 runs the first step (false) and hands the object to
// 0x14086ed10; otherwise runs the second step on the state.
void CombatBehaviorFallbackSelector_NextChildSelector_Update(void* object)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (reinterpret_cast<ThreadStateMode*>(state)->mode != 1) {
        CombatBehaviorThread_Ascend_void(state);
    } else {
        CombatBehaviorThread_SetFailed(state, false);
        CombatBehaviorFallbackSelector_NextChildSelector_Enter(object);
    }
}
}   // namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_Update

// @f4 0x14087f060
namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_CombatBehaviorChargingMovement {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const void* pActiveNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class BehaviorBaseA {};
class BehaviorBaseB {};
class CombatBehaviorContextChargingMovement : public BehaviorBaseA, public BehaviorBaseB {};
template<class Context, class F, class A> class CombatBehaviorMemberFunc1 {
public:
    F Function;
    A Arg1;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x20];
};
template<class E> class CombatBehaviorTreeNodeExecuteFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x14087f060
template<>
void CombatBehaviorTreeNodeExecuteFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement, void (CombatBehaviorContextChargingMovement::*)(float), float> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Value.Expression.Function)(Value.Expression.Arg1);
    if (pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_CombatBehaviorChargingMovement

// @f4 0x14087f0f0
namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_CombatBehaviorChargingMovement_2 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const void* pActiveNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class BehaviorBaseA {};
class BehaviorBaseB {};
class CombatBehaviorContextChargingMovement : public BehaviorBaseA, public BehaviorBaseB {};
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x20];
};
template<class E> class CombatBehaviorTreeNodeExecuteFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x14087f0f0
template<>
void CombatBehaviorTreeNodeExecuteFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, void (CombatBehaviorContextChargingMovement::*)()> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Value.Expression.Function)();
    if (pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_CombatBehaviorChargingMovement_2

// @f4 0x14087f180
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement()
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement

// @f4 0x14087f1b0
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement_2 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDynamicSelector_ConditionalChildSelector_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement_2(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement_2(BehaviorThread* thread)
{
    CombatBehaviorDynamicSelector_ConditionalChildSelector_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement_2

// @f4 0x14087f1c0
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement_3 {
struct SelectorRecord
{
    uint32_t state;
    int32_t childIndex;
};

struct SelectorSaveBuffer
{
    unsigned char* records;
    uint32_t capacity;
    uint32_t usedBytes;
    unsigned char recordState[0x110];
    uint32_t selectorOffset;
};

struct BehaviorChildArray;

struct BehaviorSaveRegistry
{
    unsigned char registryState[0x138];
    BehaviorChildArray* children;
    void* activeChild;
    uint32_t mode;
};

extern __declspec(thread) BehaviorSaveRegistry* CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend_void(BehaviorSaveRegistry* registry);
void CombatBehaviorThread_SetFailed(BehaviorSaveRegistry* registry, bool release);
void CombatBehaviorFallbackSelector_NextChildSelector_Enter(SelectorRecord* record);

struct FallbackSelector
{
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement_3(SelectorSaveBuffer& buffer);
};

void FallbackSelector::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement_3(SelectorSaveBuffer& buffer)
{
    SelectorRecord* record = reinterpret_cast<SelectorRecord*>(buffer.records + buffer.selectorOffset);
    BehaviorSaveRegistry* registry = CombatBehaviorController_pCurrentThread;
    if (registry->mode != 1)
        return CombatBehaviorThread_Ascend_void(registry);

    CombatBehaviorThread_SetFailed(registry, false);
    return CombatBehaviorFallbackSelector_NextChildSelector_Enter(record);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChargingMovement_3

// @f4 0x14087f220
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Update {
void CombatBehaviorAOEAttack_Update(unsigned char* apData);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Update(void* apUnused, unsigned char** appBase)
{
	CombatBehaviorAOEAttack_Update(*appBase + *(unsigned int*)((unsigned char*)appBase + 0x120));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Update

// @f4 0x14087f230
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Update {
void CombatBehaviorAdvance_Update(unsigned char* apData);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Update(void* apUnused, unsigned char** appBase)
{
	CombatBehaviorAdvance_Update(*appBase + *(unsigned int*)((unsigned char*)appBase + 0x120));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Update

// @f4 0x14087f240
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Update {
void CombatBehaviorAnimate_Update(unsigned char* apData);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Update(void* apUnused, unsigned char** appBase)
{
	CombatBehaviorAnimate_Update(*appBase + *(unsigned int*)((unsigned char*)appBase + 0x120));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Update

// @f4 0x14087f250
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBackoff_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Update(BehaviorThread* thread)
{
    CombatBehaviorBackoff_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Update

// @f4 0x14087f260
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Update {
void CombatBehaviorChargePast_Update(unsigned char* apData);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Update(void* apUnused, unsigned char** appBase)
{
	CombatBehaviorChargePast_Update(*appBase + *(unsigned int*)((unsigned char*)appBase + 0x120));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Update

// @f4 0x14087f270
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCircle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Update(BehaviorThread* thread)
{
    CombatBehaviorCircle_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Update

// @f4 0x14087f280
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFallback_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Update(BehaviorThread* thread)
{
    CombatBehaviorFallback_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Update

// @f4 0x14087f290
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFlipDynamicObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Update(BehaviorThread* thread)
{
    CombatBehaviorFlipDynamicObject_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Update

// @f4 0x14087f2a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Update {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Update()
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Update

// @f4 0x14087f2d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorIdle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Update(BehaviorThread* thread)
{
    CombatBehaviorIdle_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Update

// @f4 0x14087f2e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorRepeat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Update(BehaviorThread* thread)
{
    CombatBehaviorRepeat_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Update

// @f4 0x14087f2f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAdvance_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Update(BehaviorThread* thread)
{
    CombatBehaviorAdvance_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Update

// @f4 0x14087f300
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSequence_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Update(BehaviorThread* thread)
{
    CombatBehaviorSequence_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Update

// @f4 0x14087f310
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Update {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Update()
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Update

// @f4 0x14087f340
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSideswipe_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Update(BehaviorThread* thread)
{
    CombatBehaviorSideswipe_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Update

// @f4 0x14087f350
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSprintAway_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Update(BehaviorThread* thread)
{
    CombatBehaviorSprintAway_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Update

// @f4 0x14087f360
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSurround_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Update(BehaviorThread* thread)
{
    CombatBehaviorSurround_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Update

// @f4 0x14087f370
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWithdraw_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Update(BehaviorThread* thread)
{
    CombatBehaviorWithdraw_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Update

// @f4 0x14087f380
namespace ns_CombatSharedPathT_CombatCoveredPath_Update {
uint64_t CombatCoveredPath_Update(uint64_t);
uint64_t CombatPath_SetLastState(uint64_t, uint32_t);
uint64_t CombatSharedPathT_CombatCoveredPath_UpdateQueuedPath(uint64_t);
uint64_t CombatPath_SetState(uint64_t, uint32_t);
uint64_t CombatSharedPathT_CombatCoveredPath_UpdatePartnerSearch(uint64_t);
uint64_t CombatSharedPathT_CombatCoveredPath_UpdatePartner(uint64_t);
uint64_t CombatSharedPathT_CombatCoveredPath_UpdatePath(uint64_t);

void CombatSharedPathT_CombatCoveredPath_Update(uint64_t arg1)
{
    const uint32_t value91 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value91) - 0x4) <= 2)) {
        CombatPath_SetLastState(arg1, value91);
        const uint32_t value301 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb8);
        if (!(value301 != 2)) {
            CombatSharedPathT_CombatCoveredPath_UpdatePath(arg1);
        } else {
            if (!(((value301 + 0xfffffff9u) & 0xfffffffdu) == 0)) {
                const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
                if (!(value641 == 0)) {
                    CombatSharedPathT_CombatCoveredPath_UpdatePartner(arg1);
                } else {
                    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1 + 0x78);
                    if (!(value841 == 0)) {
                        CombatSharedPathT_CombatCoveredPath_UpdatePartnerSearch(arg1);
                    } else {
                        CombatPath_SetState(arg1, 6);
                        *reinterpret_cast<uint32_t*>(arg1 + 0xb8) = 6;
                    }
                }
            } else {
                CombatSharedPathT_CombatCoveredPath_UpdateQueuedPath(arg1);
            }
        }
    } else {
        if (!(value91 != 4)) {
            CombatCoveredPath_Update(arg1);
        }
    }
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_Update

// @f4 0x14087f430
namespace ns_CombatSharedPathT_CombatPath_Update {
struct PathSegment;

struct SharedCombatPath
{
    void* virtualFunctions;
    uint64_t unknown08;
    uint32_t unknown10;
    uint32_t state;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    PathSegment* firstSegment;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    PathSegment* nextSegment;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint32_t phase;
};

void CombatPath_SetLastState(SharedCombatPath* path, uint32_t state);
void CombatPath_SetState(SharedCombatPath* path, uint32_t state);
void CombatSharedPathT_CombatPath_UpdatePath(SharedCombatPath* path);
void CombatSharedPathT_CombatPath_UpdateQueuedPath(SharedCombatPath* path);
void CombatSharedPathT_CombatPath_UpdatePartner(SharedCombatPath* path);
void CombatSharedPathT_CombatPath_UpdatePartnerSearch(SharedCombatPath* path);
void CombatPath_Update(SharedCombatPath* path);

void CombatSharedPathT_CombatPath_Update(SharedCombatPath* path)
{
    uint32_t state = path->state;
    // Advance the path only outside states 4 through 6.
    if (state - 4 > 2)
    {
        CombatPath_SetLastState(path, state);
        if (path->phase == 2)
        {
            return CombatSharedPathT_CombatPath_UpdatePath(path);
        }
        if (path->phase == 7 || path->phase == 9)
        {
            return CombatSharedPathT_CombatPath_UpdateQueuedPath(path);
        }
        if (path->nextSegment)
        {
            return CombatSharedPathT_CombatPath_UpdatePartner(path);
        }
        if (path->firstSegment)
        {
            return CombatSharedPathT_CombatPath_UpdatePartnerSearch(path);
        }
        CombatPath_SetState(path, 6);
        path->phase = 6;
    }
    else if (state == 4)
    {
        return CombatPath_Update(path);
    }
}
}   // namespace ns_CombatSharedPathT_CombatPath_Update

// @f4 0x14087f540
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorChargingMovement {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorContextChargingMovement_Update(void* argument);  // the call made with the state installed

// src: reasoned name (one instance of a template; the first parameter is unused). Installs the given state object
// for this thread, calls 0x1408467a0 with the argument and puts the previous state back.
void CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorChargingMovement(void* owner, ThreadState* state, void* argument)
{
    ThreadState* saved = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = state;
    CombatBehaviorContextChargingMovement_Update(argument);
    CombatBehaviorController_pCurrentThread = saved;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorChargingMovement

// @f4 0x14087f590
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatBehaviorChargingMovement(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement

// @f4 0x14087f5e0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_2 {
struct Object
{
    uint8_t unknown000[0x14];
    uint32_t state;
    uint8_t unknown018[0x20];
    uint8_t flags;
};

void CombatPath_Restart(Object* object);
void CombatPath_SetState(Object* object, int value);

void CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_2(Object* object)
{
    int value;
    if (object->state == 2 && (object->flags & 1))
        value = 2;
    else
        value = 0;

    switch (value)
    {
    case 1:
        CombatPath_SetState(object, 6);
        return;
    case 2:
        CombatPath_Restart(object);
        return;
    default:
        return;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_2

// @f4 0x14087f610
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_3 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

void CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_3(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown098, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_3

// @f4 0x14087f660
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_4 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_4(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_4

// @f4 0x14087f690
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_5 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_5(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_5

// @f4 0x14087f6e0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_6 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_6(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_6

// @f4 0x14087f710
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_7 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_7(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_7

// @f4 0x14087f760
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_8 {
class CombatPathWithdraw
{
public:
    const void* const* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;

    int GetResult() const
    {
        if (state == 2 && (flags & 1))
            return 2;
        return 0;
    }

    void CombatPath_Restart();
    void CombatPath_SetState(int status);
    void CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_8();
};

// Finishes or fails the path request depending on the search result.
void CombatPathWithdraw::CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_8()
{
    switch (GetResult())
    {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorChargingMovement_8

// @f4 0x140881f10
namespace ns_CombatBehaviorChildSelector_ConditionalChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool ConditionalChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_ConditionalChildSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!ConditionalChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorChildSelector_ConditionalChildSelector_Validate

// @f4 0x140881f60
namespace ns_CombatBehaviorChildSelector_RandomChanceChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool RandomChanceChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_RandomChanceChildSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!RandomChanceChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorChildSelector_RandomChanceChildSelector_Validate

// @f4 0x140881fa0
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool ConditionalChildSelector_Validate(void* apThis);

bool CombatBehaviorDynamicSelector_ConditionalChildSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!ConditionalChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Validate

// @f4 0x140881ff0
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement

// @f4 0x140882000
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_2 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_2(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_2(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_2

// @f4 0x140882010
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_3 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_3(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_3(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_3

// @f4 0x140882020
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_4 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_4(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_4(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorChargingMovement_4

// @f4 0x140882030
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorChargingMovement {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorChargingMovement(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorChargingMovement(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorChargingMovement

// @f4 0x140882040
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement {
// CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement: a filter's test of an object: true when both CombatBehaviorNode_Validate and RandomChanceChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool RandomChanceChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!RandomChanceChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement

// @f4 0x140882080
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_2 {
// CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_2: a filter's test of an object: true when both CombatBehaviorNode_Validate and ConditionalChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool ConditionalChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_2(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_2(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!ConditionalChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_2

// @f4 0x1408820c0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_3 {
extern void CombatBehaviorNode_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_3(void*, void* value)
{
    CombatBehaviorNode_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_3

// @f4 0x1408820d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Validate

// @f4 0x1408820e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Validate

// @f4 0x1408820f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Validate

// @f4 0x140882100
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Validate

// @f4 0x140882110
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Validate

// @f4 0x140882120
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Validate

// @f4 0x140882130
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Validate

// @f4 0x140882140
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_4 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_4(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_4

// @f4 0x140882150
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Validate

// @f4 0x140882160
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Validate

// @f4 0x140882170
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Validate {
extern void CombatBehaviorBranch_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Validate(void*, void* value)
{
    CombatBehaviorBranch_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Validate

// @f4 0x140882180
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Validate

// @f4 0x140882190
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Validate {
extern void CombatBehaviorNode_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Validate(void*, void* value)
{
    CombatBehaviorNode_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Validate

// @f4 0x1408821a0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_5 {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_5(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChargingMovement_5

// @f4 0x1408821b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Validate

// @f4 0x1408821c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Validate

// @f4 0x1408821d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Validate

// @f4 0x1408821e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Validate

// @f4 0x1408821f0
namespace ns_ChildSelectorBase_Validate {
// Always true (a trivial override).
bool ChildSelectorBase_Validate()
{
    return true;
}
}   // namespace ns_ChildSelectorBase_Validate

// @f4 0x140882200
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_begin {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_begin

// @f4 0x140882220
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_begin {
// src: reasoned name (a small string container: the high flag bit selects the inline buffer)

// A string body that keeps short contents inside the object and long ones on the heap.
struct BSSmallString {
    unsigned int flags;
    unsigned int unk04;
    union {
        const char* heapData;
        char inlineData[0x30];
    };
    unsigned int length;
};

// Hands out a pointer to the characters, or null when the string is empty.
const char** BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_begin(BSSmallString* self, const char** out)
{
    if (self->length == 0) {
        *out = nullptr;
        return out;
    }

    if ((self->flags & 0x80000000u) != 0) {
        *out = self->inlineData;
    } else {
        *out = self->heapData;
    }
    return out;
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_begin

// @f4 0x140882250
namespace ns_BSTArray_begin_CombatBehaviorChargingMovement {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x138];
    uint32_t unknown148;
};

uint64_t* BSTArray_begin_CombatBehaviorChargingMovement(Object* object, uint64_t* result)
{
    if (object->unknown148 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace ns_BSTArray_begin_CombatBehaviorChargingMovement

// @f4 0x140882280
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_begin

// @f4 0x1408822a0
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_end {
// src: reasoned name. One 0x20-byte item of the array.
struct ArrayItem20 {
    char unk[0x20];
};

// src: reasoned name. An array of 0x20-byte items: the block at +8, the count at +0x18.
struct ItemArray20 {
    char unk00[8];
    ArrayItem20* items;  // 08
    char unk10[8];
    uint32_t count;      // 18
};

// src: reasoned name. A position in the array.
struct ItemArray20Iterator {
    ArrayItem20* item;  // 00
};

// src: reasoned name (one instance of an end() template). The position past the last item (null when empty).
ItemArray20Iterator* BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_end(ItemArray20* array, ItemArray20Iterator* result)
{
    uint32_t count = array->count;
    if (!count) {
        result->item = 0;
        return result;
    }
    result->item = array->items + count;
    return result;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_end

// @f4 0x1408822d0
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_end {
struct BSTArray_end_BGSCombinedCellGeometryDB_Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint32_t size;
};

extern "C" void** BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_end(BSTArray_end_BGSCombinedCellGeometryDB_Array* self, void** out)
{
    uint32_t size = self->size;
    if (size == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(&self->data);
    } else {
        base = reinterpret_cast<uint8_t*>(self->data);
    }
    *out = base + static_cast<uint64_t>(size) * 24;
    return out;
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_end

// @f4 0x140882310
namespace ns_BSTArray_end_CombatBehaviorChargingMovement {
extern "C" void* BSTArray_end_CombatBehaviorChargingMovement(void* self, void** out)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x148);
    if (count == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* data;
    if ((*reinterpret_cast<uint32_t*>(self) & 0x80000000U) != 0) {
        data = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        data = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    uint64_t offset = static_cast<uint64_t>(count) * 0xA0;
    *out = data + offset;
    return out;
}
}   // namespace ns_BSTArray_end_CombatBehaviorChargingMovement

// @f4 0x140882350
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_end

// @f4 0x142a70ef0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement

// @f4 0x142a70f20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorChargingMovement {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorChargingMovement()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorChargingMovement

// @f4 0x142a70f30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement

// @f4 0x142a70f40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_2

// @f4 0x142a70f50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_3

// @f4 0x142a70f60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_4

// @f4 0x142a70f70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_5

// @f4 0x142a70f80
namespace ns_init_CombatEventT_CombatActorHitEvent_uiEventID_CombatBehaviorChargingMovement {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int CombatEvent_GenerateEventID_uiEventTypeCounter;
extern int CombatEventT_CombatActorHitEvent_uiEventID;

void init_CombatEventT_CombatActorHitEvent_uiEventID_CombatBehaviorChargingMovement()
{
    CombatEventT_CombatActorHitEvent_uiEventID = CombatEvent_GenerateEventID_uiEventTypeCounter++;
}
}   // namespace ns_init_CombatEventT_CombatActorHitEvent_uiEventID_CombatBehaviorChargingMovement

// @f4 0x142a70fa0
namespace ns_init_CombatEventT_CombatMeleeAttackEvent_uiEventID_CombatBehaviorChargingMovement {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatMeleeAttackEvent_uiEventID;

void init_CombatEventT_CombatMeleeAttackEvent_uiEventID_CombatBehaviorChargingMovement()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMeleeAttackEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatMeleeAttackEvent_uiEventID_CombatBehaviorChargingMovement

// @f4 0x142a70fc0
namespace ns_init_CombatEventT_CombatNonSupportContactEvent_uiEventID {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatNonSupportContactEvent_uiEventID;

void init_CombatEventT_CombatNonSupportContactEvent_uiEventID()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatNonSupportContactEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatNonSupportContactEvent_uiEventID

// @f4 0x142a70fe0
namespace ns_init_ChargingCloseMovementTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeChargingCloseMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeChargingCloseMovement ChargingCloseMovementTree;
// vtable of CombatBehaviorTreeChargingCloseMovement (src: RTTI)
extern const void* const CombatBehaviorTreeChargingCloseMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_ChargingCloseMovementTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "ChargingCloseMovement": dynamic initializer of the global CombatBehaviorTreeChargingCloseMovement
void InitCombatBehaviorTreeChargingCloseMovement()
{
    CombatBehaviorTree_ctor(&ChargingCloseMovementTree, "ChargingCloseMovement");
    ChargingCloseMovementTree.vtable = CombatBehaviorTreeChargingCloseMovement_vftable;
    atexit_atonexit(atexit_ChargingCloseMovementTree);
}
}   // namespace ns_init_ChargingCloseMovementTree

// @f4 0x142a71020
namespace ns_init_ChargingMovementTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeChargingMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeChargingMovement ChargingMovementTree;
// vtable of CombatBehaviorTreeChargingMovement (src: RTTI)
extern const void* const CombatBehaviorTreeChargingMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_ChargingMovementTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "ChargingMovement": dynamic initializer of the global CombatBehaviorTreeChargingMovement
void InitCombatBehaviorTreeChargingMovement()
{
    CombatBehaviorTree_ctor(&ChargingMovementTree, "ChargingMovement");
    ChargingMovementTree.vtable = CombatBehaviorTreeChargingMovement_vftable;
    atexit_atonexit(atexit_ChargingMovementTree);
}
}   // namespace ns_init_ChargingMovementTree

// @f4 0x142a71060
namespace ns_init_DEG_15_CombatBehaviorChargingMovement {
extern float DEG_1_CombatBehaviorChargingMovement;
extern float real_41700000;
extern float DEG_15_CombatBehaviorChargingMovement;

void init_DEG_15_CombatBehaviorChargingMovement()
{
	DEG_15_CombatBehaviorChargingMovement = real_41700000 * DEG_1_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_DEG_15_CombatBehaviorChargingMovement

// @f4 0x142a71080
namespace ns_init_DEG_180_CombatBehaviorChargingMovement {
extern float DEG_1_CombatBehaviorChargingMovement;
extern float real_43340000;
extern float DEG_180_CombatBehaviorChargingMovement;

void init_DEG_180_CombatBehaviorChargingMovement()
{
	DEG_180_CombatBehaviorChargingMovement = real_43340000 * DEG_1_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_DEG_180_CombatBehaviorChargingMovement

// @f4 0x142a710a0
namespace ns_init_DEG_1_CombatBehaviorChargingMovement {
extern float DEG_TO_RAD_CombatBehaviorChargingMovement;
extern float DEG_1_CombatBehaviorChargingMovement;

void init_DEG_1_CombatBehaviorChargingMovement()
{
    DEG_1_CombatBehaviorChargingMovement = DEG_TO_RAD_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_DEG_1_CombatBehaviorChargingMovement

// @f4 0x142a710c0
namespace ns_init_DEG_360_CombatBehaviorChargingMovement {
extern float DEG_1_CombatBehaviorChargingMovement;
extern float real_43b40000;
extern float DEG_360_CombatBehaviorChargingMovement;

void init_DEG_360_CombatBehaviorChargingMovement()
{
	DEG_360_CombatBehaviorChargingMovement = real_43b40000 * DEG_1_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_DEG_360_CombatBehaviorChargingMovement

// @f4 0x142a710e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorChargingMovement {
extern unsigned char EmptyIdentifierSC_CombatBehaviorChargingMovement[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorChargingMovement()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatBehaviorChargingMovement, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorChargingMovement

// @f4 0x142a710f0
namespace ns_init_InitialFlourishBlackboardFlag {
extern unsigned char InitialFlourishBlackboardFlag[];
void CombatBlackboardFlag_ctor(void*, const char*, int);
void atexit_atonexit(void (*)());
void atexit_InitialFlourishBlackboardFlag();

void init_InitialFlourishBlackboardFlag()
{
    CombatBlackboardFlag_ctor(InitialFlourishBlackboardFlag, "InitialFlourish", 2);
    atexit_atonexit(atexit_InitialFlourishBlackboardFlag);
}
}   // namespace ns_init_InitialFlourishBlackboardFlag

// @f4 0x142a71120
namespace ns_init_autoRegisterCombatPathCharge {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorChargingMovement(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatBehaviorChargingMovement(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorChargingMovement(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathCharge();

extern StaticSlot autoRegisterCombatPathCharge;
extern StaticSlot autoRegisterCombatPathCharge_at_8;
extern StaticSlot autoRegisterCombatPathCharge_at_10;
extern StaticSlot autoRegisterCombatPathCharge_at_18;
extern StaticSlot autoRegisterCombatPathCharge_at_20;
extern StaticSlot autoRegisterCombatPathCharge_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_2;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_3;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_4;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_5;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_6;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathCharge() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorChargingMovement(&autoRegisterCombatPathCharge, CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement());
    AutoRegisterPathBuilderFactory_ctor_CombatBehaviorChargingMovement(&autoRegisterCombatPathCharge_at_8, CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorChargingMovement(&autoRegisterCombatPathCharge_at_10);
    autoRegisterCombatPathCharge.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable;
    autoRegisterCombatPathCharge_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_2;
    autoRegisterCombatPathCharge_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_3;
    autoRegisterCombatPathCharge_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_4;
    autoRegisterCombatPathCharge_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_5;
    autoRegisterCombatPathCharge_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_6;
    atexit_atonexit(atexit_autoRegisterCombatPathCharge);
}
}   // namespace ns_init_autoRegisterCombatPathCharge

// @f4 0x142a711c0
namespace ns_init_autoRegisterCombatPathingGoalPolicyWithdraw {
struct RegistrationSlot
{
    const void* dispatch;
};

extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw;
extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw_at_8;
extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw_at_10;
extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw_at_18;
extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw_at_20;
extern RegistrationSlot autoRegisterCombatPathingGoalPolicyWithdraw_at_28;

extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_7[];
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_8[];
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_9[];
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_10[];
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_11[];
extern const void* AutoRegisterCombatPathingRequestGeneric_vftable_12[];

uint32_t CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorChargingMovement_2(RegistrationSlot* slot, uint32_t requestType);
void AutoRegisterPathBuilderFactory_ctor_CombatBehaviorChargingMovement_2(RegistrationSlot* slot, uint32_t requestType);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorChargingMovement_2(RegistrationSlot* slot);
void atexit_autoRegisterCombatPathingGoalPolicyWithdraw();
int atexit_atonexit(void (*cleanup)());

int init_autoRegisterCombatPathingGoalPolicyWithdraw()
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatBehaviorChargingMovement_2(&autoRegisterCombatPathingGoalPolicyWithdraw, CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2());
    AutoRegisterPathBuilderFactory_ctor_CombatBehaviorChargingMovement_2(&autoRegisterCombatPathingGoalPolicyWithdraw_at_8, CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatBehaviorChargingMovement_2(&autoRegisterCombatPathingGoalPolicyWithdraw_at_10);
    autoRegisterCombatPathingGoalPolicyWithdraw.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_7;
    autoRegisterCombatPathingGoalPolicyWithdraw_at_8.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_8;
    autoRegisterCombatPathingGoalPolicyWithdraw_at_10.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_9;
    autoRegisterCombatPathingGoalPolicyWithdraw_at_18.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_10;
    autoRegisterCombatPathingGoalPolicyWithdraw_at_20.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_11;
    autoRegisterCombatPathingGoalPolicyWithdraw_at_28.dispatch = AutoRegisterCombatPathingRequestGeneric_vftable_12;
    return atexit_atonexit(atexit_autoRegisterCombatPathingGoalPolicyWithdraw);
}
}   // namespace ns_init_autoRegisterCombatPathingGoalPolicyWithdraw

// @f4 0x142a71260
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorChargingMovement {
extern float fHk2BSScaleSC_CombatBehaviorChargingMovement;
extern float fBS2HkScaleSC_CombatBehaviorChargingMovement;

float init_bhkConvert_fBS2HkScaleSC_CombatBehaviorChargingMovement()
{
    fBS2HkScaleSC_CombatBehaviorChargingMovement = 1.0f / fHk2BSScaleSC_CombatBehaviorChargingMovement;
    return 1.0f / fHk2BSScaleSC_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorChargingMovement

// @f4 0x142a71280
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorChargingMovement {
extern float DEG_15_CombatBehaviorChargingMovement;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorChargingMovement;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorChargingMovement()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorChargingMovement = DEG_15_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorChargingMovement

// @f4 0x142a712a0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorChargingMovement {
extern float DEG_1_CombatBehaviorChargingMovement;
extern float fSmallAngleS_CombatBehaviorChargingMovement;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorChargingMovement()
{
    fSmallAngleS_CombatBehaviorChargingMovement = DEG_1_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorChargingMovement

// @f4 0x142a712c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorChargingMovement {
extern float DEG_1_CombatBehaviorChargingMovement;
extern float fSmallAngleSpeedS_CombatBehaviorChargingMovement;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorChargingMovement()
{
    fSmallAngleSpeedS_CombatBehaviorChargingMovement = DEG_1_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorChargingMovement

// @f4 0x142a712e0
namespace ns_init_registerCombatChargingSearchData {
extern unsigned char registerCombatChargingSearchData[];
void AutoRegisterCombatObject_CombatChargingSearchData_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatChargingSearchData();

void init_registerCombatChargingSearchData()
{
    AutoRegisterCombatObject_CombatChargingSearchData_ctor(registerCombatChargingSearchData);
    atexit_atonexit(atexit_registerCombatChargingSearchData);
}
}   // namespace ns_init_registerCombatChargingSearchData

// @f4 0x142a71300
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorChargingMovement {
extern float fBS2HkScaleSC_CombatBehaviorChargingMovement;
extern float vBS2HkScaleSC_CombatBehaviorChargingMovement;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorChargingMovement;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorChargingMovement;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorChargingMovement()
{
	vBS2HkScaleSC_CombatBehaviorChargingMovement = fBS2HkScaleSC_CombatBehaviorChargingMovement;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorChargingMovement = fBS2HkScaleSC_CombatBehaviorChargingMovement;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorChargingMovement = fBS2HkScaleSC_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorChargingMovement

// @f4 0x142a71330
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorChargingMovement {
extern float fHk2BSScaleSC_CombatBehaviorChargingMovement;
extern float vHk2BSScaleSC_CombatBehaviorChargingMovement;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorChargingMovement;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorChargingMovement;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorChargingMovement()
{
	vHk2BSScaleSC_CombatBehaviorChargingMovement = fHk2BSScaleSC_CombatBehaviorChargingMovement;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorChargingMovement = fHk2BSScaleSC_CombatBehaviorChargingMovement;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorChargingMovement = fHk2BSScaleSC_CombatBehaviorChargingMovement;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorChargingMovement

// @f4 0x142bc4d10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorChargingMovement

// @f4 0x142bc4d70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement

// @f4 0x142bc4d80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_2

// @f4 0x142bc4d90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_3

// @f4 0x142bc4da0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_4

// @f4 0x142bc4db0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorChargingMovement_5

// @f4 0x142bc4dc0
namespace ns_atexit_ChargingCloseMovementTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ChargingCloseMovementTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_ChargingCloseMovementTree() { CombatBehaviorTree_dtor(&ChargingCloseMovementTree); }
}   // namespace ns_atexit_ChargingCloseMovementTree

// @f4 0x142bc4dd0
namespace ns_atexit_ChargingMovementTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ChargingMovementTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_ChargingMovementTree() { CombatBehaviorTree_dtor(&ChargingMovementTree); }
}   // namespace ns_atexit_ChargingMovementTree

// @f4 0x142bc4de0
namespace ns_atexit_InitialFlourishBlackboardFlag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InitialFlourishBlackboardFlag;
void BSFixedString_dtor(void *object);

void atexit_InitialFlourishBlackboardFlag() { BSFixedString_dtor(&InitialFlourishBlackboardFlag); }
}   // namespace ns_atexit_InitialFlourishBlackboardFlag

// @f4 0x142bc4df0
namespace ns_atexit_autoRegisterCombatPathCharge {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathCharge;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathCharge()
{
    autoRegisterCombatPathCharge.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathCharge

// @f4 0x142bc4e30
namespace ns_atexit_autoRegisterCombatPathingGoalPolicyWithdraw {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingGoalPolicyWithdraw;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingGoalPolicyWithdraw()
{
    autoRegisterCombatPathingGoalPolicyWithdraw.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingGoalPolicyWithdraw

// @f4 0x142bc4e70
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorChargingMovement {
// A hash map that keeps its entries in the object itself.
struct StaticHashMap;
void BSTScatterTableBase_dtor_CombatBehaviorChargingMovement(StaticHashMap* map);
extern StaticHashMap instance_at_8_CombatBehaviorChargingMovement;

// Exit-time destructor of a global hash map: calls its destructor.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorChargingMovement()
{
    BSTScatterTableBase_dtor_CombatBehaviorChargingMovement(&instance_at_8_CombatBehaviorChargingMovement);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorChargingMovement

// @f4 0x142bc4e80
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorChargingMovement_2 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_19;
void BSTArray_DestructItems_CombatBehaviorChargingMovement_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorChargingMovement_2()
{
    if (BSTSingletonImplicit_instance_19.heap.data) {
        BSTArray_DestructItems_CombatBehaviorChargingMovement_2(&BSTSingletonImplicit_instance_19, 0, BSTSingletonImplicit_instance_19.base.size);
        BSTSingletonImplicit_instance_19.heap.Deallocate();
        BSTSingletonImplicit_instance_19.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_19.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_19.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorChargingMovement_2

// @f4 0x142bc4ee0
namespace ns_atexit_registerCombatChargingSearchData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatChargingSearchData;

void atexit_registerCombatChargingSearchData()
{
    registerCombatChargingSearchData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatChargingSearchData

// @f4 0x142bc4ef0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_4;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_4); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement

// @f4 0x142bc4f00
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_3;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_2() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_3); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_2

// @f4 0x142bc4f10
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_2;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_3() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_2); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_3

// @f4 0x142bc4f20
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_4() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_4

// @f4 0x142bc4f30
namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeExecuteFunction_type_2;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement() { BSFixedString_dtor(&CombatBehaviorTreeNodeExecuteFunction_type_2); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement

// @f4 0x142bc4f40
namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeExecuteFunction_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeExecuteFunction_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement_2

// @f4 0x142bc4f50
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_14;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_14); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement

// @f4 0x142bc4f60
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_10;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_10); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_2

// @f4 0x142bc4f70
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_3() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_3

// @f4 0x142bc4f80
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_5;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_4() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_5); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_4

// @f4 0x142bc4f90
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_5() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_5

// @f4 0x142bc4fa0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_6() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_6

// @f4 0x142bc4fb0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_7 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_7() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_7

// @f4 0x142bc4fc0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_8 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_7;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_8() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_7); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_8

// @f4 0x142bc4fd0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_9 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_9() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_9

// @f4 0x142bc4fe0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_15;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_10() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_15); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_10

// @f4 0x142bc4ff0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_11 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_4;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_11() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_4); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_11

// @f4 0x142bc5000
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_12 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_11;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_12() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_11); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_12

// @f4 0x142bc5010
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_13 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_13() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_13

// @f4 0x142bc5020
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_14 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_14() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_14

// @f4 0x142bc5030
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_15 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_13;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_15() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_13); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_15

// @f4 0x142bc5040
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_16 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_2;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_16() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_2); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_16

// @f4 0x142bc5050
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_17 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_3;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_17() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_3); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_17

// @f4 0x142bc5060
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_18 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_9;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_18() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_9); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_18

// @f4 0x142bc5070
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_19 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_8;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_19() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_8); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_19

// @f4 0x142bc5080
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_12;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_20() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_12); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_20

// @f4 0x142bc5090
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_21 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_6;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_21() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_6); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_21

// @f4 0x142bc50a0
namespace ns_atexit_CombatBehaviorTreeValueNode_type_CombatBehaviorChargingMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeValueNode_unsigned_int_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeValueNode_type_CombatBehaviorChargingMovement() { BSFixedString_dtor(&CombatBehaviorTreeValueNode_unsigned_int_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeValueNode_type_CombatBehaviorChargingMovement

// @f4 0x142bc50b0
namespace ns_atexit_CombatBehaviorTreeValueNode_type_CombatBehaviorChargingMovement_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeValueNode_float_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeValueNode_type_CombatBehaviorChargingMovement_2() { BSFixedString_dtor(&CombatBehaviorTreeValueNode_float_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeValueNode_type_CombatBehaviorChargingMovement_2

// @f4 0x142bc50c0
namespace ns_atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeCreateContextNodeBase_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type() { BSFixedString_dtor(&CombatBehaviorTreeCreateContextNodeBase_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type
