// Functions of Umbra/Hash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <string.h>
namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428f25e0
namespace ns_Umbra_Hash_int_int_rehash {
namespace Umbra
{

class OutOfMemoryException // src: PDB 1.10.155
{
};

class MemoryAllocator // src: reasoned (Umbra::Allocator)
{
public:
    virtual ~MemoryAllocator();
    virtual void* allocate(unsigned __int64 size, unsigned int alignment);
    virtual void deallocate(void* memory);
};

// Umbra::Hash<int, int>  // src: PDB 1.10.155
class Hash
{
public:
    struct Entry
    {
        int next;          // 0x00
        unsigned int hash; // 0x04
        int value;         // 0x08
    };

    MemoryAllocator* m_allocator; // 0x00
    int* m_buckets;               // 0x08
    Entry* m_entries;             // 0x10
    int m_numUsed;                // 0x18
    int m_numSlots;               // 0x1c

    bool rehash(unsigned __int64 size);
};

} // namespace Umbra

bool Umbra::Hash::rehash(unsigned __int64 size) // src: PDB 1.10.155
{
    if (size == 0)
    {
        size = 2 * m_numSlots;
        if (size < 4)
            size = 4;
    }

    Umbra::Hash::Entry* newEntries = 0;
    int* newBuckets = 0;
    try
    {
        Umbra::MemoryAllocator* allocator = m_allocator;
        int* memory = (int*)allocator->allocate(12 * size + 16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();
        *memory = (int)size;
        newEntries = (Umbra::Hash::Entry*)(memory + 4);

        memory = (int*)m_allocator->allocate(4 * size + 16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();
        *memory = (int)size;
        newBuckets = memory + 4;

        size_t entryBytes = 12 * size;
        memset(newEntries, 0, entryBytes);
        memset(newBuckets, 0, 4 * size);

        for (int i = 0; i < (int)size; ++i)
        {
            newEntries[i].next = -1;
            newBuckets[i] = -1;
        }

        int copied = 0;
        if (m_numSlots != 0)
        {
            for (int slot = 0; slot < m_numSlots; ++slot)
            {
                int index = m_buckets[slot];
                if (index != -1)
                {
                    unsigned int mask = (unsigned int)size - 1;
                    do
                    {
                        unsigned int hash = m_entries[index].hash;
                        unsigned int bucket = (hash + (hash >> 10) + (hash >> 20) + (hash >> 5)) & mask;
                        newEntries[copied].hash = hash;
                        newEntries[copied].value = m_entries[index].value;
                        newEntries[copied].next = newBuckets[bucket];
                        newBuckets[bucket] = copied;
                        ++copied;
                        index = m_entries[index].next;
                    } while (index != -1);
                }
            }

            if (m_buckets)
            {
                Umbra::MemoryAllocator* allocator = m_allocator;
                int* const oldBuckets = m_buckets - 4;
                allocator->deallocate(oldBuckets);
            }
            if (m_entries)
            {
                Umbra::MemoryAllocator* allocator = m_allocator;
                int* const oldEntries = (int*)m_entries - 4;
                allocator->deallocate(oldEntries);
            }
        }

        for (int i = copied; i < (int)size; ++i)
            newEntries[i].next = i + 1;
        ((Umbra::Hash::Entry*)((unsigned char*)newEntries + entryBytes))[-1].next = -1;

        m_numUsed = copied;
        m_buckets = newBuckets;
        m_entries = newEntries;
        m_numSlots = (int)size;
    }
    catch (Umbra::OutOfMemoryException)
    {
        // Q14: Keep the allocator and allocation header in separate locals as above.
        if (newBuckets)
        {
            Umbra::MemoryAllocator& allocator = *m_allocator;
            int* const& bucketHeader = newBuckets - 4;
            allocator.deallocate(bucketHeader);
        }
        if (newEntries)
        {
            Umbra::MemoryAllocator& allocator = *m_allocator;
            int* const& entryHeader = (int*)newEntries - 4;
            allocator.deallocate(entryHeader);
        }
        throw;
    }

    return true;
}
}   // namespace ns_Umbra_Hash_int_int_rehash
