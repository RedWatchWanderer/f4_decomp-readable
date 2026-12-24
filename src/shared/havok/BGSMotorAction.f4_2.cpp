// Functions of shared/havok/BGSMotorAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x140059c20
namespace ns_BGSMotorAction_GetVelForce {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Sub20 {
    uint8_t unk00[0x20];
    __m128 vec20;
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0059c20 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern Sub20* ExtraInitActions_Find(void* entry, uint32_t idx);

// src: PC_PDB_2019 0x140059c20
bool fn_140059c20(Obj0059c20* self, __m128* outVec) {
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0x16);
    }
    if (e) {
        Sub20* s = ExtraInitActions_Find(e, 1);
        if (s) {
            *outVec = s->vec20;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSMotorAction_GetVelForce

// @f4 0x140059df0
namespace ns_BGSMotorAction_IsOn {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Result
{
    char pad00[0x30];
    uint8_t flag;               // 0x30
};

struct Table
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock lock;     // 0x20
};

struct Found;
Found* BaseExtraList_GetExtraData(void* entries, uint8_t kind);
Result* ExtraInitActions_Find(Found* found, int arg);

struct Owner
{
    char pad00[0x100];
    Table* table;     // 0x100

    bool BGSMotorAction_IsOn();
};

bool Owner::BGSMotorAction_IsOn()
{
    Table* t = table;
    Found* found;
    {
        BSAutoWriteLock guard(&t->lock);
        found = BaseExtraList_GetExtraData(t->entries, 0x16);
    }
    if (found)
    {
        Result* r = ExtraInitActions_Find(found, 1);
        if (r && r->flag)
            return true;
    }
    return false;
}
}   // namespace ns_BGSMotorAction_IsOn
