// Functions of bsshader/BSMultiIndexTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1428bdd40
namespace ns_BSMultiIndexTriShape_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiCloningProcess;

class BSMultiIndexTriShape : public NiObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }

    __declspec(nothrow) BSMultiIndexTriShape();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSMultiIndexTriShape* clone, NiCloningProcess& kCloning);

private:
    char shapeData[480];
};

// src: PC_PDB_2019 0x1428bdd40
NiObject* BSMultiIndexTriShape::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSMultiIndexTriShape* clone = new BSMultiIndexTriShape;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_BSMultiIndexTriShape_CreateClone

// @f4 0x1428bdeb0
namespace ns_BSMultiIndexTriShape_ctor_BSTriShape {
// src: PC_PDB_2019 0x1428bdeb0

struct NiPoint3
{
    float fX;
    float fY;
    float fZ;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
    NiPoint3& operator=(const NiPoint3& rhs) { fX = rhs.fX; fY = rhs.fY; fZ = rhs.fZ; return *this; }
};

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;

    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};

struct XMFLOAT4X4
{
    float m[4][4];
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long DecRefCount()
    {
        long l = _InterlockedDecrement(&m_uiRefCount);
        if (l == 0)
            DeleteThis();
        return l;
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class BSShaderProperty : public NiRefObject
{
};

// Scatter table header (hash map storage); only the fields the constructor touches are named.
struct CloneScatterTable
{
    uint32_t uiUnknown00;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    const void* pEndOfList;
    uint64_t uiUnknown18;
    void* pStorage;
    // end of table
};

class NiCloningProcess
{
public:
    uint64_t uiUnknown00;
    CloneScatterTable kCloneMap;
    uint64_t uiUnknown30;   // meaning unknown
    CloneScatterTable kProcessedMap;
    uint32_t uiCopyType;
    uint8_t ucCloneBehavior;
    NiPoint3 kScale;
};

class BSGeometry
{
public:
    virtual ~BSGeometry();
    uint64_t uiUnknown008;   // meaning unknown
    uint64_t uiUnknown010;   // meaning unknown
    uint64_t uiUnknown018;   // meaning unknown
    uint64_t uiUnknown020;   // meaning unknown
    uint64_t uiUnknown028;   // meaning unknown
    uint64_t uiUnknown030;   // meaning unknown
    uint64_t uiUnknown038;   // meaning unknown
    uint64_t uiUnknown040;   // meaning unknown
    uint64_t uiUnknown048;   // meaning unknown
    uint64_t uiUnknown050;   // meaning unknown
    uint64_t uiUnknown058;   // meaning unknown
    uint64_t uiUnknown060;   // meaning unknown
    uint64_t uiUnknown068;   // meaning unknown
    uint64_t uiUnknown070;   // meaning unknown
    uint64_t uiUnknown078;   // meaning unknown
    uint64_t uiUnknown080;   // meaning unknown
    uint64_t uiUnknown088;   // meaning unknown
    uint64_t uiUnknown090;   // meaning unknown
    uint64_t uiUnknown098;   // meaning unknown
    uint64_t uiUnknown0A0;   // meaning unknown
    uint64_t uiUnknown0A8;   // meaning unknown
    uint64_t uiUnknown0B0;   // meaning unknown
    uint64_t uiUnknown0B8;   // meaning unknown
    uint64_t uiUnknown0C0;   // meaning unknown
    uint64_t uiUnknown0C8;   // meaning unknown
    uint64_t uiUnknown0D0;   // meaning unknown
    uint64_t uiUnknown0D8;   // meaning unknown
    uint64_t uiUnknown0E0;   // meaning unknown
    uint64_t uiUnknown0E8;   // meaning unknown
    uint64_t uiUnknown0F0;   // meaning unknown
    uint64_t uiUnknown0F8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint8_t ucType;   // geometry type tag (name is a guess; the constructor sets 7)
};

class BSTriShape : public BSGeometry
{
public:
    uint32_t TriangleCount;
    uint16_t VertexCount;
    uint16_t uiUnknown166;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown

    BSTriShape();
    void CopyMembers(BSTriShape* apDest, NiCloningProcess& arCloning);
};

class BSMultiIndexTriShape : public BSTriShape
{
public:
    void* pAltIndexBuffer;   // BSGraphics::IndexBuffer*
    uint32_t uiAltPrimCount;
    XMFLOAT4X4 MaterialProjection;
    NiPointer<BSShaderProperty> spAdditionalShaderProperty;
    bool bUseAdditionalTriList;
    NiColorA fMaterialParams;
    float fMaterialScale;
    float fNormalDampener;

    BSMultiIndexTriShape(BSTriShape* apTriShape);
};

extern const uint8_t BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern const uint8_t BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern const uint32_t NiObjectNET_ms_eCopyType;
extern const uint8_t NiObjectNET_ms_cAppendCharacter;
extern const float NiPoint3_UNIT_ALL;
extern const float NiPoint3_UNIT_ALL_y;
extern const float NiPoint3_UNIT_ALL_z;

void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(CloneScatterTable* apTable);

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};
void BSTScatterTableBase_dtor_NiObject_bool_256(CloneScatterTable* apTable);

BSMultiIndexTriShape::BSMultiIndexTriShape(BSTriShape* apTriShape)
    : pAltIndexBuffer(0), bUseAdditionalTriList(false), fMaterialParams(0.0f, 0.0f, 0.0f, 0.0f)
{
    MemoryContextScope kContext(0x24);

    NiCloningProcess kclone;
    kclone.kCloneMap.uiCapacity = 0;
    kclone.kCloneMap.uiFreeCount = 0;
    kclone.kCloneMap.uiFreeIdx = 0;
    kclone.kCloneMap.pEndOfList = &BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
    kclone.kCloneMap.pStorage = 0;
    kclone.kProcessedMap.uiCapacity = 0;
    kclone.kProcessedMap.uiFreeCount = 0;
    kclone.kProcessedMap.uiFreeIdx = 0;
    kclone.kProcessedMap.pEndOfList = &BSTScatterTableKernel_deadbeef_NiObject_bool_256;
    kclone.kProcessedMap.pStorage = 0;
    kclone.uiCopyType = NiObjectNET_ms_eCopyType;
    kclone.ucCloneBehavior = NiObjectNET_ms_cAppendCharacter;
    kclone.kScale = NiPoint3(NiPoint3_UNIT_ALL, NiPoint3_UNIT_ALL_y, NiPoint3_UNIT_ALL_z);

    apTriShape->CopyMembers(this, kclone);
    spAdditionalShaderProperty = 0;
    ucType = 7;
    BSTScatterTableBase_dtor_NiObject_bool_256(&kclone.kProcessedMap);
    BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&kclone.kCloneMap);
}
}   // namespace ns_BSMultiIndexTriShape_ctor_BSTriShape
