// Functions of bsmain/BSCombinedTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include <type_traits>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cff910
namespace ns_BSCombinedTriShape_TextureArrayDescription_Initialize {
struct CountTable {
    void BSCombinedTriShape_TextureArrayDescription_Initialize(uint32_t count);
    void BSStaticArray_unsigned_int_SetSize();

    uint32_t* counts;
    uint64_t unk08;
    uint64_t total;
    uint64_t pending;
    bool dirty;
};

// Resets the table and zeroes the first count entries.
void CountTable::BSCombinedTriShape_TextureArrayDescription_Initialize(uint32_t count) {
    BSStaticArray_unsigned_int_SetSize();
    for (uint32_t i = 0; i < count; ++i) {
        counts[i] = 0;
    }
    total = 0;
    pending = 0;
    dirty = false;
}
}   // namespace ns_BSCombinedTriShape_TextureArrayDescription_Initialize

// @f4 0x141cff960
namespace ns_BSCombinedTriShape_TextureArrayInfo_Initialize {
class BSCombinedTriShape
{
public:
    struct TextureArrayDescription
    {
        unsigned int* pIndices;
        unsigned int uiCount;
        void* pTextureArray;
        void* pMasterTexture;
        bool bValid;
    };

    struct TextureArrayInfo
    {
        void Initialize(unsigned int auiObjectCount);

        TextureArrayDescription Descs[5];
    };
};

// src: PC_PDB_2019 0x141cff960
void BSCombinedTriShape::TextureArrayInfo::Initialize(unsigned int auiObjectCount)
{
    for (unsigned int i = 0; i < 5; ++i)
    {
        TextureArrayDescription& rDesc = Descs[i];
        if (auiObjectCount != rDesc.uiCount)
        {
            unsigned int* pOld = rDesc.pIndices;
            if (pOld)
            {
                MemoryManager::Instance().Deallocate(pOld, false);
                rDesc.pIndices = 0;
            }
            rDesc.uiCount = auiObjectCount;
            if (auiObjectCount > 0)
            {
                uint64_t uiBytes = static_cast<uint64_t>(auiObjectCount) * sizeof(unsigned int);
                rDesc.pIndices = static_cast<unsigned int*>(MemoryManager::Instance().Allocate(uiBytes, 0, false));
            }
            else
            {
                rDesc.pIndices = 0;
            }
        }

        for (unsigned int j = 0; j < auiObjectCount; ++j)
        {
            rDesc.pIndices[j] = 0;
        }

        rDesc.pTextureArray = 0;
        rDesc.pMasterTexture = 0;
        rDesc.bValid = false;
    }
}
}   // namespace ns_BSCombinedTriShape_TextureArrayInfo_Initialize

// @f4 0x141cffb40
namespace ns_BSCombinedTriShape_CopyMembers {
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

static __forceinline void MemoryManagerFree(void* apMem, bool abAligned) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(apMem, abAligned);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw()
    {
        unsigned int newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& rhs) throw()
    {
        T* pOld = m_pObject;
        T* pNew = rhs.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw()
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                T::Delete(pOld);
        }
        return *this;
    }
    T* pPtr;
};

namespace BSGraphics
{
    class StructuredBuffer;
    class Texture;
    class Renderer
    {
    public:
        void IncRef(StructuredBuffer* apBuffer) throw();
        void DecRef(StructuredBuffer* apBuffer) throw();
    };
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSTextureArray
{
    class StaticTexture : public NiRefObject
    {
    };
}

namespace BSCombinedTriShapeUtil
{
    struct CombineObjectsMaterialHandle
    {
        volatile long iRefCount;
        void* pData;

        void IncRef() throw() { _InterlockedIncrement(&iRefCount); }
        void DecRef() throw()
        {
            if (_InterlockedDecrement(&iRefCount) == 0 && pData)
                MemoryManagerFree(pData, true);
        }
    };
}

class NiCloningProcess;

class BSTriShape
{
public:
    virtual ~BSTriShape() throw();
    void CopyMembers(BSTriShape* pkDest, NiCloningProcess& kCloning) throw();
    char pad08[0x168];
};

class BSCombinedTriShape : public BSTriShape
{
public:
    struct TextureFileNameArray
    {
        static void Delete(TextureFileNameArray* apArray) throw();
        volatile long uiRefCount;
    };
    struct WorldData
    {
        char data[0x40];
    };
    struct CombinedData;

    virtual ~BSCombinedTriShape() throw();
    void CopyMembers(BSCombinedTriShape* pkDest, NiCloningProcess& kCloning);

    BSTSmartPointer<TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> pTextureFileNames[5];
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];
    BSTArray<WorldData, BSTArrayHeapAllocator> WorldDatas;
    CombinedData* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle* pLocalMaterialData;
    unsigned int uiNumObjects;
    unsigned int uiMaterialSize;
    BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator> EnvMapArray;
};

extern void BSCombinedTriShape_TextureFileNameArray_dtor(BSCombinedTriShape::TextureFileNameArray* self) throw();  // BSCombinedTriShape::TextureFileNameArray::~TextureFileNameArray
extern bool BSTArray_CopyTo_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator(BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>* self, BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>& arDestArray) throw();  // BSTArray<WorldData>::CopyTo

__forceinline void BSCombinedTriShape::TextureFileNameArray::Delete(TextureFileNameArray* apArray) throw()
{
    BSCombinedTriShape_TextureFileNameArray_dtor(apArray);
    MemoryManagerFree(apArray, false);
}

// src: PC_PDB_2019 0x141cffb40
void BSCombinedTriShape::CopyMembers(BSCombinedTriShape* pkDest, NiCloningProcess& kCloning)
{
    BSTriShape::CopyMembers(pkDest, kCloning);
    if (pDynamicData)
        BSGraphics_gRenderer.IncRef(pDynamicData);
    if (pMaterialData)
        BSGraphics_gRenderer.IncRef(pMaterialData);
    if (pLocalMaterialData)
        pLocalMaterialData->IncRef();
    if (pkDest->pDynamicData)
        BSGraphics_gRenderer.DecRef(pkDest->pDynamicData);
    if (pkDest->pMaterialData)
        BSGraphics_gRenderer.DecRef(pkDest->pMaterialData);
    if (pkDest->pLocalMaterialData)
        pkDest->pLocalMaterialData->DecRef();
    pkDest->pDynamicData = pDynamicData;
    pkDest->pMaterialData = pMaterialData;
    pkDest->pLocalMaterialData = pLocalMaterialData;
    BSTArray_CopyTo_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator(&WorldDatas, pkDest->WorldDatas);
    for (int i = 0; i < 5; ++i)
        pkDest->pStaticTextures[i] = pStaticTextures[i];
    for (int i = 0; i < 5; ++i)
        pkDest->pTextureFileNames[i] = pTextureFileNames[i];
}
}   // namespace ns_BSCombinedTriShape_CopyMembers

// @f4 0x141cffd20
namespace ns_BSCombinedTriShape_LoadBinary {
class BSCombinedTriShape;

void BSCombinedTriShape_LoadBinary(BSCombinedTriShape*)
{
}
}   // namespace ns_BSCombinedTriShape_LoadBinary

// @f4 0x141cffd30
namespace ns_BSCombinedTriShape_LinkObject {
struct Object;
struct Type1_1f0;

struct Object
{
	char pad00[0x1e8];
	unsigned __int64 u1e8;
	Type1_1f0* p1f0;
	unsigned int u1f8;
	unsigned int u1fc;
};

struct Type1_1f0
{
	char pad00[0x8];
	unsigned __int64 u8;
};

extern char BSGraphics_gRenderer[];
void BSTriShape_LinkObject();
unsigned __int64 BSGraphics_Renderer_CreateStructuredBuffer(void*, unsigned int, unsigned int, unsigned char, unsigned char, unsigned __int64, unsigned char, unsigned char);

void BSCombinedTriShape_LinkObject(Object* apThis)
{
	BSTriShape_LinkObject();
	unsigned __int64 r1 = BSGraphics_Renderer_CreateStructuredBuffer(BSGraphics_gRenderer, apThis->u1fc, apThis->u1f8, 1, 1, apThis->p1f0->u8, 0, 0);
	unsigned __int64 v0 = r1;
	apThis->u1e8 = v0;
}
}   // namespace ns_BSCombinedTriShape_LinkObject

// @f4 0x141cffd90
namespace ns_BSCombinedTriShape_RegisterStreamables {
void BSTriShape_RegisterStreamables();

void BSCombinedTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}
}   // namespace ns_BSCombinedTriShape_RegisterStreamables

// @f4 0x141cffda0
namespace ns_BSCombinedTriShape_SaveBinary {
class BSCombinedTriShape;

void BSCombinedTriShape_SaveBinary(BSCombinedTriShape*)
{
}
}   // namespace ns_BSCombinedTriShape_SaveBinary

// @f4 0x141cffdb0
namespace ns_BSCombinedTriShape_IsEqual {
class BSCombinedTriShape;

bool BSCombinedTriShape_IsEqual(const BSCombinedTriShape*)
{
    return false;
}
}   // namespace ns_BSCombinedTriShape_IsEqual

// @f4 0x141cffdc0
namespace ns_BSCombinedTriShape_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class Object_BSCombinedTriShape_ctor
{
public:
    Object_BSCombinedTriShape_ctor() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0x10, true);
    }

    char data[0x220];
};

Object_BSCombinedTriShape_ctor* BSCombinedTriShape_CreateObject()
{
    ScopedMemoryContext context(0x3b);
    return new Object_BSCombinedTriShape_ctor;
}
}   // namespace ns_BSCombinedTriShape_CreateObject

// @f4 0x141cffe50
namespace ns_BSCombinedTriShape_ctor_void {
extern "C" {
    void BSTriShape_ctor_void(void* p);
    void BSTArrayHeapAllocator_ctor(void* p);
    void BSTArrayBase_ctor(void* p);

    extern char BSCombinedTriShape_vftable[];
}

struct ArrayWrap {
    uint8_t alloc[0x10];
    uint8_t base[8];

    __forceinline void Init() {
        BSTArrayHeapAllocator_ctor(alloc);
        BSTArrayBase_ctor(base);
    }
};

struct CombinedTriShape {
    void* vftable;
    uint8_t pad08[0x150];
    uint8_t flag158;
    uint8_t pad159[0x17];
    uint64_t q170[10];
    ArrayWrap arr1;
    uint64_t q1d8[5];
    ArrayWrap arr2;

    CombinedTriShape* Ctor();
};

// src: PC_PDB_2019 0x141cffe50
CombinedTriShape* CombinedTriShape::Ctor() {
    BSTriShape_ctor_void(this);
    vftable = BSCombinedTriShape_vftable;
    q170[0] = 0; q170[1] = 0; q170[2] = 0; q170[3] = 0; q170[4] = 0;
    q170[5] = 0; q170[6] = 0; q170[7] = 0; q170[8] = 0; q170[9] = 0;
    arr1.Init();
    q1d8[0] = 0; q1d8[1] = 0; q1d8[2] = 0; q1d8[3] = 0; q1d8[4] = 0;
    arr2.Init();
    flag158 = 0xf;
    return this;
}
}   // namespace ns_BSCombinedTriShape_ctor_void

// @f4 0x141d004f0
namespace ns_BSCombinedTriShape_SetTextureFileName {
struct Element
{
    void* data;
};

struct Bucket
{
    uint64_t pad;
    Element* items;   // 0x08
};

struct Owner
{
    char pad[0x170];
    Bucket* buckets[1];   // 0x170
};

void BSFixedString_operator_assign_BSFixedString(Element* self, const Element* source) throw();

void BSCombinedTriShape_SetTextureFileName(Owner* self, uint32_t bucket, uint32_t index, const Element* source)
{
    BSFixedString_operator_assign_BSFixedString(&self->buckets[bucket]->items[index], source);
}
}   // namespace ns_BSCombinedTriShape_SetTextureFileName

// @f4 0x141d00680
namespace ns_BSCombinedTriShape_UpdateMaterialData {
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& aRhs) throw();
    const char* pString;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pNew)
    {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSGraphics
{
    class StructuredBuffer;
    class Texture;
    class Renderer
    {
    public:
        void WriteToStructuredBuffer(StructuredBuffer* apBuffer, void* apSource, unsigned int auiElementSize, unsigned int auiElementCount) throw();
    };
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_Lock(BSGraphics::Renderer* self) throw();  // Renderer lock
extern void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* self) throw();  // Renderer unlock

namespace BSTextureArray
{
    class StaticTexture : public NiRefObject
    {
    public:
        StaticTexture(unsigned int auiWidth, unsigned int auiHeight, bool abFlag) throw();
        static void* operator new(size_t aSize)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(aSize, 0, false);
        }
        static void operator delete(void*) throw();
        virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
        virtual void SetData(void* apData, unsigned int auiSize);
        BSFixedString Name;
        char pad18[0x48];
    };
}

namespace BSCombinedTriShapeUtil
{
    struct MaterialData
    {
        char pad00[0x40];
        unsigned int TextureIndex[5];
        char pad54[0x8];
    };
    struct CombineObjectsMaterialHandle
    {
        volatile long iRefCount;
        MaterialData* pData;
    };
}

class BSTriShape
{
public:
    virtual ~BSTriShape();
    char pad08[0x168];
};

class BSCombinedTriShape : public BSTriShape
{
public:
    struct TextureArrayInfo
    {
        unsigned int* pIndices;
        void* pad08;
        void* pData;
        unsigned int uiWidth;
        unsigned int uiHeight;
        bool bFlag;
    };

    void UpdateMaterialData(TextureArrayInfo& arInfos);

    void* pTextureFileNames[5];
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];
    char WorldDatas[0x18];
    void* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle* pLocalMaterialData;
    unsigned int uiNumObjects;
    unsigned int uiMaterialSize;
};

// src: PC_PDB_2019 0x141d00680
void BSCombinedTriShape::UpdateMaterialData(TextureArrayInfo& arInfos)
{
    for (unsigned int i = 0; i < 5; ++i) {
        TextureArrayInfo& info = (&arInfos)[i];
        if (info.uiWidth) {
            BSTextureArray::StaticTexture* pTexture = new BSTextureArray::StaticTexture(info.uiWidth, info.uiHeight, info.bFlag);
            pTexture->Name = BSFixedString("[BSCombinedTriShape]");
            if (info.pData && pTexture) {
                pTexture->SetData(info.pData, info.uiWidth);
                pStaticTextures[i] = pTexture;
            }
        }
        for (unsigned int j = 0; j < uiNumObjects; ++j)
            pLocalMaterialData->pData[j].TextureIndex[i] = info.pIndices[j];
    }
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_gRenderer.WriteToStructuredBuffer(pMaterialData, pLocalMaterialData->pData, uiMaterialSize, uiNumObjects);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
}
}   // namespace ns_BSCombinedTriShape_UpdateMaterialData

// @f4 0x141d00810
namespace ns_BSCombinedTriShape_SetSubGeomLocalTransform {
// One row of the block: a 32-bit value and three floats.
struct BSCombinedTriShape_SetSubGeomLocalTransform_Row
{
    BSCombinedTriShape_SetSubGeomLocalTransform_Row& operator=(const BSCombinedTriShape_SetSubGeomLocalTransform_Row& o)
    {
        uint32_t v = o.value;
        float    c = o.z;
        float    b = o.y;
        float    a = o.x;
        value = v;
        x = a;
        y = b;
        z = c;
        return *this;
    }

    uint32_t value;
    float    x, y, z;
};

// Reasoned: a 64-byte block (three rows and four 32-bit values).
struct BSCombinedTriShape_SetSubGeomLocalTransform_Block
{
    BSCombinedTriShape_SetSubGeomLocalTransform_Row rows[3];
    uint32_t          extra[4];
};

// An entry of the owner's table (240 bytes, the block first).
struct BSCombinedTriShape_SetSubGeomLocalTransform_Entry
{
    BSCombinedTriShape_SetSubGeomLocalTransform_Block block;
    uint8_t             unk40[0xb0];
};

struct BSCombinedTriShape_SetSubGeomLocalTransform_Owner
{
    void BSCombinedTriShape_SetSubGeomLocalTransform(const BSCombinedTriShape_SetSubGeomLocalTransform_Block& block, uint32_t index);

    uint8_t              unk000[0x1c0];
    BSCombinedTriShape_SetSubGeomLocalTransform_Entry* entries; // 0x1c0
};

// Stores the block in the entry at the index.
void BSCombinedTriShape_SetSubGeomLocalTransform_Owner::BSCombinedTriShape_SetSubGeomLocalTransform(const BSCombinedTriShape_SetSubGeomLocalTransform_Block& block, uint32_t index)
{
    entries[index].block = block;
}
}   // namespace ns_BSCombinedTriShape_SetSubGeomLocalTransform

// @f4 0x141d00cf0
namespace ns_BSCombinedTriShape_SetupCombinedData {
extern "C" {
void BSCombinedTriShape_UpdateCPUWorldBuffer(void* self);
void BSGraphics_Renderer_WriteToStructuredBuffer(void* a, void* b, void* c, int d, int e);
}

extern char BSGraphics_gRenderer[];

struct Target {
    char pad0[0x1d8];
    void* field1;   // +0x1d8
    void* field2;   // +0x1e0
    char pad1[0x10];
    int field3;     // +0x1f8
};

// BSCombinedTriShape_SetupCombinedData
void BSCombinedTriShape_SetupCombinedData(Target* self) {
    BSCombinedTriShape_UpdateCPUWorldBuffer(self);
    BSGraphics_Renderer_WriteToStructuredBuffer(BSGraphics_gRenderer, self->field2, self->field1, 100, self->field3);
}
}   // namespace ns_BSCombinedTriShape_SetupCombinedData

// @f4 0x141d00d40
namespace ns_BSCombinedTriShape_UpdateWorldBound {
struct NiTransform
{
    float rot[9];
    float translate[3];
    float scale;
    float pad;
};

struct NiBound
{
    uint32_t centerX;
    uint32_t centerY;
    uint32_t centerZ;
    float radius;

    NiBound& operator=(const NiBound& other)
    {
        uint32_t x = other.centerX;
        float r = other.radius;
        centerX = x;
        centerY = other.centerY;
        centerZ = other.centerZ;
        radius = r;
        return *this;
    }
};

extern "C" void NiBound_Update_NiBound_NiTransform(NiBound& self, const NiBound& local, const NiTransform& transform);
extern "C" void NiBound_Merge(NiBound& self, const NiBound* other);

struct NiAVObject
{
    uint8_t pad[0x70];
    NiTransform worldTransform;
};

struct WorldData
{
    uint8_t pad[0xc0];
    NiBound worldBound;
    NiBound localBound;
    NiAVObject* pObject;
    uint8_t pad2[0x8];
};

struct WorldDataArray
{
    WorldData* data;
    uint32_t size;
    uint32_t capacity;
    uint64_t stats;
};

struct BSCombinedTriShape
{
    uint8_t pad[0xb0];
    NiBound worldBound;
    uint8_t pad2[0x100];
    WorldDataArray worldDatas;
    uint8_t pad3[0x20];
    uint32_t uiNumObjects;

    void UpdateWorldBound();
};

void BSCombinedTriShape::UpdateWorldBound()
{
    for (uint32_t i = 0; i < uiNumObjects; i++)
    {
        NiBound& bound = worldDatas.data[i].worldBound;
        NiBound_Update_NiBound_NiTransform(bound, worldDatas.data[i].localBound, worldDatas.data[i].pObject->worldTransform);
        if (i == 0)
        {
            worldBound = bound;
        }
        else
        {
            NiBound_Merge(worldBound, &bound);
        }
    }
}
}   // namespace ns_BSCombinedTriShape_UpdateWorldBound

// @f4 0x141d00f60
namespace ns_BSCombinedTriShapeUtil_CreateLocalMaterialData {
// BSCombinedTriShapeUtil_CreateLocalMaterialData: allocates a 16-byte-aligned pool block for a_count 0x5c-byte records followed
// by a small trailer, initialises the trailer (count 1 and a pointer back to the block start)
// and returns the trailer.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, uint64_t a_size, uint32_t a_alignment, bool a_aligned);

struct Record5C
{
    unsigned char pad00[0x5c];
};

struct BlockTrailer
{
    uint32_t count;
    uint32_t pad04;
    void* blockStart;
};

BlockTrailer* BSCombinedTriShapeUtil_CreateLocalMaterialData(uint32_t a_count)
{
    if (MemoryManager_Instance_uiinitFence.state != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    uint64_t count = a_count;
    Record5C* records = static_cast<Record5C*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(Record5C) + sizeof(BlockTrailer), 0x10, true));
    BlockTrailer* trailer = reinterpret_cast<BlockTrailer*>(&records[count]);
    trailer->count = 1;
    trailer->blockStart = records;
    return trailer;
}
}   // namespace ns_BSCombinedTriShapeUtil_CreateLocalMaterialData

// @f4 0x141d00fd0
namespace ns_BSCombinedTriShapeUtil_DecRef {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

struct Shared
{
    volatile long refCount;
    uint32_t pad;
    void* data;
};

void BSCombinedTriShapeUtil_DecRef(Shared* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0)
    {
        void* data = self->data;
        if (data)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, true);
        }
    }
}
}   // namespace ns_BSCombinedTriShapeUtil_DecRef

// @f4 0x141d02060
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Clear {
struct BSGraphics_Texture;  // BSGraphics::Texture

// BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>
struct BSGraphics_TexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_TexturePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_Clear

// @f4 0x141d02090
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_Clear {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSCombinedTriShape_WorldDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_Clear

// @f4 0x141d020c0
namespace ns_BSTArray_ConstructDefaultItems_BSCombinedTriShape {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 NiPoint3_ZERO_2;

struct __declspec(align(16)) NiMatrix3 {
    float rows[3][4];
};
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
};
struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(NiPoint3_ZERO_2), radius(0.0f) {}
};

class BSCombinedTriShape {
public:
    struct WorldData {
        NiTransform local, world, previousWorld;
        NiBound localBound, worldBound;
        unsigned char remainingData[16];
        WorldData() {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141d020c0
void BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    BSCombinedTriShape::WorldData* next = static_cast<BSCombinedTriShape::WorldData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSCombinedTriShape::WorldData;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSCombinedTriShape

// @f4 0x141d02170
namespace ns_BSStaticArray_unsigned_int_ConstructElements {
// Does nothing (an empty override or callback).
void BSStaticArray_unsigned_int_ConstructElements()
{
}
}   // namespace ns_BSStaticArray_unsigned_int_ConstructElements

// @f4 0x141d02180
namespace ns_BSStaticArray_unsigned_int_DeallocateElements {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSStaticArray_unsigned_int_DeallocateElements(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BSStaticArray_unsigned_int_DeallocateElements

// @f4 0x141d02210
namespace ns_BSCombinedTriShape_GetRTTI {
class NiRTTI;
class BSCombinedTriShape;
extern const NiRTTI BSCombinedTriShape_ms_RTTI;

// src: RTTI identifies the receiver of BSCombinedTriShape_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSCombinedTriShape_GetRTTI(const BSCombinedTriShape*)
{
    return &BSCombinedTriShape_ms_RTTI;
}
}   // namespace ns_BSCombinedTriShape_GetRTTI

// @f4 0x141d02220
namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace ns_BSTArray_BSGraphics_Texture_BSTArrayHeapAllocator_InitialReserve

// @f4 0x141d02260
namespace ns_BSTArray_InitialReserve_BSCombinedTriShape {
// BSTArray_InitialReserve_BSCombinedTriShape: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 240-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BSCombinedTriShape(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_InitialReserve_BSCombinedTriShape(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 240);
}
}   // namespace ns_BSTArray_InitialReserve_BSCombinedTriShape

// @f4 0x141d022a0
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of physics records.  src: reasoned name
class PhysicsRecordArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

void BSTArray_ConstructDefaultItems_BSCombinedTriShape(PhysicsRecordArray* array, uint32_t first, uint32_t last);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count, uint32_t itemSize);

bool BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup(PhysicsRecordArray* array, uint32_t capacity, uint32_t size)
{
    uint32_t reserveSize = size;
    if (capacity > size)
        reserveSize = capacity;

    array->base.size = 0;
    HeapAllocatorFunctor allocator(array);
    bool allocated = BSTArrayBase_InitialReserve(&array->base, allocator, reserveSize, 240);
    if (allocated && size)
    {
        BSTArray_ConstructDefaultItems_BSCombinedTriShape(array, 0, size);
        array->base.size = size;
    }
    return allocated;
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_InitialSetup

// @f4 0x141d02330
namespace ns_BSCombinedTriShape_IsBSCombinedTriShape {
class BSCombinedTriShape;

BSCombinedTriShape* BSCombinedTriShape_IsBSCombinedTriShape(BSCombinedTriShape* self)
{
    return self;
}
}   // namespace ns_BSCombinedTriShape_IsBSCombinedTriShape

// @f4 0x141d02340
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_QAllocSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_QAllocSize

// @f4 0x141d02350
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BSCombinedTriShape_TextureFileNameArray {
class MemoryManager;

struct ReferencedResourceStorag {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSCombinedTriShape_TextureFileNameArray_dtor(ReferencedResourceStorag* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorag* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSCombinedTriShape_TextureFileNameArray_dtor(resource);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BSCombinedTriShape_TextureFileNameArray

// @f4 0x141d023c0
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetAllocSize {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSCombinedTriShape_WorldDataArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 240  /* sizeof(BSCombinedTriShape::WorldData) */);
}
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141d02420
namespace ns_BSStaticArray_unsigned_int_SetSize {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BSStaticArray_unsigned_int_AllocateElements(Object*);

void BSStaticArray_unsigned_int_SetSize(Object* apThis, unsigned int auiArg1)
{
	if ((unsigned int)auiArg1 != apThis->u8)
	{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	}
	apThis->u8 = (unsigned int)auiArg1;
	BSStaticArray_unsigned_int_AllocateElements(apThis);
	}
}
}   // namespace ns_BSStaticArray_unsigned_int_SetSize

// @f4 0x141d024a0
namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

class BSCombinedTriShape
{
public:
    // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
    struct WorldData
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        uint64_t unkD8;
        uint64_t unkE0;
        uint64_t unkE8;
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x141d024a0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_BSCombinedTriShape_WorldData_BSTArrayHeapAllocator_SetSize

// @f4 0x142af5a50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape

// @f4 0x142af5a60
namespace ns_init_BSCombinedTriShape_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSCombinedTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCombinedTriShape type by name.  src: STRING "BSCombinedTriShape"
void init_BSCombinedTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSCombinedTriShape_ms_RTTI, "BSCombinedTriShape", &BSTriShape_ms_RTTI);
}
}   // namespace ns_init_BSCombinedTriShape_ms_RTTI

// @f4 0x142bfec60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSCombinedTriShape
