// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <algorithm>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <emmintrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x14161e410
namespace ns_BShkbAnimationGraph_BlendPoses {
class hkaSkeleton;
class hkbGeneratorOutput { public: char* m_tracks; bool m_deleteTracks;
    int boneCount() const { return *(int*)(m_tracks+4)>2 && !(m_tracks[0x3c]&16) ? *(short*)(m_tracks+0x32) : 0; }
    hkQsTransformf* pose() const { return (hkQsTransformf*)(m_tracks+*(short*)(m_tracks+0x34)); }
};
class hkaSkeletonUtils { public: static void blendPoses(unsigned,const hkQsTransformf* __restrict,const hkQsTransformf*,float,hkQsTransformf*); };
class hkbGeneratorOutputUtils { public: static void blendOutputs(const hkaSkeleton*,const hkbGeneratorOutput&,const hkbGeneratorOutput&,float,hkbGeneratorOutput&); };
void SetNumData_hkbGeneratorOutput_u_int_hkaSkeleton(hkbGeneratorOutput&,unsigned,const hkaSkeleton*);
class BShkbAnimationGraph { unsigned short BlendPoses(float,hkbGeneratorOutput&,unsigned short) const;
    const hkaSkeleton* skeleton() const { return *(const hkaSkeleton**)(*(char**)((char*)this+0x240)+0x20); }
    hkbGeneratorOutput& previous() const { return **(hkbGeneratorOutput**)((char*)this+0x398); }
    hkbGeneratorOutput& current() const { return **(hkbGeneratorOutput**)((char*)this+0x390); }
};
// src: PC_PDB_2019 0x14161e410
unsigned short BShkbAnimationGraph::BlendPoses(float afPercent,hkbGeneratorOutput& arBlendedOutput,unsigned short ausNumBones) const {
    int oldCount=previous().boneCount();
    int newCount=current().boneCount();
    unsigned short available=(unsigned short)(newCount<oldCount?newCount:oldCount);
    unsigned short count=ausNumBones<available?ausNumBones:available;
    SetNumData_hkbGeneratorOutput_u_int_hkaSkeleton(arBlendedOutput,0,skeleton());
    hkbGeneratorOutputUtils::blendOutputs(skeleton(),previous(),current(),afPercent,arBlendedOutput);
    hkaSkeletonUtils::blendPoses(count,previous().pose(),current().pose(),afPercent,arBlendedOutput.pose());
    SetNumData_hkbGeneratorOutput_u_int_hkaSkeleton(arBlendedOutput,count,skeleton());
    *(float*)(arBlendedOutput.m_tracks+0x38)=1.0f;
    float* weights=(float*)(arBlendedOutput.pose()+*(short*)(arBlendedOutput.m_tracks+0x32));
    for(int i=0;i<count+1;++i) weights[i]=1.0f;
    return count;
}
}   // namespace ns_BShkbAnimationGraph_BlendPoses

// @f4 0x14161eb00
namespace ns_BShkbAnimationGraph_ResetGeneratingInternals {
struct Inner
{
    char pad00[0x20];
    void* handle;                     // 0x20
};

struct Owner
{
    char pad00[0x240];
    Inner* inner;           // 0x240
    char pad248[0x350 - 0x248];
    float minX;                       // 0x350
    float minY;                       // 0x354
    char pad358[0x390 - 0x358];
    void* first;                      // 0x390
    void* second;                     // 0x398
    char pad3a0[0x3ac - 0x3a0];
    uint32_t cleared[2];               // 0x3ac

    void BShkbAnimationGraph_ResetGeneratingInternals();
};

void SetNumData_hkbGeneratorOutput_u_int_hkaSkeleton(void* object, void* arg, void* handle);

void Owner::BShkbAnimationGraph_ResetGeneratingInternals()
{
    cleared[0] = cleared[1] = 0;
    minX = -3.402823466e+38f;
    minY = -3.402823466e+38f;
    if (first)
        SetNumData_hkbGeneratorOutput_u_int_hkaSkeleton(first, 0, inner->handle);
    if (second)
        SetNumData_hkbGeneratorOutput_u_int_hkaSkeleton(second, 0, inner->handle);
}
}   // namespace ns_BShkbAnimationGraph_ResetGeneratingInternals

// @f4 0x141622180
namespace ns_BShkbAnimationGraph_GetTargetImpl {
struct Obj {
    char m_pad_0x0[0x388];
    void* m_value;
};

void* BShkbAnimationGraph_GetTargetImpl(Obj* self) { return self->m_value; }
}   // namespace ns_BShkbAnimationGraph_GetTargetImpl

// @f4 0x141622190
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_BShkbAnimationGraph_SyncFromTargetImpl {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void FromRotation(const NiMatrix3 &rot);
};

class NiAVObject {
public:
    char header[0x30];
    NiTransform m_kLocal;
    char rest[0x148 - 0x70];
    struct BoneEntry *m_pBones;
};

struct BoneEntry {
    NiTransform m_kLocal;
    char pad[0x88 - sizeof(NiTransform)];
    NiAVObject *m_pObject;
    char tail[0xa0 - 0x90];
};

extern const NiTransform NiTransform_IDENTITY;

struct BSFlattenedBoneRef {
    NiAVObject *pObject;
    int iIndex;
    inline const NiTransform *GetLocalTransform() const {
        const NiTransform *result = &NiTransform_IDENTITY;
        if (pObject) {
            if (iIndex >= 0) {
                BoneEntry &entry = pObject->m_pBones[iIndex];
                result = &entry.m_kLocal;
                if (entry.m_pObject)
                    result = &entry.m_pObject->m_kLocal;
            } else {
                result = &pObject->m_kLocal;
            }
        }
        return result;
    }
};

struct hkbGeneratorOutput {
    struct Tracks {
        char masterHeader[0x10];
        struct {
            short capacity, numData, dataOffset, elementSizeBytes;
            float onFraction;
            char flags, type;
            char pad[2];
        } trackHeaders[3];
    } *m_tracks;
    hkQsTransformf *accessPoseLocal() {
        return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->trackHeaders[2].dataOffset);
    }
};

struct hkbCharacter {
    char header[0x30];
    hkbGeneratorOutput *m_generatorOutput;
    char rest[0xd8 - 0x38];
};

extern void NiQuaternion_FromRotation(NiQuaternion *self, const NiMatrix3 &rot);

class BShkbAnimationGraph {
public:
    char header[0x1c8];
    hkbCharacter CharacterInstance;
    BSTArrayHeapAllocator BoneMappingAlloc;
    BSTArrayBase BoneMappingBase;
    void SyncFromTargetImpl();
    const BSFlattenedBoneRef &BoneRef(unsigned i) const { return static_cast<const BSFlattenedBoneRef *>(BoneMappingAlloc.data)[i]; }
};

// src: PC_PDB_2019 0x141622190
void BShkbAnimationGraph::SyncFromTargetImpl() {
    hkQsTransformf *pose = CharacterInstance.m_generatorOutput->accessPoseLocal();
    for (unsigned i = 0; i < BoneMappingBase.size; ++i) {
        if (!BoneRef(i).pObject)
            continue;
        const NiTransform *local = BoneRef(i).GetLocalTransform();
        NiQuaternion niquat;
        NiQuaternion_FromRotation(&niquat, local->m_Rotate);
        hkVector4f pos;
        pos(3) = 0.0f;
        hkQuaternionf &rot = pose[i].m_rotation;
        rot.m_vec(0) = niquat.m_fX;
        rot.m_vec(1) = niquat.m_fY;
        rot.m_vec(2) = niquat.m_fZ;
        rot.m_vec(3) = niquat.m_fW;
        rot.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
        pos(0) = local->m_Translate.x;
        pos(1) = local->m_Translate.y;
        pos(2) = local->m_Translate.z;
        pose[i].m_translation = pos;
    }
}
}   // namespace ns_BShkbAnimationGraph_SyncFromTargetImpl
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141622310
namespace ns_BShkbAnimationGraph_GetStateImpl {
struct BSFixedString_141622310
{
    const char* data;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const char* key, uint32_t seed) throw();
void BSFixedString_operator_assign_BSFixedString(BSFixedString_141622310* self, const BSFixedString_141622310* other) throw();     // BSFixedString::operator=

extern BSFixedString_141622310 StateIDVariableNameSC;

struct Entry
{
    const char* key;
    int value;
    Entry* next;
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;          // 0x04
    uint32_t free;              // 0x08
    uint32_t pad0c;
    Entry* sentinel;  // 0x10
    uint64_t pad18;
    Entry* entries;   // 0x20

    Entry* Find(const BSFixedString_141622310& key) throw()
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key.data, 0);
        Entry* found = 0;
        if (entries)
        {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next)
            {
                do
                {
                    if (e->key == key.data)
                    {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }
};

inline Entry* Find_141622310(Table* table, Entry* entries, uint32_t hash, const char* const* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct NameData
{
    char pad00[0x80];
    Table table;                  // 0x80
    char padA8[0xf0 - 0xa8];
    BSFixedString_141622310* names;         // 0xf0
    uint64_t padF8;
    uint32_t nameCount;                     // 0x100
};

struct IndexData
{
    char pad00[0x10];
    int* indices;           // 0x10
    int count;              // 0x18
};

IndexData* BShkbUtils_GetCurrentVariableSetFromGraph(void* source) throw();

struct Owner
{
    char pad000[0x370];
    NameData* data;       // 0x370
    void* source;                   // 0x378

    bool BShkbAnimationGraph_GetStateImpl(BSFixedString_141622310* out);
};

bool Owner::BShkbAnimationGraph_GetStateImpl(BSFixedString_141622310* out)
{
    IndexData* indexData = BShkbUtils_GetCurrentVariableSetFromGraph(source);
    if (indexData)
    {
        Table* table = &data->table;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, StateIDVariableNameSC.data, 0);
        Entry* found = Find_141622310(table, table->entries, hash, &StateIDVariableNameSC.data);
        int index = 0;
        bool ok = found != 0;
        if (ok)
            index = found->value;
        if (ok && index >= 0 && index < indexData->count)
        {
            int nameIndex = indexData->indices[index];
            if (nameIndex >= 0 && (uint32_t)nameIndex < data->nameCount)
            {
                BSFixedString_operator_assign_BSFixedString(out, &data->names[(uint32_t)nameIndex]);
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_GetStateImpl

// @f4 0x14162a0a0
namespace ns_BSTArray_CopyTo_BShkbAnimationGraph {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

namespace BShkbUtils {
    // A saved hkVector4.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData (field type)
    struct SavedHavokVectorData {
        float x;
        float y;
        float z;
        float w;
    };

    // A saved hkQuaternion.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData (field type)
    struct SavedHavokQuaternionData {
        float x;
        float y;
        float z;
        float w;
    };

    // A saved hkQsTransform: translation, rotation and scale.  src: PC_PDB_2019 (field type)
    struct SavedHavokQsTransformData {
        SavedHavokVectorData Translation;
        SavedHavokQuaternionData Rotation;
        SavedHavokVectorData Scale;
    };

    // The saved state of one look-at bone.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData
    struct SavedLookAtModifierBoneData {
        SavedHavokVectorData CurrentFwdAxisLS;
        SavedHavokQuaternionData CurrentRotMS;
        float fCurrentGain;
        float fDefaultOffsetFwd;
        float fDefaultOffsetVert;
        SavedHavokQsTransformData CustomRefTransformMS;
        SavedHavokQsTransformData CustomRefTransformLS;
        float fCustomOffsetFwd;
        float fCustomOffsetVert;
        SavedHavokQsTransformData CurrentRefTransformMS;
        SavedHavokQsTransformData CurrentRefTransformLS;
        float fCurrentOffsetFwd;
        float fCurrentOffsetVert;
    };
}

// A position in the array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14162a0a0
class Unknown : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    typedef BShkbUtils::SavedLookAtModifierBoneData Item;

    Item* Data() const { return static_cast<Item*>(pBuffer); }

    Unknown_Iterator<const Item> begin() const
    {
        const Item* first = nullptr;
        if (size) {
            first = Data();
        }
        return Unknown_Iterator<const Item>(first);
    }
    Unknown_Iterator<const Item> end() const
    {
        const Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = Data() + size;
        }
        return Unknown_Iterator<const Item>(last);
    }

    void Add(const Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Item));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BSTArray_ConstructItems_u_int_u_int_BShkbUtils_SavedLookAtModifierBoneData(index, 1, item);
        }
    }

    // BSTArray::SetSize.  src: f4decomp_symbols.json
    bool BSTArray_SetSize_BShkbAnimationGraph(uint32_t count);

    // CopyTo: copies every item into arDestArray, growing it when it is shorter.  src: PC_PDB_2019 0x14162a0a0
    bool BSTArray_CopyTo_BShkbAnimationGraph(Unknown& arDestArray) const;

private:
    // Copy-constructs count items from item at index.  src: f4decomp_symbols.json (BSTArray::ConstructItems)
    void BSTArray_ConstructItems_u_int_u_int_BShkbUtils_SavedLookAtModifierBoneData(uint32_t index, uint32_t count, const Item& item);
};

bool Unknown::BSTArray_CopyTo_BShkbAnimationGraph(Unknown& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        arDestArray.BSTArray_SetSize_BShkbAnimationGraph(size);
        return true;
    }
    if (arDestArray.uiAllocSize < size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &arDestArray;
        if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.uiAllocSize, size, sizeof(Item))) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Add(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BShkbAnimationGraph

// @f4 0x14162a3b0
namespace ns_BSTObjectArena_CopyTo_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8 {
class hkbBehaviorGraph;

template <class T>
struct BSTSmartPointerHavokRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>; operator= is out of line, 0x1416391f0)
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);

    T* pPtr;
};

// src: PC_PDB_2019 (LoadedBehavior: the loaded behavior graph)
struct LoadedBehavior
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> spBehaviorGraph;
};

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it (top bit of the size).
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }
    uint32_t QAllocSize() const { return uiAllocSize & 0x7FFFFFFF; }

    uint32_t uiAllocSize;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->QAllocSize();
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* p = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr) {
            if (p >= pCurr->aItems + N && pCurr->pNext)
                p = pCurr->pNext->aItems;
        }
        return const_iterator(p, 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    template <class A>
    bool CopyTo(BSTArray<T, A>& arDestArray) const;

    Page* pHead;          // +08
    Page** ppTail;        // +10
    Page* pCurr;          // +18
    Page* pAvail;         // +20
    char* pCurrAddPos;    // +28
    char* pCurrHeadPos;   // +30
    unsigned int Size;    // +38
};

// src: PC_PDB_2019 0x14162a3b0
template <>
template <>
bool BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<8> >(BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= Size)
    {
        uint32_t uiIndex = 0;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
            arDestArray[uiIndex++] = *kIter;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.Reserve(Size))
    {
        uint32_t uiIndex = 0;
        const uint32_t uiDestSize = arDestArray.size;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSTObjectArena_CopyTo_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8

// @f4 0x14162a600
namespace ns_Find_BShkbAnimationGraph {
namespace BShkbAnimationGraph {
struct PushediStateInfo {
    uint64_t state;
    uint32_t priority;
    uint32_t pad10;
};
}

struct BSTTupleIntPushediStateInfo {
    int First;
    uint8_t pad04[4];
    BShkbAnimationGraph::PushediStateInfo Second;
};

namespace {
struct iStateComparison {
};
}

struct StateInfoArray {
    uint32_t capacityAndFlags;   // 0x00
    uint32_t pad04;              // 0x04
    uint8_t data[8];             // 0x08
    uint32_t pad10[4];           // 0x10
    uint32_t size;               // 0x20
    uint32_t pad24;              // 0x24
};

// src: PC_PDB_2019 0x14162a600
unsigned int Find(StateInfoArray const& arArray, BSTTupleIntPushediStateInfo const& arValue, unsigned int aiStartIndex, iStateComparison const& arFunctor)
{
    unsigned int result = 0xffffffffu;
    for (unsigned int index = aiStartIndex; index < arArray.size && result == 0xffffffffu; ++index) {
        BSTTupleIntPushediStateInfo* entries = (arArray.capacityAndFlags & 0x80000000u) ? (BSTTupleIntPushediStateInfo*)((uint8_t*)&arArray + 8) : *(BSTTupleIntPushediStateInfo**)((uint8_t*)&arArray + 8);
        const BSTTupleIntPushediStateInfo& item = entries[index];
        if (item.First == arValue.First && item.Second.priority == arValue.Second.priority && item.Second.state == arValue.Second.state)
            result = index;
    }
    return result;
}
}   // namespace ns_Find_BShkbAnimationGraph

// @f4 0x14162a680
namespace ns_Find_BShkbAnimationGraph_2 {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t first;
    uint64_t second;
};

int Find_BShkbAnimationGraph(Container* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    while (startIndex < count)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].first == target->first &&
            object->entries[startIndex].second == target->second)
            result = (int)startIndex;
        ++startIndex;
    }
    return result;
}
}   // namespace ns_Find_BShkbAnimationGraph_2

// @f4 0x14162a6e0
namespace ns_Find_BShkbAnimationGraph_3 {
struct Key
{
    uint64_t a;
    uint64_t b;
};

struct KeyArray
{
    char pad00[8];
    Key* data;        // 0x08
    char pad10[8];
    uint32_t size;              // 0x18

    uint32_t Find_BShkbAnimationGraph_2(const Key* key);
};

uint32_t KeyArray::Find_BShkbAnimationGraph_2(const Key* key)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < size && found == 0xffffffff; ++i)
    {
        if (data[i].a == key->a && data[i].b == key->b)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_BShkbAnimationGraph_3

// @f4 0x14162a740
namespace ns_Find_BShkbAnimationGraph_4 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BShkbAnimationGraph_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BShkbAnimationGraph_4

// @f4 0x14162a790
namespace ns_Find_BShkbAnimationGraph_5 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BShkbAnimationGraph_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BShkbAnimationGraph_5

// @f4 0x14162a7e0
namespace ns_FindFirstGreaterEqualSorted_BShkbAnimationGraph {
struct PushediStateInfo
{
    uint64_t stateData[2];
};

struct StateTuple
{
    int First;
    PushediStateInfo Second;
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator
{
protected:
    const void* GetData() const
    {
        return capacityAndFlags & 0x80000000u ? inlineStorage : data;
    }

private:
    uint32_t capacityAndFlags;
    union
    {
        uint8_t inlineStorage[Bytes];
        void* data;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->GetData())[index];
    }
};

struct iStateReverseSortingFunctor
{
    int operator()(const StateTuple& left, const StateTuple& right) const
    {
        if (left.First < right.First)
            return 1;
        if (right.First >= left.First)
            return 0;
        return -1;
    }
};

unsigned int FindFirstGreaterEqualSorted_BShkbAnimationGraph(
    const BSTArray<StateTuple, BSTSmallArrayHeapAllocator<24> >& array,
    const StateTuple& value, const iStateReverseSortingFunctor& compare)
{
    unsigned int found = 0xffffffffu;
    if (array.size == 0) {
        found = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(array.size) - 1;
        while (low <= high && found == 0xffffffffu) {
            const int middle = low + ((high - low) >> 1);
            const int result = compare(value, array[middle]);
            if (result < 0)
                high = middle - 1;
            else if (result > 0)
                low = middle + 1;
            else
                found = static_cast<unsigned int>(middle);
        }
        if (found == 0xffffffffu)
            found = static_cast<unsigned int>(low);
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BShkbAnimationGraph

// @f4 0x14162a870
namespace ns_FindFirstGreaterEqualSorted_BShkbAnimationGraph_2 {
// src: PC_PDB_2019 0x14162a870
// Binary search (FindFirstGreaterEqualSorted) over a reverse-sorted small array of iState entries.

struct PushediStateInfo
{
    uint64_t field00;
    uint64_t field08;
};

struct StateTuple
{
    int First;
    int pad04;
    PushediStateInfo Second;
};

struct SmallStateArray
{
    uint32_t uiCapacityAndFlags;
    uint32_t pad04;
    union
    {
        StateTuple* pHeap;
        uint8_t kLocal[24];
    };
    uint32_t uiSize;

    const StateTuple* GetData() const
    {
        return (uiCapacityAndFlags & 0x80000000u)
            ? reinterpret_cast<const StateTuple*>(kLocal)
            : pHeap;
    }

    const StateTuple& operator[](uint32_t i) const
    {
        return GetData()[i];
    }
};

struct iStateReverseSortingFunctor
{
    int operator()(const StateTuple& a, const StateTuple& b) const
    {
        if (a.First < b.First)
            return 1;
        if (b.First >= a.First)
            return 0;
        return -1;
    }
};

unsigned int FindFirstGreaterEqualSorted_BShkbAnimationGraph_2(const SmallStateArray& arArray, const StateTuple& arValue, const iStateReverseSortingFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    if (arArray.uiSize == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.uiSize) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCmp = arFunctor(arValue, arArray[iMid]);
            if (iCmp < 0)
                iHigh = iMid - 1;
            else if (iCmp > 0)
                iLow = iMid + 1;
            else {
                iFound = iMid;
                arbFoundExact = true;
            }
        }
        if (iFound == -1)
            iFound = iLow;
    }
    return iFound;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BShkbAnimationGraph_2

// @f4 0x14162a940
namespace ns_BSTArray_ForEach_NonTransControllerSyncFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class hkbGeneratorOutput;

// A controller that runs outside the bone transforms.  src: PC_PDB_2019 (class name).  Reasoned virtual functions.
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController();
    virtual void Reset();
    virtual void SyncOutput(hkbGeneratorOutput& arOutput);
};

// src: PC_PDB_2019 (class and field names)
class NonTransControllerSyncFunctor {
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController)
    {
        if (apController) {
            apController->SyncOutput(rOutput);
        }
        return BSContainer::Continue;
    }

    hkbGeneratorOutput& rOutput;
};

// src: PC_PDB_2019 0x14162a940
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>::ForEach(NonTransControllerSyncFunctor&);
}   // namespace ns_BSTArray_ForEach_NonTransControllerSyncFunctor

// @f4 0x14162a9a0
namespace ns_BSTArray_ForEach_NonTransControllerTargetFinder {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class NiAVObject;

// src: Havok SDK (class and member names).  Only the float slot names are used here.
class hkaSkeleton {
public:
    hkUint8 m_unk00[0x58];
    hkArray<const char*> m_floatSlots;   // hkStringPtr: one tagged char pointer each
};

// A controller that runs outside the bone transforms.  src: PC_PDB_2019 (class and member names).  Reasoned fields.
class BShkNonTransformController {
public:
    // What a controller is built from: the float slot name it drives and the scene root.
    class ConstructionInfo {
    public:
        struct Target {
            uint8_t unk00[0x4c];
        };

        const char* const* pSlotName;
        NiAVObject* pRoot;
        uint8_t unk10[0x54 - 0x10];
        Target kTarget;

    protected:
        friend class NonTransControllerTargetFinder;
        void ParseName();
    };

    virtual ~BShkNonTransformController();
    virtual void Reset();
    virtual void SyncOutput(void* apOutput);
    virtual void FindTarget(ConstructionInfo::Target& arTarget, NiAVObject* apRoot);

    int iFloatSlot;
};

// src: PC_PDB_2019 (class and field names)
class NonTransControllerTargetFinder {
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController)
    {
        if (apController && static_cast<unsigned int>(apController->iFloatSlot) < uiFloatSlots) {
            BShkNonTransformController::ConstructionInfo kInfo;
            kInfo.pSlotName = &pSkeleton->m_floatSlots[apController->iFloatSlot];
            kInfo.ParseName();
            kInfo.pRoot = pRoot;
            apController->FindTarget(kInfo.kTarget, kInfo.pRoot);
        }
        return BSContainer::Continue;
    }

    hkRefPtr<const hkaSkeleton> pSkeleton;
    NiAVObject* pRoot;
    unsigned int uiFloatSlots;
};

// src: PC_PDB_2019 0x14162a9a0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>::ForEach(NonTransControllerTargetFinder&);
}   // namespace ns_BSTArray_ForEach_NonTransControllerTargetFinder

// @f4 0x14162aba0
namespace ns_BSTScatterTableBase_ForEachImpl_SaveVariablesFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: variable names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class VariableTable {
public:
    struct Entry {
        BSFixedString key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::SaveVariablesFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_SaveVariablesFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Saves each variable.  src: modding community (Buffout 4 PDB, name)
struct SaveVariablesFunctor {
    // SaveVariablesFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult SaveVariablesFunctor_operator_call(BSFixedString& key, int32_t value);

    BSContainer::ForEachResult operator()(BSFixedString& key, int32_t& value) { return SaveVariablesFunctor_operator_call(key, value); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void VariableTable::BSTScatterTableBase_ForEachImpl_SaveVariablesFunctor<SaveVariablesFunctor>(SaveVariablesFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_SaveVariablesFunctor

// @f4 0x14162ad10
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const void* data;
};

class BGSMaterialSwap {
public:
    struct Entry {
        BSFixedString material;
        float colorRemappingIndex;
    };
};

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;

private:
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* result = nullptr;
        if (apTable) {
            const Entry* entry = apTable + (auiHashValue & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>
    ScatterEntry;
typedef BSTScatterTableTraits<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage,
                             BSTScatterTableDefaultHashPolicy<BSFixedString>,
                             BSTScatterTableHeapAllocator<ScatterEntry>, 8> ScatterTraits;

// src: PC_PDB_2019 0x14162ad10
template <>
template <>
bool BSTScatterTableKernel<ScatterTraits>::GetAt(const ScatterEntry* apTable, unsigned int auiHashValue,
                                                const BSFixedString& aKey, BGSMaterialSwap::Entry& aValue) const
{
    const ScatterEntry* entry = FindEntry(apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph

// @f4 0x14162ada0
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_2 {
// src: PC_PDB_2019 0x14162ada0
// BSTScatterTableKernel<BSFixedString -> BShkbUtils::SavedDirectAtModifierData>::GetAt<SavedDirectAtModifierData>
// (BSAnimation/BShkbAnimationGraph.cpp): finds the key's entry and copies its value out; true when found.

namespace BSStringPool
{
    struct Entry;
}

// src: PC_PDB_2019 (BSFixedString, reduced: pooled strings compare by entry)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }

    BSStringPool::Entry* pData;
};

namespace BShkbUtils
{
    // src: PC_PDB_2019 (BShkbUtils::SavedHavokVectorData)
    struct SavedHavokVectorData
    {
        float x;
        float y;
        float z;
        float w;
    };

    // src: PC_PDB_2019 (BShkbUtils::SavedHavokQsTransformData, 0x30 bytes: translation, rotation, scale)
    struct SavedHavokQsTransformData
    {
        SavedHavokVectorData Translation;
        SavedHavokVectorData Rotation;
        SavedHavokVectorData Scale;
    };

    // src: PC_PDB_2019 (BShkbUtils::SavedDirectAtModifierData)
    struct SavedDirectAtModifierData
    {
        bool bFirstModify;                                  // 00
        float fHeadingOffset;                               // 04
        float fPitchOffset;                                 // 08
        bool bUseSourceBonePoseCapture;                     // 0c
        float fSourceBonePoseGain;                          // 10
        SavedHavokQsTransformData SourceBonePoseCapture;    // 14
        SavedHavokQsTransformData SourceBonePose;           // 44
        SavedHavokVectorData SourceBoneDirWS;               // 74
        bool SnapToTarget;                                  // 84
    };
}

// src: PC_PDB_2019 (BSTScatterTable building blocks)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef HashPolicy hash_policy;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, V& aValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

    unsigned int uiSize;           // 04
    unsigned int uiFree;           // 08
    unsigned int uiLastFree;       // 0c
    entry_type* pTerminator;       // 10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData,
                                                                                 BSTScatterTableDefaultKVStorage> >,
                              8>
    SavedDirectAtModifierTableTraits;

template bool BSTScatterTableKernel<SavedDirectAtModifierTableTraits>::GetAt<BShkbUtils::SavedDirectAtModifierData>(
    const SavedDirectAtModifierTableTraits::entry_type* apTable, unsigned int auiHashValue, const BSFixedString& aKey,
    BShkbUtils::SavedDirectAtModifierData& aValue) const;
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_2

// @f4 0x14162aea0
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_3 {
struct TextPart;
void BSTArray_CopyTo_BShkbAnimationGraph(const TextPart* source, TextPart* destination) throw();

// A part of a value that is copied by the engine's own code.
struct TextPart {
    TextPart& operator=(const TextPart& other) throw()
    {
        BSTArray_CopyTo_BShkbAnimationGraph(&other, this);
        return *this;
    }

    uint64_t storage[4];
};

// What the table stores for a key.
struct TableValue {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint32_t number;
    uint8_t flag3;
    TextPart first;
    TextPart second;
};

// A slot of the table: the key, the value and the chain link (null while the slot is free).
struct TableEntry {
    uint64_t key;
    TableValue value;
    TableEntry* next;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    TableEntry* Find(TableEntry* entries, uint32_t hash, const uint64_t& key) const throw()
    {
        TableEntry* found = 0;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_3(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue* value) const throw();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TableEntry* sentinel;
};

// Looks the key up and copies its value out; false when the key is not in the table.
bool ScatterTableState::BSTScatterTableKernel_GetAt_BShkbAnimationGraph_3(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue* value) const throw()
{
    TableEntry* found = Find(entries, hash, key);
    bool present = found != 0;
    if (present) {
        *value = found->value;
    }
    return present;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_3

// @f4 0x14162af60
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_4 {
struct HashEntry5 {
    void* key;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    HashEntry5* next;
};

struct HashTable5 {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry5* end;
};

struct Payload5 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
};

bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_4(HashTable5* table, HashEntry5* buckets, uint32_t hash, void** key, Payload5* out)
{
    HashEntry5* found = 0;
    if (buckets != 0) {
        HashEntry5* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out->a = found->unk08;
        out->b = found->unk0c;
        out->c = found->unk10;
        out->d = found->unk14;
        out->e = found->unk18;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_4

// @f4 0x14162aff0
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_5 {
struct Entry
{
    uint64_t key;                     // 0x00
    char name[8];                     // 0x08
    uint64_t data;                    // 0x10
    uint32_t dword18;                 // 0x18
    uint16_t w1c;                     // 0x1c
    uint16_t w1e;                     // 0x1e
    uint16_t w20;                     // 0x20
    uint16_t w22;                     // 0x22
    char pad24[4];
    Entry* next;            // 0x28
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry* sentinel;        // 0x10
};

struct Out
{
    char name[8];                     // 0x00
    uint64_t data;                    // 0x08
    uint32_t dword10;                 // 0x10
    uint16_t w14;                     // 0x14
    uint16_t w16;                     // 0x16
    uint16_t w18;                     // 0x18
    uint16_t w1a;                     // 0x1a
};

void* BSFixedString_operator_assign_BSFixedString(void* dst, void* src) throw();

static Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint64_t* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_5(Table* table, Entry* entries, uint32_t hash, const uint64_t* key, Out* out)
{
    Entry* found = Find(table, entries, hash, key);
    bool ok = found != 0;
    if (ok)
    {
        BSFixedString_operator_assign_BSFixedString(out, found->name);
        out->data = found->data;
        out->dword10 = found->dword18;
        out->w14 = found->w1c;
        out->w16 = found->w1e;
        out->w18 = found->w20;
        out->w1a = found->w22;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_5

// @f4 0x14162b0b0
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_6 {
// src: PC_PDB_2019 0x14162b0b0
typedef unsigned int UInt32;
typedef unsigned long long UInt64;

struct BSStringPool { struct Entry; };

class BSFixedString
{
public:
	BSStringPool::Entry* pData;

	bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }
};

namespace BShkbUtils
{
	struct SavedHavokQsTransformData
	{
		float fRotation[4];
		float fTranslation[4];
		float fScale[4];
	};

	struct SavedSyncClipGenData
	{
		SavedHavokQsTransformData StartWS;
		SavedHavokQsTransformData StartMS;
		SavedHavokQsTransformData EndWS;
		float fCurrentLerp;
		bool bLeadChar;
		bool bAtMark;
	};
}

struct BSTScatterTableDefaultKVStorage {};
template <class TKey> struct BSTScatterTableDefaultHashPolicy {};
template <class TEntry> struct BSTScatterTableScrapAllocator {};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
	TKey key;
	TValue value;
	BSTScatterTableEntry<TKey, TValue, TStorage>* pNext;
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TAllocator, int N>
struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> SyncClipEntry;

template <class TTraits>
class BSTScatterTableKernel
{
public:
	template <class TValue>
	bool GetAt(const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* apTable,
		UInt32 auiHashValue, const BSFixedString& aKey, TValue& aValue) const;

	UInt32 uiUnk0;
	UInt32 uiSize;
	UInt32 uiFree;
	UInt32 uiLastFree;
	SyncClipEntry* pTerminator;
};

extern "C" void* memcpy(void*, const void*, UInt64);

template <class TTraits>
template <class TValue>
bool BSTScatterTableKernel<TTraits>::GetAt(
	const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* apTable,
	UInt32 auiHashValue, const BSFixedString& aKey, TValue& aValue) const
{
	const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* pEntry = 0;

	if (apTable)
	{
		const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* pFound =
			&apTable[auiHashValue & (uiSize - 1)];

		if (pFound != 0 && pFound->pNext != 0)
		{
			do
			{
				if (pFound->key == aKey)
				{
					pEntry = pFound;
					break;
				}

				pFound = pFound->pNext;
			}
			while (pFound != 0 && pFound != pTerminator);
		}
	}

	bool bFound = pEntry != 0;

	if (bFound)
		memcpy(&aValue, &pEntry->value, sizeof(TValue));

	return bFound;
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedSyncClipGenData,
	BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
	BSTScatterTableScrapAllocator<SyncClipEntry>, 8> > SyncClipKernel;

template bool SyncClipKernel::GetAt<BShkbUtils::SavedSyncClipGenData>(
	const SyncClipEntry*, UInt32, const BSFixedString&, BShkbUtils::SavedSyncClipGenData&) const;
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_6

// @f4 0x14162b1b0
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_7 {
struct HashEntry {
    uint64_t key;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry* end;
};

struct Value {
    uint32_t data[24];
};

bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_7(HashTable* table, HashEntry* buckets, uint32_t hash, uint64_t* key, Value* out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint64_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out->data[0] = found->unk08;
        out->data[1] = found->unk0c;
        out->data[2] = found->unk10;
        out->data[3] = found->unk14;
        out->data[4] = found->unk18;
        out->data[5] = found->unk1c;
        out->data[6] = found->unk20;
        out->data[7] = found->unk24;
        out->data[8] = found->unk28;
        out->data[9] = found->unk2c;
        out->data[10] = found->unk30;
        out->data[11] = found->unk34;
        out->data[12] = found->unk38;
        out->data[13] = found->unk3c;
        out->data[14] = found->unk40;
        out->data[15] = found->unk44;
        out->data[16] = found->unk48;
        out->data[17] = found->unk4c;
        out->data[18] = found->unk50;
        out->data[19] = found->unk54;
        out->data[20] = found->unk58;
        out->data[21] = found->unk5c;
        out->data[22] = found->unk60;
        out->data[23] = found->unk64;
        out->data[24] = found->unk68;
        out->data[25] = found->unk6c;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_7

// @f4 0x14162b2c0
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_8 {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.

struct ScatterEntry
{
    unsigned long long key;
    unsigned char value;
    ScatterEntry* next;
};

struct ScatterTable
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int unk0C;
    ScatterEntry* sentinel;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_8(ScatterTable* table, ScatterEntry* entries, unsigned int hash, const unsigned long long* key, unsigned char* out)
{
    ScatterEntry* entry = table->FindEntry(entries, hash, *key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_8

// @f4 0x14162b330
namespace ns_BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed) throw();

struct Entry
{
    uint64_t key;                     // 0x00
    int value;                        // 0x08
    uint32_t pad0c;
    Entry* next;            // 0x10
};

struct Table
{
    char pad00[0x4];
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry* sentinel;        // 0x10
    uint64_t pad18;
    Entry* entries;         // 0x20
};

inline Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint64_t* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct IndexData
{
    char pad00[0x10];
    int* indices;                     // 0x10
    int count;                        // 0x18
    int pad1c;
    __m128* values;                   // 0x20
};

struct Data
{
    char pad00[0x80];
    Table table;            // 0x80
};

IndexData* BShkbUtils_GetCurrentVariableSetFromGraph(void* source) throw();

struct Owner
{
    char pad000[0x370];
    Data* data;             // 0x370
    void* source;                     // 0x378

    bool BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf(const uint64_t* key, __m128* out);
};

bool Owner::BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf(const uint64_t* key, __m128* out)
{
    IndexData* indexData = BShkbUtils_GetCurrentVariableSetFromGraph(source);
    if (indexData)
    {
        Table* table = &data->table;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
        Entry* found = Find(table, table->entries, hash, key);
        int index = 0;
        bool ok = found != 0;
        if (ok)
            index = found->value;
        if (ok && index >= 0 && index < indexData->count)
        {
            *out = indexData->values[indexData->indices[index]];
            return true;
        }
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf

// @f4 0x14162b520
namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_int {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b520
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<int>(const BSFixedString& arVarName, int& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    arVal = set->words[index];
    return true;
}
}   // namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_int

// @f4 0x14162b600
namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_float {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b600
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<float>(const BSFixedString& arVarName, float& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    float real;
    memcpy(&real, &set->words[index], sizeof(real));
    arVal = real;
    return true;
}
}   // namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_float

// @f4 0x14162b6e0
namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_bool {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b6e0
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<bool>(const BSFixedString& arVarName, bool& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    arVal = set->words[index] != 0;
    return true;
}
}   // namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_bool

// @f4 0x14162b7c0
namespace ns_BSTScatterTableBase_KillTable_void_short_short_bool_BShkbAnimationGraph {
// BSTScatterTableBase_KillTable_void_short_short_bool_BShkbAnimationGraph: empties a scatter table with 16-bit keys: every entry in use is handed (key and value) to the given
// function and marked free; when asked, the entry block goes back to the table's scrap allocator (ScrapHeap_Deallocate,
// ScrapHeap::Deallocate per CommonLibF4 id 923307) and the table is left without entries and capacity (a table without
// entries just loses its capacity); the free count and the free index then take the capacity. The table is a private
// stand-in of BSTScatterTable (CommonLibF4 BSTHashMap.h) with field names in own words.

class ScrapAllocator
{
public:
    void ScrapHeap_Deallocate(void* block);   // ScrapHeap::Deallocate (src: CommonLibF4 id 923307)
};

class ScatterTable
{
public:
    struct Value
    {
        uint8_t unknown000[0x6];
    };

    struct Entry
    {
        uint16_t key;
        Value value;
        Entry* next;
    };

    typedef void (*Visit)(const uint16_t& key, const Value& value);

    void BSTScatterTableBase_KillTable_void_short_short_bool_BShkbAnimationGraph(Visit visit, bool freeMemory);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint8_t unknown010[0x8];
    ScrapAllocator* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable_void_short_short_bool_BShkbAnimationGraph(Visit visit, bool freeMemory)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                visit(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeMemory)
        {
            allocator->ScrapHeap_Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_short_short_bool_BShkbAnimationGraph

// @f4 0x14162b860
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_short_bool {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_void_BSFixedString_short_bool(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_short_bool

// @f4 0x14162b900
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_float_bool_BShkbAnimationGraph {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_void_BSFixedString_float_bool_BShkbAnimationGraph(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_float_bool_BShkbAnimationGraph

// @f4 0x14162b9a0
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_ClipGeneratorSaveData_bool {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    uint64_t unk10;
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, BSFixedString* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_ClipGeneratorSaveData_bool(HashMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_ClipGeneratorSaveData_bool

// @f4 0x14162ba60
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedDirectAtModifierData_bool {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* data;
    void* end;
};

struct Node {
    uint8_t unk00[8];
    uint8_t unk08[0x88];
    void* unk90;
};

extern "C" void BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedDirectAtModifierData_bool(Cls* self, void (*callback)(void*, void*), uint8_t flag)
{
    Node* node = static_cast<Node*>(self->end);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk90 != nullptr) {
                    callback(node, node->unk08);
                    node->unk90 = nullptr;
                    BSFixedString_dtor(node);
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x98);
            } while (count != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->data, self->end);
            self->count = 0;
            self->end = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t n = self->count;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedDirectAtModifierData_bool

// @f4 0x14162bb10
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedLayerGeneratorData_bool {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedLayerGeneratorData_bool(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedLayerGeneratorData_bool

// @f4 0x14162bca0
namespace ns_BSTScatterTableBase_KillTable_BShkbAnimationGraph {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* unk18;
    void* unk20;
};

extern "C" void BSTScatterTableBase_KillTable_BShkbAnimationGraph(Cls* self, void (*callback)(void*, void*), uint8_t flag)
{
    void* rsi = self->unk20;
    if (rsi != nullptr) {
        uint32_t ebp = self->count;
        if (ebp != 0) {
            uint8_t* rbx = static_cast<uint8_t*>(rsi) + 8;
            do {
                --ebp;
                if (*reinterpret_cast<void**>(rbx + 0x10) != nullptr) {
                    callback(rsi, rbx);
                    *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
                    BSFixedString_dtor(rbx);
                    BSFixedString_dtor(rsi);
                }
                rsi = static_cast<uint8_t*>(rsi) + 0x20;
                rbx += 0x20;
            } while (ebp != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t eax = self->count;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BShkbAnimationGraph

// @f4 0x14162bd60
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_bool {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x8];
    void* unk18;
    void* unk20;
};

struct Node {
    uint8_t unk00[0x8];
    uint8_t unk08[0x18];
    void* unk20;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_bool(Cls* self, void (*callback)(void*, void*), uint8_t flag)
{
    Node* node = static_cast<Node*>(self->unk20);
    if (node != nullptr) {
        uint32_t n = self->count;
        if (n != 0) {
            do {
                --n;
                if (node->unk20 != nullptr) {
                    callback(node, reinterpret_cast<uint8_t*>(node) + 8);
                    node->unk20 = nullptr;
                    BSFixedString_dtor(node);
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x28);
            } while (n != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_bool

// @f4 0x14162be00
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedStateMachineData_bool {
void BSFixedString_dtor(void** string);

// One chained hash-map slot with a string key and a script value.  src: reasoned name
struct MapEntry
{
    void* key;                      // 0x00
    void* value;                    // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    MapEntry* next;       // 0x28
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, void** value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedStateMachineData_bool(HashMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(&entry->value);
                    BSFixedString_dtor(&entry->key);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedStateMachineData_bool

// @f4 0x14162bec0
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedSyncClipGenData_bool {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void ScrapHeap_Deallocate(void* heap, void* block) throw();

struct Element
{
    BSFixedString name;         // 0x00
    void* shared;               // 0x08
    char pad10[0x90];
    void* owner;                // 0xa0
};

typedef void (*Callback)(Element* element, void** shared);

struct Owner
{
    char pad00[4];
    uint32_t count;             // 0x04
    uint32_t used;              // 0x08
    uint32_t used2;             // 0x0c
    char pad10[8];
    void* heap;                 // 0x18
    Element* elements; // 0x20

    void BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedSyncClipGenData_bool(Callback callback, bool freeMemory);
};

void Owner::BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedSyncClipGenData_bool(Callback callback, bool freeMemory)
{
    Element* e = elements;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->owner)
                {
                    callback(e, &e->shared);
                    e->owner = 0;
                    e->name.~BSFixedString();
                }
                ++e;
            } while (n);
        }
        if (freeMemory)
        {
            ScrapHeap_Deallocate(heap, elements);
            count = 0;
            elements = 0;
        }
    }
    else
    {
        count = 0;
    }
    used = count;
    used2 = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedSyncClipGenData_bool

// @f4 0x14162bf70
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedTweenerModifierData_bool {
struct BSFixedString {
    void* m_pData;
    ~BSFixedString();
};

struct SavedTweenerModifierData {
    unsigned char _pad[0x68];
};

struct ScatterEntry {
    BSFixedString            key;     // +0x00
    SavedTweenerModifierData value;   // +0x08
    unsigned long long       hash;    // +0x70
};                                    // 0x78

struct ScrapHeap {
    void Deallocate(void* p);
};

struct ScatterTable {
    unsigned char _pad0[4];   // +0x00
    unsigned int  count;      // +0x04
    unsigned int  num;        // +0x08
    unsigned int  occupied;   // +0x0c
    unsigned char _pad1[8];   // +0x10
    ScrapHeap*    heap;       // +0x18
    ScatterEntry* pTable;     // +0x20

    void KillTable(void (&aFunctor)(BSFixedString const&, SavedTweenerModifierData const&), bool abFreeMemory);
};

// src: PC_PDB_2019 0x14162bf70
void ScatterTable::KillTable(void (&aFunctor)(BSFixedString const&, SavedTweenerModifierData const&), bool abFreeMemory)
{
    ScatterEntry* p = this->pTable;
    if (p)
    {
        unsigned int n = this->count;
        while (n--)
        {
            if (p->hash)
            {
                aFunctor(p->key, p->value);
                p->hash = 0;
                p->key.~BSFixedString();
            }
            ++p;
        }
        if (abFreeMemory)
        {
            this->heap->Deallocate(this->pTable);
            this->count = 0;
            this->pTable = 0;
        }
    }
    else
    {
        this->count = 0;
    }
    unsigned int c = this->count;
    this->num = c;
    this->occupied = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedTweenerModifierData_bool

// @f4 0x14163f1f0
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_14 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint8_t pad[8]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining string-pair items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) { curItem->~Item(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_14

// @f4 0x14163f350
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_15 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t a;
    uint64_t b;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_15

// @f4 0x14163f4a0
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ClearFront {
struct FreeListPage
{
    void* slots[32];
    FreeListPage* next;
};

struct PagedFreeList
{
    void* allocator;
    FreeListPage* head;
    FreeListPage** tailLink;
    FreeListPage* lastPage;
    FreeListPage* recycledPages;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(PagedFreeList* list, FreeListPage* page);

void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ClearFront(PagedFreeList* list, bool releasePage)
{
    ++list->readCursor;
    FreeListPage*& head = list->head;
    FreeListPage* page = head;
    FreeListPage** nextLink = &page->next;
    if (reinterpret_cast<uintptr_t>(list->readCursor) >= reinterpret_cast<uintptr_t>(nextLink)) {
        FreeListPage* next = *nextLink;
        if (page == list->lastPage) {
            list->tailLink = &head;
            list->writeCursor = 0;
            list->readCursor = 0;
            list->lastPage = 0;
        } else {
            list->readCursor = next->slots;
        }

        if (releasePage) {
            BSTObjectArenaScrapAlloc_Deallocate(list, page);
        } else {
            *nextLink = list->recycledPages;
            list->recycledPages = head;
        }
        head = next;
    }
    --list->count;
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x14163f530
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph {
struct BlockQueueStorage
{
    void* owner;
    char* block;
    void* blockMap;
    void* allocator;
    void* endBlock;
    void* endEntry;
    char* cursor;
    unsigned int count;
};

extern void BSFixedString_dtor(void* entry);
extern void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph(BlockQueueStorage* queue, unsigned char releaseBlock);

// src: reasoned name; destroys a sixteen-byte queue entry and advances across block boundaries.
void DestroyAndAdvanceQueueEntry(BlockQueueStorage* queue, unsigned char releaseBlock)
{
    BSFixedString_dtor(queue->cursor);
    queue->cursor += 16;
    if (queue->cursor >= queue->block + 512)
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph(queue, releaseBlock);
    --queue->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph

// @f4 0x14163f580
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_2 {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void BSFixedString_dtor(void* object);
void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_2(Pool* pool, bool flag);

void BSTObjectArena_ClearFront_BShkbAnimationGraph(Pool* pool, bool flag) {
    Slot* slot = pool->cursor;
    BSFixedString_dtor(&slot->field_8);
    BSFixedString_dtor(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_2(pool, flag);
    }
    --pool->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_2

// @f4 0x14163f5e0
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_3 {
class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_() throw();

    const char* data;
};

struct Element
{
    BSFixedString_dtor_ name;
    char pad[0x88];
};

class Pool
{
public:
    void BSTObjectArena_ClearFront_BShkbAnimationGraph_2(uint8_t flag);

    char pad00[8];
    char* base;                         // 0x08
    char pad10[0x20];
    Element* current;         // 0x30
    uint32_t count;                     // 0x38
};

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_3(Pool* pool, uint8_t flag);

void Pool::BSTObjectArena_ClearFront_BShkbAnimationGraph_2(uint8_t flag)
{
    current->name.~BSFixedString_dtor_();
    ++current;
    if ((char*)current >= base + 0x1200)
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_3(this, flag);
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_3

// @f4 0x14163f630
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_4 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_4(Object* object, bool flag);

void BSTObjectArena_ClearFront_BShkbAnimationGraph_3(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_4(object, flag);
    --object->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_4

// @f4 0x14163f680
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_5 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;                 // 0x18

    void Clear() throw()
    {
        if (data) {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct Entry {
    BSFixedString name;                // 0x00
    uint8_t pad08[0x10];
    ScrapArray first;        // 0x18
    ScrapArray second;       // 0x38

    void Destroy() throw()
    {
        second.Clear();
        first.Clear();
        name.~BSFixedString();
    }
};

struct Pool {
    uint8_t pad00[8];
    uint8_t* block;                    // 0x08
    uint8_t pad10[0x20];
    Entry* head;             // 0x30
    int32_t count;                     // 0x38

    void BSTObjectArena_ClearFront_BShkbAnimationGraph_4(bool freeMemory);
};

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_5(Pool* pool, bool freeMemory) throw();

void Pool::BSTObjectArena_ClearFront_BShkbAnimationGraph_4(bool freeMemory)
{
    head->Destroy();
    head = (Entry*)((uint8_t*)head + sizeof(Entry));
    if ((uint8_t*)head >= block + 0xb00)
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_5(this, freeMemory);
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_5

// @f4 0x14163f720
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_6 {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void BSFixedString_dtor(void* object);
void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_6(Pool* pool, bool flag);

void BSTObjectArena_ClearFront_BShkbAnimationGraph_5(Pool* pool, bool flag) {
    Slot* slot = pool->cursor;
    BSFixedString_dtor(&slot->field_8);
    BSFixedString_dtor(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_6(pool, flag);
    }
    --pool->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_6

// @f4 0x14163f780
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_7 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_7(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    void* unk30;
    int32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_BShkbAnimationGraph_6(Cls* self, uint8_t flag)
{
    BSFixedString_dtor(self->unk30);
    void* rax = self->unk08;
    self->unk30 = static_cast<uint8_t*>(self->unk30) + 0x20;
    rax = static_cast<uint8_t*>(rax) + 0x400;
    if (self->unk30 >= rax) {
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_7(self, flag);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_7

// @f4 0x14163f7d0
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_8 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_8(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_BShkbAnimationGraph_7(Cls* self, uint8_t flag)
{
    uint64_t rbx = self->unk30;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
    BSFixedString_dtor(reinterpret_cast<void*>(rbx));
    uint64_t rax = self->unk08 + 0x500;
    self->unk30 += 0x28;
    if (self->unk30 >= rax) {
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_8(self, flag);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_8

// @f4 0x14163f830
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_9 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_9(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_BShkbAnimationGraph_8(Cls* self, uint8_t flag)
{
    BSFixedString_dtor(reinterpret_cast<void*>(self->unk30));
    uint64_t limit = self->unk08 + 0x1400;
    self->unk30 += 0xa0;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_9(self, flag);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_9

// @f4 0x14163f880
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_10 {
// Destroys one BSFixedString in place.
void BSFixedString_dtor(void* a_item);
// Drops the arena's head page, recycling or freeing it.
void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_10(void* a_arena, bool a_freeMemory);

// Arena of BSTTuple<BSFixedString, SavedTweenerModifierData>, 32 items per page
//   // src: PDB 1.10.155
namespace saved
{
	// One page: 32 items followed by the link to the next page.
	struct Page
	{
		unsigned char items[0x70 * 32];  // 0x000
		Page* next;                      // 0xE00
	};

	struct Arena
	{
		void* scrapHeap;   // 0x00
		Page* head;        // 0x08
		Page** headLink;   // 0x10
		Page* tail;        // 0x18
		Page* freeList;    // 0x20
		unsigned char* end;  // 0x28
		unsigned char* begin; // 0x30
		uint32_t size;     // 0x38
	};
}

// Arena<...>::ClearFront(bool)  // src: PDB 1.10.155
void BSTObjectArena_ClearFront_BShkbAnimationGraph_9(saved::Arena* a_arena, bool a_freeMemory)
{
	BSFixedString_dtor(a_arena->begin);
	saved::Page* head = a_arena->head;
	a_arena->begin += 0x70;
	if (a_arena->begin >= reinterpret_cast<unsigned char*>(&head->next))
		BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_10(a_arena, a_freeMemory);
	--a_arena->size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_10

// @f4 0x14163f8d0
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_11 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_11(uint64_t, uint32_t);

void BSTObjectArena_ClearFront_BShkbAnimationGraph_10(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    BSFixedString_dtor(value1 + 0x8);
    BSFixedString_dtor(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 16);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value6 < (value4 + 0x200))) {
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_11(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
    return;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_11

// @f4 0x14163f930
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_12 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_12(Object* object, bool flag);

void BSTObjectArena_ClearFront_BShkbAnimationGraph_11(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_12(object, flag);
    --object->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_12

// @f4 0x14163f980
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ClearFront {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    uint8_t pad10[0x20];
    Object2* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};


void* BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(Object*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ClearFront(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m30->m0 != 0)
    {
        HkRemoveReference(apArg1->m30->m0);
    }
    Object3* value = apArg1->m8;
    (*(__int64*)&apArg1->m30) += 8;
    if ((void*)apArg1->m30 >= (void*)&value->m100)
    {
        BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(apArg1, apArg2);
    }
    --apArg1->m38;
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x14163fa10
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_13 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_13(uint64_t, uint32_t);

void BSTObjectArena_ClearFront_BShkbAnimationGraph_12(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    BSFixedString_dtor(value1 + 0x30);
    BSFixedString_dtor(value1 + 0x28);
    BSFixedString_dtor(value1 + 0x18);
    BSFixedString_dtor(value1 + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 0x48);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value8 < (value6 + 0x900))) {
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_13(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
    return;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_13

// @f4 0x14163fa90
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_14 {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void BSFixedString_dtor(void* object);
void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_14(Pool* pool, bool flag);

void BSTObjectArena_ClearFront_BShkbAnimationGraph_13(Pool* pool, bool flag) {
    Slot* slot = pool->cursor;
    BSFixedString_dtor(&slot->field_8);
    BSFixedString_dtor(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_14(pool, flag);
    }
    --pool->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_14

// @f4 0x14163faf0
namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_15 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_15(Object* object, bool flag);

void BSTObjectArena_ClearFront_BShkbAnimationGraph_14(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_15(object, flag);
    --object->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbAnimationGraph_15

// @f4 0x14163fb40
namespace ns_BSTBTreePolicy_ClearImpl_BShkbAnimationGraph {
extern void BSTBTreePolicy_ClearNode_BShkbAnimationGraph(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BShkbAnimationGraph(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BShkbAnimationGraph(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BShkbAnimationGraph

// @f4 0x14163fba0
namespace ns_BSTArray_ConstructDefaultItems_BShkbAnimationGraph {
void LoadedBehavior_ctor_void(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructDefaultItems_BShkbAnimationGraph(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            LoadedBehavior_ctor_void(current);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BShkbAnimationGraph

// @f4 0x14163fc00
namespace ns_BSTArray_ConstructDefaultItems_BShkbAnimationGraph_2 {
struct Record
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int32_t unk38;
    int32_t unk3c;
    int16_t unk40;
    uint16_t unk42;
    int16_t unk44;
    int16_t unk46;
};

struct Table
{
    void* unk00;
    Record* records;
};

void SubgraphIdentifier_ctor_void(uint64_t* value);
void BSFixedString_ctor_void(void*);

void BSTArray_ConstructDefaultItems_BShkbAnimationGraph_2(Table* table, uint32_t index, uint32_t count)
{
    Record* record = table->records + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (record != 0)
        {
            SubgraphIdentifier_ctor_void(&record->unk00);
            BSFixedString_ctor_void((void*)&record->unk08);
            SubgraphIdentifier_ctor_void(&record->unk10);
            BSFixedString_ctor_void((void*)&record->unk18);
            SubgraphIdentifier_ctor_void(&record->unk20);
            BSFixedString_ctor_void((void*)&record->unk28);
            BSFixedString_ctor_void((void*)&record->unk30);
            record->unk38 = -1;
            record->unk3c = 0;
            record->unk40 = -1;
            record->unk42 = 0xffff;
            record->unk44 = -1;
            record->unk46 = 0;
        }
        ++record;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BShkbAnimationGraph_2

// @f4 0x14163fcc0
namespace ns_BSTArray_ConstructDefaultItems_BShkbAnimationGraph_3 {
void BSFixedString_ctor_void(void* object);

struct Pair
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct PairArray
{
    uint64_t unk00;
    Pair* data;
};

void BSTArray_ConstructDefaultItems_BShkbAnimationGraph_3(PairArray* array, uint32_t start, uint32_t count)
{
    Pair* pair = &array->data[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (pair != 0)
        {
            BSFixedString_ctor_void(pair);
            BSFixedString_ctor_void(&pair->unk08);
        }
        ++pair;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BShkbAnimationGraph_3

// @f4 0x14163fd10
namespace ns_BSTArray_ConstructDefaultItems_BShkbAnimationGraph_4 {
extern const hkVector4 xmm_00000000000000003f80000000000000;

namespace BShkbUtils {

// A Havok vector kept as raw bytes, so a saved struct needs no 16-byte alignment.
struct SavedHavokVectorData {
    void Set(const hkVector4& vector) { memcpy_s(VectorData, sizeof(VectorData), &vector, sizeof(vector)); }

    char VectorData[16];
};

// A Havok quaternion kept as raw bytes.
struct SavedHavokQuaternionData {
    void Set(const hkQuaternion& quaternion) { memcpy_s(QuaternionData, sizeof(QuaternionData), &quaternion, sizeof(quaternion)); }

    char QuaternionData[16];
};

// A Havok transform kept as raw bytes.
struct SavedHavokQsTransformData {
    void Set(const hkQsTransform& transform) { memcpy_s(TransformData, sizeof(TransformData), &transform, sizeof(transform)); }

    char TransformData[48];
};

// One bone of a saved look-at modifier.
struct SavedLookAtModifierBoneData {
    SavedLookAtModifierBoneData()
    {
        hkVector4 fwdAxis = xmm_00000000000000003f80000000000000;
        fCurrentGain = 0.0f;
        fDefaultOffsetFwd = 0.0f;
        fDefaultOffsetVert = 0.0f;
        fCustomOffsetFwd = 0.0f;
        fCustomOffsetVert = 0.0f;
        fCurrentOffsetFwd = 0.0f;
        fCurrentOffsetVert = 0.0f;
        CurrentFwdAxisLS.Set(fwdAxis);
        hkQuaternion rotation;
        rotation.setIdentity();
        CurrentRotMS.Set(rotation);
        hkQsTransform customMS;
        customMS.setIdentity();
        CustomRefTransformMS.Set(customMS);
        hkQsTransform customLS;
        customLS.setIdentity();
        CustomRefTransformLS.Set(customLS);
        hkQsTransform currentMS;
        currentMS.setIdentity();
        CurrentRefTransformMS.Set(currentMS);
        hkQsTransform currentLS;
        currentLS.setIdentity();
        CurrentRefTransformLS.Set(currentLS);
    }

    SavedHavokVectorData CurrentFwdAxisLS;           // 0x00
    SavedHavokQuaternionData CurrentRotMS;           // 0x10
    float fCurrentGain;                              // 0x20
    float fDefaultOffsetFwd;                         // 0x24
    float fDefaultOffsetVert;                        // 0x28
    SavedHavokQsTransformData CustomRefTransformMS;  // 0x2c
    SavedHavokQsTransformData CustomRefTransformLS;  // 0x5c
    float fCustomOffsetFwd;                          // 0x8c
    float fCustomOffsetVert;                         // 0x90
    SavedHavokQsTransformData CurrentRefTransformMS; // 0x94
    SavedHavokQsTransformData CurrentRefTransformLS; // 0xc4
    float fCurrentOffsetFwd;                         // 0xf4
    float fCurrentOffsetVert;                        // 0xf8
};

}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
};

// src: PC_PDB_2019 0x14163fd10
template <>
void BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BShkbUtils::SavedLookAtModifierBoneData* item = static_cast<BShkbUtils::SavedLookAtModifierBoneData*>(QBuffer()) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++item)
        new (item) BShkbUtils::SavedLookAtModifierBoneData;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BShkbAnimationGraph_4

// @f4 0x14163fef0
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_Struct {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph(BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_Struct* self, uint64_t value, const void* src, const uint16_t* flag)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_BSFixedString(self, src);
    uint16_t v = *flag;
    self->unk10 = value;
    self->unk08 = v;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph

// @f4 0x14163ff40
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_2 {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_2(BSFixedString* self, void* a2, const void* a3, uint32_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_BSFixedString(self, a3);
    uint32_t value = *a4;
    self->unk10 = a2;
    self->unk08 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_2

// @f4 0x14163ff80
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_3 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_BSFixedString(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_3(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_BSFixedString(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_3

// @f4 0x14163ffd0
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_4 {
class BSFixedString { public: BSFixedString(const BSFixedString& o) throw(); void* pData; };
namespace BShkbUtils { struct ClipGeneratorSaveData { BSFixedString Name; int Value; }; }
struct BSTScatterTableEntry
{
    BSFixedString key;
    BShkbUtils::ClipGeneratorSaveData value;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const BSFixedString& k, const BShkbUtils::ClipGeneratorSaveData& v, BSTScatterTableEntry* n) : key(k), value(v), pNext(n) {}
};
struct Kernel
{
    static void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_4(BSTScatterTableEntry* apEntry, BSTScatterTableEntry* apNext, const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue);
};
// src: PC_PDB_2019 0x14163ffd0
void Kernel::BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_4(BSTScatterTableEntry* apEntry, BSTScatterTableEntry* apNext, const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue)
{
    new (apEntry) BSTScatterTableEntry(aKey, aValue, apNext);
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_4

// @f4 0x142bfc0f0
namespace ns_atexit_BShkbAnimationGraph_GraphTypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BShkbAnimationGraph_GraphTypeName;
void BSFixedString_dtor(void *object);

void atexit_BShkbAnimationGraph_GraphTypeName() { BSFixedString_dtor(&BShkbAnimationGraph_GraphTypeName); }
}   // namespace ns_atexit_BShkbAnimationGraph_GraphTypeName

// @f4 0x142bfc110
namespace ns_atexit_NoMoreVariablesNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoMoreVariablesNameSC;
void BSFixedString_dtor(void *object);

void atexit_NoMoreVariablesNameSC() { BSFixedString_dtor(&NoMoreVariablesNameSC); }
}   // namespace ns_atexit_NoMoreVariablesNameSC

// @f4 0x142bfc120
namespace ns_atexit_BSAnimationGraphEventUtils_QStateEnterPayload_StateEnterPayloadNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateEnterPayloadNameSC;
void BSFixedString_dtor(void *object);

void atexit_BSAnimationGraphEventUtils_QStateEnterPayload_StateEnterPayloadNameSC() { BSFixedString_dtor(&StateEnterPayloadNameSC); }
}   // namespace ns_atexit_BSAnimationGraphEventUtils_QStateEnterPayload_StateEnterPayloadNameSC

// @f4 0x142bfc130
namespace ns_atexit_BSAnimationGraphEventUtils_QStateExitPayload_StateExitPayloadNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateExitPayloadNameSC;
void BSFixedString_dtor(void *object);

void atexit_BSAnimationGraphEventUtils_QStateExitPayload_StateExitPayloadNameSC() { BSFixedString_dtor(&StateExitPayloadNameSC); }
}   // namespace ns_atexit_BSAnimationGraphEventUtils_QStateExitPayload_StateExitPayloadNameSC

// @f4 0x142bfc140
namespace ns_atexit_StateIDVariableNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateIDVariableNameSC;
void BSFixedString_dtor(void *object);

void atexit_StateIDVariableNameSC() { BSFixedString_dtor(&StateIDVariableNameSC); }
}   // namespace ns_atexit_StateIDVariableNameSC

// @f4 0x142bfc150
namespace ns_atexit_bAlwaysSaveAllInfoS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bAlwaysSaveAllInfoS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAlwaysSaveAllInfo:Animation" (the key of the setting at bAlwaysSaveAllInfoS)
void DestroyINISetting_bAlwaysSaveAllInfo_Animation()
{
	bAlwaysSaveAllInfoS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bAlwaysSaveAllInfoS));
	Setting_dtor(&bAlwaysSaveAllInfoS);
}
}   // namespace ns_atexit_bAlwaysSaveAllInfoS

// @f4 0x142bfc190
namespace ns_atexit_bDrawAnimPoseInVDB {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDrawAnimPoseInVDB_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawAnimPoseInVDB:Animation" (the key of the setting at bDrawAnimPoseInVDB_2)
void DestroyINISetting_bDrawAnimPoseInVDB_Animation()
{
	bDrawAnimPoseInVDB_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDrawAnimPoseInVDB_2));
	Setting_dtor(&bDrawAnimPoseInVDB_2);
}
}   // namespace ns_atexit_bDrawAnimPoseInVDB

// @f4 0x142bfc1d0
namespace ns_atexit_bDrawRagdollPoseInVDB {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDrawRagdollPoseInVDB_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawRagdollPoseInVDB:Animation" (the key of the setting at bDrawRagdollPoseInVDB_2)
void DestroyINISetting_bDrawRagdollPoseInVDB_Animation()
{
	bDrawRagdollPoseInVDB_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDrawRagdollPoseInVDB_2));
	Setting_dtor(&bDrawRagdollPoseInVDB_2);
}
}   // namespace ns_atexit_bDrawRagdollPoseInVDB

// @f4 0x142bfc210
namespace ns_atexit_bDriveRagdollWithGraphS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDriveRagdollWithGraphS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDriveRagdollWithGraph:Animation" (the key of the setting at bDriveRagdollWithGraphS)
void DestroyINISetting_bDriveRagdollWithGraph_Animation()
{
	bDriveRagdollWithGraphS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDriveRagdollWithGraphS));
	Setting_dtor(&bDriveRagdollWithGraphS);
}
}   // namespace ns_atexit_bDriveRagdollWithGraphS

// @f4 0x142bfc250
namespace ns_atexit_bFootIKS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bFootIKS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bFootIK:Animation" (the key of the setting at bFootIKS)
void DestroyINISetting_bFootIK_Animation()
{
	bFootIKS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bFootIKS));
	Setting_dtor(&bFootIKS);
}
}   // namespace ns_atexit_bFootIKS

// @f4 0x142bfc290
namespace ns_atexit_bHandIKS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bHandIKS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bHandIK:Animation" (the key of the setting at bHandIKS)
void DestroyINISetting_bHandIK_Animation()
{
	bHandIKS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bHandIKS));
	Setting_dtor(&bHandIKS);
}
}   // namespace ns_atexit_bHandIKS

// @f4 0x142bfc2d0
namespace ns_atexit_fAnimInterpFarDistS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAnimInterpFarDistS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAnimInterpFarDist:Animation" (the key of the setting at fAnimInterpFarDistS)
void DestroyINISetting_fAnimInterpFarDist_Animation()
{
	fAnimInterpFarDistS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAnimInterpFarDistS));
	Setting_dtor(&fAnimInterpFarDistS);
}
}   // namespace ns_atexit_fAnimInterpFarDistS

// @f4 0x142bfc310
namespace ns_atexit_fAnimInterpMaxTimeS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAnimInterpMaxTimeS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAnimInterpMaxTime:Animation" (the key of the setting at fAnimInterpMaxTimeS)
void DestroyINISetting_fAnimInterpMaxTime_Animation()
{
	fAnimInterpMaxTimeS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAnimInterpMaxTimeS));
	Setting_dtor(&fAnimInterpMaxTimeS);
}
}   // namespace ns_atexit_fAnimInterpMaxTimeS

// @f4 0x142bfc350
namespace ns_atexit_fAnimInterpMinTimeS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAnimInterpMinTimeS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAnimInterpMinTime:Animation" (the key of the setting at fAnimInterpMinTimeS)
void DestroyINISetting_fAnimInterpMinTime_Animation()
{
	fAnimInterpMinTimeS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAnimInterpMinTimeS));
	Setting_dtor(&fAnimInterpMinTimeS);
}
}   // namespace ns_atexit_fAnimInterpMinTimeS

// @f4 0x142bfc390
namespace ns_atexit_fAnimInterpNearDistS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAnimInterpNearDistS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAnimInterpNearDist:Animation" (the key of the setting at fAnimInterpNearDistS)
void DestroyINISetting_fAnimInterpNearDist_Animation()
{
	fAnimInterpNearDistS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAnimInterpNearDistS));
	Setting_dtor(&fAnimInterpNearDistS);
}
}   // namespace ns_atexit_fAnimInterpNearDistS

// @f4 0x142bfc3d0
namespace ns_atexit_fAnimInterpSlopS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAnimInterpSlopS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAnimInterpSlop:Animation" (the key of the setting at fAnimInterpSlopS)
void DestroyINISetting_fAnimInterpSlop_Animation()
{
	fAnimInterpSlopS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAnimInterpSlopS));
	Setting_dtor(&fAnimInterpSlopS);
}
}   // namespace ns_atexit_fAnimInterpSlopS

// @f4 0x142bfc410
namespace ns_atexit_fBoneLODDistanceScaleS {
struct INISetting
{
    const void* vtable;
};

struct INISettingCollection
{
    virtual void Destroy();
    virtual void Register(INISetting* setting);
    virtual void Unregister(INISetting* setting);
};

extern const void* SettingT_INISettingCollection_vftable[];
extern INISetting fBoneLODDistanceScaleS;
extern INISettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(INISetting* setting);

void atexit_fBoneLODDistanceScaleS()
{
    fBoneLODDistanceScaleS.vtable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Unregister(&fBoneLODDistanceScaleS);
    Setting_dtor(&fBoneLODDistanceScaleS);
}
}   // namespace ns_atexit_fBoneLODDistanceScaleS

// @f4 0x142bfc450
namespace ns_atexit_registerBShkbAnimationGraphLoadScrapper {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSAnimationGraphLoadScrapper_vftable;
extern void* registerBShkbAnimationGraphLoadScrapper;

void atexit_registerBShkbAnimationGraphLoadScrapper()
{
    registerBShkbAnimationGraphLoadScrapper = &BSAnimationGraphLoadScrapper_vftable;
}
}   // namespace ns_atexit_registerBShkbAnimationGraphLoadScrapper

// @f4 0x142bfc460
namespace ns_atexit_s_stepListener {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char s_stepListener;
void GraphPhysicsStepListener_dtor(void *object);

void atexit_s_stepListener() { GraphPhysicsStepListener_dtor(&s_stepListener); }
}   // namespace ns_atexit_s_stepListener
