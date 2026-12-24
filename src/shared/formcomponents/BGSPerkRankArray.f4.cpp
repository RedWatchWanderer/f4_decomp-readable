// Functions of shared/formcomponents/BGSPerkRankArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x140146630
namespace ns_BGSPerkRankArray_InitComponent {
class TESForm;
class BGSPerk;

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// One perk of a form and its rank.
struct PerkRankData {
    PerkRankData() : pPerk(nullptr), cCurrentRank(1) {}

    static void* operator new[](size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete[](void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    BGSPerk* pPerk;
    int8_t cCurrentRank;
};

// The visit slot of PerkRankVisitor (its vtable's first entry).
typedef BSContainer::ForEachResult (*PerkRankVisitFunc)(void* apVisitor, PerkRankData* apData);

// The vtable of the unit's InitItemPerkRankDataVisitor (a class in an anonymous namespace).  src: RTTI
extern const PerkRankVisitFunc InitItemPerkRankDataVisitor_vftable[];

// InitItemPerkRankDataVisitor: a PerkRankVisitor that initializes each perk entry for its owner form.
struct InitItemPerkRankDataVisitor {
    const PerkRankVisitFunc* pVtable;
    TESForm* pOwner;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase's out-of-line constructor and destructor (not declared in BSTArray.h yet).
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

// The scrap heap block of a BSScrapArray.
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapArrayFunctor {
    const void* const* pVtable;
    BSScrapArrayAllocator* pAllocator;
};

// A dynamic array on the thread's scrap heap.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() { BSTArrayBase_ctor(&static_cast<BSTArrayBase&>(*this)); }
    ~BSScrapArray() {
        if (data) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(&static_cast<BSTArrayBase&>(*this));
    }

    uint32_t GetSize() const { return size; }

    void Add(const T& arItem) {
        ScrapArrayFunctor kFunctor;
        kFunctor.pVtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        kFunctor.pAllocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), capacity, sizeof(T));
        kFunctor.pVtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (uiIndex != (uint32_t)-1) {
            new (&static_cast<T*>(data)[uiIndex]) T(arItem);
        }
    }

    uint32_t GetItemIndex(const T& arItem) const {
        uint32_t uiIndex = (uint32_t)-1;
        uint32_t i = 0;
        if (size) {
            const T* pItem = static_cast<const T*>(data);
            for (; i < size && uiIndex == (uint32_t)-1; ++i, ++pItem) {
                if (*pItem == arItem) {
                    uiIndex = i;
                }
            }
        }
        return uiIndex;
    }
};

// The perks of an actor base, with their ranks.
class BGSPerkRankArray {
public:
    virtual void InitComponent(TESForm* apOwner);

    PerkRankData* pPerksA;   // +0x08
    uint32_t uiPerkCount;    // +0x10
};

// Initializes every perk entry for the owner, then drops the entries without a perk.
// src: PC_PDB_2019 0x140146630
void BGSPerkRankArray::InitComponent(TESForm* apOwner) {
    if (pPerksA) {
        InitItemPerkRankDataVisitor visitor;
        visitor.pVtable = InitItemPerkRankDataVisitor_vftable;
        visitor.pOwner = apOwner;
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        for (uint32_t i = 0; i < uiPerkCount && eResult == BSContainer::FOR_EACH_CONTINUE; ++i) {
            eResult = visitor.pVtable[0](&visitor, &pPerksA[i]);
        }

        const int32_t iPerkCount = uiPerkCount;
        BSScrapArray<uint32_t> indicesToRemoveA;
        for (int32_t i = 0; i < iPerkCount; ++i) {
            if (!pPerksA[i].pPerk) {
                indicesToRemoveA.Add(i);
            }
        }

        if (indicesToRemoveA.GetSize()) {
            if (indicesToRemoveA.GetSize() == uiPerkCount) {
                delete[] pPerksA;
                pPerksA = nullptr;
            } else {
                const uint32_t uiNewCount = uiPerkCount - indicesToRemoveA.GetSize();
                PerkRankData* pNewPerksA = new PerkRankData[uiNewCount];
                uint32_t uiNewIndex = 0;
                for (uint32_t i = 0; i < uiPerkCount; ++i) {
                    if (indicesToRemoveA.GetItemIndex(i) == (uint32_t)-1) {
                        const PerkRankData* pSource = &pPerksA[i];
                        memcpy(&pNewPerksA[uiNewIndex++], pSource, sizeof(PerkRankData));
                    }
                }
                delete[] pPerksA;
                pPerksA = pNewPerksA;
            }
            uiPerkCount -= indicesToRemoveA.GetSize();
        }
    }
}
}   // namespace ns_BGSPerkRankArray_InitComponent

// @f4 0x140146c50
namespace ns_TESFile_GetChunkDataStructStream_PerkRankData {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool TESFile_GetChunkData_void_u_int(SaveSource* a_source, void* a_data, uint32_t a_size);
void PerkRankData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_PerkRankData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        PerkRankData_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_PerkRankData
