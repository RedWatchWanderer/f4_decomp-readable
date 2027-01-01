// Functions of shared/facegen/BSFaceGenMorphData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "types/BSTriShape.h"
#include "types/FffTriMorphS.h"
#include "types/FffTriDiffMorphS.h"
#include "types/FffTriStatMorphS.h"
#include "types/WrinkleWeightData.h"

// @f4 0x1406833e0  shared/facegen/BSFaceGenMorphData.cpp:162
namespace ns_BSFaceGenMorphDataHead_ctor {
// The memory context of the current thread.
extern __declspec(thread) uint32_t etMemContextS;


// Sets the thread's memory context for a scope.
struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// NiRefObject, BSFaceGenMorphDataHead, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > and
// BSTArrayBase::IAllocatorFunctor vtables.  src: f4decomp_symbols.json
extern const void* NiRefObject_vftable[];
extern const void* BSFaceGenMorphDataHead_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// NiRefObject::ms_uiObjects, the count of live reference-counted objects.
extern long NiRefObject_ms_uiObjects;

// The block of a BSTSmallArray: up to 4 bytes kept in place, more on the heap.  src: RTTI (BSTSmallArrayHeapAllocator<4>)
class Unknown_Allocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[4];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// BSTArrayBase constructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// A BSTSmallArray of bytes.  src: PC_PDB_2019 (BSTSmallArray<unsigned char,4>)
class BSTSmallArray_unsigned_char_4 {
public:
    void Init()
    {
        ExtendedBuffer.capacity = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    uint32_t GetCapacity() const { return ExtendedBuffer.capacity & 0x7fffffff; }
    uint8_t* GetData() { return static_cast<uint8_t*>((ExtendedBuffer.capacity & 0x80000000) ? static_cast<void*>(&ExtendedBuffer.heap) : ExtendedBuffer.heap); }

    uint32_t Add(uint8_t item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable;
        functor.allocator = &ExtendedBuffer;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(uint8_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        uint8_t* data = GetData();
        if (data + index) {
            data[index] = item;
        }
        return index;
    }

    Unknown_Allocator ExtendedBuffer;
    BSTArrayBase base;
};

// The pooled string handle.  src: PC_PDB_2019 BSFixedString
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    const char* pData;
};

// A counted array of the tri file.  src: PC_PDB_2019 CSArray
struct CSArray_FffTriDiffMorphS {
    void* pBuffer;
    void* unk08;
    uint32_t iSize;
};

// A morph of a tri file.  src: PC_PDB_2019 FffTriMorphS / FffTriDiffMorphS
struct FffTriDiffMorphS {
    BSFixedString label;
    uint8_t cType;
    CSArray_FffTriDiffMorphS vtxDelta;
    float fScale;
    uint32_t uiVertCount;
    uint32_t uiDestVertCount;
    uint32_t uiRunCount;
};

// Reads compacted data while it is held.  src: f4decomp_symbols.json (CompactingStore::Accessor)
namespace CompactingStore {
class Accessor {
public:
    Accessor();
    ~Accessor();

    void* pStoreBlock;
    void* pAddress;
};
}


// The data of a tri file.  src: PC_PDB_2019 FffTriFileDataS
struct FffTriFileDataS {
    const FffTriDiffMorphS* GetDiffMorph(CompactingStore::Accessor& accessor, uint32_t index) const;

    CSArray_FffTriDiffMorphS diffMorphList;
};

// The name of a known morph and how it blends.  src: PC_PDB_2019 BSFaceGenMorphData::BS_MORPH_DATA
struct Unknown_MorphData {
    BSFixedString pName;
    bool bBlendIn;
};

// BSFaceGenMorphData::Morphs, the 54 known morphs.
extern Unknown_MorphData BSFaceGenMorphData_Morphs[54];


// The morphs of a head: for each known morph the tri file's morph that drives it, and the other morphs.
// src: PC_PDB_2019 BSFaceGenMorphDataHead
class BSFaceGenMorphDataHead {
public:
    BSFaceGenMorphDataHead(const FffTriFileDataS& arFaceGenTri);

    const void* const* vtable;
    uint32_t m_uiRefCount;
    const FffTriFileDataS* rTri;
    uint8_t MorphMapping[108];
    WrinkleWeightData** pWrinkleWeightData;
    BSTSmallArray_unsigned_char_4 DynamicMorphA;
};

// Maps every morph of the tri file to the known morph of the same name; the unknown ones that move vertices are kept
// as dynamic morphs.
// src: PC_PDB_2019 0x1406833e0
BSFaceGenMorphDataHead::BSFaceGenMorphDataHead(const FffTriFileDataS& arFaceGenTri)
{
    uint32_t mapped = 0;
    vtable = NiRefObject_vftable;
    m_uiRefCount = mapped;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    rTri = &arFaceGenTri;
    pWrinkleWeightData = nullptr;
    vtable = BSFaceGenMorphDataHead_vftable;
    DynamicMorphA.Init();
    Unknown_ContextScope context(0x50);
    memset(MorphMapping, 0xff, sizeof(MorphMapping));
    uint32_t count = arFaceGenTri.diffMorphList.iSize;
    if (count > 0xb0) {
        count = 0xb0;
    }
    for (uint32_t i = 0; i < count; ++i) {
        CompactingStore::Accessor access;

        const FffTriDiffMorphS* morph = arFaceGenTri.GetDiffMorph(access, i);
        uint32_t ivertCount = morph->uiVertCount;
        uint8_t index = 0xff;
        for (uint8_t j = 0; j < 54 && index == 0xff; ++j) {
            if (BSFaceGenMorphData_Morphs[j].pName == morph->label) {
                index = j;
            }
        }
        if (index != 0xff) {
            MorphMapping[mapped++] = index;
            MorphMapping[mapped++] = static_cast<uint8_t>(i);
        } else if (ivertCount) {
            DynamicMorphA.Add(static_cast<uint8_t>(i));
        }

    }
}
}   // namespace ns_BSFaceGenMorphDataHead_ctor

// @f4 0x140684130  shared/facegen/BSFaceGenMorphData.cpp:497
namespace ns_BSFaceGenMorphDataHair_ApplyMorph {
struct WrinkleWeightData;


class CompactingStore {
public:
    class Accessor {
    public:
        Accessor();
        ~Accessor();

        void* pStoreBlock;
        uint32_t uiLock;
    };
};

class FffTriFileDataS {
public:
    const FffTriDiffMorphS* GetDiffMorph(CompactingStore::Accessor& arAccess, unsigned int auiIndex) const;
    const FffTriStatMorphS* GetStatMorph(CompactingStore::Accessor& arAccess, unsigned int auiIndex) const;
};

namespace BSFaceGenMorph {
    void ApplyMorphs(unsigned int auiCount, FffTriMorphS** appMorphs, WrinkleWeightData** appWrinkles, float* apValues, BSTriShape* apGeom);
}

class BSFaceGenMorphData {
public:
    virtual ~BSFaceGenMorphData();

    char pad08[0x8];
    FffTriFileDataS* pTriData;   // 0x10
};

class BSFaceGenMorphDataHair : public BSFaceGenMorphData {
public:
    void ApplyMorph(BSTriShape* apGeom, float afModifierValue);

    // Inline in the game; the helper's name is assumed.
    const FffTriMorphS* GetMorph(CompactingStore::Accessor& arAccess) const {
        const FffTriMorphS* pMorph = 0;
        if (uiHairMorphIndex < 0xb0)
            pMorph = pTriData->GetDiffMorph(arAccess, uiHairMorphIndex);
        else if (uiHairMorphIndex < 0xff)
            pMorph = pTriData->GetStatMorph(arAccess, uiHairMorphIndex - 0xb0);
        return pMorph;
    }

    unsigned int uiHairMorphIndex;   // 0x18
};

// src: PC_PDB_2019 0x140684130
void BSFaceGenMorphDataHair::ApplyMorph(BSTriShape* apGeom, float afModifierValue)
{
    if (apGeom && uiHairMorphIndex != 0xff && afModifierValue >= 0.0f) {
        CompactingStore::Accessor maccess;
        FffTriMorphS* pm = (FffTriMorphS*)GetMorph(maccess);
        BSFaceGenMorph::ApplyMorphs(1, &pm, 0, &afModifierValue, apGeom);
    }
}
}   // namespace ns_BSFaceGenMorphDataHair_ApplyMorph

// @f4 0x1406842d0  shared/facegen/BSFaceGenMorphData.cpp:517
namespace ns_BSFaceGenBaseMorphExtraData_ctor_FffTriFileDataS {
extern BSFixedString BSFaceGenBaseMorphExtraData_sTag;
class NiExtraData {
public:
    NiExtraData(const BSFixedString &);
    virtual ~NiExtraData();
    char objectData[16];
};
struct FffTriFileDataS {
    char header[0x30];
    NiPoint3 *AdditionalVertA_pBuffer;
    void *vertexData;
    unsigned AdditionalVertA_iSize;
};
class BSDynamicTriShape;
class BSGeometry {
public:
    struct Table { void *slots[11]; BSDynamicTriShape *(*IsDynamicTriShape)(BSGeometry *); } *vtable;
};
class BSDynamicTriShape {
public:
    char geometry[0x150];
    unsigned __int64 uiVertexDesc;
    char triangleData[12];
    unsigned short VertexCount;
    unsigned DynamicStride() const { return static_cast<unsigned>((uiVertexDesc >> 2) & 0x3c); }
};
namespace CompactingStore { class Accessor { void *state[2]; public: Accessor(); ~Accessor(); }; }
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
class BSFaceGenBaseMorphExtraData : public NiExtraData {
    NiPoint3 *pBaseVerts;
    unsigned iVertsCount, iVertsModelCount;
public:
    virtual ~BSFaceGenBaseMorphExtraData();
    BSFaceGenBaseMorphExtraData(BSGeometry *, const FffTriFileDataS &);
};
extern void BSFaceGenBaseMorphExtraData_AllocateBaseVerts(BSFaceGenBaseMorphExtraData *);
extern const void *BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape *);
extern void BSGraphics_Utility_ConvertHALFToNiPoint3Stream(const unsigned short *, NiPoint3 *, unsigned, unsigned);
extern void BSDynamicTriShape_UnlockDynamicData(BSDynamicTriShape *);

// src: PC_PDB_2019 0x1406842d0
BSFaceGenBaseMorphExtraData::BSFaceGenBaseMorphExtraData(BSGeometry *apMesh, const FffTriFileDataS &arData)
    : NiExtraData(BSFaceGenBaseMorphExtraData_sTag) {
    MemoryContext context(0x50);
    BSDynamicTriShape *pdtri = apMesh->vtable->IsDynamicTriShape(apMesh);
    if (pdtri) {
        unsigned extra = arData.AdditionalVertA_iSize;
        iVertsModelCount = pdtri->VertexCount;
        iVertsCount = iVertsModelCount + extra;
        BSFaceGenBaseMorphExtraData_AllocateBaseVerts(this);
        CompactingStore::Accessor maccess;
        NiPoint3 *pdest = pBaseVerts;
        const unsigned short *ppositions = static_cast<const unsigned short *>(BSDynamicTriShape_LockDynamicDataForRead(pdtri));
        BSGraphics_Utility_ConvertHALFToNiPoint3Stream(ppositions, pdest, iVertsCount, pdtri->DynamicStride());
        BSDynamicTriShape_UnlockDynamicData(pdtri);
        if (extra) {
            CompactingStore::Accessor accessor;
            CompactingStore::Accessor bvaccess;
            memcpy(pdest + iVertsModelCount, arData.AdditionalVertA_iSize ? arData.AdditionalVertA_pBuffer : 0, extra * sizeof(NiPoint3));
        }
    } else {
        pBaseVerts = 0;
        iVertsCount = iVertsModelCount = 0;
    }
}
}   // namespace ns_BSFaceGenBaseMorphExtraData_ctor_FffTriFileDataS
