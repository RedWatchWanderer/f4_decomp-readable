// Functions of game/misc/AppMemory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140d0c060
namespace ns_BSResource_EntryBucketQueue_Process_lambda_d9da564e {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_TES_3(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_d9da564e(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_TES_3(owner->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_d9da564e

// @f4 0x142a9dcb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory

// @f4 0x142a9dcc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_2

// @f4 0x142a9dcd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_3

// @f4 0x142a9dce0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_4

// @f4 0x142a9dcf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_5

// @f4 0x142a9dd00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_6

// @f4 0x142a9dd10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_7

// @f4 0x142a9dd20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_8 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_8();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_8

// @f4 0x142a9dd30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_9 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_9();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_9()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_9);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_9

// @f4 0x142a9dd40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_10 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_10();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_10()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_10);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_10

// @f4 0x142a9dd50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_11 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_11();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_11()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_11);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_11

// @f4 0x142a9dd60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_12 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_12();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_12()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_12);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppMemory_12

// @f4 0x142a9dd70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AppMemory {
extern unsigned char EmptyIdentifierSC_AppMemory[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AppMemory()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AppMemory, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AppMemory

// @f4 0x142a9dd80
namespace ns_init_bhkConvert_fBS2HkScaleSC_AppMemory {
extern float fHk2BSScaleSC_AppMemory;
extern float fBS2HkScaleSC_AppMemory;

float init_bhkConvert_fBS2HkScaleSC_AppMemory()
{
    fBS2HkScaleSC_AppMemory = 1.0f / fHk2BSScaleSC_AppMemory;
    return 1.0f / fHk2BSScaleSC_AppMemory;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AppMemory

// @f4 0x142a9dda0
namespace ns_init_bhkConvert_vBS2HkScaleSC_AppMemory {
extern float fBS2HkScaleSC_AppMemory;
extern float vBS2HkScaleSC_AppMemory;
extern float vBS2HkScaleSC_m128_f32_1_AppMemory;
extern float vBS2HkScaleSC_m128_f32_2_AppMemory;

void init_bhkConvert_vBS2HkScaleSC_AppMemory()
{
	vBS2HkScaleSC_AppMemory = fBS2HkScaleSC_AppMemory;
	vBS2HkScaleSC_m128_f32_1_AppMemory = fBS2HkScaleSC_AppMemory;
	vBS2HkScaleSC_m128_f32_2_AppMemory = fBS2HkScaleSC_AppMemory;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AppMemory

// @f4 0x142a9ddd0
namespace ns_init_bhkConvert_vHk2BSScaleSC_AppMemory {
extern float fHk2BSScaleSC_AppMemory;
extern float vHk2BSScaleSC_AppMemory;
extern float vHk2BSScaleSC_m128_f32_1_AppMemory;
extern float vHk2BSScaleSC_m128_f32_2_AppMemory;

void init_bhkConvert_vHk2BSScaleSC_AppMemory()
{
	vHk2BSScaleSC_AppMemory = fHk2BSScaleSC_AppMemory;
	vHk2BSScaleSC_m128_f32_1_AppMemory = fHk2BSScaleSC_AppMemory;
	vHk2BSScaleSC_m128_f32_2_AppMemory = fHk2BSScaleSC_AppMemory;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AppMemory

// @f4 0x142bd8b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory

// @f4 0x142bd8b30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_2

// @f4 0x142bd8b40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_3

// @f4 0x142bd8b50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_4

// @f4 0x142bd8b60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_5

// @f4 0x142bd8b70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_6

// @f4 0x142bd8b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_7

// @f4 0x142bd8b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_8

// @f4 0x142bd8ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_9 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_9()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_9

// @f4 0x142bd8bb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_10()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_10

// @f4 0x142bd8bc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_11 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_11()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_11

// @f4 0x142bd8bd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_12 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_12()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppMemory_12
