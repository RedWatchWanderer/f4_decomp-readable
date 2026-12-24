// Functions of game/interface/BSIdleInputWatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1409e5f40
namespace ns_BSIdleInputWatcher_ctor {
class BSIdleInputWatcher;
extern BSIdleInputWatcher* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
struct IdleSingleton
{
    unsigned char storage;
    IdleSingleton();
};
class BSInputEventReceiver
{
    unsigned int uiCurrInputTimeCount;
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(0xffffffff) {}
    virtual ~BSInputEventReceiver();
};
class MenuOpenCloseEvent;
class IdleInputEvent;
template<class T> class BSTEventSink {public: virtual ~BSTEventSink();};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator {ConstructedHeapAllocator() {BSTArrayHeapAllocator_ctor(this);}};
struct ConstructedArrayBase : BSTArrayBase {ConstructedArrayBase() {BSTArrayBase_ctor(this);}};
struct EventSinkArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock {ConstructedSpinLock() {owningThread=0;lockCount=0;}};
template<class T> class BSTEventSource
{
    ConstructedSpinLock mLock;
    EventSinkArray pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
public:
    BSTEventSource() : mLock(ConstructedSpinLock()), cNotifying(0) {}
};
class BSIdleInputWatcher : public IdleSingleton, public BSInputEventReceiver, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSource<IdleInputEvent>
{
    unsigned __int64 uiLastInputTime;
    unsigned char byDisableCount;
    bool bIsInputIdle;
public:
    BSIdleInputWatcher();
    virtual ~BSIdleInputWatcher();
};
inline IdleSingleton::IdleSingleton() {BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher=static_cast<BSIdleInputWatcher*>(this);}
// src: PC_PDB_2019 0x1409e5f40
BSIdleInputWatcher::BSIdleInputWatcher() : uiLastInputTime(~static_cast<unsigned __int64>(0)), byDisableCount(0), bIsInputIdle(false) {}
}   // namespace ns_BSIdleInputWatcher_ctor

// @f4 0x142bc6d90
namespace ns_atexit_fSecsBeforeIdle {
// src: PC_PDB_2019 0x142a756f0: fSecsBeforeIdle. One definition, two functions: its dynamic initializer 0x142a756f0 and its atexit
// destructor 0x142bc6d90.
SettingT<INISettingCollection> fSecsBeforeIdle("fSecsBeforeIdle:General", 120.0f);
}   // namespace ns_atexit_fSecsBeforeIdle
