// Functions of shared/tesforms/world/BGSLoadedReferenceCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>

// @f4 0x14037abb0
namespace ns_lambda_b7509ea5_operator_call {
class TBO_InstanceData;
class TESObjectREFR;
class HandleManager;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
    BSPointerHandle& operator=(const BSPointerHandle& arOther)
    {
        this->iHandle = arOther.iHandle;
        return *this;
    }
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject);
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool IsDead(bool abNotEssential) const;
    char pad08[0x8];
    uint32_t iFormFlags;
    uint32_t iFormID;
    char pad18[0x2];
    uint8_t cFormType;
    char pad1b[0x5];
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arOther) : pObject(arOther.pObject), pInstanceData(arOther.pInstanceData) {}
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};


class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class FindObjectIterator;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0xE0 - 0x30];
    TESForm* pObjectReference;
    char pade8[0x100 - 0xE8];
    ExtraDataList* pExtraList;

    bool GetQuestObject() const;
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;
    template <class T> void ForEachInventoryItem(T& arFunctor, bool abFlag) const;
};

class TESObjectCONT : public TESForm
{
public:
    bool CanActivate(TESObjectREFR* apContainerRef, TESObjectREFR* apActivator, bool abFlag);
};

enum { CONT_ID = 0x1F, ACHR_ID = 0x41 };

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class A1, class A2, class A3> uint32_t Add(A1 aArg1, A2 aArg2, A3 aArg3);
};

class FindObjectIterator
{
public:
    struct ObjectData;
    uint32_t eFormType;
    TESForm* pObject;
    char pad10[0x4];
    BSPointerHandle<TESObjectREFR> hFoundRef;
    float fFoundDistSq;
    BSTArray<ObjectData, BSScrapArrayAllocator> Results;
    char pad[0x40 - 0x20 - sizeof(BSTArray<ObjectData, BSScrapArrayAllocator>)];
    NiPoint3 Position;
    float fRadius;
};

// CheckCanAccess
bool CheckCanAccess_BGSLoadedReferenceCollection(TESObjectREFR* apRef, TESObjectREFR* apActivator);

extern "C" float real_ff7fffff;

namespace BSContainer {
enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

struct SearchList {
    void* pHead;
    TESForm** ppFirst;
};

struct FindRefVisitor {
    FindObjectIterator* pIterator;
    TESForm*& rpLastObject;
    SearchList& rList;
    TESObjectREFR*& rpActivator;
    uint32_t& ruiFlags;
    TESObjectREFR* GetActivator() const { return rpActivator; }
};

// src: PC_PDB_2019 0x14037abb0
// Q14: the match flag is an int tested through an unsigned char cast
BSContainer::ForEachResult lambda_b7509ea5_operator_call(FindRefVisitor& arSelf, void* apUnused, BSPointerHandle<TESObjectREFR>& arhRef)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arhRef, spRef);
    TESObjectREFR* pRef = spRef;
    if (pRef) {
        if (!static_cast<bool>((pRef->iFormFlags >> 11) & 1) && !static_cast<bool>((pRef->iFormFlags >> 5) & 1) && !pRef->GetQuestObject()
            && !static_cast<bool>((pRef->iFormFlags >> 25) & 1)) {
            FindObjectIterator* pIterator = arSelf.pIterator;
            float fDistSq;
            if (0.0f < pIterator->fRadius) {
                fDistSq = pRef->GetDistanceSqFromPoint(pIterator->Position);
            } else {
                fDistSq = real_ff7fffff;
            }
            if (fDistSq < arSelf.pIterator->fRadius * arSelf.pIterator->fRadius) {
                if (arSelf.rpLastObject != *arSelf.rList.ppFirst) {
                    arSelf.pIterator->hFoundRef = arhRef;
                    arSelf.pIterator->fFoundDistSq = fDistSq;
                    TESForm* pBase = pRef->pObjectReference;
                    if (pBase->cFormType == CONT_ID) {
                        if (static_cast<TESObjectCONT*>(pBase)->CanActivate(pRef, arSelf.GetActivator(), false)
                            && ((arSelf.ruiFlags & 8) || CheckCanAccess_BGSLoadedReferenceCollection(pRef, arSelf.GetActivator()))) {
                            pRef->ForEachInventoryItem(*arSelf.pIterator, false);
                        }
                    } else if (pRef->cFormType == ACHR_ID ? pRef : 0) {
                        if (arSelf.ruiFlags & (pRef->IsDead(false) ? 2 : 4)) {
                            pRef->ForEachInventoryItem(*arSelf.pIterator, false);
                        }
                    }
                } else {
                    TESForm* pBase = pRef->pObjectReference;
                    int bMatch;
                    if (arSelf.pIterator->pObject) {
                        bMatch = pBase == arSelf.pIterator->pObject;
                    } else {
                        bMatch = pBase->cFormType == arSelf.pIterator->eFormType;
                    }
                    if ((unsigned char)bMatch && ((arSelf.ruiFlags & 8) || CheckCanAccess_BGSLoadedReferenceCollection(pRef, arSelf.GetActivator()))) {
                        TBO_InstanceData* pData = pRef->pExtraList->GetInstanceData();
                        arSelf.pIterator->Results.Add(arhRef, BGSObjectInstance(pRef->pObjectReference, pData), fDistSq);
                    }
                }
            }
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_lambda_b7509ea5_operator_call

// @f4 0x14037c5c0
namespace ns_RunEnumRefsFunc_operator_call {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->m_handle = arOther.m_handle; }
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

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    // src: reasoned name (all three coordinates equal)
    bool operator==(const NiPoint3& arOther) const
    {
        return x == arOther.x && y == arOther.y && z == arOther.z;
    }
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    void* parentCell;                       // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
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

// src: reasoned name (FLT_MAX, the radius that means no limit)
extern const float real_7f7fffff;

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::RunEnumRefsFunc)
    // src: reasoned name (the members: two optional spheres a reference must lie in, then the callback)
    struct RunEnumRefsFunc
    {
        const NiPoint3* pCenter;                            // 00
        float fRadius;                                      // 08
        const NiPoint3* pSecondCenter;                      // 10
        float fSecondRadius;                                // 18
        bool (*pCallback)(TESObjectREFR* apRef, void* apData);  // 20
        void* pCallbackData;                                // 28

        BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef);
    };
}

// src: reasoned name (squared distance between two points)
inline float GetSquaredDistance(const NiPoint3& arA, const NiPoint3& arB)
{
    float fX = arA.x - arB.x;
    float fY = arA.y - arB.y;
    float fZ = arA.z - arB.z;
    return fX * fX + fY * fY + fZ * fZ;
}

// src: PC_PDB_2019 0x14037c5c0
// Runs the callback on a loaded reference that lies inside both spheres; a callback that answers yes stops the walk.
BSContainer::ForEachResult RunEnumRefsFunc::operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    NiPointer<TESObjectREFR> spfound;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spfound);
    if (spfound) {
        BSScopedHandleRef<TESObjectREFR> spref(spfound);
        if (fRadius == real_7f7fffff || GetSquaredDistance(spref->location, *pCenter) < fRadius * fRadius) {
            if (fSecondRadius == real_7f7fffff
                || (fRadius == fSecondRadius && *pCenter == *pSecondCenter)
                || GetSquaredDistance(spref->location, *pSecondCenter) < fSecondRadius * fSecondRadius) {
                if (!pCallback || pCallback(spref, pCallbackData))
                    eResult = BSContainer::kStop;
            }
        }
    }
    return eResult;
}
}   // namespace ns_RunEnumRefsFunc_operator_call

// @f4 0x14037c720
namespace ns_RunEnumRefsSimplifiedFunc_operator_call {
class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    float SqrLength() const { return x * x + y * y + z * z; }
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
};
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle&);
    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

namespace
{
// Member names inferred from the distance filter and callback arguments.
class RunEnumRefsSimplifiedFunc
{
public:
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef);
    const NiPoint3* pCenter;
    float fRadius;
    bool (*pCallback)(TESObjectREFR*, void*);
    void* pCallbackData;
};

// src: PC_PDB_2019 0x14037c720
BSContainer::ForEachResult RunEnumRefsSimplifiedFunc::operator()(unsigned int, BSPointerHandle<TESObjectREFR> ahRef)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref)
    {
        const NiPoint3& location = spref->data.Location;
        if (fRadius == FLT_MAX ||
            (location - *pCenter).SqrLength() < fRadius * fRadius)
        {
            if (!pCallback || pCallback(spref, pCallbackData))
                result = BSContainer::kStop;
        }
    }
    return result;
}
}
}   // namespace ns_RunEnumRefsSimplifiedFunc_operator_call
