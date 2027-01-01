#pragma once
// The array and the hash table of the Umbra library (src: PC_PDB_2019: names and methods; the names of the members are guessed).
#include "shared/umbra_types.h"
#include <string.h>

namespace Umbra {
// An array begins 16 bytes behind its block of memory, which begins with the number of elements.
static const int ARRAY_HEADER_SIZE = 16;    // name guessed

// Destroys the elements; the answer is the block of memory.
template <class T> void* deleteArray(T* array)
{
    char* memory = reinterpret_cast<char*>(array) - ARRAY_HEADER_SIZE;
    const int count = *reinterpret_cast<int*>(memory);
    for (int i = 0; i < count; i++)
        array[i].~T();
    return memory;
}

template <class A> void* allocThrow(A* allocator, size_t size, const char* info)
{
    void* memory = allocator->allocate(size, info);
    if (!memory)
        throw OutOfMemoryException();
    return memory;
}

Allocator* getAllocator();

// Something with an allocator.
class Base
{
public:
    Allocator* getAllocator() const { return m_allocator; }

protected:
    Base(Allocator* allocator) : m_allocator(allocator ? allocator : Umbra::getAllocator()) {}

    template <class T> T* newArray(void* memory, int count)
    {
        *static_cast<int*>(memory) = count;
        return reinterpret_cast<T*>(static_cast<char*>(memory) + ARRAY_HEADER_SIZE);
    }

private:
    Allocator* m_allocator;    // 0x0
};

template <class T> class Array : public Base
{
public:
    Array(Allocator* allocator = NULL) : Base(allocator), m_ptr(NULL), m_size(0), m_capacity(0) {}
    ~Array() { release(); }

    T* getPtr() const { return m_ptr; }
    int getSize() const { return m_size; }

private:
    void release()
    {
        if (m_ptr)
            getAllocator()->deallocate(deleteArray(m_ptr));
        m_ptr = NULL;
        m_size = 0;
        m_capacity = 0;
    }

    T* m_ptr;          // 0x08
    int m_size;        // 0x10
    int m_capacity;    // 0x14
};

template <class Key, class Value> class Hash : public Base
{
public:
    Hash(Allocator* allocator = NULL) : Base(allocator), m_heads(NULL), m_entries(NULL), m_firstFree(-1), m_numSlots(0), m_numKeys(0) {}
    ~Hash() { clear(); }

    void clear()
    {
        if (m_heads)
            getAllocator()->deallocate(deleteArray(m_heads));
        if (m_entries)
            getAllocator()->deallocate(deleteArray(m_entries));
        m_heads = NULL;
        m_entries = NULL;
        m_firstFree = -1;
        m_numSlots = 0;
        m_numKeys = 0;
    }

private:
    struct Entry
    {
        int next;    // 0x0, index of the next entry of the list or of the next free one, -1: none
        Key key;
        Value value;
    };

    static unsigned int getHashVal(const Key& key, unsigned int mask)
    {
        const unsigned int k = key;
        return (k + (k >> 10) + (k >> 20) + (k >> 5)) & mask;
    }

    bool rehash(size_t size);

    int* m_heads;        // 0x08, for each hash value the first entry, -1: none
    Entry* m_entries;    // 0x10
    int m_firstFree;     // 0x18
    int m_numSlots;      // 0x1c
    int m_numKeys;       // 0x20
};

// Makes room for size entries, a power of two; 0: twice as many as now.
template <class Key, class Value> bool Hash<Key, Value>::rehash(size_t size)
{
    if (size == 0)
    {
        size = 2 * m_numSlots;
        if (size < 4)
            size = 4;
    }

    Entry* entries = NULL;
    int* heads = NULL;
    try
    {
        entries = newArray<Entry>(allocThrow(getAllocator(), size * sizeof(Entry) + ARRAY_HEADER_SIZE, NULL), static_cast<int>(size));
        heads = newArray<int>(allocThrow(getAllocator(), size * sizeof(int) + ARRAY_HEADER_SIZE, NULL), static_cast<int>(size));
    }
    catch (OutOfMemoryException)
    {
        if (heads)
            getAllocator()->deallocate(deleteArray(heads));
        if (entries)
            getAllocator()->deallocate(deleteArray(entries));
        throw;
    }

    memset(entries, 0, size * sizeof(Entry));
    memset(heads, 0, size * sizeof(int));
    for (int i = 0; i < static_cast<int>(size); i++)
    {
        entries[i].next = -1;
        heads[i] = -1;
    }

    int numEntries = 0;
    if (m_numSlots != 0)
    {
        for (int slot = 0; slot < m_numSlots; slot++)
        {
            for (int index = m_heads[slot]; index != -1; index = m_entries[index].next)
            {
                const unsigned int hash = getHashVal(m_entries[index].key, static_cast<unsigned int>(size) - 1);
                entries[numEntries].key = m_entries[index].key;
                entries[numEntries].value = m_entries[index].value;
                entries[numEntries].next = heads[hash];
                heads[hash] = numEntries;
                numEntries++;
            }
        }
        if (m_heads)
            getAllocator()->deallocate(deleteArray(m_heads));
        if (m_entries)
            getAllocator()->deallocate(deleteArray(m_entries));
    }

    for (int i = numEntries; i < static_cast<int>(size); i++)
        entries[i].next = i + 1;
    entries[size - 1].next = -1;

    m_firstFree = numEntries;
    m_heads = heads;
    m_entries = entries;
    m_numSlots = static_cast<int>(size);
    return true;
}
}
