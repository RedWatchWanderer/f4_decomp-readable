#pragma once
// Basic types of the Umbra library (src: PC_PDB_2019: names, methods, members of the public types).
#include <float.h>
#include <stddef.h>

namespace Umbra {
class Allocator
{
public:
    virtual ~Allocator() {}
    virtual void* allocate(size_t size, const char* info) = 0;
    virtual void deallocate(void* ptr) = 0;
};

// Hands every request on to the allocator of the game.
class UserCallbackAllocator : public Allocator
{
public:
    UserCallbackAllocator(Allocator* allocator) : m_allocator(allocator) {}
    virtual ~UserCallbackAllocator() {}
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* ptr);

private:
    Allocator* m_allocator;    // 0x8, name guessed
};

// Has one block of memory and gives it out once.
class SingleBlockAllocator : public Allocator
{
public:
    SingleBlockAllocator(void* block, size_t size) : m_block(block), m_size(size), m_used(false) {}
    virtual ~SingleBlockAllocator() {}
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* ptr);

    void* getBlock() const { return m_block; }
    size_t getBlockSize() const { return m_size; }

private:
    void* m_block;    // 0x08, names guessed
    size_t m_size;    // 0x10
    bool m_used;      // 0x18
};

// Thrown when an allocator has no memory.
class OutOfMemoryException
{
};

// Inside the library the members are x, y and z; the header that the game sees has v[3].
class Vector3
{
public:
    Vector3() {}
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A box along the axes; it begins as an empty one.
class AABB
{
public:
    AABB() : m_min(FLT_MAX, FLT_MAX, FLT_MAX), m_max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    AABB(const Vector3& mn, const Vector3& mx) : m_min(mn), m_max(mx) {}
    AABB(const AABB& other) : m_min(other.m_min), m_max(other.m_max) {}

    const Vector3& getMin() const { return m_min; }
    const Vector3& getMax() const { return m_max; }
    bool isOK() const { return m_min.x <= m_max.x && m_min.y <= m_max.y && m_min.z <= m_max.z; }
    bool contains(const AABB& other) const
    {
        return other.m_min.x >= m_min.x && m_max.x >= other.m_max.x && other.m_min.y >= m_min.y && m_max.y >= other.m_max.y &&
               other.m_min.z >= m_min.z && m_max.z >= other.m_max.z;
    }

private:
    Vector3 m_min;    // 0x0, names guessed
    Vector3 m_max;    // 0xc
};

class Tome
{
public:
    enum Status
    {
        STATUS_OK = 0,
        STATUS_UNINITIALIZED = 1,
        STATUS_CORRUPT = 2,
        STATUS_OLDER_VERSION = 3,
        STATUS_NEWER_VERSION = 4,
        STATUS_BAD_ENDIAN = 5,
        STATUS_BAD_ALIGN = 6,
        STATUS_OUT_OF_MEMORY = 7
    };

    Status getStatus() const;
};

class TomeCollection
{
public:
    enum ErrorCode
    {
        SUCCESS = 0,
        ERROR_OUT_OF_MEMORY = 1,
        ERROR_INVALID_PARAM = 2,
        ERROR_NO_MATCHING_DATA = 3,
        ERROR_CORRUPT_TOME = 4,
        ERROR_OVERLAPPING_TOMES = 5,
        ERROR_IO = 6,
        ERROR_OLDER_VERSION = 7,
        ERROR_NEWER_VERSION = 8,
        ERROR_CORRUPTED = 9,
        ERROR_UNBUILT = 10,
        ERROR_BAD_ENDIAN = 11,
        ERROR_INVALID_INPUT_TOMES = 12
    };
};
}
