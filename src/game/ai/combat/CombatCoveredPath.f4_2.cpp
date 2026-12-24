// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <intrin.h>

// @f4 0x1408ad370
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatCoveredPath_RequestSuppressiveFire {
#define BSTARRAY_SPECIAL_MEMBERS

template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void reset() {
        if (m_pObject) {
            NiPointer previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
    void operator=(T* p) {
        T* old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor*>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.m_pObject != 0;
}

class ResolvedActor {
public:
    NiPointer<Actor> owner;
    Actor* actor;
    explicit ResolvedActor(ActorHandle handle) {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, owner);
        actor = owner.m_pObject;
    }
};
extern void BSPathingLocation_ctor_void(BSPathingLocation*);
extern void BSPathingLocation_dtor(BSPathingLocation*);
class PathLocation : public BSPathingLocation {
public:
    PathLocation() { BSPathingLocation_ctor_void(this); }
    ~PathLocation() { BSPathingLocation_dtor(this); }
};
template<class T> class CombatFlagsT {
public:
    T value;
    CombatFlagsT(T flags) : value(flags) {}
};
class CombatSuppressiveFireBehavior : public NiRefObject {};
class CombatController;
template<class T, class U> struct BSTTuple;
class FireSuppressorArray : public BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> {
public:
    ~FireSuppressorArray() {
        if (data) { Deallocate(); size = 0; }
    }
};
class CombatSuppressiveFireRequest {
public:
    CombatSuppressiveFireRequest(Actor&, const NiPoint3&, const NiPoint3&, CombatFlagsT<int>);
    FireSuppressorArray SuppressorArray;
    Actor* pActor;
    NiPoint3 ActorLocation, ThreatLocation;
    float fActorThreatAngle;
    NiPointer<CombatSuppressiveFireBehavior> spBehavior;
    int eType;
    CombatFlagsT<int> Flags;
};
class CombatTacticalUtilities {
public:
    static bool CanRequestSuppressiveFire(Actor*);
    static CombatSuppressiveFireBehavior* RequestSuppressiveFireBehavior(CombatSuppressiveFireRequest&);
};
class CombatPath : public NiRefObject {
public:
    virtual void PureSlot2() = 0;
    virtual void SaveGame(class BGSSaveGameBuffer*) const;
    virtual void LoadGame(class BGSLoadGameBuffer*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void PureSlot8() = 0;
    virtual bool GetPathDestination(BSPathingLocation&) const;
    ActorHandle hActor;
    int eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    class CombatPathController* spPathController;
    CombatFlagsT<int> Flags;
};
class CombatCoverLocation;
class CombatCoveredPath : public CombatPath {
public:
    int eInternalState;
    CombatPath* spCoveredPath;
    CombatCoverLocation* spCoverLocation;
protected:
    NiPoint3 CalculateAimLocation(const NiPoint3&) const;
    bool RequestSuppressiveFire(NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;
};

// src: PC_PDB_2019 0x1408ad370
bool CombatCoveredPath::RequestSuppressiveFire(NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const {
    ResolvedActor spactor(hActor);
    Actor* actor = spactor.actor;
    if (!arspBehavior.m_pObject && CombatTacticalUtilities::CanRequestSuppressiveFire(actor) && eSpeed >= 4) {
        const unsigned flag = 1u << 20;
        bool saved = ((actor->uiFlags >> 20) & 1) != 0;
        actor->uiFlags &= ~flag;
        PathLocation destination, coverLocation;
        GetPathDestination(destination);
        const NiPoint3& location = spCoveredPath->GetPathDestination(coverLocation) ? coverLocation.Location : destination.Location;
        CombatSuppressiveFireRequest request(*actor, CalculateAimLocation(location), destination.Location,
                                              spCoverLocation ? 0x40000000 : 1);
        arspBehavior = CombatTacticalUtilities::RequestSuppressiveFireBehavior(request);
        if (saved) actor->uiFlags |= flag;
        else actor->uiFlags &= ~flag;
    }
    return arspBehavior.m_pObject != 0;
}
}   // namespace ns_CombatCoveredPath_RequestSuppressiveFire
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1408b0080
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x1408b0080
#define BSTARRAY_SPECIAL_MEMBERS

struct __declspec(align(8)) NodePosition {
    NodePosition(const NodePosition& arSource) : uiX(arSource.uiX), uiY(arSource.uiY), uiZ(arSource.uiZ) {}
    uint32_t uiX;
    uint32_t uiY;
    uint32_t uiZ;
};

struct __declspec(align(8)) NodeInfo {
    NodeInfo(const NodeInfo& arSource)
        : uiCost(arSource.uiCost), usEdge(arSource.usEdge), ucSide(arSource.ucSide), ucFlags(arSource.ucFlags) {}
    uint32_t uiCost;
    uint16_t usEdge;
    uint8_t ucSide;
    uint8_t ucFlags;
};

class CombatNavmeshSearchNode {
public:
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& arSource)
        : pNavmesh(arSource.pNavmesh), usTriangle(arSource.usTriangle), Position(arSource.Position), Info(arSource.Info) {}

    void* pNavmesh;
    uint16_t usTriangle;
    NodePosition Position;
    NodeInfo Info;
};

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::AppendTo<CombatNavmeshSearchNode, BSScrapArrayAllocator>(
    BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1408b74a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTDerivedCreator_CombatCoveredPathDebugData_CombatObjectBase_Create {
#define BSTARRAY_SPECIAL_MEMBERS

extern long NiRefObject_ms_uiObjects;   // NiRefObject::ms_uiObjects

// src: PC_PDB_2019 (NiRefObject: its inline constructor counts the live objects)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BSFixedString constructors)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);

    void* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;   // the first-use flags of the empty string below
extern BSFixedString BSFixedString_QEmptyString_empty;  // "empty"; src: PC_PDB_2019 data names
extern const char string_2[];   // ""
void __cdecl atexit_BSFixedString_QEmptyString_empty();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The pointer held at 0x10 (its real type is not in the facts): starts out null.
template <class T>
class NullPointer
{
public:
    NullPointer() : pObject(0) {}

    T* pObject;
};

// src: PC_PDB_2019 (CombatObjectBase)
class CombatObjectBase : public NiRefObject
{
};

// src: PC_PDB_2019 (CombatCoveredPathDebugData; field names assumed)
class CombatCoveredPathDebugData : public CombatObjectBase
{
public:
    explicit CombatCoveredPathDebugData(const BSFixedString& arName = QEmptyString()) : strName(arName) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    NullPointer<void> spPath;        // 0x10
    BSTArray<void*> PointsA;         // 0x18
    BSFixedString strName;           // 0x30
};

// src: PC_PDB_2019 (BSTDerivedCreator<T, Base>::Create)
template <class Base>
class IBSTCreator
{
public:
    virtual Base* Create() const = 0;
};

template <class T, class Base>
class BSTDerivedCreator : public IBSTCreator<Base>
{
public:
    virtual Base* Create() const;
};

// Creates a covered-path debug data object.
// src: PC_PDB_2019 0x1408b74a0
template <>
CombatObjectBase* BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>::Create() const
{
    return new CombatCoveredPathDebugData;
}
}   // namespace ns_BSTDerivedCreator_CombatCoveredPathDebugData_CombatObjectBase_Create
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
