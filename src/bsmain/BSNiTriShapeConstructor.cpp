// Functions of bsmain/BSNiTriShapeConstructor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <type_traits>
#include "NiPoint3.h"
#include "shared/RefCounted.h"
#include "shared/NiColorA.h"
#include "types/NiNode.h"

// @f4 0x141d02e20
namespace ns_BSNiTriShapeConstructor_ctor {


class NiPoint3;
class NiColorA;
struct BSNiTriShapeConstructor {
    RefCounted *spParentNode;
    void *pVertexArray;
    void *pColorArray;
    void *pIndicesArray;
    void *unk20;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void *lock, void *state);

BSNiTriShapeConstructor *BSNiTriShapeConstructor_ctor(BSNiTriShapeConstructor *self, RefCounted *owner)
{
    self->spParentNode = owner;
    if (owner != 0)
        _InterlockedIncrement(&owner->refCount);

    self->pVertexArray = 0;
    self->pColorArray = 0;
    self->pIndicesArray = 0;
    self->unk20 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    self->pVertexArray = MemoryManager_Instance_cbuffer.Allocate(0xbfff4, 0, false);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *block = MemoryManager_Instance_cbuffer.Allocate(0xffff0, 0, false);
    if (block != 0)
    {
        int count = 0xfffe;
        uint64_t *cursor = (uint64_t *)((uint8_t *)block + 8);
        do
        {
            --count;
            cursor[-1] = 0;
            cursor[0] = 0;
            cursor += 2;
        } while (count >= 0);
    }
    else
    {
        block = 0;
    }
    self->pColorArray = block;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    self->pIndicesArray = MemoryManager_Instance_cbuffer.Allocate(0x5fffa, 0, false);

    return self;
}
}   // namespace ns_BSNiTriShapeConstructor_ctor

// @f4 0x141d03010
namespace ns_BSNiTriShapeConstructor_AddTriangles_uint {
struct NiPoint3
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct NiColorA
{
    uint32_t r;
    uint32_t g;
    uint32_t b;
    uint32_t a;
};

struct BSNiTriShapeConstructor
{
    uint64_t spParentNode;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    uint16_t* pIndicesArray;
    uint32_t uiVertexCount;
    uint32_t uiIndicesCount;
    void AddTriangles(uint32_t count, const Source* source, const NiColorA& vertex);
};

void BSNiTriShapeConstructor_Flush(BSNiTriShapeConstructor* builder);

void BSNiTriShapeConstructor::AddTriangles(uint32_t count, const Source* source, const NiColorA& vertex)
{
    if (uiVertexCount + count > 0xffff || uiIndicesCount + count > 0x2fffd)
        BSNiTriShapeConstructor_Flush(this);

    Source* destination = (Source*)&pVertexArray[uiVertexCount];
    destination->unk00 = source->unk00;
    destination->unk08 = source->unk08;
    destination->unk10 = source->unk10;
    destination->unk18 = source->unk18;
    destination->unk20 = source->unk20;

    for (uint32_t i = 0; i < count; ++i)
    {
        pColorArray[uiVertexCount + i] = vertex;
        pIndicesArray[uiIndicesCount + i] = (uint16_t)i + (uint16_t)uiVertexCount;
    }

    uiVertexCount += count;
    uiIndicesCount += count;
}
}   // namespace ns_BSNiTriShapeConstructor_AddTriangles_uint

// @f4 0x141d03100
namespace ns_BSNiTriShapeConstructor_AddTriangles_uint_ushort {
class NiPoint3;
class NiColorA;
struct BSNiTriShapeConstructor {
    uint64_t spParentNode;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    uint16_t* pIndicesArray;
    uint32_t uiVertexCount;
    uint32_t uiIndicesCount;
    void AddTriangles(uint32_t vertexCount, uint32_t indexCount, const NiPoint3* vertexData, const NiColorA* unkData, const uint16_t* indexData);
};

void BSNiTriShapeConstructor_Flush(BSNiTriShapeConstructor* self);

void BSNiTriShapeConstructor::AddTriangles(uint32_t vertexCount, uint32_t indexCount,
                   const NiPoint3* vertexData, const NiColorA* unkData, const uint16_t* indexData)
{
    if (uiVertexCount + vertexCount > 0xffff || uiIndicesCount + indexCount > 0x2fffd)
        BSNiTriShapeConstructor_Flush(this);

    memcpy((uint8_t*)pVertexArray + (uint64_t)uiVertexCount * 12, vertexData, (uint64_t)vertexCount * 12);
    memcpy((uint8_t*)pColorArray + (uint64_t)uiVertexCount * 16, unkData, (uint64_t)vertexCount * 16);
    memcpy(pIndicesArray + uiIndicesCount, indexData, (uint64_t)indexCount * 2);

    for (uint32_t i = 0; i < indexCount; i++)
        pIndicesArray[uiIndicesCount + i] += (uint16_t)uiVertexCount;

    uiVertexCount += vertexCount;
    uiIndicesCount += indexCount;
}
}   // namespace ns_BSNiTriShapeConstructor_AddTriangles_uint_ushort

// @f4 0x141d03200
namespace ns_BSNiTriShapeConstructor_AddTriangles_BSScrapArray {
// src: PC_PDB_2019 0x141d03200
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(NiPoint3 const& o) { x=o.x; y=o.y; z=o.z; return *this; }
};

template <class T>
class BSScrapArray {
    char m_pad0[8];
    T* m_pData;
    char m_pad1[8];
    unsigned int m_uiSize;
public:
    unsigned int size() const { return m_uiSize; }
    T const& operator[](unsigned int i) const { return m_pData[i]; }
};

class BSNiTriShapeConstructor {
    NiNode* spParentNode;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned short* pIndicesArray;
    unsigned int uiVertexCount;
    unsigned int uiIndicesCount;
public:
    void Flush();
    void AddTriangles(BSScrapArray<NiPoint3> const& arVertexArray,
                      BSScrapArray<NiColorA> const& arColorArray,
                      BSScrapArray<unsigned short> const& arIndicesArray);
};

void BSNiTriShapeConstructor::AddTriangles(BSScrapArray<NiPoint3> const& arVertexArray,
                                           BSScrapArray<NiColorA> const& arColorArray,
                                           BSScrapArray<unsigned short> const& arIndicesArray)
{
    if (uiVertexCount + arVertexArray.size() > 0xffff ||
        arIndicesArray.size() + uiIndicesCount > 0x2fffd)
        Flush();

    unsigned int j = 0;
    while (j < arIndicesArray.size()) {
        unsigned short idx = arIndicesArray[j] + uiVertexCount;
        pIndicesArray[uiIndicesCount++] = idx;
        ++j;
    }

    unsigned int i = 0;
    while (i < arVertexArray.size()) {
        pVertexArray[uiVertexCount] = arVertexArray[i];
        pColorArray[uiVertexCount] = arColorArray[i];
        ++uiVertexCount;
        ++i;
    }
}
}   // namespace ns_BSNiTriShapeConstructor_AddTriangles_BSScrapArray

// @f4 0x141d03310
namespace ns_BSNiTriShapeConstructor_Flush {
struct Obj1;
struct Obj2;
struct Obj3;

class NiNode;
class NiPoint3;
class NiColorA;
struct BSNiTriShapeConstructor
{
    NiNode* spParentNode;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    void* pIndicesArray;
    uint32_t uiVertexCount;
    uint32_t uiIndicesCount;
};

struct Obj1
{
    virtual void vf0();
    virtual void* vf1(int, void*, uint32_t, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, bool);
};

struct Obj2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void* vf42(int, void*);
};

struct Obj3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58(void*, bool);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* IRendererResourceManager_pInstance;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void ScrapHeap_Deallocate(void*, void*);
void* ScrapHeap_Allocate(void*, unsigned __int64, unsigned __int64);
void* memcpy_2(void*, const void*, unsigned __int64);
void BSGeometry_AttachProperty_NiShadeProperty(void*, void*);

void BSNiTriShapeConstructor_Flush(BSNiTriShapeConstructor* self)
{
    if (self->uiVertexCount > 0 && self->uiIndicesCount > 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* scrap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        void* positions = ScrapHeap_Allocate(scrap, (unsigned __int64)self->uiVertexCount * 12, 8);
        void* colors = ScrapHeap_Allocate(scrap, (unsigned __int64)self->uiVertexCount * 16, 8);
        void* indices = ScrapHeap_Allocate(scrap, (unsigned __int64)self->uiIndicesCount * 2, 8);
        memcpy_2(positions, self->pVertexArray, (unsigned __int64)self->uiVertexCount * 12);
        memcpy_2(colors, self->pColorArray, (unsigned __int64)self->uiVertexCount * 16);
        memcpy_2(indices, self->pIndicesArray, (unsigned __int64)self->uiIndicesCount * 2);
        void* mgr = IRendererResourceManager_pInstance;
        void* shape = ((Obj1*)mgr)->vf1((int)(self->uiIndicesCount / 3u), indices, self->uiVertexCount, positions, 0, 0, 0, 0, 0, colors, 0, 0, 0, 0, 0, false);
        void* prop = ((Obj2*)IRendererResourceManager_pInstance)->vf42(0, 0);
        BSGeometry_AttachProperty_NiShadeProperty(shape, prop);
        ((Obj3*)self->spParentNode)->vf58(shape, true);
        self->uiVertexCount = 0;
        self->uiIndicesCount = 0;
        ScrapHeap_Deallocate(scrap, indices);
        ScrapHeap_Deallocate(scrap, colors);
        ScrapHeap_Deallocate(scrap, positions);
    }
}
}   // namespace ns_BSNiTriShapeConstructor_Flush
