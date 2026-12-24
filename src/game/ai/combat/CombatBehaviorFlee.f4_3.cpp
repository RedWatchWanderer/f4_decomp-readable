// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <float.h>
#include <new>

// @f4 0x14113b830
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFleeToCover_Enter {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence);

extern SettingT<GameSettingCollection> fCombatFleeCoverDistanceMin;
extern SettingT<GameSettingCollection> fCombatFleeCoverDistanceMax;
extern SettingT<GameSettingCollection> fCombatFleeCoverSearchRadius;
extern SettingT<GameSettingCollection> fCombatFleeCoverSearchDistance;
extern SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMax;

struct EngineHeap {
    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}
};

class NiRefObject : public EngineHeap {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects)); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long c = _InterlockedDecrement(&m_uiRefCount);
        if (c == 0)
            DeleteThis();
    }

    long m_uiRefCount;                  // 0x08

    static unsigned int ms_uiObjects;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long c = _InterlockedDecrement(&m_uiRefCount);
        if ((c & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class Actor {
public:
    bool DoesSwim();

    char m_unk00[0x20];
    BSHandleRefObject m_handleRef;      // 0x20
    char m_unk30[0x2d0 - 0x30];
    bool IsPlayerTeammate() const { return (uiBoolBits >> 26) & 1; }

    unsigned int uiBoolBits;            // 0x2d0
};

template <>
class NiPointer<Actor> {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->m_handleRef.DecRefCount();
    }
    Actor* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspOut);
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }
    NiPointer<T> spObject;
    T* pObject;
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    char m_unk00[0x68];
    BSPointerHandle<Actor> hAttacker;   // 0x68
    char m_unk6C[0x178 - 0x6c];
    Actor* pCachedAttacker;             // 0x178
};

struct CombatBehaviorTreeData {
    char m_unk00[0x68];
    CombatController* pController;      // 0x68
};

struct CombatBehaviorThreadData {
    char m_unk00[0x158];
    CombatBehaviorTreeData* pTreeData;  // 0x158
};

extern "C" __declspec(thread) CombatBehaviorThreadData* CombatBehaviorController_pCurrentThread;

inline CombatController* GetCurrentCombatController() { return CombatBehaviorController_pCurrentThread->pTreeData->pController; }

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    T Flags;
};

template <class T>
__forceinline CombatFlagsT<T> MakeFlags(T aFlags)
{
    CombatFlagsT<T> k(aFlags);
    CombatFlagsT<T>* ap[1] = { &k };
    ap[0]->Flags = aFlags;
    return k;
}

class CombatRange {
public:
    CombatRange(float afMin, float afMax) : fMin(afMin), fMax(afMax) {}
    float fMin;
    float fMax;
};

class CombatCoverSearchData {
public:
    CombatCoverSearchData(CombatController* apController, CombatFlagsT<int> aFlags, const CombatRange& arRange,
                          const CombatRange& arDistanceRange);
    ~CombatCoverSearchData();

    char m_unk00[0x78];
};

class CombatPathingSearchArea;

class CombatCoverSearch : public NiRefObject {
public:
    CombatCoverSearch(const CombatCoverSearchData& arData);
    void SetSearchArea(CombatPathingSearchArea* apArea);

    char m_unk10[0x178 - 0x10];
};

class CombatCoverSearchResult : public NiRefObject {
public:
    CombatCoverSearchResult(CombatCoverSearch* apSearch);

    char m_unk10[0x20 - 0x10];
};

extern "C" unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

namespace CombatMathUtilities {
struct Sphere {
    Sphere(const float* apCenter, float afRadius) : usFlags(0), ucType(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), bInverted(false)
    {
        fCenter[0] = apCenter[0];
        fCenter[1] = apCenter[1];
        fCenter[2] = apCenter[2];
        fRadius = afRadius;
    }

    unsigned short usFlags;
    unsigned char ucType;
    bool bInverted;
    float fCenter[3];
    float fRadius;
};

class GenericShape {
public:
    GenericShape(const Sphere& arSphere) { memcpy_s(Data, sizeof(Data), &arSphere, sizeof(arSphere)); }
    char Data[0xa0];
};
} // namespace CombatMathUtilities

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0), bLocal(1) {}
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeap;
        char Local[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    void ConstructItems(unsigned int auiIndex, unsigned int auiCount, U aItem);

    void push_back(const T& arItem)
    {
        unsigned int index =
            AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->uiCapacity, sizeof(T));
        if (index != 0xffffffff)
            ConstructItems<const T&>(index, 1, arItem);
    }
};

class CombatObject : public NiRefObject {
public:
};

struct CombatPathingSearchAreaShapes {
    BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > Shapes;   // 0x10
};

class CombatPathingSearchArea : public CombatObject, public CombatPathingSearchAreaShapes {
public:
    __forceinline CombatPathingSearchArea(const CombatMathUtilities::GenericShape& arShape) { Shapes.push_back(arShape); }
    virtual ~CombatPathingSearchArea();
};

struct PathingRequestData {
    char m_unk00[0xdc];
    unsigned char ucFlags;              // 0xdc

    void SetAllowWalk(bool abWalk)
    {
        if (abWalk)
            ucFlags |= 2;
        else
            ucFlags &= ~2;
    }
};

class CombatPath : public NiRefObject {
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Start();                       // 0x30
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual PathingRequestData* GetRequestData();   // 0x88

    void SetSearchRadius(float afDistance);
    void SetSearchDistance(float afDistance);
};

class CombatPathingGoalPolicyFindCover {
public:
    CombatPathingGoalPolicyFindCover(CombatCoverSearch* apSearch) : pUnk00(0), spCoverSearch(apSearch) {}

    void* pUnk00;
    NiPointer<CombatCoverSearch> spCoverSearch;
};

class CombatPathUtilities {
public:
    template <class T>
    static CombatPath* CreateGenericPath(Actor* apActor, const T& arGoal, CombatFlagsT<__int64> aFlags);
};

class CombatBehaviorContextFlee {
public:
    static void AddFleeAvoidNodes(CombatPath* apPath, float afDistance);
};

extern "C" char* pPlayer_2;
extern "C" unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class CombatBehaviorFleeBase {
public:
    NiPointer<CombatPath> spCombatPath;     // 0x00
    char m_unk08[8];
};

class CombatCoverLocation : public NiRefObject {
};

class CombatBehaviorFleeToCover : public CombatBehaviorFleeBase {
public:
    void Enter();

    NiPointer<CombatCoverLocation> spCoverLocation;             // 0x10
    NiPointer<CombatCoverSearch> spCoverSearch;                 // 0x18
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;     // 0x20
};

__forceinline CombatController* StoreFlagAfterCtrl(CombatController* pCtrl)
{
    CombatFlagsT<int> k(0x102);
    CombatFlagsT<int>* ap[1] = { &k };
    ap[0]->Flags = 0x102;
    return pCtrl;
}
// src: PC_PDB_2019 0x14113b830
void CombatBehaviorFleeToCover::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetCurrentCombatController()->GetAttacker());

    spCoverSearch = new CombatCoverSearch(CombatCoverSearchData(
        StoreFlagAfterCtrl(GetCurrentCombatController()), CombatFlagsT<int>(0x102),
        CombatRange(fCombatFleeCoverDistanceMax.uValue.f, FLT_MAX),
        CombatRange(fCombatFleeCoverDistanceMin.uValue.f, FLT_MAX)));
    spCoverSearchResult = new CombatCoverSearchResult(spCoverSearch);

    CombatPathingGoalPolicyFindCover findCoverGoal(spCoverSearch);
    if (spattacker.pObject->IsPlayerTeammate()) {
        spCoverSearch->SetSearchArea(new CombatPathingSearchArea(CombatMathUtilities::GenericShape(
            CombatMathUtilities::Sphere(reinterpret_cast<const float*>(pPlayer_2 + 0xd0),
                                        fCombatHidePlayerTeammateDistanceMax.uValue.f))));
    }

    spCombatPath = CombatPathUtilities::CreateGenericPath(spattacker.pObject, findCoverGoal, CombatFlagsT<__int64>(7));
    spCombatPath->SetSearchRadius(fCombatFleeCoverSearchRadius.uValue.f);
    spCombatPath->SetSearchDistance(fCombatFleeCoverSearchDistance.uValue.f);
    CombatPath* ppath = spCombatPath;
    ppath->GetRequestData()->SetAllowWalk(spattacker.pObject->DoesSwim());
    CombatBehaviorContextFlee::AddFleeAvoidNodes(spCombatPath, FLT_MAX);
    spCombatPath->Start();
}
}   // namespace ns_CombatBehaviorFleeToCover_Enter
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
