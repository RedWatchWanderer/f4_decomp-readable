// src: PC_PDB_2019 0x140d58fd0
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class TESObjectREFR {
public:
    uint64_t m_vtable;
    uint64_t SourceFiles;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    long m_uiRefCount;
};

class HitData {
public:
    HitData(const HitData& other);
    uint64_t m_data[0x1c];
};

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

class MemoryManager {
    friend class TaskQueueInterface;
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
public:
    void* Allocate(size_t size, unsigned int align, bool allowZero);
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

struct BSPackedTask {
    uint32_t type;
    uint32_t m_flags;
    TESObjectREFR* target;
    HitData* hitData;
    uint64_t m_payload[13];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& task);
    void QueueActorCreateBlood(TESObjectREFR* target, const HitData& hit);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

void TaskQueueInterface::QueueActorCreateBlood(TESObjectREFR* apTarget, const HitData& arHitData) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 6;
    task.target = apTarget;
    if (apTarget) {
        _InterlockedIncrement(&apTarget->m_uiRefCount);
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Allocate(0xe0, 0, false);
    HitData* copy = mem ? new (mem) HitData(arHitData) : 0;
    task.hitData = copy;

    if (TaskQueueInterface_bActive) {
        unsigned long mainThread = TaskQueueInterface_ThreadID;
        if (mainThread != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = pActiveQueue->Push(task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
