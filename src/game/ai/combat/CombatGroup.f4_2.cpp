// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <new>

// @f4 0x141025910
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatGroup_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject {
public:
    virtual ~BSHandleRefObject();

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3FFu) == 0) {
            DeleteThis();
        }
    }
};

class Actor
    : public TESForm
    , public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObj) {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->iRefCount)) == 0) {
            delete apObj;
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        RefCount<T>::Release(pObject);
    }

    T* pObject;
};

template <uint32_t INDEX_BITS = 21, uint32_t AGE_BITS = 5>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

class HandleManager;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& aOut);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& aHandle) {
        BSPointerHandle<T> handleCopy = aHandle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, spObject);
        pObject = spObject.get();
    }

    T* get() const { return pObject; }

private:
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
struct BSTArrayTrivial {
    static const bool value = false;
};

template <class T, bool Trivial = BSTArrayTrivial<T>::value>
struct BSTArrayDestructHelper {
    static void Destruct(T* apData, uint32_t aCount) {
        for (uint32_t i = 0; i < aCount; ++i) {
            apData[i].~T();
        }
    }
};

template <class T>
struct BSTArrayDestructHelper<T, true> {
    static void Destruct(T*, uint32_t) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        T* pBuf = static_cast<T*>(data);
        if (pBuf) {
            BSTArrayDestructHelper<T>::Destruct(pBuf, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t aIndex) {
        return static_cast<T*>(data)[aIndex];
    }
};

template <class T>
class CombatFlagsT {
public:
    T uiFlags;
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatActor {
public:
    BSPointerHandle<Actor> hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int32_t> Flags;
};

class CombatTarget : public CombatActor {
public:
    int32_t DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor> hDetectingMember;
    uint16_t usAttackerCount;
};

class CombatObject : public NiRefObject {
};

class CombatCluster : public CombatObject {
public:
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MemberArray;
    float BoxData[24];
    float fHeading;
};

class CombatMember : public CombatActor {
public:
    NiPointer<CombatCluster> spCluster;
};

class CombatGroup;

class DetectionListener : public NiRefObject {
public:
    virtual void OnDetectionSlot2();
    virtual void OnDetectionSlot3();
    virtual void OnDetectionSlot4();
    virtual void Unregister();
};

class CombatGroupDetectionListener : public DetectionListener {
public:
    CombatGroup* pCombatGroup;
};

class CombatBlackboard {
public:
    ~CombatBlackboard();

    static void operator delete(void* apPtr) {
        MemoryManager::Instance().Deallocate(apPtr, false);
    }

    uint64_t aMapData[6];
    uint64_t aStackData[2];
    BSReadWriteLock Lock;
    uint32_t uiFlags;
};

class BSNavmeshInfo;
class BSPathingCell;
class TESObjectREFR;

class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

class BSPathingLOSGridMap {
public:
    virtual ~BSPathingLOSGridMap();

    uint64_t aNavMeshToLOSGridMap[6];
    float fPercentSeen;
    BSPathingLocation Center;
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    uint32_t iRefCount;
};

class CombatSearchLocation {
public:
    BGSWorldLocation WorldLoc;
    BSPointerHandle<Actor> hActor;
    int32_t eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int32_t> Flags;
};

struct CombatSearchDoor {
    BSPointerHandle<TESObjectREFR> hDoor;
    BSPointerHandle<TESObjectREFR> hLinkedDoor;
    uint8_t ucFailedAttempts;
    bool bInvestigated;
    bool bReserved;
};

template <> struct BSTArrayTrivial<CombatTarget> { static const bool value = true; };
template <> struct BSTArrayTrivial<CombatSearchLocation> { static const bool value = true; };
template <> struct BSTArrayTrivial<CombatSearchDoor> { static const bool value = true; };

class CombatManager {
public:
    void NotifyCombatGroupRemovedMember(CombatGroup* apGroup, Actor* apMember);
};

extern CombatManager* BSTSingletonSDMBase_pinstanceS_75;
extern void CombatManager_NotifyCombatGroupRemovedTarget(CombatManager* apMgr, CombatGroup* apGroup, Actor* apTarget);

class CombatGroup {
public:
    ~CombatGroup();

    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    uint32_t uiSearchCount;
    BSTSmartPointer<BSPathingLOSGridMap> spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor> hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    uint32_t uiInitializedMemberCount;
    uint32_t uiFleeingMemberCount;
    uint32_t uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141025910
CombatGroup::~CombatGroup() {
    for (uint32_t i = 0, uiCount = TargetArray.size; i < uiCount; ++i) {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].hActor);
        if (Actor* pTarget = sptarget.get()) {
            CombatManager_NotifyCombatGroupRemovedTarget(BSTSingletonSDMBase_pinstanceS_75, this, pTarget);
        }
    }
    for (uint32_t i = 0, uiCount = MemberArray.size; i < uiCount; ++i) {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (Actor* pMember = spmember.get()) {
            BSTSingletonSDMBase_pinstanceS_75->NotifyCombatGroupRemovedMember(this, pMember);
        }
    }
    delete pCombatBlackboard;
    spDetectionListener->Unregister();
}
}   // namespace ns_CombatGroup_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141028eb0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatGroup_BuildTargetLastSeenLocationArray {
#define BSTARRAY_SPECIAL_MEMBERS


class Actor;
class HandleManager;

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data)
            this->size = 0;
    }
    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiAllocSize, sizeof(T));
    }
    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& rhs) { uiHandle = rhs.uiHandle; return *this; }

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;   // the value of an invalid handle

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    // An object whose reference count (low 10 bits) is zero gets the invalid handle; otherwise one is made.
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && !(apObject->uiRefCount & 0x3ff)) {
            BSPointerHandle<T> hNone;
            hNone.uiHandle = BSUntypedPointerHandle_21_5_hNull;
            return hNone;
        }
        return CreateHandle(apObject);
    }
};

extern float AITimer_fTimer;          // the current AI time

// Only the size (0x20) matters here: Actor reaches its handle count through the second base.
class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles; // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;      // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;   // 0x1A
};

class NiRefObject
{
public:
    virtual ~NiRefObject();

    long uiRefCount;   // 0x08; the low 10 bits are the reference count
};

class BSHandleRefObject : public NiRefObject
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

// One target of a combat group (size 0xD0); only the fields this function reads are named.
struct CombatTarget
{
    BSPointerHandle<Actor> hTarget;   // 0x00 (name is a guess)
    unsigned int uiUnknown04;         // meaning unknown
    uint64_t uiUnknown08;             // meaning unknown
    uint64_t uiUnknown10;             // meaning unknown
    uint64_t uiUnknown18;             // meaning unknown
    uint64_t uiUnknown20;             // meaning unknown
    uint64_t uiUnknown28;             // meaning unknown
    uint64_t uiUnknown30;             // meaning unknown
    uint64_t uiUnknown38;             // meaning unknown
    uint64_t uiUnknown40;             // meaning unknown
    NiPoint3 LastSeenLocation;        // 0x48 (name is a guess)
    unsigned int uiUnknown54;         // meaning unknown
    uint64_t uiUnknown58;             // meaning unknown
    uint64_t uiUnknown60;             // meaning unknown
    uint64_t uiUnknown68;             // meaning unknown
    uint64_t uiUnknown70;             // meaning unknown
    uint64_t uiUnknown78;             // meaning unknown
    uint64_t uiUnknown80;             // meaning unknown
    uint64_t uiUnknown88;             // meaning unknown
    uint64_t uiUnknown90;             // meaning unknown
    uint64_t uiUnknown98;             // meaning unknown
    uint64_t uiUnknownA0;             // meaning unknown
    float fLastSeenTimeStamp;         // 0xA8 (name is a guess)
    unsigned int uiUnknownAC;         // meaning unknown
    uint64_t uiUnknownB0;             // meaning unknown
    uint64_t uiUnknownB8;             // meaning unknown
    uint64_t uiUnknownC0;             // meaning unknown
    uint64_t uiUnknownC8;             // meaning unknown
};

// src: PC_PDB_2019 (class layout; only the fields up to TargetArray)
class CombatGroup
{
public:
    void BuildTargetLastSeenLocationArray(BSTArray<NiPoint3, BSTArrayHeapAllocator>& arLastSeenLocationArray,
                                          float afMaxTime, Actor* apIgnoreActor) const;

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
};

// src: PC_PDB_2019 0x141028eb0
void CombatGroup::BuildTargetLastSeenLocationArray(BSTArray<NiPoint3, BSTArrayHeapAllocator>& arLastSeenLocationArray,
                                                   float afMaxTime, Actor* apIgnoreActor) const
{
    arLastSeenLocationArray.Clear();
    arLastSeenLocationArray.SetAllocSize(TargetArray.size);

    BSPointerHandle<Actor> hignoreActor;
    hignoreActor = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apIgnoreActor);
    for (unsigned int i = 0; i < TargetArray.size; ++i) {
        const CombatTarget& kTarget = TargetArray[i];
        if (AITimer_fTimer - kTarget.fLastSeenTimeStamp >= afMaxTime || kTarget.hTarget.uiHandle == hignoreActor.uiHandle)
            continue;
        arLastSeenLocationArray.Add(kTarget.LastSeenLocation);
    }
}
}   // namespace ns_CombatGroup_BuildTargetLastSeenLocationArray
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141034730
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSTArray_CombatTarget_BSTArrayHeapAllocator {
#define BSTARRAY_SPECIAL_MEMBERS

class CombatTarget
{
public:
    CombatTarget& operator=(const CombatTarget& other);

private:
    unsigned char opaqueState[0xd0];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const;

    bool empty() const { return size == 0; }
    const T* begin() const { return empty() ? 0 : static_cast<const T*>(data); }
    const T* end() const { return empty() ? 0 : static_cast<const T*>(data) + size; }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    bool Reserve(uint32_t newCapacity)
    {
        if (capacity < newCapacity)
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            return SetAllocSize(functor, capacity, newCapacity, sizeof(T));
        }
        return true;
    }

    void Append(const T& value)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            index = AddUninitialized(functor, capacity, sizeof(T));
        }
        if (index != static_cast<uint32_t>(-1))
            ConstructItems<const T&>(index, 1, value);
    }

private:
    template <class Arg> void ConstructItems(uint32_t index, uint32_t count, Arg&& value);
};

// src: PC_PDB_2019 0x141034730
template <class T, class Allocator>
template <class U, class OtherAllocator>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const
{
    if (arDestArray.size >= this->size)
    {
        struct Iterator { const T* rz_it; };
        Iterator it = { this->begin() };
        const T* last = this->end();
        uint32_t copyIndex = 0;
        for (; it.rz_it != last; ++it.rz_it)
            arDestArray[copyIndex++] = *it.rz_it;
        arDestArray.SetSize(this->size);
        return true;
    }

    if (!arDestArray.Reserve(this->size))
        return false;

    const uint32_t destSize = arDestArray.size;
    struct Iterator2 { const T* rz_it; };
    Iterator2 it2 = { this->begin() };
    const T* last2 = this->end();
    uint32_t appendIndex = 0;
    for (; it2.rz_it != last2; ++it2.rz_it)
    {
        if (appendIndex < destSize)
            arDestArray[appendIndex++] = *it2.rz_it;
        else
            arDestArray.Append(*it2.rz_it);
    }
    return true;
}

template bool BSTArray<CombatTarget, BSTArrayHeapAllocator>::
    CopyTo<CombatTarget, BSTArrayHeapAllocator>(
        BSTArray<CombatTarget, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace ns_BSTArray_CopyTo_BSTArray_CombatTarget_BSTArrayHeapAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
