// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "NiPoint3A.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140d3a9c0
namespace ns_Main_OnIdle_UpdateHighActorsArraySorted {
class Actor;
struct PositionPlayerEvent;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class NiAVObject {
public:
    char pad00[0x108];
    unsigned __int64 uiFlags;
    bool QAppCulled() const { return ((uiFlags >> 0x27) & 1) != 0; }
};

class Actor {
public:
    virtual ~Actor();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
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
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual NiAVObject* Get3D() const; // slot 0x8C (+0x460)

    char pad08[0x18];
    BSHandleRefObject handleRef; // +0x20
    char pad30[0xd0 - 0x30];
    __declspec(align(16)) NiPoint3A location; // +0xd0
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

extern Actor* pPlayer_2;
// Out-parameter declared as raw Actor*& so spactor stays enregistered in rbx without cross-TU escape (same-header GetSmartPointer does not retain &spOut).
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& aHandle, Actor*& apOut);
extern const NiPoint3& TESObjectREFR_GetMultiBoundHalfExtent(Actor* self);

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace TupleUtils {
template <class T1, class T2>
struct FirstObjectSortingFunctor {};
}

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

extern __declspec(thread) unsigned int etMemContextS_2;

class MemoryContext {
    unsigned int previous;
public:
    MemoryContext(unsigned int id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

extern unsigned int ArrayPartitionRecursive_Main(
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator>& arArray,
    const TupleUtils::FirstObjectSortingFunctor<float, ActorHandle>& arFunctor,
    unsigned int aiLowIndex,
    unsigned int aiHighIndex);

extern void ArrayQuickSortRecursive_Main(
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator>& arArray,
    const TupleUtils::FirstObjectSortingFunctor<float, ActorHandle>& arFunctor,
    unsigned int aiLowIndex,
    unsigned int aiHighIndex);

extern unsigned int BSTArray_Add_Main(
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator>* self,
    float afDistSq,
    ActorHandle aHandle);

class Main;
struct HighActorSortLambda;
extern BSContainer::ForEachResult lambda_774c3124_operator_call(const HighActorSortLambda* self, ActorHandle& ahActor);

struct HighActorSortLambda {
    float* pfSqMaxDist;
    Main* pThis;
    HighActorSortLambda(float& afDist, Main* apThis) : pfSqMaxDist(&afDist), pThis(apThis) {}
    // Forced inline: wrapper forwards operator() to the same-TU lambda body at 0x140d41ab0 with no extra call.
    __forceinline BSContainer::ForEachResult operator()(ActorHandle& ahActor) const {
        return lambda_774c3124_operator_call(this, ahActor);
    }
};

struct ActorHandleIterator {
    ActorHandle* pCur;
    ActorHandle& operator*() const { return *pCur; }
    ActorHandleIterator& operator++() {
        ++pCur;
        return *this;
    }
    bool operator!=(ActorHandle* apEnd) const { return pCur != apEnd; }
};

template <class T>
static __forceinline void ClearArray(BSTArray<T, BSTArrayHeapAllocator>& arArray) {
    // Forced inline: BSTArray::Clear is inlined at +0x0046..+0x0054.
    if (arArray.data) {
        arArray.Deallocate();
        arArray.size = 0;
    }
}

class ProcessLists {
public:
    char pad00[0x40];
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;

    // Forced inline: BSTArray::begin/end and ProcessLists::ForEachHighActorHandle are inlined at +0x0080..+0x00c1.
    __forceinline ActorHandleIterator GetBeginA() {
        ActorHandleIterator it = { 0 };
        if (HighActorHandleArray.size)
            it.pCur = static_cast<ActorHandle*>(HighActorHandleArray.data);
        return it;
    }
    __forceinline ActorHandle* GetEndA() {
        ActorHandle* p = 0;
        if (HighActorHandleArray.size)
            p = static_cast<ActorHandle*>(HighActorHandleArray.data) + HighActorHandleArray.size;
        return p;
    }

    template <class F>
    __forceinline void ForEachHighActorHandle(const F& aFunctor) {
        ActorHandleIterator it = GetBeginA();
        ActorHandle* pEnd = GetEndA();
        for (; it != pEnd; ++it) {
            ActorHandle hActor = *it;
            if (aFunctor(hActor) != BSContainer::Continue)
                break;
        }
    }
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;

template <class Functor, class Array>
static __forceinline void ArraySort(Array& arArray) {
    // Forced inline: ArraySort and one level of ArrayQuickSortRecursive are inlined at +0x00c3..+0x0117.
    unsigned int uiCount = arArray.size;
    if (uiCount > 1) {
        unsigned int uiHigh = uiCount - 1;
        if (0 < uiHigh) {
            Functor kFunctor;
            unsigned int uiPivot = ArrayPartitionRecursive_Main(arArray, kFunctor, 0, uiHigh);
            if (uiPivot > 0)
                ArrayQuickSortRecursive_Main(arArray, kFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                ArrayQuickSortRecursive_Main(arArray, kFunctor, uiPivot + 1, uiHigh);
        }
    }
}

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator> sortedVisibleHighActorsA;
    char pad20[616 - 32];

    void OnIdle_UpdateHighActorsArraySorted(float fMaxDistance);
};

// Free-function form with explicit closure self pointer required by @f4-second-body for lambda_774c312478e3f5808debc6c3e76528a0::operator(); IPA summary eliminates escape on fSqMaxDist so +0x0069 movss precedes +0x006f mov [rsp+0x28],rbx.
// @f4-second-body 0x140d41ab0
BSContainer::ForEachResult lambda_774c3124_operator_call(const HighActorSortLambda* self, ActorHandle& ahActor) {
    Actor* pRawActor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, pRawActor);
    NiPointer<Actor> spactor(pRawActor);
    if (spactor && spactor->Get3D() && !spactor->Get3D()->QAppCulled()) {
        __declspec(align(16)) NiPoint3A distVectorC;
        __m128 vDelta = _mm_sub_ps(_mm_load_ps(&pPlayer_2->location.x), _mm_load_ps(&spactor->location.x));
        _mm_store_ps(&distVectorC.x, vDelta);
        __m128 vSq = _mm_mul_ps(vDelta, vDelta);
        __m128 vTmp = _mm_shuffle_ps(vSq, vSq, 0x99);
        vSq = _mm_add_ss(vSq, vTmp);
        vTmp = _mm_shuffle_ps(vTmp, vTmp, 0x55);
        vSq = _mm_add_ss(vSq, vTmp);
        vSq = _mm_shuffle_ps(vSq, vSq, 0);
        float fDistSq = _mm_cvtss_f32(vSq);

        const NiPoint3& halfExt = TESObjectREFR_GetMultiBoundHalfExtent(spactor);
        float fHalfY = halfExt.y;
        float fHalf = (halfExt.x > fHalfY) ? halfExt.x : fHalfY;
        fDistSq -= fHalf * fHalf;
        float fClamped = (fDistSq < 1.0f) ? 1.0f : fDistSq;
        if (fClamped < *self->pfSqMaxDist)
            BSTArray_Add_Main(&self->pThis->sortedVisibleHighActorsA, fClamped, ahActor);
    }
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x140d3a9c0
void Main::OnIdle_UpdateHighActorsArraySorted(float fMaxDistance) {
    MemoryContext kMemContext(0x65);
    ClearArray(sortedVisibleHighActorsA);
    float fSqMaxDist = (fMaxDistance == 3.402823466e+38f) ? fMaxDistance : (fMaxDistance * fMaxDistance);
    BSTSingletonSDMBase_pinstanceS_15->ForEachHighActorHandle(HighActorSortLambda(fSqMaxDist, this));
    ArraySort<TupleUtils::FirstObjectSortingFunctor<float, ActorHandle> >(sortedVisibleHighActorsA);
}
}   // namespace ns_Main_OnIdle_UpdateHighActorsArraySorted

// @f4 0x140d41ab0
namespace ns_lambda_774c3124_operator_call {
class HandleManager;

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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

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

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (NiAVObject; only the flags word at 108 is used here)
// src: modding-community layout (the flags word at 108)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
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
    uint64_t unkb8;                         // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t flags;                         // 108
};

class TESObjectCELL;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (slots 01 to 8b of the primary virtual table are not used here; each carries its
// slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69(); virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c();
    virtual void Virtual6d(); virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70();
    virtual void Virtual71(); virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74();
    virtual void Virtual75(); virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78();
    virtual void Virtual79(); virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c();
    virtual void Virtual7d(); virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80();
    virtual void Virtual81(); virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84();
    virtual void Virtual85(); virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88();
    virtual void Virtual89(); virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;

    // src: PC_PDB_2019 0x1404807a0
    const NiPoint3& GetMultiBoundHalfExtent();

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
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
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

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    // Only made from a pointer that a lookup found, so the pointer is not tested again.
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (BSTTuple<float,BSPointerHandle<Actor> >)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 0x140d42f40
    template <class A1, class A2>
    uint32_t Add(A1 a1, A2 a2);
};

// src: reasoned layout (the object whose list of nearby actors the lambda fills; the list is at 08)
struct NearbyActorList
{
    uint64_t unk00;                                                                     // 00
    BSTArray<BSTTuple<float, BSPointerHandle<Actor> >, BSTArrayHeapAllocator> actors;   // 08
};

// src: reasoned name (the player character)
extern "C" Actor* pPlayer_2;
// src: reasoned name (the smallest distance kept)
extern "C" float real_3f800000;

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (<lambda_774c312478e3f5808debc6c3e76528a0>, a lambda of Game/Misc/Main.cpp)
// src: reasoned layout (the closure: the largest distance kept and the list, both captured by reference)
struct lambda_774c312478e3f5808debc6c3e76528a0
{
    BSContainer::ForEachResult operator()(BSPointerHandle<Actor>& ahActor) const;

    const float& rfMaxDistance;     // 00
    NearbyActorList& rList;         // 08
};

// src: PC_PDB_2019 0x140d41ab0
BSContainer::ForEachResult lambda_774c312478e3f5808debc6c3e76528a0::operator()(BSPointerHandle<Actor>& ahActor) const
{
    // Look the actor up; an actor that no longer resolves is skipped.
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    if (spactor)
    {
        // Q14: the reference is handed to a second holder that drops it; one holder with a destructor handed
        // straight to the lookup keeps the pointer in memory and reloads it from there.
        BSScopedHandleRef<Actor> spref(spactor);

        // Only actors with loaded 3D whose flag bit 39 is clear are considered.
        // Q14: the flag word is shifted and narrowed before the test; a mask test with a 64-bit constant
        // compiles to a different test.
        if (spref->Get3D() && !((uint8_t)(spref->Get3D()->flags >> 39) & 1))
        {
            // Squared distance from the player to the actor.
            __m128 distVectorC = _mm_sub_ps(_mm_load_ps(&pPlayer_2->location.x),
                                            _mm_load_ps(&spref->location.x));
            // Q14: the difference is also kept as four floats; without that copy the frame shrinks.
            __declspec(align(16)) float afDelta[4];
            _mm_store_ps(afDelta, distVectorC);
            __m128 vSq = _mm_mul_ps(distVectorC, distVectorC);
            __m128 vYZ = _mm_shuffle_ps(vSq, vSq, 0x99);
            vSq = _mm_add_ss(vSq, vYZ);
            vYZ = _mm_shuffle_ps(vYZ, vYZ, 0x55);
            vSq = _mm_add_ss(vSq, vYZ);
            vSq = _mm_shuffle_ps(vSq, vSq, 0);
            float fDistanceSq = _mm_cvtss_f32(vSq);

            // Take the actor's size off: the larger of its two horizontal half extents, squared.
            const NiPoint3& extent = spref->GetMultiBoundHalfExtent();
            // Q14: both extents are read into locals, y first; comparing the members in place reads x first.
            float fY = extent.y;
            float fX = extent.x;
            float fRadius = fX > fY ? fX : fY;
            float fDistance = fDistanceSq - fRadius * fRadius;

            // Never below the smallest distance kept.
            // Q14: the result starts at the minimum and takes the distance when it is not below it; raising the
            // distance to the minimum in place compiles to a different branch.
            float fClamped = real_3f800000;
            if (fDistance >= real_3f800000)
                fClamped = fDistance;

            // Actors closer than the largest distance are added to the list with their distance.
            if (fClamped < rfMaxDistance)
                rList.actors.Add(fClamped, ahActor);
        }
    }
    // The search goes on with the next actor.
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_lambda_774c3124_operator_call
