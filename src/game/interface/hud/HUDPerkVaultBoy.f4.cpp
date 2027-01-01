// Functions of game/interface/hud/HUDPerkVaultBoy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <type_traits>
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/BSGFxDisplayObject.h"
#include "shared/BSTOptional.h"
#include "shared/BSTValueEvent.h"
#include "shared/ShowingPerkVaultBoyState.h"
#include "shared/BSTValueRequestEvent.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSPerk.h"
#include "types/ApplyColorUpdateEvent.h"
#include "types/HUDPerkVaultBoySwfDisplayEvent.h"

// @f4 0x140a76600  game/interface/hud/HUDPerkVaultBoy.cpp:37
namespace ns_HUDPerkVaultBoy_dtor {
class BSFixedString {const char* data;public:~BSFixedString();};
struct HUDPerkVaultBoyData {
    BSFixedString SwfName;
    const BGSSoundDescriptorForm* pSoundForm;
    bool VATSCritAppliedAnim,VATSCritFilledAnim,DialogueSpeechChallengeAnim;
};
class HUDPerkVaultBoySwfDisplayEvent:public BSTValueEvent<HUDPerkVaultBoyData> {};
class ShowingPerkVaultBoyState:public BSTValueEvent<bool> {};
template<class T>class BSTEventSink {public:virtual ~BSTEventSink() {}};
template<class T>class BSTEventSource {public:void UnregisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {template<class T>class EventSource {unsigned char base[16];public:BSTEventSource<T> source;};}
extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
template<class T>class BSTValueEventSink:public BSTEventSink<T> {
public:
    struct BSTEventValueData {BSTOptional<HUDPerkVaultBoyData> OptionalValue;bool EventReceived;} EventDataStruct;
    BSSpinLock DataLock;
    virtual ~BSTValueEventSink() {if(BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent)BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent->source.UnregisterSink(this);}
};
template<class T>class BSTValueEventSource {unsigned char storage[16];public:virtual ~BSTValueEventSource();};
class BSGFxShaderFXTarget:public BSGFxDisplayObject,public BSTEventSink<ApplyColorUpdateEvent> {unsigned char storage[88];public:virtual ~BSGFxShaderFXTarget();};
class HUDComponentBase:public BSGFxShaderFXTarget {unsigned char storage[72];public:virtual ~HUDComponentBase();};
class HUDPerkVaultBoy:public HUDComponentBase {
    BSTValueEventSource<ShowingPerkVaultBoyState> HUDShowingVaultBoy;
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
    bool QueueUnloadSwfAfterFadeOut;
public:virtual ~HUDPerkVaultBoy();
};
// src: PC_PDB_2019 0x140a76600
HUDPerkVaultBoy::~HUDPerkVaultBoy() {}
}   // namespace ns_HUDPerkVaultBoy_dtor

// @f4 0x140a766a0  game/interface/hud/HUDPerkVaultBoy.cpp:44
namespace ns_HUDPerkVaultBoy_UpdateDisplayObject {
// src: PC_PDB_2019 0x140a766a0

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;
    const char* pData;
};


namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abForce);
}

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
            };

            Value(const BSFixedString& arString) : pObjectInterface(0), Type(6) { mValue.pString = arString.QString(); }
            ~Value()
            {
                if (static_cast<bool>((Type >> 6) & 1))
                    pObjectInterface->ObjectRelease(this, mValue.pData);
            }

            ObjectInterface* pObjectInterface;   // +00
            unsigned int Type;                 // +08
            union
            {
                const char* pString;
                void* pData;
            } mValue;                            // +10
            void* DataAux;                      // +18
        };
    }
}

class BSGFxObject
{
public:
    void* pMovieView;
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult);
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : hasValue(false)
    {
        if (arOther.hasValue) {
            new (cStorage) T(arOther.QValue());
            hasValue = true;
        }
    }
    ~BSTOptional()
    {
        if (hasValue)
            QValue().~T();
    }
    T& QValue() { return *reinterpret_cast<T*>(cStorage); }
    const T& QValue() const { return *reinterpret_cast<const T*>(cStorage); }
    union
    {
        char cStorage[sizeof(T)];
        void* pAlign;
    };
    bool hasValue;
};

class HUDPerkVaultBoySwfDisplayEvent
{
public:
    BSFixedString sSwfName;                 // +00
    const BGSSoundDescriptorForm* pSound;   // +08
    bool bFlag10;                           // +10
    bool bFlag11;                           // +11
    bool bFlag12;                           // +12
};


template <class Event>
class BSTValueEventSink
{
public:
    struct ValueState
    {
        BSTOptional<Event> OptionalValue;   // +00
        bool EventReceived;                  // +20
    };
    virtual ~BSTValueEventSink();
    __forceinline ValueState QValueAndClearChanged()
    {
        BSAutoLock<BSSpinLock> kLock(DataLock);
        ValueState kResult(EventDataStruct);
        EventDataStruct.EventReceived = false;
        return kResult;
    }
    ValueState EventDataStruct;     // +08
    BSSpinLock DataLock;     // +30
};

template <class Event>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();
    __forceinline void SetValue(bool abValue)
    {
        BSAutoLock<BSSpinLock> kLock(DataLock);
        if (OptionalValue_hasValue) {
            OptionalValue_AlignedBuffer = abValue;
        }
        else {
            OptionalValue_AlignedBuffer = abValue;
            OptionalValue_hasValue = true;
        }
        BroadcastEvent();
    }
    void BroadcastEvent();
    bool OptionalValue_AlignedBuffer;           // +08
    bool OptionalValue_hasValue;        // +09
    BSSpinLock DataLock;     // +0C
};

class HUDComponentBase
{
public:
    virtual ~HUDComponentBase();
    virtual void UpdateDisplayObject();
    bool IsWidgetDisplayEnabled() const;

    BSGFxObject kUIObject;    // +08
    char pad10[0xec - 0x10];
    int iDisplayState;        // +EC
    char padF0[0xf8 - 0xf0];
};

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* apComponent);   // HUDComponentBase::DisableWidgetDisplay

class HUDPerkVaultBoy : public HUDComponentBase
{
private:
    virtual void UpdateDisplayObject();

    BSTValueEventSource<ShowingPerkVaultBoyState> HUDShowingVaultBoy;      // +F8
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;       // +110
    bool QueueUnloadSwfAfterFadeOut;                                       // +148
};

void HUDPerkVaultBoy::UpdateDisplayObject()
{
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::ValueState currentVBEvent = CurrentPerkVB.QValueAndClearChanged();
    if (currentVBEvent.EventReceived && currentVBEvent.OptionalValue.hasValue && !currentVBEvent.OptionalValue.QValue().bFlag11 && !currentVBEvent.OptionalValue.QValue().bFlag10 && !currentVBEvent.OptionalValue.QValue().bFlag12) {
        {
            Scaleform::GFx::Value kArg(currentVBEvent.OptionalValue.QValue().sSwfName);
            kUIObject.Invoke("SWFLoad", 0, &kArg, 1);
        }
        UIUtils::PlayMenuSound(currentVBEvent.OptionalValue.QValue().pSound, true);
        HUDComponentBase_EnableWidgetDisplay(this);
        HUDShowingVaultBoy.SetValue(true);
        QueueUnloadSwfAfterFadeOut = false;
    }
    if (QueueUnloadSwfAfterFadeOut && iDisplayState == 1 && !IsWidgetDisplayEnabled()) {
        QueueUnloadSwfAfterFadeOut = false;
        kUIObject.Invoke("SWFUnload", 0);
        HUDShowingVaultBoy.SetValue(false);
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace ns_HUDPerkVaultBoy_UpdateDisplayObject

// @f4 0x140a76900  game/interface/hud/HUDPerkVaultBoy.cpp:79
namespace ns_HUDPerkVaultBoy_onLastFrame {
namespace Scaleform {
namespace GFx {
namespace FunctionHandler {
struct Params {
    void* pRetVal;
    void* pMovie;
    void* pThis;
    void* pArgsWithThisRef;
    void* pArgs;
    unsigned int ArgCount;
    void* pUserData;
};
} // namespace FunctionHandler
} // namespace GFx
} // namespace Scaleform

class BSFixedString {
public:
    BSFixedString() {}
    BSFixedString(const char* value);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString() {}

    const char* data;
};

struct FixedStringStorage {
    uint64_t pData;
};

struct GFxValueStub {
    uint64_t unk0;
    volatile uint32_t flags;
    uint32_t pad;
    const char* str;
};

struct BSTValueEventSink_BSTEventValueData {
    FixedStringStorage swfName;
    uint64_t value;
    bool b1;
    bool b2;
    bool b3;
    bool padding[5];
    bool OptionalValue_hasValue;
    bool pad1[7];
    bool EventReceived;
    bool pad2[7];

    BSTValueEventSink_BSTEventValueData() {}
};

class HUDPerkVaultBoy;

void HUDComponentBase_DisableWidgetDisplay(HUDPerkVaultBoy* self);
void BSFixedString_dtor(BSFixedString* self);

class HUDComponentBase {
public:
};

class HUDPerkVaultBoy : public HUDComponentBase {
    void onLastFrame(const Scaleform::GFx::FunctionHandler::Params& arParams);

    char pad0[0x118];
    BSTValueEventSink_BSTEventValueData CurrentPerkVB_EventDataStruct;
    BSSpinLock CurrentPerkVB_DataLock;
    bool QueueUnloadSwfAfterFadeOut;

    friend void ns_HUDPerkVaultBoy_onLastFrame::HUDComponentBase_DisableWidgetDisplay(HUDPerkVaultBoy* self);
};

// src: PC_PDB_2019 0x140a76900
void HUDPerkVaultBoy::onLastFrame(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    const GFxValueStub* arg = static_cast<const GFxValueStub*>(arParams.pArgs);
    const uint32_t shifted = arg->flags >> 6;
    const char* name;
    if (shifted & 1)
        name = *reinterpret_cast<const char* const*>(arg->str);
    else
        name = arg->str;
    FixedStringStorage swfName;
    new (&swfName.pData) BSFixedString(name);

    BSSpinLock* lockPtr = &CurrentPerkVB_DataLock;
    lockPtr->Lock();
    BSTValueEventSink_BSTEventValueData* src = &CurrentPerkVB_EventDataStruct;
    BSTValueEventSink_BSTEventValueData curPerkSwfEvent;
    curPerkSwfEvent.OptionalValue_hasValue = false;
    if (src->OptionalValue_hasValue)
    {
        new (&curPerkSwfEvent.swfName.pData) BSFixedString(*reinterpret_cast<BSFixedString*>(&src->swfName.pData));
        const uint64_t value = src->value;
        curPerkSwfEvent.OptionalValue_hasValue = true;
        curPerkSwfEvent.value = value;
        curPerkSwfEvent.b1 = src->b1;
        curPerkSwfEvent.b2 = src->b2;
        curPerkSwfEvent.b3 = src->b3;
    }
    curPerkSwfEvent.EventReceived = src->EventReceived;
    if (lockPtr)
        lockPtr->Unlock();

    if (curPerkSwfEvent.OptionalValue_hasValue)
    {
        if (reinterpret_cast<BSFixedString*>(&curPerkSwfEvent.swfName.pData)->data == reinterpret_cast<BSFixedString*>(&swfName.pData)->data)
        {
            QueueUnloadSwfAfterFadeOut = true;
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    if (curPerkSwfEvent.OptionalValue_hasValue)
    {
        BSFixedString_dtor(reinterpret_cast<BSFixedString*>(&curPerkSwfEvent.swfName.pData));
        curPerkSwfEvent.OptionalValue_hasValue = false;
    }
    BSFixedString_dtor(reinterpret_cast<BSFixedString*>(&swfName.pData));
}
}   // namespace ns_HUDPerkVaultBoy_onLastFrame

// @f4 0x140a76cb0  bsmenu/components/BSGFxFunctionHandler.h:116
#pragma push_macro("LocalBSFixedStringCS")
#pragma push_macro("LocalBSGFxFunctionBase")
#pragma push_macro("LocalBSTFunction")
#pragma push_macro("LocalFunctionHandler")
#pragma push_macro("LocalHUDPerkVaultBoy")
#pragma push_macro("LocalMemoryManager")
#pragma push_macro("LocalParams")
#pragma push_macro("LocalUsesBSGFXFunctionHandler")
#pragma push_macro("LocalValue")
namespace ns_UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy {
// addr: 0x140a76cb0
// src: Fallout UsesBSGFXFunctionHandler AddFunction for HUDPerkVaultBoy (PC_PDB_2019 0x140a76cb0)

#define LocalMemoryManager MemoryManager
#define LocalValue Value
#define LocalParams Params
#define LocalFunctionHandler FunctionHandler
#define LocalBSFixedStringCS BSFixedStringCS
#define LocalBSGFxFunctionBase BSGFxFunctionBase
#define LocalUsesBSGFXFunctionHandler UsesBSGFXFunctionHandler
#define LocalHUDPerkVaultBoy HUDPerkVaultBoy
#define LocalBSTFunction BSTFunction

class LocalMemoryManager
{
    friend class LocalBSGFxFunctionBase;
protected:
    static void UpdateInitState(char* aManager, unsigned int* aState);
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

namespace Scaleform
{
    namespace GFx
    {
        class LocalValue
        {
        public:
            char pad00[0x18];
        };

        class LocalFunctionHandler
        {
        public:
            struct LocalParams
            {
                char pad00[0x8];
            };
        };
    }
}

class LocalBSFixedStringCS
{
public:
    void* pData;
};

class UsesBSGFXFunctionHandler;

class LocalBSGFxFunctionBase
{
public:
    LocalBSGFxFunctionBase(UsesBSGFXFunctionHandler& arHandler, const LocalBSFixedStringCS& arName, const Scaleform::GFx::LocalValue& arValue);
    virtual ~LocalBSGFxFunctionBase();
    virtual void Call(const Scaleform::GFx::LocalFunctionHandler::LocalParams& arParams);

    static void* operator new(unsigned __int64 auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
    }

    char pad08[0x18];
};

// One slot of the handler's function array (an owning pointer).
template <class T>
struct UniquePtr
{
    T* pPtr;
};

class UsesBSGFXFunctionHandler
{
public:
    template <class T>
    void UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::LocalFunctionHandler::LocalParams&), const LocalBSFixedStringCS& arFuncName);

    void PushFunction(LocalBSGFxFunctionBase* apFunction)
    {
        unsigned int capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = base.AddUninitialized(functor, capacity, sizeof(UniquePtr<LocalBSGFxFunctionBase>));
        if (index != 0xffffffff)
        {
            UniquePtr<LocalBSGFxFunctionBase>* pSlot = (UniquePtr<LocalBSGFxFunctionBase>*)allocator.data + index;
            if (pSlot)
                pSlot->pPtr = apFunction;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class HUDPerkVaultBoyBase
{
public:
    virtual ~HUDPerkVaultBoyBase();

    Scaleform::GFx::LocalValue value;
    char pad20[0x8];
};

class LocalHUDPerkVaultBoy : public HUDPerkVaultBoyBase, public UsesBSGFXFunctionHandler
{
};

template <class T>
class LocalBSTFunction : public LocalBSGFxFunctionBase
{
public:
    typedef void (T::*MemberFunc)(const Scaleform::GFx::LocalFunctionHandler::LocalParams&);

    LocalBSTFunction(T* apOwner, MemberFunc apFunc, const LocalBSFixedStringCS& arName)
        : LocalBSGFxFunctionBase(*apOwner, arName, apOwner->value)
    {
        pOwner = apOwner;
        pFunc = apFunc;
    }
    virtual ~LocalBSTFunction();
    virtual void Call(const Scaleform::GFx::LocalFunctionHandler::LocalParams& arParams);

    MemberFunc pFunc;
    T* pOwner;
};

template <class T>
void UsesBSGFXFunctionHandler::UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::LocalFunctionHandler::LocalParams&), const LocalBSFixedStringCS& arFuncName)
{
    LocalBSGFxFunctionBase* pFunction = new LocalBSTFunction<T>(&arOwner, pMemberFunc, arFuncName);
    PushFunction(pFunction);
}

template void UsesBSGFXFunctionHandler::UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy<LocalHUDPerkVaultBoy>(LocalHUDPerkVaultBoy&, void (LocalHUDPerkVaultBoy::*)(const Scaleform::GFx::LocalFunctionHandler::LocalParams&), const LocalBSFixedStringCS&);
}   // namespace ns_UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy
#pragma pop_macro("LocalBSFixedStringCS")
#pragma pop_macro("LocalBSGFxFunctionBase")
#pragma pop_macro("LocalBSTFunction")
#pragma pop_macro("LocalFunctionHandler")
#pragma pop_macro("LocalHUDPerkVaultBoy")
#pragma pop_macro("LocalMemoryManager")
#pragma pop_macro("LocalParams")
#pragma pop_macro("LocalUsesBSGFXFunctionHandler")
#pragma pop_macro("LocalValue")

// @f4 0x140a77da0  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_ctor {



// An optional value: storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	BSTOptional(const T& a_value) : hasValue(false)
	{
		new (AlignedBuffer) T(a_value);
		hasValue = true;
	}

	char AlignedBuffer[sizeof(T)];
	bool hasValue;
};

class BSReadWriteLock
{
public:
	BSReadWriteLock() : writerThread(0), lockCount(0) {}

	volatile long writerThread;
	volatile long lockCount;
};

struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

struct HeapLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
};

extern ValueRequestEventSourceLayout* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState[];
extern HeapLayout* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

ValueRequestEventSourceLayout* BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(void* a_storage, void* a_heap);
void BSTEventSource_RegisterSink_ShowingPerkVaultBoyState(void* a_sinks, void* a_sink);
void BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(void* a_source);

inline ValueRequestEventSourceLayout* GetRequestSource()
{
	if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState)
		BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->m_unk10);
	return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
}

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	BSTValueEventSource(const T& a_value);
	virtual ~BSTValueEventSource();

	BSTOptional<T> OptionalValue;
	BSReadWriteLock m_lock;
};

template <>
BSTValueEventSource<ShowingPerkVaultBoyState>::BSTValueEventSource(const ShowingPerkVaultBoyState& a_value) :
	OptionalValue(a_value)
{
	BSTEventSource_RegisterSink_ShowingPerkVaultBoyState(&GetRequestSource()->m_sinks, this);
	BSTValueEventSource_ShowingPerkVaultBoyState_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_ShowingPerkVaultBoyState_ctor

// @f4 0x140a77e30  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDPerkVaultBoySwfDisplayEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a77ee0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState

// @f4 0x140a77f90  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDPerkVaultBoySwfDisplayEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<HUDPerkVaultBoySwfDisplayEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDPerkVaultBoySwfDisplayEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = static_cast<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor

// @f4 0x140a78040  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingPerkVaultBoyState;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ShowingPerkVaultBoyState> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowingPerkVaultBoyState> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = static_cast<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor

// @f4 0x140a780f0
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDPerkVaultBoySwfDisplayEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);


// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage) T(other.GetValue());
            hasValue = true;
        }
    }

    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDPerkVaultBoySwfDisplayEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

// The value of HUDPerkVaultBoySwfDisplayEvent: a string, an 8-byte value and three bytes.  src: modding community
// (Buffout 4 PDB, name); layout src: reasoned (copied as a BSFixedString, a qword and three bytes)
struct HUDPerkVaultBoyData {
    BSFixedString name;
    uint64_t pad08;
    bool pad10;
    bool pad11;
    bool pad12;
};
template <>
struct BSTValueEventValue<HUDPerkVaultBoySwfDisplayEvent> {
    typedef HUDPerkVaultBoyData Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTEventValueData(BSTEventValueData& other);

        BSTOptional<typename BSTValueEventValue<Event>::Type> OptionalValue;
        bool EventReceived;
    };

    virtual ~BSTValueEventSink();


    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Copies the value (when there is one) and the received flag.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData::BSTEventValueData(BSTEventValueData& other)
    : OptionalValue(other.OptionalValue), EventReceived(other.EventReceived)
{
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a78af0
namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a78af0
// Game/Interface/HUD/HUDPerkVaultBoy.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};


template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// The value type's layout is from BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData's copy
// constructor (0x140a780f0): a string, an 8-byte value and three bytes.  Its name and member names are placeholders (the real ones are not known).

struct HUDPerkVaultBoySwfDisplayData
{
    BSFixedString strSwfName;
    BGSPerk* pPerk;
    bool bShow;
    bool bPlaySound;
    bool bAnimate;
};

class HUDPerkVaultBoySwfDisplayEvent
{
public:
    typedef HUDPerkVaultBoySwfDisplayData ValueType;
};

// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;

template <>
inline BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>* BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<typename Event::ValueType> optValue;
        bool bEventReceived;
    };

    virtual ~BSTValueEventSink() { BSTGlobalEvent::UnregisterSink<Event>(this); }

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::`scalar deleting destructor'
void* BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_scalar_deleting_dtor(BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_scalar_deleting_dtor

// @f4 0x140a79310  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_CopyEventData_CopyEventDataAction {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { DO_NOT_CLEAR = 0, CLEAR_EVENT_RECEIVED_FLAG = 1, CLEAR_EVENT_VALUE = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
};


struct HUDPerkVaultBoyData {
    BSFixedString SwfName;
    const BGSSoundDescriptorForm* pSoundForm;
    bool VATSCritAppliedAnim;
    bool VATSCritFilledAnim;
    bool DialogueSpeechChallengeAnim;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[24];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x18
};




template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<HUDPerkVaultBoyData> OptionalValue;     // +0x00
        bool EventReceived;     // +0x20
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x30
};

// src: PC_PDB_2019 0x140a79310
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData
BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, CLEAR_EVENT_RECEIVED_FLAG)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, CLEAR_EVENT_VALUE)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_CopyEventData_CopyEventDataAction

// @f4 0x140a793f0  bscore/BSTValueEvent.h:218
namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_CopyEventData {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage) T(other.GetValue());
            hasValue = true;
        }
    }

    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDPerkVaultBoySwfDisplayEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

// The value of HUDPerkVaultBoySwfDisplayEvent: a string, an 8-byte value and three bytes.  src: modding community
// (Buffout 4 PDB, name); layout src: reasoned (copied as a BSFixedString, a qword and three bytes)
struct HUDPerkVaultBoyData {
    BSFixedString name;
    uint64_t pad08;
    bool pad10;
    bool pad11;
    bool pad12;
};
template <>
struct BSTValueEventValue<HUDPerkVaultBoySwfDisplayEvent> {
    typedef HUDPerkVaultBoyData Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> OptionalValue;
        bool EventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData CopyEventData();

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

// A copy of the event data, taken under the lock.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::CopyEventData()
{
    BSAutoLock locker(DataLock);
    return EventDataStruct;
}
}   // namespace ns_BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent_CopyEventData

// @f4 0x140a794a0  bscore/BSTOptional.h:348
namespace ns_BSTOptional_HUDPerkVaultBoyData_Create {
// The engine's fixed string.  src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(BSFixedString const& other);
    void* pData;
};

// The perk Vault-Boy data.  src: PC_PDB_2019
struct HUDPerkVaultBoyData
{
    BSFixedString SwfName;             // 0x00
    const BGSSoundDescriptorForm* pSoundForm;            // 0x08
    bool VATSCritAppliedAnim;          // 0x10
    bool VATSCritFilledAnim;           // 0x11
    bool DialogueSpeechChallengeAnim;  // 0x12
};

// The optional value.  src: reasoned
class BSTOptional
{
public:
    HUDPerkVaultBoyData m_value;   // 0x00 (24 bytes)
    bool hasValue;                 // 0x18

    void Create(HUDPerkVaultBoyData const& arValue);
};

// src: reasoned 0x140a794a0
void BSTOptional::Create(HUDPerkVaultBoyData const& arValue)
{
    if (this != NULL)
        new (&m_value) HUDPerkVaultBoyData(arValue);
    hasValue = true;
}
}   // namespace ns_BSTOptional_HUDPerkVaultBoyData_Create
