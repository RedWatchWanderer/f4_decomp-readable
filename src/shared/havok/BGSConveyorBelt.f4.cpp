// Functions of shared/havok/BGSConveyorBelt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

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
bool LocalFn(Obj0057120* self) {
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
bool LocalFn(Obj0057380* self) {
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
namespace ns_BGSConveyorBelt_lambda_35216c8d_operator_call {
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
    BSVisit::BSVisitControl BGSConveyorBelt_lambda_35216c8d_operator_call(bhkNPCollisionObject* apColObj) const;

    BGSConveyorBelt::ConveyorBelt* pBelt;
};

// src: PC_PDB_2019 0x1400578f0 (<lambda_35216c8d724d3d94cbef3f88da84fd32>::operator())
BSVisit::BSVisitControl ApplySurfaceVelocityLambda::BGSConveyorBelt_lambda_35216c8d_operator_call(bhkNPCollisionObject* apColObj) const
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
}   // namespace ns_BGSConveyorBelt_lambda_35216c8d_operator_call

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

// @f4 0x1400583d0
namespace ns_BGSConveyorBelt_ConveyorBelt_ctor_BSFixedString {
// src: PC_PDB_2019 0x1400583d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class InitActionI
{
public:
    InitActionI() : unk08(0) {}
    virtual ~InitActionI();

    uint64_t unk08;   // 08
};

struct hkRefPtr_hknpLinearSurfaceVelocity
{
    hkRefPtr_hknpLinearSurfaceVelocity() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSFixedString
{
public:
    BSFixedString(BSFixedString const&);
    ~BSFixedString();

    uint8_t data[0x8];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

namespace BGSConveyorBelt {
class ConveyorBelt : public InitActionI
{
public:
    ConveyorBelt(BSFixedString const&, hkVector4f const&, bool, bool);

    hkRefPtr_hknpLinearSurfaceVelocity spSurfVel;   // 10 hkRefPtr<hknpLinearSurfaceVelocity>
    BSFixedString Target;   // 18
    hkVector4f LinVelLS;   // 20 hkVector4f
    bool On;   // 30
    bool Reverse;   // 31
};
}


BGSConveyorBelt::ConveyorBelt::ConveyorBelt(BSFixedString const& arTarget, hkVector4f const& arLinVelLS, bool aOn, bool aReverse)
    : spSurfVel(), Target(arTarget), LinVelLS(*(const __m128*)((const uint8_t*)&arLinVelLS + 0x0)), On(aOn), Reverse(aReverse)
{
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_ctor_BSFixedString

// @f4 0x140058b30
namespace ns_BSTDerivedCreator_BGSConveyorBelt_ConveyorBelt_InitActionI_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
void BSFixedString_ctor(void* string);

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSFixedString {
    BSFixedString() { BSFixedString_ctor(this); }

    const char* data;
};

// An action run when an object is set up.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InitActionI {
public:
    InitActionI() : owner(0) {}
    virtual ~InitActionI();

    void* owner;
};

// The default belt direction and speed.  src: reasoned (.rdata)
extern const __m128 xmm_00000000000000003f80000000000000;

namespace BGSConveyorBelt {
// Moves objects along a conveyor belt.  src: RTTI (vtable name); layout src: reasoned
class ConveyorBelt : public InitActionI {
public:
    ConveyorBelt() : node(0), direction(xmm_00000000000000003f80000000000000), running(false), reverse(false)
    {
    }
    ~ConveyorBelt();

    void* node;
    BSFixedString nodeName;
    __m128 direction;
    bool running;
    bool reverse;
};
}

// Allocates and constructs a new BGSConveyorBelt::ConveyorBelt.  src: modding community (Buffout 4 PDB)
template <>
InitActionI* BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x40, 16, true);  // sizeof(BGSConveyorBelt::ConveyorBelt)
    return memory ? new (memory) BGSConveyorBelt::ConveyorBelt : 0;
}
}   // namespace ns_BSTDerivedCreator_BGSConveyorBelt_ConveyorBelt_InitActionI_Create

// @f4 0x140058f30
namespace ns_BGSConveyorBelt_ConveyorBelt_OnInit {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

template <class T>
struct NiPointer {
    NiPointer() : object(0) {}
    NiPointer(T* p) : object(p) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    NiPointer(const NiPointer& other) : object(other.object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~NiPointer() {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            current->DeleteThis();
        }
    }
    T* get() const { return object; }

    T* object;
};

struct Process;
struct ItemHandle {
    NiPointer<NiRefObject> item;
    int32_t index;
};

bool BSFlattenedBoneTree_GetBoneByName(Process* process, void* key, ItemHandle* handle);

class Actor {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void Unk3c();
    virtual void Unk3d();
    virtual void Unk3e();
    virtual void Unk3f();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4a();
    virtual void Unk4b();
    virtual void Unk4c();
    virtual void Unk4d();
    virtual void Unk4e();
    virtual void Unk4f();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5a();
    virtual void Unk5b();
    virtual void Unk5c();
    virtual void Unk5d();
    virtual void Unk5e();
    virtual void Unk5f();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6a();
    virtual void Unk6b();
    virtual void Unk6c();
    virtual void Unk6d();
    virtual void Unk6e();
    virtual void Unk6f();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7a();
    virtual void Unk7b();
    virtual void Unk7c();
    virtual void Unk7d();
    virtual void Unk7e();
    virtual void Unk7f();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8a();
    virtual void Unk8b();
    virtual Process* GetProcess();
};

struct ItemQuery;
struct QueryContext {
    ItemQuery* query;
    uint32_t* result;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda(NiRefObject* item, QueryContext* context);

struct ItemQuery {
    uint32_t BGSConveyorBelt_ConveyorBelt_OnInit(Actor* actor);

    uint8_t unk00[0x18];
    uint8_t key[8];
};

// Runs the query against the actor's item (1 = continue, 2 = done).
uint32_t ItemQuery::BGSConveyorBelt_ConveyorBelt_OnInit(Actor* actor) {
    uint32_t result = 1;
    Process* process = actor->GetProcess();
    if (process) {
        ItemHandle handle;
        handle.index = -1;
        if (BSFlattenedBoneTree_GetBoneByName(process, key, &handle)) {
            QueryContext context;
            context.query = this;
            context.result = &result;
            BSVisit_TraverseScenegraphNPCollision_lambda_fc2cdbda(handle.item.get(), &context);
            if (result == 1) {
                result = 2;
            }
        } else {
            result = 2;
        }
    }
    return result;
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_OnInit

// @f4 0x1400590e0
namespace ns_BGSConveyorBelt_ConveyorBelt_Remove {
class hknpLinearSurfaceVelocity : public hkReferencedObject {};

class TESObjectREFR;
struct ReferenceVTable {
    void* slotsBeforeGet3D[140];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};
class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->Get3D(this); }
private:
    const ReferenceVTable* vtable;
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : object(0), boneIndex(-1) {}
    ~BSFlattenedBoneRef() { if (object) object->DecRefCount(); }
    NiAVObject* object;
    int boneIndex;
};

class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject*, const BSFixedString&, BSFlattenedBoneRef&);
};

namespace BGSConveyorBelt {
enum Errors { Success = 1, NoSurfaceVelocity = 5 };
class ConveyorBelt {
public:
    Errors Remove(TESObjectREFR& arReference);
private:
    unsigned char initAction[16];
    hkRefPtr<hknpLinearSurfaceVelocity> spSurfVel;
    BSFixedString Target;
    hkVector4f LinVelLS;
    bool On, Reverse;
};
}

// BSVisit::TraverseScenegraphNPCollision specialized for Remove's visitor.
struct ClearSurfaceVelocity { BGSConveyorBelt::ConveyorBelt* belt; };
namespace BSVisit { enum BSVisitControl : int; }
extern "C" BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_1365669b(NiAVObject*, const ClearSurfaceVelocity&);

// src: PC_PDB_2019 0x1400590e0
BGSConveyorBelt::Errors BGSConveyorBelt::ConveyorBelt::Remove(TESObjectREFR& arReference)
{
    // Q14: Keep one result through the surface-velocity cleanup.
    Errors result = NoSurfaceVelocity;
    if (spSurfVel) {
        if (NiAVObject* root = arReference.Get3D()) {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree::GetBoneByName(root, Target, refData)) {
                ClearSurfaceVelocity visitor = { this };
                BSVisit_TraverseScenegraphNPCollision_lambda_1365669b(refData.object, visitor);
            }
        }
        spSurfVel = 0;
        result = Success;
    }
    return result;
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_Remove
