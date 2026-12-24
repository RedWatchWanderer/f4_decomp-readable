// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140019a80
namespace ns_RangeLeaderInfo_Regroup {
// src: PC_PDB_2019 0x140019a80 (function, parameter and local names; RangeLeaderInfo's members). The other types are
// private stand-ins with the members this function uses; the handle type has the engine's copy constructor, which
// is why handles passed by value travel through a pointer here.

class Actor;
class BSHandleRefObject;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }

    long refCount;
};

class TESFormBase {
public:
    virtual ~TESFormBase();

    char unk08[0x18];
};

class Actor : public TESFormBase, public BSHandleRefObject {
public:
    const NiPoint3& GetLocationOnActor() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            T* incoming = object;
            if (incoming)
                incoming->IncRefCount();
            m_pObject = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
            object->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

// The table of live handles.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x140023740 (name and parameters). Body reasoned from that function. It is defined here, not only
// declared, because the caller below is compiled differently when the compiler can see what it does with the two
// references it is handed.
// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index) {
            handle.handle = 0;
            smartPointer = 0;
        }
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
};

extern float AITimer_fTimer;   // the AI clock's current time

class AITimeStamp {
public:
    void SetFromNow(float afDelay) { fTime = AITimer_fTimer + afDelay; }

    float fTime;
};

// src: PC_PDB_2019 (name). Members reasoned from 0x140019a80: the group, the row spacing relative to the follower
// in front, the spacing summed from the leader, and the side offset (-1, 0 or 1).
class RangeFollowerInfo {
public:
    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

// A file-static constant: defined here, as in the game, so that each use reads it straight from memory.
union InfinityVector
{
    unsigned int ui[4];
    __m128 v;
};
__declspec(align(16)) static const InfinityVector DirectX_g_XMInfinity = { { 0x7f800000, 0x7f800000, 0x7f800000, 0x7f800000 } };   // +infinity in every lane

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
    }
    NiPoint3A(float fX, float fY, float fZ)
    {
        x = fX;
        y = fY;
        z = fZ;
    }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    __m128 Load() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(Load(), pt.Load())); }
    void Unitize()
    {
        __m128 value = Load();
        __m128 zero = _mm_setzero_ps();
        __m128 sq = _mm_mul_ps(value, value);
        __m128 sh = _mm_shuffle_ps(sq, sq, 0x99);
        sq = _mm_add_ss(sq, sh);
        sh = _mm_shuffle_ps(sh, sh, 0x55);
        sq = _mm_add_ss(sq, sh);
        __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
        value = _mm_div_ps(value, len);
        value = _mm_and_ps(value, _mm_cmpneq_ps(zero, len));
        value = _mm_and_ps(value, _mm_cmpneq_ps(len, DirectX_g_XMInfinity.v));
        _mm_store_ps(&x, value);
    }
    NiPoint3A GetPerpendicular() const
    {
        __m128 value = Load();
        NiPoint3A result;
        result.z = 0.0f;
        const float fY = _mm_cvtss_f32(_mm_shuffle_ps(value, value, 0x55));
        const float fX = _mm_cvtss_f32(value);
        result.y = -fX;
        result.x = fY;
        return result;
    }
    float Dot(const NiPoint3A& pt) const
    {
        __m128 prod = _mm_mul_ps(Load(), pt.Load());
        __m128 sh = _mm_shuffle_ps(prod, prod, 0x99);
        prod = _mm_add_ss(prod, sh);
        sh = _mm_shuffle_ps(sh, sh, 0x55);
        prod = _mm_add_ss(prod, sh);
        return _mm_cvtss_f32(prod);
    }

    float x;
    float y;
    float z;
    float w;
};

class BGSRangeFormationsSingleton {
public:
    RangeFollowerInfo* QFollowerInfo(BSPointerHandle<Actor> ahFollower);
};

extern BGSRangeFormationsSingleton* BSTSingletonSDMBase_pinstanceS_5;   // the singleton instance

// The sort order's closure; it captures nothing. src: PC_PDB_2019 (the sort functions' template arguments).
struct lambda_544a6126265dafbe2921c1d1080fed71 {
};
typedef lambda_544a6126265dafbe2921c1d1080fed71 SortPredicate;

class RangeLeaderInfo {
public:
    void Regroup(BSPointerHandle<Actor> ahLeader);

    AITimeStamp fExpiration;
    BSTArray<BSPointerHandle<Actor> > FollowersA;
};

// src: PC_PDB_2019 0x14001c000 (ArrayPartitionRecursive) and 0x14001c170 (ArrayQuickSortRecursive) for this closure
unsigned int ArrayPartitionRecursive_BGSProcedureRange(BSTArray<BSPointerHandle<Actor> >* array, const SortPredicate* predicate, unsigned int low, unsigned int high);
void ArrayQuickSortRecursive_BGSProcedureRange(BSTArray<BSPointerHandle<Actor> >* array, const SortPredicate* predicate, unsigned int low, unsigned int high);


// The engine's quick sort, as far as it is inlined into 0x140019a80. src: reasoned from that function.
template <class T, class Predicate>
inline void ArrayQuickSortRecursive(BSTArray<T>& arArray, const Predicate& arPredicate, unsigned int auiLow, unsigned int auiHigh)
{
    if (auiLow < auiHigh) {
        unsigned int uiPivot = ArrayPartitionRecursive_BGSProcedureRange(&arArray, &arPredicate, auiLow, auiHigh);
        if (uiPivot > 0)
            ArrayQuickSortRecursive_BGSProcedureRange(&arArray, &arPredicate, auiLow, uiPivot - 1);
        if (uiPivot < arArray.size - 1)
            ArrayQuickSortRecursive_BGSProcedureRange(&arArray, &arPredicate, uiPivot + 1, auiHigh);
    }
}

template <class T, class Predicate>
inline void ArrayQuickSort(BSTArray<T>& arArray, const Predicate& arPredicate)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, arPredicate, 0, arArray.size - 1);
}
// src: PC_PDB_2019 0x140019a80
void RangeLeaderInfo::Regroup(BSPointerHandle<Actor> ahLeader)
{
    if (FollowersA.size > 1) {
        ArrayQuickSort(FollowersA, SortPredicate());

        NiPointer<Actor> spleader;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahLeader, spleader);
        float fTotalSpacing = 0.0f;
        for (uint32_t i = 0, uiCount = FollowersA.size; i < uiCount; ++i) {
            BSPointerHandle<Actor> hactor = FollowersA[i];
            RangeFollowerInfo* pInfo = BSTSingletonSDMBase_pinstanceS_5->QFollowerInfo(hactor);
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
            if (spactor && pInfo) {
                fTotalSpacing += pInfo->fRelativeRowSpacing;
                NiPointer<Actor> spotherActor;
                bool bPaired = false;
                if (i + 1 < uiCount) {
                    BSPointerHandle<Actor> hotherActor = FollowersA[i + 1];
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hotherActor, spotherActor);
                    if (spotherActor) {
                        RangeFollowerInfo* pOtherInfo = BSTSingletonSDMBase_pinstanceS_5->QFollowerInfo(hotherActor);
                        if (pOtherInfo && pInfo->iGroup == pOtherInfo->iGroup) {
                            float fSide = 1.0f;
                            if (spleader) {
                                NiPoint3A sppoint(spactor->GetLocationOnActor());
                                NiPoint3A spotherPoint(spotherActor->GetLocationOnActor());
                                // The game takes this point from the follower too, not from the leader.
                                NiPoint3A spleaderPoint(spactor->GetLocationOnActor());
                                NiPoint3A toLeader = spleaderPoint - sppoint;
                                NiPoint3A toOther = spotherPoint - sppoint;
                                NiPoint3A toRight = toLeader.GetPerpendicular();
                                toRight.Unitize();
                                toOther.Unitize();
                                if (toRight.Dot(toOther) < 0.0f)
                                    fSide = -1.0f;
                            }
                            pInfo->fNormalizedSideOffset = fSide;
                            pInfo->fAbsoluteRowSpacing = fTotalSpacing;
                            pOtherInfo->fNormalizedSideOffset = -fSide;
                            pOtherInfo->fAbsoluteRowSpacing = fTotalSpacing;
                            ++i;
                            bPaired = true;
                        }
                    }
                }
                if (!bPaired) {
                    pInfo->fAbsoluteRowSpacing = fTotalSpacing;
                    pInfo->fNormalizedSideOffset = 0.0f;
                }
            }
        }
    } else if (FollowersA.size == 1) {
        BSPointerHandle<Actor> hfirst = FollowersA[0];
        RangeFollowerInfo* pInfo = BSTSingletonSDMBase_pinstanceS_5->QFollowerInfo(hfirst);
        if (pInfo) {
            // Q14: the clock is read into a local before the two stores; written after them, the read moves behind
            // the stores and the bytes differ.
            const float fNow = AITimer_fTimer;
            pInfo->fNormalizedSideOffset = 1.0f;
            pInfo->fAbsoluteRowSpacing = 0.0f;
            pInfo->fExpiration.fTime = fNow + 2.0f;
        }
    }
}
}   // namespace ns_RangeLeaderInfo_Regroup

// @f4 0x14001bab0
namespace ns_lambda_53988c36_operator_call {
class HandleManager;
class RangeFollowerInfo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy is written out, so the handle passed by value to QFollowerInfo goes through a stack copy;
    // the implicit copy passes it differently and the function comes out 11 bytes shorter.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    // src: modding-community name (bit 11 of the form flags marks a disabled reference)
    // Q14: the bit is shifted down and tested in a byte; testing the mask in place gives one test instruction.
    bool IsDisabled() const { return (uint8_t)(formFlags >> 11) & 1; }
    // src: modding-community name (bit 5 of the form flags marks a deleted form)
    bool IsDeleted() const { return (uint8_t)(formFlags >> 5) & 1; }

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; none of its own members is used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor; none of its own members is used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& arHandle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aCRC, unsigned int aValue, unsigned int aStart);
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor> >)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSPointerHandle<Actor>,RangeFollowerInfo*,BSTScatterTableDefaultKVStorage>)
template <class Key, class T, class Storage>
struct BSTScatterTableEntry
{
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<...>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<...>)
template <class Key, class T, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, T, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
// src: reasoned layout (the counts first, the entry array at 20, where the removal reads it)
template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    // src: PC_PDB_2019 (BSTScatterTableKernel<...>::AlwaysMatchFunctor)
    struct AlwaysMatchFunctor
    {
    };

    // src: PC_PDB_2019 0x14001ca10
    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, Functor& arFunctor);

    // src: reasoned name (removes the entry of a key, whatever its value)
    bool Remove(const key_type& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.m_handle.m_handle, 0);
        AlwaysMatchFunctor functor;
        return ConditionalRemoveAt(pEntries, uiHash, arKey, functor);
    }

    uint32_t unk00;             // 00
    uint32_t uiSize;            // 04
    uint32_t uiFree;            // 08
    uint32_t uiCapacity;        // 0c
    void* pEntriesEnd;          // 10
    uint64_t unk18;             // 18
    entry_type* pEntries;       // 20
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor>, RangeFollowerInfo*,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor>, RangeFollowerInfo*,
    BSTScatterTableDefaultKVStorage> >, 8> > FollowerInfoKernel;

// src: PC_PDB_2019 (RangeFollowerInfo)
// src: reasoned name (the member: the time until which the follower is kept)
class RangeFollowerInfo
{
public:
    float fExpireTime;          // 00
};

// src: PC_PDB_2019 (BGSRangeFormationsSingleton)
// src: reasoned layout (the follower table at 18; the members before it are not used here)
class BGSRangeFormationsSingleton
{
public:
    // src: PC_PDB_2019 0x14001a300
    RangeFollowerInfo* QFollowerInfo(BSPointerHandle<Actor> ahfollower);

    uint64_t unk00;                         // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    FollowerInfoKernel followerInfoMap;     // 18
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern "C" char MemoryManager_Instance_cbuffer[];            // cbuffer: the storage of the heap
extern "C" unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence: 2 once the heap is set up
extern "C" float AITimer_fTimer;             // the time the follower times are compared with

// src: PC_PDB_2019 0x141b0f450 (MemoryManager::UpdateInitState)
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// src: reasoned name (the heap, set up on first use)
inline MemoryManager& GetHeapManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 (the closure of a lambda in Shared/AI/BGSProcedureRange.cpp)
// src: reasoned name (the captures: the singleton, a flag that drops every follower, a flag set once one is dropped)
struct lambda_53988c36a183fc66f0cb842d2b07498d
{
    BGSRangeFormationsSingleton* pThis;     // 00
    bool& bClearAll;                        // 08
    bool& bRemovedAny;                      // 10

    BSContainer::ForEachResult operator()(BSPointerHandle<Actor>& ahfollower, bool& abremoveFollower) const;
};

// src: PC_PDB_2019 0x14001bab0
BSContainer::ForEachResult lambda_53988c36a183fc66f0cb842d2b07498d::operator()(
    BSPointerHandle<Actor>& ahfollower, bool& abremoveFollower) const
{
    // Look the follower up; the reference is dropped at the end.
    // Q14: the lookup goes through an inline helper that returns the pointer; filling a plain pointer here and
    // handing it to the holder loads the pointer right after the lookup instead of after QFollowerInfo.
    BSScopedHandleRef<Actor> spfollower(LookupActorByHandle(ahfollower));
    RangeFollowerInfo* pInfo = pThis->QFollowerInfo(ahfollower);

    // A follower leaves when all are dropped, when it or its info is gone, when it is disabled or deleted, or
    // when its time is up.
    abremoveFollower = bClearAll || !spfollower || !pInfo || spfollower->IsDisabled() || spfollower->IsDeleted()
        || pInfo->fExpireTime - AITimer_fTimer <= 0.0f;

    if (abremoveFollower)
    {
        // Free its info and take it out of the table.
        GetHeapManager().Deallocate(pInfo, false);
        pThis->followerInfoMap.Remove(ahfollower);
        bRemovedAny = true;
    }
    // Go on with the next follower.
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_53988c36_operator_call
