// Functions of bssystem/FileFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141b4ec90
namespace ns_FileFinder_ctor {
// The singleton being built: two base subobjects.  src: reasoned name
struct SingletonObject {
    uint8_t m_pad00[0x10];      // 0x00
    uint8_t m_kSecond[0x08];    // 0x10
};

// The thread-local allocation tag the singleton construction switches.
// src: reasoned name (.tls 0x9c0)
extern "C" __declspec(thread) int32_t etMemContextS_2;

// The singleton and the flag published with it.  src: reasoned name
extern "C" void* FileFinder_pFinder;
extern "C" bool FileFinder_bUseDDXTextures;

// Initialises the two base subobjects.  src: traced callee
extern "C" void BSTArrayHeapAllocator_ctor(void* object);
extern "C" void BSTArrayBase_ctor(void* object);

// Registers a teardown function.  src: traced callee
extern "C" void NiFile_SetFileCreateFunc(void* function);
extern "C" void NiFile_SetFileAccessFunc(void* function);

// The registered teardown functions.  src: traced callee
extern "C" char FileFinder_GetFile_char_NiFile_OpenMode_u_int_address[];
extern "C" char FileFinder_AccessFile[];

// Builds the singleton, registers its teardown and publishes the flag.
// src: reasoned name
void* FileFinder_ctor(void* self, void* unused1, void* unused2, bool flag)
{
    SingletonObject* object = (SingletonObject*)self;
    BSTArrayHeapAllocator_ctor(object);
    BSTArrayBase_ctor(object->m_kSecond);

    int32_t savedTag = etMemContextS_2;
    etMemContextS_2 = 9;

    if (FileFinder_pFinder == NULL)
        FileFinder_pFinder = self;

    NiFile_SetFileCreateFunc(FileFinder_GetFile_char_NiFile_OpenMode_u_int_address);
    NiFile_SetFileAccessFunc(FileFinder_AccessFile);
    FileFinder_bUseDDXTextures = flag;

    etMemContextS_2 = savedTag;
    return self;
}
}   // namespace ns_FileFinder_ctor

// @f4 0x141b4ef00
namespace ns_FileFinder_GetFile_char_NiFile_OpenMode_u_int {
void FileFinder_GetFile_char_NiFile_OpenMode_u_int_u_int(void*, void*, void*, int);

void FileFinder_GetFile_char_NiFile_OpenMode_u_int(void* apArg1, void* apArg2, void* apArg3)
{
    FileFinder_GetFile_char_NiFile_OpenMode_u_int_u_int(apArg1, apArg2, apArg3, 0xffff);
}
}   // namespace ns_FileFinder_GetFile_char_NiFile_OpenMode_u_int

// @f4 0x141b50000
namespace ns_BSSimpleList_char_RemoveAll_FileFinder {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_char_scalar_deleting_dtor_FileFinder(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_char_RemoveAll_FileFinder(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            BSSimpleList_char_scalar_deleting_dtor_FileFinder(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace ns_BSSimpleList_char_RemoveAll_FileFinder

// @f4 0x141b50090
namespace ns_BSTArray_char_BSTArrayHeapAllocator_RemoveFast_FileFinder {
// Removes count items from index on in an array of pointers without keeping the order: the gap is filled from
// the end of the array.


class Item;

// A BSTArray of item pointers; a private stand-in until include/ has the BSTArray template.
class ItemArray
{
public:
    void BSTArray_char_BSTArrayHeapAllocator_RemoveFast_FileFinder(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

void ItemArray::BSTArray_char_BSTArrayHeapAllocator_RemoveFast_FileFinder(uint32_t index, uint32_t count)
{
    uint32_t after = items.size - index - count;
    uint32_t moved = after < count ? after : count;
    items.MoveItems(allocator.data, index, items.size - moved, moved, sizeof(Item*));
    items.size -= count;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_RemoveFast_FileFinder

// @f4 0x141b500f0
namespace ns_BSSimpleList_char_RemoveHead_FileFinder {
extern "C" void BSSimpleList_char_dtor_FileFinder(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
};

struct List {
    Node* head;
    Node* tail;
};

extern "C" void BSSimpleList_char_RemoveHead_FileFinder(List* self, void (*callback)(void*, void*), void* arg)
{
    Node* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (callback != nullptr) {
            callback(node, arg);
            return;
        }
        BSSimpleList_char_dtor_FileFinder(node);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace ns_BSSimpleList_char_RemoveHead_FileFinder

// @f4 0x141b50170
namespace ns_FileFinder_RemovePath {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct PointerArray
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    void FileFinder_RemovePath(uint32_t index);
};

// Frees the element's memory and removes it from the array, keeping the order.
void PointerArray::FileFinder_RemovePath(uint32_t index)
{
    void* memory = data[index];
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    uint32_t size = base.size;
    uint32_t count = 1;
    uint32_t remaining = size - index - 1;
    if (remaining < count)
        count = remaining;
    base.MoveItems(data, index, size - count, count, sizeof(void*));
    --base.size;
}
}   // namespace ns_FileFinder_RemovePath
