// Functions of Havok/physics/physics/extensions/actions/hknpActionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <algorithm>
#include <intrin.h>
#include <type_traits>

// @f4 0x1414d4e00
namespace ns_hknpActionManager_ctor {
// src: RTTI
class ActionManagerBase {
public:
    virtual ~ActionManagerBase();

protected:
    ActionManagerBase() : memSizeAndRefCount(0xffff0001u) {}

private:
    uint32_t memSizeAndRefCount; // src: reasoned from the packed reference-count initializer
};

// src: modding community
template <class T>
struct ActionArray {
    ActionArray() : data(0), size(0), capacityAndFlags(0x80000000u) {}

    T* data;
    int size;
    uint32_t capacityAndFlags;
};

// src: reasoned from the word array and bit count
struct ActionBitField {
    ActionBitField() : numBits(0) {}

    ActionArray<uint32_t> words;
    int numBits;

    void hkBitFieldBase_setSizeAndFill(int start, int size, int fillValue) throw();
};

class hknpActionManager;
class hknpAction; // src: RTTI
struct hknpStepInput; // src: RTTI
class hkVector4f; // src: RTTI
struct hknpBodyId; // src: RTTI

// src: RTTI and the signal slot names
namespace hkSignal2_subscribe_hknpActionManager { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace hkSignal2_subscribe_hknpActionManager_3 { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace hkSignal1_subscribe_hknpActionManagerEx_void_hknpActionManagerEx_hknpWorld_char { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace hkSignal2_subscribe_hknpActionManager_2 { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }

// src: reasoned from the world access and signal subscriptions
class hknpWorld {
public:
    struct Signal {
        void* slots;
        template <class Callback>
        void subscribe(hknpActionManager* listener, Callback callback, const char* name) throw();
    };

    struct BodyAccessLock {
        uintptr_t state;

        void hknpThreadSafetyCheck_acquireReadAccess() throw();
        void hknpThreadSafetyCheck_releaseReadAccess() throw();
    };

    std::aligned_storage<0x20, 8>::type worldBase;
    ActionArray<void> bodies;
    std::aligned_storage<0x480, 8>::type bodyAndSimulationState;
    struct Signals {
        hkSignal1_subscribe_hknpActionManagerEx_void_hknpActionManagerEx_hknpWorld_char::Signal worldSignal;
        hkSignal2_subscribe_hknpActionManager_2::Signal vectorSignal;
        std::aligned_storage<0x28, 8>::type signalState;
        hkSignal2_subscribe_hknpActionManager_3::Signal bodySignal;
        std::aligned_storage<0x88, 8>::type eventSignals;
        hkSignal2_subscribe_hknpActionManager::Signal stepSignal;
    };

    Signals signals;
    std::aligned_storage<0x110, 8>::type simulationState;
    BodyAccessLock bodyAccessLock;
};

// src: RTTI and the ActionManager signal slot name
class hknpActionManager : public ActionManagerBase {
public:
    explicit hknpActionManager(hknpWorld* world);
    virtual ~hknpActionManager();

    void hknpActionManagerEx_onPreCollide(hknpWorld*, const hknpStepInput&);
    void hknpActionManagerEx_onBodyDestroyed(hknpWorld*, hknpBodyId);
    void hknpActionManagerEx_onWorldDestroyed(hknpWorld*);
    void hknpActionManagerEx_onWorldShifted(hknpWorld*, const hkVector4f&);

private:
    hknpWorld* world;
    ActionArray<hknpAction*> actions;
    ActionBitField bodyFlags;
    struct ExecutionState {
        ExecutionState() : actionState(0), stepState(0) {}
        void* actionState;
        void* stepState;
    };

    ExecutionState executionState;
};

struct ScopedReadAccess {
    hknpWorld::BodyAccessLock* lock;
    ScopedReadAccess(hknpWorld::BodyAccessLock* l) : lock(l) { lock->hknpThreadSafetyCheck_acquireReadAccess(); }
    ~ScopedReadAccess() { lock->hknpThreadSafetyCheck_releaseReadAccess(); }
};

hknpActionManager::hknpActionManager(hknpWorld* world)
    : world(world)
{
    hknpWorld* bodyWorld = this->world;
    int bodyCapacity;
    {
        ScopedReadAccess guard(&bodyWorld->bodyAccessLock);
        bodyCapacity = static_cast<int>(bodyWorld->bodies.capacityAndFlags & 0x3fffffffu);
    }
    bodyFlags.hkBitFieldBase_setSizeAndFill(0, bodyCapacity, 0);
    hknpWorld::Signals& signals = this->world->signals;
    signals.stepSignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onPreCollide, "ActionManager");
    signals.bodySignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onBodyDestroyed, "ActionManager");
    signals.worldSignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onWorldDestroyed, "ActionManager");
    signals.vectorSignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onWorldShifted, "ActionManager");
}
}   // namespace ns_hknpActionManager_ctor
