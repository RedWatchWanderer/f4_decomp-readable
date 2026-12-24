// Functions of shared/distantterrain/BGSTerrainNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1407c6370
namespace ns_BGSTerrainNode_UpdateWaterVisibility {
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

class TESObjectCELL : public TESForm
{
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);

    uint64_t unk00[0x58 / 8];
    TESObjectCELL* pInteriorCell;   // 58
};

extern "C" TES* tes_2;

namespace BSPrecomputedVisibility
{
    class MultiCellVisibilityData
    {
    public:
        bool IsCellVisibilityActive(uint32_t auiCellID) const;
    };
}

extern "C" BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

class BSGeometrySegmentData
{
public:
    void EnableAllSegments();
    void EnableSegment(uint32_t auiSegment, uint32_t auiSubSegment, bool abUpdate);
    void DisableSegment(uint32_t auiSegment, uint32_t auiSubSegment, bool abUpdate);
    bool GetSegmentEnabled(uint32_t auiSegment, uint32_t auiSubSegment) const;
    bool GetSegmentEmpty(uint32_t auiSegment, uint32_t auiSubSegment) const;
    void UpdateDrawData();

    uint32_t GetNumSegments() const { return bSingleSegment ? 1 : uiNumSegments; }

    uint64_t unk00[5];
    uint32_t unk28;
    uint32_t uiNumSegments;   // 2c
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3c;
    bool bSingleSegment;      // 3d
};

class BSGeometry;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual BSGeometry* IsGeometry();   // 68
};

class BSGeometry : public NiAVObject
{
public:
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual BSGeometrySegmentData* GetSegmentData();   // 1d8
};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    uint16_t GetSize() const { return m_usESize; }
    T& GetAt(uint32_t auiIndex) { return m_pBase[auiIndex]; }

    T* m_pBase;            // 08
    uint16_t m_usMaxSize;  // 10
    uint16_t m_usSize;     // 12
    uint16_t m_usESize;    // 14
    uint16_t m_usGrowBy;   // 16
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk008[(0x120 - 8) / 8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
};

class BGSTerrainManager;

class BGSTerrainNode
{
public:
    void UpdateWaterVisibility(NiNode* apWaterNode);

private:
    void BuildCellCache(BSScrapArray<TESObjectCELL*>& arCellCache) const;

    BGSTerrainManager* pManager;
    void* ChunkHandle;
    void* BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    uint32_t uiNodeState;     // 40
    uint32_t uiNodeNumber;    // 44
    int16_t sBaseCellX;
    int16_t sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c6370
void BGSTerrainNode::UpdateWaterVisibility(NiNode* apWaterNode)
{
    const bool& bwater = (uiNodeState >> 14) & 1;
    bool bcullWater = bwater && !tes_2->pInteriorCell;
    uint32_t uiChildCount = apWaterNode->m_kChildren.GetSize();
    if (!bcullWater) {
        for (uint32_t i = 0; i < uiChildCount; ++i)
            apWaterNode->m_kChildren.GetAt(i)->IsGeometry()->GetSegmentData()->EnableAllSegments();
    } else {
        BSScrapArray<TESObjectCELL*> cellCache;
        BuildCellCache(cellCache);
        for (uint32_t i = 0; i < uiChildCount; ++i) {
            BSGeometrySegmentData* psegmentData = apWaterNode->m_kChildren.GetAt(i)->IsGeometry()->GetSegmentData();
            uint32_t uiNumSegments = psegmentData->GetNumSegments();
            for (uint32_t j = 0; j < uiNumSegments; ++j) {
                TESObjectCELL* pcell = cellCache[j];
                bool benabled = psegmentData->GetSegmentEnabled(j, 0xff);
                if (!psegmentData->GetSegmentEmpty(j, 0xff) && tes_2->IsCellLoaded(pcell, true)
                    && BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->IsCellVisibilityActive(pcell->iFormID)) {
                    if (benabled)
                        psegmentData->DisableSegment(j, 0xff, false);
                } else if (!benabled) {
                    psegmentData->EnableSegment(j, 0xff, false);
                }
            }
            psegmentData->UpdateDrawData();
        }
    }
}
}   // namespace ns_BGSTerrainNode_UpdateWaterVisibility

// @f4 0x1407c7720
namespace ns_BGSTerrainNode_BuildCellCache {
class TES;
class TESWorldSpace;
class TESObjectCELL;


extern TES* tes_2;

extern TESWorldSpace* TES_GetWorldSpace(const TES* self);
extern TESObjectCELL* TESWorldSpace_GetCellFromKey(const TESWorldSpace* self, unsigned int auiKey);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayAllocatorFunctor<class BSScrapArrayAllocator>& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self);

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
static __forceinline void Swap(T& a, T& b);

template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    BSScrapArray() {
        allocator.allocator = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray() {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

template <class T>
static __forceinline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

static __forceinline TESObjectCELL* GetCell(const TESWorldSpace* ws, int x, int y)
{
    return TESWorldSpace_GetCellFromKey(ws, ((unsigned int)x << 16) | (y & 0xffff));
}

// Cell grid coordinate, low word of the cell key first.
struct CellCoord {
    int y;
    int x;
};

class BGSTerrainNode {
public:
    void* pManager;
    void* handles[5];
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;

    void BuildCellCache(BSScrapArray<TESObjectCELL*>& arCellCache) const;
};

// src: PC_PDB_2019 0x1407c7720
void BGSTerrainNode::BuildCellCache(BSScrapArray<TESObjectCELL*>& arCellCache) const
{
    unsigned int level = (uiNodeState >> 21) & 0x3fc;
    TESWorldSpace* worldSpace = TES_GetWorldSpace(tes_2);
    short baseY = sBaseCellY;
    short baseX = sBaseCellX;
    BSScrapArray<TESObjectCELL*> cellCache;
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&cellCache.allocator);
        BSTArrayBase_InitialReserve(&cellCache.base, functor, 16, 8);
    }
    unsigned int count = cellCache.allocator.capacity;
    for (unsigned int i = 0; i < count; ++i) {
        const div_t& d = div((int)i, (int)level);
        CellCoord coord;
        coord.x = baseX + d.quot;
        coord.y = baseY + d.rem;
        TESObjectCELL* cell = GetCell(worldSpace, coord.x, coord.y);
        unsigned int cap = cellCache.allocator.capacity;
        BSTArrayBase* base = &cellCache.base;
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &cellCache.allocator;
        unsigned int index = base->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), cap, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<TESObjectCELL**>(cellCache.allocator.data) + index) TESObjectCELL*(cell);
    }
    Swap(cellCache.base.size, arCellCache.base.size);
    Swap(cellCache.allocator.allocator, arCellCache.allocator.allocator);
    Swap(cellCache.allocator.data, arCellCache.allocator.data);
    Swap(cellCache.allocator.capacity, arCellCache.allocator.capacity);
}
}   // namespace ns_BGSTerrainNode_BuildCellCache
