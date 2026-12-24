// Functions of shared/havok/BGSConveyorBelt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x140057080
namespace ns_BGSConveyorBelt_Remove {
struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

// Holds a read lock for the scope.  src: modding community (BSAutoReadLock)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

struct ExtraEntry;
struct ExtraPart;
struct ExtraOwner;

struct ExtraList {
    uint64_t unk00;
    uint8_t data[0x18];
    BSReadWriteLock lock;
};

ExtraEntry* BaseExtraList_GetExtraData(void* data, uint8_t type);
ExtraPart* ExtraInitActions_Find(ExtraEntry* entry, uint32_t kind);
uint32_t BGSConveyorBelt_ConveyorBelt_Remove(ExtraPart* part, ExtraOwner* owner);
void ExtraInitActions_RemoveAction(ExtraOwner* owner, ExtraPart* part);

struct ExtraOwner {
    uint32_t BGSConveyorBelt_Remove();

    uint8_t unk00[0x100];
    ExtraList* extra;
};

// Applies the owner's type-0x16 extra data, or returns 5 when there is none.
uint32_t ExtraOwner::BGSConveyorBelt_Remove() {
    ExtraList* list = extra;
    ExtraEntry* entry;
    {
        BSAutoReadLock guard(&list->lock);
        entry = BaseExtraList_GetExtraData(list->data, 0x16);
    }
    if (entry) {
        ExtraPart* part = ExtraInitActions_Find(entry, 2);
        if (part) {
            uint32_t result = BGSConveyorBelt_ConveyorBelt_Remove(part, this);
            ExtraInitActions_RemoveAction(this, part);
            return result;
        }
    }
    return 5;
}
}   // namespace ns_BGSConveyorBelt_Remove

// @f4 0x140057120
namespace ns_BGSConveyorBelt_HasConveyorBelt {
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

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0057120 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern void* ExtraInitActions_Find(void* entry, uint32_t idx);

// src: PC_PDB_2019 0x140057120
bool fn_140057120(Obj0057120* self) {
    Inner100* inner = self->inner100;
    void* s = nullptr;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0x16);
    }
    if (e) {
        s = ExtraInitActions_Find(e, 2);
    }
    return s != nullptr;
}
}   // namespace ns_BGSConveyorBelt_HasConveyorBelt

// @f4 0x140057380
namespace ns_BGSConveyorBelt_IsOn {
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

struct Sub30 {
    uint8_t unk00[0x30];
    uint8_t b30;
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Obj0057380 {
    uint8_t unk00[0x100];
    Inner100* inner100;
};

extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);
extern Sub30* ExtraInitActions_Find(void* entry, uint32_t idx);

// src: PC_PDB_2019 0x140057380
bool fn_140057380(Obj0057380* self) {
    Inner100* inner = self->inner100;
    void* e;
    {
        ScopedReadLock guard(&inner->lock20);
        e = BaseExtraList_GetExtraData(inner->sub8, 0x16);
    }
    if (e) {
        Sub30* s = ExtraInitActions_Find(e, 2);
        if (s && s->b30 != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSConveyorBelt_IsOn

// @f4 0x1400578f0
namespace ns_lambda_35216c8d_operator_call {
class hknpSurfaceVelocity;

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x140fd08f0)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkNPCollisionObject
{
public:
    hknpBSWorld* AccessWorld() const;   // AccessWorld
};

namespace BGSConveyorBelt
{
    class ConveyorBelt
    {
    public:
        void SetSurfaceVelocity(hknpBSWorld& arWorld, const bhkNPCollisionObject& arColObj, hknpSurfaceVelocity* apSurfaceVelocity);

        uint8_t pad00[0x10];
        hknpSurfaceVelocity* pSurfaceVelocity;   // 10
        uint8_t pad18[0x30 - 0x18];
        bool bEnabled;                           // 30
    };
}

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };
}

// Stand-in for <lambda_35216c8d724d3d94cbef3f88da84fd32> (BGSConveyorBelt.cpp): captures the belt; visits each collision object.
struct ApplySurfaceVelocityLambda
{
    BSVisit::BSVisitControl lambda_35216c8d_operator_call(bhkNPCollisionObject* apColObj) const;

    BGSConveyorBelt::ConveyorBelt* pBelt;
};

// src: PC_PDB_2019 0x1400578f0 (<lambda_35216c8d724d3d94cbef3f88da84fd32>::operator())
BSVisit::BSVisitControl ApplySurfaceVelocityLambda::lambda_35216c8d_operator_call(bhkNPCollisionObject* apColObj) const
{
    bhkWorldLock lock(apColObj->AccessWorld(), bhkWorldLock::kWrite);
    if (hknpBSWorld* pWorld = apColObj->AccessWorld())
    {
        if (pBelt->bEnabled)
            pBelt->SetSurfaceVelocity(*pWorld, *apColObj, pBelt->pSurfaceVelocity);
        else
            pBelt->SetSurfaceVelocity(*pWorld, *apColObj, 0);
    }
    return BSVisit::kContinue;
}
}   // namespace ns_lambda_35216c8d_operator_call

// @f4 0x1400579b0
namespace ns_BGSConveyorBelt_GetConveyorBelt {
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

struct Result;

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

    Result* BGSConveyorBelt_GetConveyorBelt();
};

Result* Owner::BGSConveyorBelt_GetConveyorBelt()
{
    Table* t = table;
    Found* found;
    {
        BSAutoWriteLock guard(&t->lock);
        found = BaseExtraList_GetExtraData(t->entries, 0x16);
    }
    if (found)
        return ExtraInitActions_Find(found, 2);
    return 0;
}
}   // namespace ns_BGSConveyorBelt_GetConveyorBelt
