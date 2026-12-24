// Functions of Havok/cloth/cloth/simcloth/hclSimClothInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141dda810
namespace ns_hclSimClothInstance_createCurrentPositionsPlug {
// Havok cloth setup: allocates a 0x110-byte buffer set from the thread block allocator,
// points its buffers at the source data and resets its two transforms to identity.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class BlockAllocator {
public:
    virtual ~BlockAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* p, int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    BlockAllocator* allocator;  // +0x58
};

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;

struct Matrix4 {
    __m128 col0;
    __m128 col1;
    __m128 col2;
    __m128 col3;
};

struct ClothSetup {
    uint8_t unk00[0x58];
    void* triangles;        // +0x58
    int32_t indexCount;     // +0x60
    uint8_t unk64[0xe8];
    bool hasNormals;        // +0x14c
};

struct ClothSource {
    uint8_t unk00[0x10];
    ClothSetup* setup;      // +0x10
    void* positions;        // +0x18
    int32_t stride;         // +0x20
    uint8_t unk24[0x14];
    void* normals;          // +0x38
};

struct ClothBuffers {
    uint8_t unk00[0x10];
    void* positions;        // +0x10
    int32_t positionStride; // +0x18
    uint8_t positionType;   // +0x1c
    int32_t positionFlag;   // +0x20
    void* triangles;        // +0x28
    int32_t triangleCount;  // +0x30
    uint8_t triangleType;   // +0x34
    uint8_t triangleFlags;  // +0x35
    void* normals;          // +0x38
    int32_t normalStride;   // +0x40
    uint8_t normalType;     // +0x44
    int32_t normalFlag;     // +0x48
    uint8_t unk4c[0x34];
    Matrix4 transform0;     // +0x80
    Matrix4 transform1;     // +0xc0
};

ClothBuffers* hclBuffer_ctor(void* mem);

ClothBuffers* hclSimClothInstance_createCurrentPositionsPlug(ClothSource* src)
{
    ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = tm->allocator->BlockAlloc(0x110);
    ClothBuffers* b = mem ? hclBuffer_ctor(mem) : 0;
    b->positions = src->positions;
    b->positionStride = src->stride;
    b->positionType = 0x10;
    b->positionFlag = 1;
    if (src->setup->hasNormals) {
        b->normals = src->normals;
        b->normalStride = src->stride;
        b->normalType = 0x10;
        b->normalFlag = 1;
    } else {
        b->normals = 0;
        b->normalStride = 0;
        b->normalType = 0;
    }
    if (src->setup->indexCount > 0) {
        b->triangles = src->setup->triangles;
        b->triangleCount = src->setup->indexCount / 3;
        b->triangleType = 6;
        b->triangleFlags = 1;
    } else {
        b->triangles = 0;
        b->triangleCount = 0;
        b->triangleType = 0;
        b->triangleFlags = 0;
    }
    b->transform0.col0 = g_vectorfConstants_29_m128_f32_0;
    b->transform0.col1 = g_vectorfConstants_30_m128_f32_0;
    b->transform0.col2 = g_vectorfConstants_31_m128_f32_0;
    b->transform0.col3 = g_vectorfConstants_32_m128_f32_0;
    b->transform1.col0 = g_vectorfConstants_29_m128_f32_0;
    b->transform1.col1 = g_vectorfConstants_30_m128_f32_0;
    b->transform1.col2 = g_vectorfConstants_31_m128_f32_0;
    b->transform1.col3 = g_vectorfConstants_32_m128_f32_0;
    return b;
}
}   // namespace ns_hclSimClothInstance_createCurrentPositionsPlug

// @f4 0x141dda970
namespace ns_hclSimClothInstance_createPreviousPositionsPlug {
char* hclSimClothInstance_createCurrentPositionsPlug(void* object);

// Creates the object's entry with hclSimClothInstance_createCurrentPositionsPlug and initialises it: the owner pointer (from +0x28) and cleared state;
// returns the entry.
char* hclSimClothInstance_createPreviousPositionsPlug(char* object)
{
    char* entry = hclSimClothInstance_createCurrentPositionsPlug(object);
    *reinterpret_cast<void**>(entry + 0x10) = *reinterpret_cast<void**>(object + 0x28);
    *reinterpret_cast<void**>(entry + 0x38) = 0;
    *reinterpret_cast<uint32_t*>(entry + 0x40) = 0;
    entry[0x44] = 0;
    return entry;
}
}   // namespace ns_hclSimClothInstance_createPreviousPositionsPlug

// @f4 0x141dda9a0
namespace ns_hclSimClothInstance_addAction {
struct ArrayAllocator;
struct ReferencedObject;

struct ReferencedObject
{
    void* vtable;

    union ReferenceState
    {
        long word;
        struct
        {
            uint32_t references : 16;
            uint32_t ownership : 16;
        };
    } state;

    void AddReference()
    {
        if (state.ownership == 0)
            return;

        long expected;
        long desired;
        do
        {
            expected = state.word;
            desired = (expected & ~0xffff) | ((expected + 1) & 0xffff);
        } while (_InterlockedCompareExchange(&state.word, desired, expected) != expected);
    }
};
struct ObjectArray;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(ArrayAllocator* allocator, ObjectArray* array, int32_t elementSize);

struct ObjectArray
{
    ReferencedObject** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Append(ReferencedObject* object)
    {
        if (count == (capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(ReferencedObject*));
        }
        entries[count] = object;
        ++count;
    }
};

struct Container
{
    uint8_t reserved[0x110];
    ObjectArray objects;

    void hclSimClothInstance_addAction(ReferencedObject* object);
};

// Takes a reference to the object and appends it to the container's object array.
void Container::hclSimClothInstance_addAction(ReferencedObject* object)
{
    object->AddReference();
    objects.Append(object);
}
}   // namespace ns_hclSimClothInstance_addAction

// @f4 0x141ddaad0
namespace ns_hclSimClothInstance_updateParticlesAabb {
// One timer mark in a thread's monitor stream.
struct hkMonitorTimerCommand
{
    const char* m_commandAndMonitor;
    hkUint32 m_time0;

    void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
};

// The per-thread stream the profiling marks are written to.
struct hkMonitorStreamData
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    char* getEnd() const { return m_end; }
    void setEnd(char* apEnd) { m_end = apEnd; }

    void mark(const char* apCommandAndMonitor)
    {
        if (memoryAvailable())
        {
            hkMonitorTimerCommand* pCommand = reinterpret_cast<hkMonitorTimerCommand*>(getEnd());
            pCommand->m_commandAndMonitor = apCommandAndMonitor;
            pCommand->setTime();
            setEnd(reinterpret_cast<char*>(pCommand + 1));
        }
    }
};

extern hkThreadLocalData<hkMonitorStreamData*> hkMonitorStream_m_instance; // the calling thread's monitor stream
extern const char string_92[];                             // the timer end command

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject
{
public:
    void updateParticlesAabb();

    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
    hkArray<hkVector4f> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
};

// src: PC_PDB_2019 0x141ddaad0
void hclSimClothInstance::updateParticlesAabb()
{
    hkMonitorStreamData& rStream = *hkMonitorStream_m_instance.getData();
    rStream.mark("TtUpdate Particles AABB");

    hkAabb aabb;
    aabb.setEmpty();
    const int numParticles = m_particlePositions.getSize();
    const hkVector4f* position = m_particlePositions.begin();
    for (int i = 0; i < numParticles; ++i, ++position)
    {
        aabb.includePoint(*position);
    }
    m_particlesAabb = aabb;

    rStream.mark(string_92);
}
}   // namespace ns_hclSimClothInstance_updateParticlesAabb

// @f4 0x141ddaf30
namespace ns_hclSimClothInstance_getSimulationInfo {
// Returns the object's override at +0x1D8, or else the part at +0x10 of the object its +0x10 points to.
char* hclSimClothInstance_getSimulationInfo(const char* object)
{
    char* found = *reinterpret_cast<char* const*>(object + 0x1D8);
    if (!found) {
        found = *reinterpret_cast<char* const*>(object + 0x10) + 0x10;
    }
    return found;
}
}   // namespace ns_hclSimClothInstance_getSimulationInfo
