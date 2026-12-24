// Functions of bsdevices/BSInputEvent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b2d300
namespace ns_BSInputEventQueue_StartInputProcessing {
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
void* BSInputEventQueue_GetQueueHead(void*, int32_t*);
}

struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lock;
};

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct BSInputEventReceiver {
    virtual void ProcessEvent(void*);
    int32_t iLastEventTime;
};

struct BSInputEventQueue {
    uint64_t singletonBase;
    uint8_t ButtonEventsA[1920];
    uint8_t CharEventsA[720];
    uint8_t MouseEventsA[192];
    uint8_t CursorEventsA[192];
    uint8_t ThumbstickEventsA[432];
    uint8_t ConnectEventsA[144];
    uint8_t KinectEventsA[192];
    BSReadWriteLock InputLock;
    void* pQueueHead;
    void* pQueueTail;
    uint32_t uiEventTimeCounter;
};

// src: PC_PDB_2019 0x141b2d300
void fn_141b2d300(BSInputEventQueue* self, BSInputEventReceiver& arReceiver) {
    BSAutoReadLock guard(&self->InputLock);
    if (arReceiver.iLastEventTime == -1) {
        BSAutoReadLock inner(&self->InputLock);
        arReceiver.iLastEventTime = (int32_t)self->uiEventTimeCounter;
    } else {
        arReceiver.ProcessEvent(BSInputEventQueue_GetQueueHead(self, &arReceiver.iLastEventTime));
    }
}
}   // namespace ns_BSInputEventQueue_StartInputProcessing
