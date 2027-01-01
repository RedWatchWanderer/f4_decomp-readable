// Functions of bsdevices/BSInputEvent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "types/InputEvent.h"
#include "types/BSInputEventQueue.h"

// @f4 0x141b2d300  bsdevices/BSInputEvent.cpp:296
// src: PDB 1.10.155 name BSInputEventQueue::StartInputProcessing.
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
void* BSInputEventQueue_GetQueueHead(void*, int32_t*);
}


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
    virtual void PerformInputProcessing(void*);
    int32_t uiCurrInputTimeCount;
};


// src: PC_PDB_2019 0x141b2d300
void BSInputEventQueue_StartInputProcessing(BSInputEventQueue* self, BSInputEventReceiver& arReceiver) {
    BSAutoReadLock guard(&self->InputLock);
    if (arReceiver.uiCurrInputTimeCount == -1) {
        BSAutoReadLock inner(&self->InputLock);
        arReceiver.uiCurrInputTimeCount = (int32_t)self->uiEventTimeCounter;
    } else {
        arReceiver.PerformInputProcessing(BSInputEventQueue_GetQueueHead(self, &arReceiver.uiCurrInputTimeCount));
    }
}
