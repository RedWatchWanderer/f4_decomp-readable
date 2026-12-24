// Functions of game/interface/hud/HUDQuestNotifications in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140a83dd0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDObjectiveUpdates_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace Scaleform {
    namespace GFx {
        class Value {
        public:
            class ObjectInterface {
            public:
                void ObjectRelease(Value* pval, void* pdata);
            };

            bool IsManagedValue() const {
                return (Type & 0x40) != 0;
            }
            ~Value() {
                if (IsManagedValue()) {
                    pObjectInterface->ObjectRelease(this, mValue);
                    pObjectInterface = 0;
                }
                Type = 0;
            }

            ObjectInterface* pObjectInterface;
            uint32_t Type;
            void* mValue;
            uint64_t DataAux;
        };
    }
}

struct ApplyColorUpdateEvent {};
struct HUDModeInitParams {};

extern const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA();
extern float fQuestFadePerSecond_uValue_str;

class BSGFxObject {
public:
    BSGFxObject(const Scaleform::GFx::Value& aVal);
    Scaleform::GFx::Value GetMember(const char* apName) const;
    Scaleform::GFx::Value GetElement(uint32_t auiIndex) const;
    uint32_t GetArraySize() const;

    uint8_t pad00[0x38];
};

class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad40[0x10];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void push_back(const T& val) {
        uint32_t idx;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            idx = AddUninitialized(functor, Allocator::QAllocSize(), sizeof(T));
        }
        T* pSlot = static_cast<T*>(Allocator::QBuffer()) + idx;
        if (pSlot) {
            new (pSlot) T(val);
        }
    }
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}
    void* QBuffer() { return (capacity & 0x80000000) ? static_cast<void*>(buffer.localBuf) : buffer.pHeap; }
    uint32_t QAllocSize() const { return capacity & 0x7fffffff; }

    uint32_t capacity;
    union {
        void* pHeap;
        uint8_t localBuf[N];
    } buffer;
};

template <class T>
class BSTSmallArray8 : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    void push_back(const T& val) {
        uint32_t idx;
        {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
            idx = AddUninitialized(functor, QAllocSize(), sizeof(T));
        }
        if (idx != 0xffffffff) {
            T* pSlot = static_cast<T*>(QBuffer()) + idx;
            if (pSlot) {
                new (pSlot) T(val);
            }
        }
    }

    T& back() {
        return static_cast<T*>(QBuffer())[size - 1];
    }
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& aVal);
    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    uint8_t pad58[0x90 - 0x58];
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjects;
    uint8_t padA8[0xb0 - 0xa8];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    HUDComponentBase(const Scaleform::GFx::Value& aParent, const char* apPath, const HUDModeInitParams& arParams);

    uint8_t padB0[0xe8 - 0xb0];
    float fDuration;
    uint8_t padEC[0xf8 - 0xec];
};

class CanDisplayNextHUDObjective {
public:
    bool bValue;
    CanDisplayNextHUDObjective(bool v = false) : bValue(v) {}
};

class ObjectivesInWayOfXP {
public:
    bool bValue;
    ObjectivesInWayOfXP(bool v = false) : bValue(v) {}
};

class HUDObjectiveDisplayEvent;
class ShowingExperienceEvent;

template <class T>
class BSTValueRequestEvent {};

template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* apSink);
    uint8_t pad[0x58];
};

class BSTGlobalEvent {
public:
    class KillSDMEventSource {};

    template <class T>
    class EventSource {
    public:
        EventSource(KillSDMEventSource* apKill);
        uint8_t pad00[0x10];
        BSTEventSource<T> source;
    };

    uint8_t pad00[0x10];
    KillSDMEventSource killSource;
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >* BSTSingletonSDMBase_pinstanceS_199;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_98[0x70];
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >* BSTSingletonSDMBase_pinstanceS_215;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_114[0x70];

template <class T>
BSTGlobalEvent::EventSource<BSTValueRequestEvent<T> >* GetValueEventSingleton();

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >* GetValueEventSingleton<CanDisplayNextHUDObjective>() {
    if (!BSTSingletonSDMBase_pinstanceS_199) {
        BSTSingletonSDMBase_pinstanceS_199 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_98) BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDObjective> >(&BSTSingletonSDMBase_pinstanceS_8->killSource);
    }
    return BSTSingletonSDMBase_pinstanceS_199;
}

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >* GetValueEventSingleton<ObjectivesInWayOfXP>() {
    if (!BSTSingletonSDMBase_pinstanceS_215) {
        BSTSingletonSDMBase_pinstanceS_215 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_114) BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP> >(&BSTSingletonSDMBase_pinstanceS_8->killSource);
    }
    return BSTSingletonSDMBase_pinstanceS_215;
}

static inline void FlushSpinLock(BSSpinLock) {}
template <class T>
struct BSTOptional {
    BSTOptional(const T& aVal) : bHasValue(false) {
        value = aVal;
        bHasValue = true;
    }
    T value;
    bool bHasValue;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    BSTValueEventSource(const T& aVal) : opt(aVal) {
        lock.owningThread = 0;
        lock.lockCount = 0;
        FlushSpinLock(lock);
        GetValueEventSingleton<T>()->source.RegisterSink(this);
        BroadcastEvent();
    }
    void BroadcastEvent();

    BSTOptional<T> opt;
    BSSpinLock lock;
};

template <class T>
class BSTValueEventSink;

template <>
class BSTValueEventSink<HUDObjectiveDisplayEvent> {
public:
    BSTValueEventSink();
    uint8_t pad[0x30];
};

template <>
class BSTValueEventSink<ShowingExperienceEvent> {
public:
    BSTValueEventSink();
    uint8_t pad[0x18];
};

class HUDObjectiveUpdates : public HUDComponentBase {
public:
    HUDObjectiveUpdates(const Scaleform::GFx::Value& aParent, const char* apPath);
    virtual ~HUDObjectiveUpdates();

    BSGFxObject ObjectiveDataV;
    BSGFxObject ShownObjectivesV;
    BSGFxObject ObjectiveItemPoolV;
    BSTValueEventSource<CanDisplayNextHUDObjective> CanDisplayNextSource;
    BSTValueEventSource<ObjectivesInWayOfXP> ObjectivesInWaySource;
    BSTValueEventSink<HUDObjectiveDisplayEvent> ObjectiveDisplaySink;
    BSTValueEventSink<ShowingExperienceEvent> ShowingExperienceSink;
    BSTSmallArray8<BSGFxShaderFXTarget*> PoolTargets;
    bool bUnknown268;
};

HUDObjectiveUpdates::HUDObjectiveUpdates(const Scaleform::GFx::Value& aParent, const char* apPath)
    : HUDComponentBase(aParent, apPath, nsHUDModes_QQuestUpdateModesA())
    , ObjectiveDataV(GetMember("ObjectiveDataV"))
    , ShownObjectivesV(GetMember("ShownObjectivesV"))
    , ObjectiveItemPoolV(GetMember("ObjectiveItemPoolV"))
    , CanDisplayNextSource(CanDisplayNextHUDObjective(false))
    , ObjectivesInWaySource(ObjectivesInWayOfXP(false))
    , ObjectiveDisplaySink()
    , ShowingExperienceSink()
    , PoolTargets()
    , bUnknown268(false)
{
    fDuration = fQuestFadePerSecond_uValue_str;
    uint32_t uiCount = ObjectiveItemPoolV.GetArraySize();
    for (uint32_t i = 0; i < uiCount; ++i) {
        Scaleform::GFx::Value elem = ObjectiveItemPoolV.GetElement(i);
        BSGFxShaderFXTarget* pTarget = new BSGFxShaderFXTarget(elem);
        PoolTargets.push_back(pTarget);
        BSGFxShaderFXTarget* pObj = PoolTargets.back();
        ShaderFXObjects.push_back(pObj);
    }
}
}   // namespace ns_HUDObjectiveUpdates_ctor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
