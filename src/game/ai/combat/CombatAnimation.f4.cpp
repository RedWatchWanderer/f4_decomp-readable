// Functions of game/ai/combat/CombatAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140ff9600
namespace ns_CombatAnimation_ctor_Actor_CombatAnimation_ANIM_ActionInput_Data {
class BGSAction:public TESForm {};class TESIdleForm;
class BSFixedString {public:const char* pString;BSFixedString();~BSFixedString();};
class ActionInput {
public:
    enum ACTIONPRIORITY {CombatPriority=2};
    struct Data {union {float fData;int iData;unsigned int uiData;};};
    virtual ~ActionInput();
    TESObjectREFR* spRef;TESObjectREFR* spTargetRef;BGSAction* pAction;ACTIONPRIORITY ePriority;Data ActionData;
protected:ActionInput(ACTIONPRIORITY,TESObjectREFR*,BGSAction*,TESObjectREFR*,Data);
};
class ActionOutput {
public:BSFixedString AnimEvent,TargetAnimEvent;int iResult;TESIdleForm* pSequence;const TESIdleForm* pAnimObjIdle;unsigned int uiSequenceIndex;
    ActionOutput():iResult(0),pSequence(0),pAnimObjIdle(0),uiSequenceIndex(0){}
};
class BGSActionData:public ActionInput,public ActionOutput {
public:unsigned int uiFlags;
    BGSActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data):ActionInput(priority,actor,action,target,data),uiFlags(0){}
};
class TESActionData:public BGSActionData {
public:
    virtual ~TESActionData();
    TESActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data):BGSActionData(priority,actor,action,target,data){}
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:ScrapHeap* pScrapHeap;void* pBuffer;unsigned int uiAllocSize;
    BSScrapArrayAllocator():pScrapHeap(0),pBuffer(0),uiAllocSize(0){}
};
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T>class BSScrapArray:public BSScrapArrayAllocator,public BSTArrayBase {
public:BSScrapArray(){BSTArrayBase_ctor(this);}
};
namespace AnimationSystemUtils {class UtilsClipData;}
class BGSDefaultObjectManager {public:unsigned char formState[32];TESForm* pObjectArray[394];};
template<class T>class BSTSingletonImplicit {public:static T& QInstance();};
extern int pCombatAnimationActionArray[];
class CombatAnimation {
public:
    enum ANIM {UnknownAnimation=0};enum STATE {InitialState=0};
    TESActionData ActionData;BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;STATE eState;
    CombatAnimation(Actor* apActor,ANIM aeAnim,ActionInput::Data aActionData);
};
// src: PC_PDB_2019 0x140ff9600
CombatAnimation::CombatAnimation(Actor* apActor,ANIM aeAnim,ActionInput::Data aActionData):ActionData(ActionInput::CombatPriority,apActor,0,0,aActionData),eState(InitialState) {
    int index=pCombatAnimationActionArray[aeAnim];
    ActionData.pAction=static_cast<BGSAction*>(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[index]);
}
}   // namespace ns_CombatAnimation_ctor_Actor_CombatAnimation_ANIM_ActionInput_Data

// @f4 0x140ff96c0
namespace ns_CombatAnimation_ctor_Actor_BGSAction_ActionInput_Data {
void BSTArrayBase_ctor(BSTArrayBase* base);

class TESObjectREFR;
class BGSAction;
class TESIdleForm;

class BSFixedString
{
public:
    BSFixedString();

    void* pData;
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_DEFAULT
    };

    struct Data
    {
        unsigned int uiData;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData);

public:
    char inputState[0x20];
};

class ActionOutput
{
public:
    ActionOutput() : eResult(0), pSequence(0), pIdleForm(0), uiSequenceIndex(0) {}

    BSFixedString AnimationEvent;
    BSFixedString TargetAnimationEvent;
    int eResult;
    TESIdleForm* pSequence;
    TESIdleForm* pIdleForm;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aActionData), uiFlags(0)
    {
    }
    virtual ~BGSActionData();

    unsigned int uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aActionData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aActionData)
    {
    }
    virtual ~TESActionData();
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pAllocator(0), data(0), capacity(0) {}

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSScrapArray
{
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

namespace AnimationSystemUtils {
struct UtilsClipData;
}

class Actor;

class CombatAnimation
{
public:
    enum STATE
    {
        STATE_NONE
    };

    CombatAnimation(Actor* apActor, BGSAction* apAction, ActionInput::Data aActionData);

    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
};

// src: PC_PDB_2019 0x140ff96c0
CombatAnimation::CombatAnimation(Actor* apActor, BGSAction* apAction, ActionInput::Data aActionData)
    : ActionData(static_cast<ActionInput::ACTIONPRIORITY>(2), reinterpret_cast<TESObjectREFR*>(apActor), apAction, 0, aActionData),
      eState(STATE_NONE)
{
}
}   // namespace ns_CombatAnimation_ctor_Actor_BGSAction_ActionInput_Data

// @f4 0x140ff9750
namespace ns_CombatAnimation_ctor_Actor_TESObjectREFR_CombatAnimation_ANIM_ActionInput_Data {
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;};
class BGSAction:public TESForm {};
class TESObjectREFR {public:virtual ~TESObjectREFR();};
class Actor:public TESObjectREFR {};
template<class T> class NiPointer {T* ptr;};
class ActionInput {
public:
    struct Data {union {float fData;int iData;unsigned int uiData;};Data():fData(0) {}};
    enum ACTIONPRIORITY {};
    virtual ~ActionInput();
    NiPointer<TESObjectREFR> spRef,spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
protected:ActionInput(ACTIONPRIORITY,TESObjectREFR*,BGSAction*,TESObjectREFR*,Data);
};
class BSFixedString {const char* data;public:BSFixedString();};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent,TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
    ActionOutput():iResult(0),pSequence(0),pAnimObjIdle(0),uiSequenceIndex(0) {}
};
class BGSActionData:public ActionInput,public ActionOutput {
public:
    unsigned int uiFlags;
    BGSActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data)
        :ActionInput(priority,actor,action,target,data),uiFlags(0) {}
};
class TESActionData:public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority,TESObjectREFR* actor,BGSAction* action,TESObjectREFR* target,Data data)
        :BGSActionData(priority,actor,action,target,data) {}
    virtual ~TESActionData();
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
    BSScrapArrayAllocator():pScrapHeap(0),pBuffer(0),uiAllocSize(0) {}
};
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){BSTArrayBase_ctor(this);}};
template<class T> class BSScrapArray:public BSScrapArrayAllocator,public ArrayBaseConstructor {};
namespace AnimationSystemUtils {class UtilsClipData;}
template<class T> class BSTSingletonImplicit {public:static T& QInstance();};
class BGSDefaultObjectManager:public TESForm {public:TESForm* pObjectArray[394];bool pObjectInitArray[394];};
extern int pCombatAnimationActionArray[];
class CombatAnimation {
public:
    enum ANIM {};
    enum STATE {};
    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
    CombatAnimation(Actor*,TESObjectREFR*,ANIM,ActionInput::Data);
};
// src: PC_PDB_2019 0x140ff9750
CombatAnimation::CombatAnimation(Actor* actor,TESObjectREFR* target,ANIM anim,ActionInput::Data data)
    :ActionData(static_cast<ActionInput::ACTIONPRIORITY>(2),actor,0,target,data),eState(static_cast<STATE>(0)) {
    int index=pCombatAnimationActionArray[anim];
    BGSDefaultObjectManager& manager=BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    ActionData.pAction=static_cast<BGSAction*>(manager.pObjectArray[index]);
}
}   // namespace ns_CombatAnimation_ctor_Actor_TESObjectREFR_CombatAnimation_ANIM_ActionInput_Data

// @f4 0x140ff9810
namespace ns_CombatAnimation_ctor_Actor_TESObjectREFR_BGSAction_ActionInput_Data {
// src: PC_PDB_2019 0x140ff9810
// CombatAnimation::CombatAnimation: the combat AI's animation request, an action (priority 2) by the actor on the
// target, plus an empty scrap array for the clips it selects.

class TESObjectREFR;
class Actor;
class BGSAction;
class ScrapHeap;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;    // 00
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);  // BSTArrayBase::BSTArrayBase

// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
    };

    // src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

    TESObjectREFR* pSource;         // 08
    TESObjectREFR* pTarget;         // 10
    BGSAction* pAction;             // 18
    ACTIONPRIORITY ePriority;       // 20
    Data kData;                     // 24
};

// Reasoned: the animation events and sequence an action resolved to, as a second base without a vtable (the
// constructor builds these before TESActionData's vtable store); field names describe their roles.
class ActionOutput
{
public:
    ActionOutput() : uiResult(0), pSequence(0), pAnimData(0), uiSequenceIndex(0) {}

    BSFixedString strAnimEvent;         // 00
    BSFixedString strTargetAnimEvent;   // 08
    unsigned int uiResult;              // 10
    void* pSequence;                    // 18
    void* pAnimData;                    // 20
    unsigned int uiSequenceIndex;       // 28
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public ActionInput, public ActionOutput
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        ActionInput(aePriority, apSource, apAction, apTarget, aData),
        uiFlags(0)
    {
    }
    virtual ~TESActionData();

    unsigned int uiFlags;   // 58
};

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}

    ScrapHeap* pScrapHeap;      // 00
    void* pData;                // 08
    unsigned int uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSScrapArray<T>: allocator then the element count)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
};

namespace AnimationSystemUtils {
    struct UtilsClipData;
}

class CombatAnimation
{
public:
    enum STATE
    {
    };

    CombatAnimation(Actor* apActor, TESObjectREFR* apTarget, BGSAction* apAction, ActionInput::Data aActionData);

    TESActionData ActionData;                                       // 00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;     // 60
    STATE eState;                                                   // 80
};

CombatAnimation::CombatAnimation(Actor* apActor, TESObjectREFR* apTarget, BGSAction* apAction, ActionInput::Data aActionData) :
    ActionData(ActionInput::ACTIONPRIORITY(2), (TESObjectREFR*)apActor, apAction, apTarget, aActionData),
    eState(STATE(0))
{
}
}   // namespace ns_CombatAnimation_ctor_Actor_TESObjectREFR_BGSAction_ActionInput_Data

// @f4 0x140ffa4a0
namespace ns_CombatAnimation_CalculateEventTime {
namespace BSStringPool {
struct Entry;
}

// src: reasoned layout from the weighted clip constructor and event lookup
struct SubgraphIdentifier {
    uint64_t id;
};

namespace AnimationGraphData {
struct WeightedClipData {
    SubgraphIdentifier subgraph;
    BSFixedString clipName;
    BSFixedString bindingName;
    float playbackSpeed;
    float weight;
    float duration;
    float localTime;
    bool looping;
};
}

class ScrapHeap;

// src: PC_PDB_2019 allocator and arena names, reasoned page and cursor names
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : private Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

public:
    struct Iterator {
        explicit Iterator(T* endItem) : item(endItem), page(nullptr) {}

        Iterator(Page* currentPage, T* currentItem)
        {
            page = currentPage;
            item = currentPage ? currentItem : nullptr;
        }

        T* item;
        Page* page;

        const T& operator*() const { return *item; }
        bool operator!=(const Iterator& rhs) const { return item != rhs.item; }

        Iterator& operator++()
        {
            ++item;
            if (item >= page->items + PageSize) {
                page = page->next;
                if (page)
                    item = page->items;
            }
            return *this;
        }
    };

    BSTObjectArena()
        : head(nullptr), tailLink(&head), tail(nullptr), spare(nullptr),
          writeCursor(nullptr), readCursor(nullptr), size(0)
    {}

    ~BSTObjectArena();

    Iterator begin() const
    {
        return readCursor == writeCursor ? end() : Iterator(head, readCursor);
    }

    Iterator end() const
    {
        T* item = writeCursor;
        if (tail && item >= tail->items + PageSize && tail->next)
            item = tail->next->items;
        return Iterator(item);
    }

private:
    Page* head;
    Page** tailLink;
    Page* tail;
    Page* spare;
    T* writeCursor;
    T* readCursor;
    unsigned size;
};

typedef BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> AnimationArena;

// src: PC_PDB_2019 query declaration, reasoned reference count layout
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    bool QueryAnimations(float time, AnimationArena& arena, int graphIndex) const;

    long refCount;
};

// src: PC_PDB_2019 smart pointer and reference-counting policy names
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* operator->() const { return ptr; }

private:
    T* ptr;
};

typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> AnimationGraphManagerPtr;

// src: RTTI base order, PC_PDB_2019 animation graph interface, reasoned virtual slot names
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
    virtual void SetAnimationGraphManagerImpl(const AnimationGraphManagerPtr& manager);
    virtual bool CreateAnimationGraphManagerImpl(AnimationGraphManagerPtr& manager);
    virtual bool GetAnimationGraphManagerImpl(AnimationGraphManagerPtr& manager) const;

    bool GetAnimationGraphManager(AnimationGraphManagerPtr& manager) const
    {
        return GetAnimationGraphManagerImpl(manager);
    }
};

class TESFile;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {};

class ClipGeneratorData;
class BoundAnimationData;

// src: PC_PDB_2019 lookup declarations, reasoned clip data fields
class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        AnimationClipData() : generatorData(nullptr), boundData(nullptr) {}
        bool GetEventTime(const BSFixedString& event, float& eventTime) const;

    private:
        const ClipGeneratorData* generatorData;
        const BoundAnimationData* boundData;
    };

    bool GetClipInformation(const SubgraphIdentifier& subgraph, const BSFixedString& clipName,
                            AnimationClipData& clipData) const;
};

extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_18;
extern const float real_7f7fffff;

class CombatAnimation {
public:
    static float CalculateEventTime(const Actor& arActor, const BSFixedString& arEvent);
};

// src: PC_PDB_2019 0x140ffa4a0
float CombatAnimation::CalculateEventTime(const Actor& arActor, const BSFixedString& arEvent)
{
    float eventTime = real_7f7fffff;
    AnimationGraphManagerPtr spmanager;
    AnimationArena animationArena;

    if (arActor.GetAnimationGraphManager(spmanager) &&
        spmanager->QueryAnimations(0.0f, animationArena, -1)) {
        for (AnimationArena::Iterator it = animationArena.begin(), end = animationArena.end();
             it != end; ++it) {
            const AnimationGraphData::WeightedClipData& clip = *it;
            const AnimationClipDataSingleton* singleton = BSTSingletonSDMBase_pinstanceS_18;
            AnimationClipDataSingleton::AnimationClipData clipData;
            if (singleton->GetClipInformation(clip.subgraph, clip.clipName, clipData)) {
                float feventTime = 0.0f;
                if (clipData.GetEventTime(arEvent, feventTime) && feventTime > clip.localTime) {
                    float time = (feventTime - clip.localTime) / clip.playbackSpeed;
                    if (time <= eventTime)
                        eventTime = time;
                }
            }
        }
    }
    return eventTime;
}
}   // namespace ns_CombatAnimation_CalculateEventTime

// @f4 0x140ffa6b0
namespace ns_CombatAnimation_LoadClipData {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESObjectREFR;
class BGSAction;
class TESIdleForm;
class ClipGeneratorData;
class BoundAnimationData;

// Who acts and what action they take.  src: PC_PDB_2019 ActionInput
class ActionInput {
public:
    virtual ~ActionInput();

    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    uint32_t ePriority;
    uint32_t ActionData;
};

// What an action produced.  src: PC_PDB_2019 ActionOutput
class ActionOutput {
public:
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int32_t iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    uint32_t uiSequenceIndex;
};

// src: PC_PDB_2019 BGSActionData
class BGSActionData : public ActionInput, public ActionOutput {
public:
    uint32_t uiFlags;
};

// src: PC_PDB_2019 TESActionData
class TESActionData : public BGSActionData {
};

namespace AnimationSystemUtils {

// One animation clip an event plays.  src: PC_PDB_2019 AnimationSystemUtils::UtilsClipData
struct UtilsClipData {
    UtilsClipData();
    ~UtilsClipData();

    // src: PC_PDB_2019 0x1407ff850 (AnimationSystemUtils::UtilsClipData::operator=, folded with the copy constructor)
    UtilsClipData& AnimationSystemUtils_UtilsClipData_ctor_AnimationSystemUtils_UtilsClipData(const UtilsClipData& arCopy);

    const ClipGeneratorData* pClipData;
    const BoundAnimationData* pAnimData;
    float fPlaybackSpeed;
    float fMotionWeight;
    float fCurrentTime;
};

// src: f4decomp_symbols.json
bool GetClipInfoFromEvent(const TESObjectREFR& arRef, const BSFixedString& arEvent, UtilsClipData& arClipData);

}

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSScrapArray<AnimationSystemUtils::UtilsClipData>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_ClipArray {
    void Add(const AnimationSystemUtils::UtilsClipData& aValue)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(AnimationSystemUtils::UtilsClipData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            AnimationSystemUtils::UtilsClipData* slot = static_cast<AnimationSystemUtils::UtilsClipData*>(allocator.data) + index;
            if (slot) {
                slot->AnimationSystemUtils_UtilsClipData_ctor_AnimationSystemUtils_UtilsClipData(aValue);
            }
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// An attack or move animation combat plays.  src: PC_PDB_2019 CombatAnimation
class CombatAnimation {
public:
    enum STATE {
        STATE_NONE = 0,
        STATE_LOADED = 1,
        STATE_FAILED = 2
    };

    // Looks up the clips of the action's animation event once; false when that failed.
    // src: PC_PDB_2019 0x140ffa6b0
    bool LoadClipData();

    TESActionData ActionData;
    Unknown_ClipArray ClipData;
    STATE eState;
};

bool CombatAnimation::LoadClipData()
{
    if (eState == STATE_NONE) {
        AnimationSystemUtils::UtilsClipData clipData;
        const TESObjectREFR& ref = *ActionData.spRef;
        eState = AnimationSystemUtils::GetClipInfoFromEvent(ref, ActionData.AnimEvent, clipData) ? STATE_LOADED : STATE_FAILED;
        if (eState == STATE_LOADED) {
            ClipData.Add(clipData);
        }
    }
    return eState != STATE_FAILED;
}
}   // namespace ns_CombatAnimation_LoadClipData
