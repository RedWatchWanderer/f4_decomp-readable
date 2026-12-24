// Functions of game/misc/BGSImpactManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140d1d010
namespace ns_PlayOneShot {
struct Object
{
    char pad00[0x20];
    char member[1];             // 0x20
};

struct Subject
{
    char unknown[1];
};

struct Manager
{
    char unknown[1];
};

struct Context
{
    char unknown[1];
};

bool ImpactSoundDistanceTest(Object* object, Subject* subject);
Manager* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(Manager* manager, Subject* subject);
void BSAudioManager_GetSoundHandle(Manager* manager, Context* context, void* member, float value, int flags, void* extra);
void BSSoundHandle_SetObjectToFollow(Context* context, void* other);
void BSSoundHandle_SetPosition(Context* context, Subject* subject);
void BSSoundHandle_SetPriority(Context* context, uint8_t value);
bool BSSoundHandle_Play(Context* context);

bool PlayOneShot_BGSImpactManager(Context* context, Object* object, Subject* subject, void* other, bool restore)
{
    if (object && ImpactSoundDistanceTest(object, subject))
    {
        float value = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), subject);
        BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), context, object->member, value, 0x10, 0);
        if (other)
            BSSoundHandle_SetObjectToFollow(context, other);
        else
            BSSoundHandle_SetPosition(context, subject);
        if (restore)
            BSSoundHandle_SetPriority(context, 0xff);
        return BSSoundHandle_Play(context);
    }
    return false;
}
}   // namespace ns_PlayOneShot

// @f4 0x140d1d160
namespace ns_BSTList_RemoveAt {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Node
{
    Node* next;       // 0x00
    Node* prev;       // 0x08

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

struct Iterator
{
    Node* node;
};

struct List
{
    Iterator* BSTList_RemoveAt(Iterator* result, Iterator* position);
};

Iterator* List::BSTList_RemoveAt(Iterator* result, Iterator* position)
{
    Node* node = position->node;
    Node* next = node->next;
    node->prev->next = next;
    node->next->prev = node->prev;
    node->prev = 0;
    node->next = 0;
    delete node;
    result->node = next;
    return result;
}
}   // namespace ns_BSTList_RemoveAt

// @f4 0x140d1d1e0
namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_SetSize {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_BGSImpactManager(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BGSImpactManagerDebugDatumArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 32  /* sizeof(BGSImpactManagerDebugDatum) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 32  /* sizeof(BGSImpactManagerDebugDatum) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_BGSImpactManager(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_BGSImpactManager(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_SetSize
