// Functions of bsgraphics/win32/BSGraphicsRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141d21070
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd {
// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (tries to reserve a slot; when the ring is full returns false, else stores the item and advances the publish cursor over filled slots)
bool TryPushPointer(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0)
            return false;
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published)
            break;
        published = ring->publishIndex;
    }
    return true;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd

// @f4 0x141d21120
namespace ns_BSCriticalSection_TryLock {
bool BSCriticalSection_TryLock(CRITICAL_SECTION* section)
{
    return TryEnterCriticalSection(section) != 0;
}
}   // namespace ns_BSCriticalSection_TryLock

// @f4 0x141d21160
namespace ns_BSTObjectArena_begin_void_BSGraphicsRenderer {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_void_BSGraphicsRenderer() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_void_BSGraphicsRenderer() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_begin_void_BSGraphicsRenderer
