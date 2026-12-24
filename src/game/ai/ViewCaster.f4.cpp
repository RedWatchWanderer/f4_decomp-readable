// Functions of game/ai/ViewCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1409ddfa0
namespace ns_ViewCasterBase_GetViewCasterData {
// src: PC_PDB_2019 0x1409ddfa0
// ViewCasterData ViewCasterBase::GetViewCasterData() const: copies the view caster's current data under its
// read lock.

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

// Read-lock scope guard.  Reasoned name.
struct BSReadLockGuard
{
    BSReadLockGuard(BSReadWriteLock* lock_) : lock(lock_) { lock->LockForRead(); }
    ~BSReadLockGuard()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

class NiAVObject;

// src: PC_PDB_2019 (ViewCasterData)
struct ViewCasterData
{
    ObjectRefHandle hActivatePickRef;      // 00
    ObjectRefHandle hMagnetismRef;         // 04
    ObjectRefHandle hTelekinesisPickRef;   // 08
    ObjectRefHandle hDialoguePickRef;      // 0c
    NiAVObject* pAVObject;                          // 10
    NiAVObject* pShapeCastAVObject;                 // 18
    uint32_t uiCollisionGroup;                      // 20
};

// ViewCasterBase::GetViewCasterDataRef, declared as in this unit's other match.
struct Object;
void* ViewCasterBase_GetViewCasterDataRef(Object* object);

// src: PC_PDB_2019 (ViewCasterBase)
class ViewCasterBase
{
public:
    ViewCasterData GetViewCasterData() const;

    char ViewCasterEvent[0x50];       // 00 BSTValueEventSource<ViewCasterUpdateEvent>
    char PickContactPoint[0x10];      // 50 BSTOptional<NiPoint3>
    BSReadWriteLock ViewCasterLock;   // 60
};

ViewCasterData ViewCasterBase::GetViewCasterData() const
{
    BSReadLockGuard locker(const_cast<BSReadWriteLock*>(&ViewCasterLock));
    return *(const ViewCasterData*)ViewCasterBase_GetViewCasterDataRef((Object*)this);
}
}   // namespace ns_ViewCasterBase_GetViewCasterData

// @f4 0x1409e3310
namespace ns_BSTGlobalEvent_EventSource_ctor_ViewCaster {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ViewCasterUpdateEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >* BSTSingletonSDMBase_pinstanceS_117;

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
    class EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_117 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_ViewCaster

// @f4 0x1409e33c0
namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ViewCasterUpdateEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>* BSTSingletonSDMBase_pinstanceS_118;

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
    class EventSource<ViewCasterUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ViewCasterUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_118 = static_cast<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor

// @f4 0x1409e3e80
namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent {
template <class T>
struct BSTOptional {
    BSTOptional() {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            value = a_other.value;
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

struct ViewCasterData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    struct __declspec(align(8)) Status {
        bool unk00;
        BSTOptional<uint32_t> target;   // +0x04
    } status;                                       // +0x28
};

class ViewCasterUpdateEvent {
public:
    ViewCasterUpdateEvent() : hasValue(false) {}
    explicit ViewCasterUpdateEvent(const ViewCasterData& a_data) : data(a_data), hasValue(true) {}

    ViewCasterData data;
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>* BSTSingletonSDMBase_pinstanceS_118;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_26[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_8;

inline BSTEventSource<ViewCasterUpdateEvent>* GetEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_118) {
        BSTSingletonSDMBase_pinstanceS_118 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_26) BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>(BSTSingletonSDMBase_pinstanceS_8 + 0x10);
    }
    return &BSTSingletonSDMBase_pinstanceS_118->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    ViewCasterData value;   // +0x08
    bool hasValue;                    // +0x40
    uint8_t pad41[7];
    BSSpinLock lock;                  // +0x48
};

// src: PC_PDB_2019 0x1409e3e80
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<ViewCasterUpdateEvent>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource()->Notify(ViewCasterUpdateEvent(value));
    } else {
        GetEventSource()->Notify(ViewCasterUpdateEvent());
    }
}
}   // namespace ns_BSTValueEventSource_ViewCasterUpdateEvent_BroadcastEvent

// @f4 0x142a74c40
namespace ns_init_bUseFuzzyPicking {
// src: PC_PDB_2019 0x142a74c40: bUseFuzzyPicking. One definition, two functions: its dynamic initializer 0x142a74c40 and its atexit
// destructor 0x142bc68f0.
SettingT<INISettingCollection> bUseFuzzyPicking("bUseFuzzyPicking:Interface", true);
}   // namespace ns_init_bUseFuzzyPicking

// @f4 0x142a74ef0
namespace ns_init_fLargeActivatePickLength_G {
// src: PC_PDB_2019 0x142a74ef0: fLargeActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74ef0 and its atexit
// destructor 0x142bc6a70.
SettingT<INISettingCollection> fLargeActivatePickLength_G("fLargeActivatePickLength_G:Interface", 500.0f);
}   // namespace ns_init_fLargeActivatePickLength_G

// @f4 0x142a75160
namespace ns_init_iMaxViewCasterPicksFuzzy {
// src: PC_PDB_2019 0x142a75160: iMaxViewCasterPicksFuzzy. One definition, two functions: its dynamic initializer 0x142a75160 and its atexit
// destructor 0x142bc6b70.
SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy("iMaxViewCasterPicksFuzzy:Interface", 5);
}   // namespace ns_init_iMaxViewCasterPicksFuzzy

// @f4 0x142a751c0
namespace ns_init_iMaxViewCasterPicksGamebryo {
// src: PC_PDB_2019 0x142a751c0: iMaxViewCasterPicksGamebryo. One definition, two functions: its dynamic initializer 0x142a751c0 and its atexit
// destructor 0x142bc6bb0.
SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo("iMaxViewCasterPicksGamebryo:Interface", 10);
}   // namespace ns_init_iMaxViewCasterPicksGamebryo

// @f4 0x142a75220
namespace ns_init_iMaxViewCasterPicksHavok {
// src: PC_PDB_2019 0x142a75220: iMaxViewCasterPicksHavok. One definition, two functions: its dynamic initializer 0x142a75220 and its atexit
// destructor 0x142bc6bf0.
SettingT<INISettingCollection> iMaxViewCasterPicksHavok("iMaxViewCasterPicksHavok:Interface", 10);
}   // namespace ns_init_iMaxViewCasterPicksHavok

// @f4 0x142bc68f0
namespace ns_atexit_bUseFuzzyPicking {
// src: PC_PDB_2019 0x142a74c40: bUseFuzzyPicking. One definition, two functions: its dynamic initializer 0x142a74c40 and its atexit
// destructor 0x142bc68f0.
SettingT<INISettingCollection> bUseFuzzyPicking("bUseFuzzyPicking:Interface", true);
}   // namespace ns_atexit_bUseFuzzyPicking

// @f4 0x142bc6930
namespace ns_atexit_f3rdPersonCameraBoneHeightMult_G {
// src: PC_PDB_2019 0x142a74ca0: f3rdPersonCameraBoneHeightMult_G. One definition, two functions: its dynamic initializer 0x142a74ca0 and its atexit
// destructor 0x142bc6930.
SettingT<INISettingCollection> f3rdPersonCameraBoneHeightMult_G("f3rdPersonCameraBoneHeightMult:Interface", 3.0f);
}   // namespace ns_atexit_f3rdPersonCameraBoneHeightMult_G

// @f4 0x142bc6970
namespace ns_atexit_f3rdPersonCameraPickBoost_G {
// src: PC_PDB_2019 0x142a74d10: f3rdPersonCameraPickBoost_G. One definition, two functions: its dynamic initializer 0x142a74d10 and its atexit
// destructor 0x142bc6970.
SettingT<INISettingCollection> f3rdPersonCameraPickBoost_G("f3rdPersonCameraPickBoost:Interface", 20.0f);
}   // namespace ns_atexit_f3rdPersonCameraPickBoost_G

// @f4 0x142bc69b0
namespace ns_atexit_fActivatePickLength_G {
// src: PC_PDB_2019 0x142a74d80: fActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74d80 and its atexit
// destructor 0x142bc69b0.
SettingT<INISettingCollection> fActivatePickLength_G("fActivatePickLength:Interface", 180.0f);
}   // namespace ns_atexit_fActivatePickLength_G

// @f4 0x142bc69f0
namespace ns_atexit_fActivatePickRadius_G {
// src: PC_PDB_2019 0x142a74df0: fActivatePickRadius_G. One definition, two functions: its dynamic initializer 0x142a74df0 and its atexit
// destructor 0x142bc69f0.
SettingT<INISettingCollection> fActivatePickRadius_G("fActivatePickRadius:Interface", 16.0f);
}   // namespace ns_atexit_fActivatePickRadius_G

// @f4 0x142bc6a30
namespace ns_atexit_fCommandActivatePickRadius_G {
// src: PC_PDB_2019 0x142a74e80: fCommandActivatePickRadius_G. One definition, two functions: its dynamic initializer 0x142a74e80 and its atexit
// destructor 0x142bc6a30.
SettingT<INISettingCollection> fCommandActivatePickRadius_G("fCommandActivatePickRadius:Interface", 32.0f);
}   // namespace ns_atexit_fCommandActivatePickRadius_G

// @f4 0x142bc6a70
namespace ns_atexit_fLargeActivatePickLength_G {
// src: PC_PDB_2019 0x142a74ef0: fLargeActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74ef0 and its atexit
// destructor 0x142bc6a70.
SettingT<INISettingCollection> fLargeActivatePickLength_G("fLargeActivatePickLength_G:Interface", 500.0f);
}   // namespace ns_atexit_fLargeActivatePickLength_G

// @f4 0x142bc6b30
namespace ns_atexit_fTeammateCommandMenuDegrees {
// src: PC_PDB_2019 0x142a750f0: fTeammateCommandMenuDegrees. One definition, two functions: its dynamic initializer 0x142a750f0 and its atexit
// destructor 0x142bc6b30.
SettingT<INISettingCollection> fTeammateCommandMenuDegrees("fTeammateCommandMenuDegrees:Combat", 16.0f);
}   // namespace ns_atexit_fTeammateCommandMenuDegrees

// @f4 0x142bc6b70
namespace ns_atexit_iMaxViewCasterPicksFuzzy {
// src: PC_PDB_2019 0x142a75160: iMaxViewCasterPicksFuzzy. One definition, two functions: its dynamic initializer 0x142a75160 and its atexit
// destructor 0x142bc6b70.
SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy("iMaxViewCasterPicksFuzzy:Interface", 5);
}   // namespace ns_atexit_iMaxViewCasterPicksFuzzy

// @f4 0x142bc6bb0
namespace ns_atexit_iMaxViewCasterPicksGamebryo {
// src: PC_PDB_2019 0x142a751c0: iMaxViewCasterPicksGamebryo. One definition, two functions: its dynamic initializer 0x142a751c0 and its atexit
// destructor 0x142bc6bb0.
SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo("iMaxViewCasterPicksGamebryo:Interface", 10);
}   // namespace ns_atexit_iMaxViewCasterPicksGamebryo

// @f4 0x142bc6bf0
namespace ns_atexit_iMaxViewCasterPicksHavok {
// src: PC_PDB_2019 0x142a75220: iMaxViewCasterPicksHavok. One definition, two functions: its dynamic initializer 0x142a75220 and its atexit
// destructor 0x142bc6bf0.
SettingT<INISettingCollection> iMaxViewCasterPicksHavok("iMaxViewCasterPicksHavok:Interface", 10);
}   // namespace ns_atexit_iMaxViewCasterPicksHavok
