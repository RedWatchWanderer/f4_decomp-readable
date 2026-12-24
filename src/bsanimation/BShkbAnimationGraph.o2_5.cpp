// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <new>

// @f4 0x141627180
namespace ns_BShkbAnimationGraph_SetPhysicsWorldImpl {
struct Obj {
    char m_pad_0x0[0x3b8];
    void* m_value;
};

void BShkbAnimationGraph_SetPhysicsWorldImpl(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_BShkbAnimationGraph_SetPhysicsWorldImpl

// @f4 0x141627190
namespace ns_BShkbAnimationGraph_ResetRagdollImpl {
struct Part;
void hkbRagdollDriver_reset(Part* part);

// An object with an optional part at +0x208.  src: reasoned name
struct Owner {
    char unknown000[0x208];
    Part* part;

    void BShkbAnimationGraph_ResetRagdollImpl();
};

// Hands the part on when there is one.
void Owner::BShkbAnimationGraph_ResetRagdollImpl()
{
    if (part)
        hkbRagdollDriver_reset(part);
}
}   // namespace ns_BShkbAnimationGraph_ResetRagdollImpl

// @f4 0x141627360
namespace ns_BShkbAnimationGraph_UpdateRagdollConstraintsImpl {
class BShkbAnimationGraph;

void BShkbAnimationGraph_UpdateRagdollConstraintsImpl(BShkbAnimationGraph*)
{
}
}   // namespace ns_BShkbAnimationGraph_UpdateRagdollConstraintsImpl

// @f4 0x1416277c0
namespace ns_BShkbAnimationGraph_RemoveAttachmentsFromWorldImpl {
class BShkbAnimationGraph;

void BShkbAnimationGraph_RemoveAttachmentsFromWorldImpl(BShkbAnimationGraph*)
{
}
}   // namespace ns_BShkbAnimationGraph_RemoveAttachmentsFromWorldImpl

// @f4 0x1416277d0
namespace ns_BShkbAnimationGraph_RestoreOriginalMassInRagdollImpl {
struct hkbPhysicsInterface;
struct RagdollData;
struct RagdollDriver;
struct bhkWorld;

struct RagdollData
{
    uint8_t pad0[0x30];
    short NumBones;
};

struct RagdollDriver
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void* GetBone(int) = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual RagdollData* GetRagdollData() = 0;
};

struct hkbPhysicsInterface
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void RestoreOriginalMass(void*, int, void*) = 0;
};

struct bhkWorld
{
    uint8_t pad0[0x30];
    hkbPhysicsInterface* mPhysicsInterface;
};

struct BShkbAnimationGraph
{
    uint8_t pad0[0x1c8];
    uint8_t CharacterInstance[1];
    uint8_t pad1c9[0x47];
    RagdollDriver* pRagdollDriver;
    uint8_t pad218[0x1a0];
    bhkWorld* pPhysicsWorld;

    void RestoreOriginalMassInRagdollImpl();
    __forceinline BShkbAnimationGraph(const BShkbAnimationGraph& rhs_) : pRagdollDriver((&rhs_.pRagdollDriver)[0]), pPhysicsWorld(rhs_.pPhysicsWorld) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(CharacterInstance, rhs_.CharacterInstance, sizeof(CharacterInstance)); memcpy(pad1c9, rhs_.pad1c9, sizeof(pad1c9)); memcpy(pad218, rhs_.pad218, sizeof(pad218)); }
    BShkbAnimationGraph() {}
};

extern "C" void* hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(void*, void*, void*, void*) throw();
extern "C" hkbPhysicsInterface* hkbContext_getPhysicsInterface(void*) throw();
extern "C" void hkbContext_dtor(void*) throw();

void BShkbAnimationGraph::RestoreOriginalMassInRagdollImpl()
{

    hkbPhysicsInterface* physicsFromWorld = pPhysicsWorld != 0 ? pPhysicsWorld->mPhysicsInterface : 0;
    int i = 0;
    uint8_t context[0x60];
    hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(context, CharacterInstance, physicsFromWorld, 0);
    {
      hkbPhysicsInterface* physicsInterface = hkbContext_getPhysicsInterface(context);
      RagdollDriver* ragdoll = pRagdollDriver;
      if (physicsInterface != 0 && ragdoll != 0)
      {
          RagdollData* ragdollData = ragdoll->GetRagdollData();
          auto* fieldPtr1 = &ragdollData->NumBones;
          const int& numBones = (fieldPtr1)[0];
          if (numBones > 0)
          {
              for (; i < numBones; ++i)
              {
                  void* bone = ragdoll->GetBone(i);
                  physicsInterface->RestoreOriginalMass(bone, 1, ragdoll);
              }
          }
      }
      hkbContext_dtor(context);
    }
}
}   // namespace ns_BShkbAnimationGraph_RestoreOriginalMassInRagdollImpl

// @f4 0x1416278b0
namespace ns_BShkbAnimationGraph_SetRagdollTargetSyncImpl {
struct BodyId
{
    int32_t index;
};

struct CollisionBody
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint16_t flags;

    enum { Disabled = 0x80 };
};

struct PhysicsWorld;
struct BodyList
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    PhysicsWorld* world;
    BodyId* ids;
    int32_t count;

    BodyId* Begin() const { return ids; }
};

struct PhysicsCollection
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    BodyList* bodies;
};

PhysicsCollection* BSRagdollUtils_GetNPRagdollInterface(PhysicsCollection* collection);
CollisionBody* bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(PhysicsWorld* world, const BodyId& id);

inline CollisionBody* ResolveBody(PhysicsCollection* collection, const BodyId& source)
{
    BodyId id = source;
    BodyList* bodies = collection->bodies;
    PhysicsWorld* world = bodies->world;
    return bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(world, id);
}

struct PhysicsOwner
{
    PhysicsCollection* GetCollection() const
    {
        const size_t collectionOffset = 0x210;
        return *reinterpret_cast<PhysicsCollection* const*>(reinterpret_cast<const char*>(this) + collectionOffset);
    }

    void BShkbAnimationGraph_SetRagdollTargetSyncImpl(bool enabled);
};

void PhysicsOwner::BShkbAnimationGraph_SetRagdollTargetSyncImpl(bool enabled)
{
    PhysicsCollection* collection = BSRagdollUtils_GetNPRagdollInterface(GetCollection());
    if (collection && collection->bodies)
    {
        BodyList* bodies = collection->bodies;
        BodyId* body = bodies->Begin();
        BodyId* end = body + bodies->count;
        for (; body != end; ++body)
        {
            CollisionBody* entry = ResolveBody(collection, *body);
            if (entry)
            {
                if (!enabled)
                {
                    entry->flags |= CollisionBody::Disabled;
                }
                else
                {
                    entry->flags &= static_cast<uint16_t>(~CollisionBody::Disabled);
                }
            }
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_SetRagdollTargetSyncImpl

// @f4 0x141627970
namespace ns_BShkbAnimationGraph_EaseInConstraintsImpl {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}

    int m_enum;
};

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject, reduced)
class hkReferencedObject
{
public:
    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    static void operator delete(void* p, size_t numBytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes); }

    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkHandle)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpWorld
{
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
};

class hknpAction : public hkReferencedObject
{
};

// src: Havok (hknpActionManager)
class hknpActionManager
{
public:
    hkResult addAction(hknpAction* action);
};

// hknpBSWorld::getActionManager (src: PC_PDB_2019; not bound in the symbol map yet)
hknpActionManager* hknpBSWorld_getActionManager(hknpBSWorld* apWorld) throw();

// src: Havok (hknpEaseConstraintsAction)
class hknpEaseConstraintsAction : public hknpAction
{
public:
    void loosenConstraints(const hknpWorld& world);
    void restoreConstraints(const hknpWorld& world, float duration);
};

// src: PC_PDB_2019 (hknpSafeEaseConstraintsAction)
class hknpSafeEaseConstraintsAction : public hknpEaseConstraintsAction
{
public:
    hknpSafeEaseConstraintsAction(hknpBSWorld* apWorld, const hknpConstraintId* apConstraintIds, int aiNumConstraints);

    char unk10[0x58 - 0x10];    // fields of the action, not used here (0x58 bytes in all)
};

// src: Havok (hknpRagdoll, reduced)
class hknpRagdoll
{
public:
    char unk00[0x18];
    hknpBSWorld* m_world;                       // 18
    char unk20[0x10];
    hknpConstraintId* m_constraintIds;          // 30 (hkArray data)
    int m_numConstraintIds;                     // 38 (hkArray size)
};

class hkbRagdollInterface;

// src: Havok (hkbnpRagdollInterface, reduced)
class hkbnpRagdollInterface
{
public:
    char unk00[0x18];
    hknpRagdoll* m_ragdoll;                     // 18
};

// src: PC_PDB_2019 (BSRagdollUtils)
namespace BSRagdollUtils
{
    hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface* apInterface);
}

// src: Havok (hkbCharacter, reduced)
class hkbCharacter
{
public:
    char unk00[0x48];
    hkbRagdollInterface* m_ragdollInterface;    // 48
};

// src: PC_PDB_2019 (BShkbAnimationGraph, reduced)
class BShkbAnimationGraph
{
private:
    virtual void EaseInConstraintsImpl(float afDuration) throw();

public:
    char unk08[0x1c8 - 0x08];
    hkbCharacter CharacterInstance;             // 1c8
};

// src: PC_PDB_2019 0x141627970
// Eases the ragdoll's constraints back in over the given time through a one-shot physics action.
void BShkbAnimationGraph::EaseInConstraintsImpl(float afDuration) throw()
{
    hkbnpRagdollInterface* pInterface = BSRagdollUtils::GetNPRagdollInterface(CharacterInstance.m_ragdollInterface);
    if (pInterface)
    {
        hknpRagdoll* pRagdoll = pInterface->m_ragdoll;
        if (pRagdoll)
        {
            hknpBSWorld* pWorld = pRagdoll->m_world;
            if (pWorld)
            {
                hknpSafeEaseConstraintsAction* pAction =
                    new hknpSafeEaseConstraintsAction(pWorld, pRagdoll->m_constraintIds, pRagdoll->m_numConstraintIds);
                pAction->loosenConstraints(*pWorld);
                pAction->restoreConstraints(*pWorld, afDuration);
                hknpBSWorld_getActionManager(pWorld)->addAction(pAction);
                pAction->removeReference();
            }
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_EaseInConstraintsImpl

// @f4 0x141627a70
namespace ns_BShkbAnimationGraph_SetConstraintsEnabledForUnlockedBonesImpl {
class BShkbAnimationGraph;

void BShkbAnimationGraph_SetConstraintsEnabledForUnlockedBonesImpl(BShkbAnimationGraph*)
{
}
}   // namespace ns_BShkbAnimationGraph_SetConstraintsEnabledForUnlockedBonesImpl

// @f4 0x141627a80
namespace ns_BShkbAnimationGraph_UpdateRagdollConstraintStateImpl {
class BShkbAnimationGraph;

void BShkbAnimationGraph_UpdateRagdollConstraintStateImpl(BShkbAnimationGraph*)
{
}
}   // namespace ns_BShkbAnimationGraph_UpdateRagdollConstraintStateImpl

// @f4 0x141627a90
namespace ns_BShkbAnimationGraph_GetRagdollPoseAABBImpl {
// src: RTTI / symbols in the executable
extern "C" void* BSRagdollUtils_GetNPRagdollInterface(void* ragdoll);
extern "C" void hknpWorld_getBodyAabb(void* world, uint32_t bodyId, void* aabb);

struct Aabb
{
    __m128 min;
    __m128 max;
};
struct RagdollData
{
    char        pad[0x18];
    void*       world;
    uint32_t*   bodyIds;
    int32_t     count;
};
struct Interface
{
    char pad[0x18];
    RagdollData* data;
};
struct Graph
{
    char pad[0x210];
    void* ragdoll;
};

void BShkbAnimationGraph_GetRagdollPoseAABBImpl(Graph* self, Aabb& out)
{
    void* iface = BSRagdollUtils_GetNPRagdollInterface(self->ragdoll);
    if (!iface)
        return;
    RagdollData* data = ((Interface*)iface)->data;
    if (!data)
        return;
    uint32_t* begin = data->bodyIds;
    void* world = data->world;
    uint32_t* end = begin + data->count;
    for (; begin != end; ++begin) {
        Aabb body;
        hknpWorld_getBodyAabb(world, *begin, &body);
        out.min = _mm_min_ps(out.min, body.min);
        out.max = _mm_max_ps(out.max, body.max);
    }
}
}   // namespace ns_BShkbAnimationGraph_GetRagdollPoseAABBImpl

// @f4 0x141627b30
namespace ns_BShkbAnimationGraph_GetRagdollPhysicsWorldImpl {
extern "C" void* BSRagdollUtils_GetNPRagdollInterface(void*);
void BShkbAnimationGraph_GetRagdollPhysicsWorldImpl(const void* self, void** outWorld, void** outBh) {
    void* rag = *(void**)((const char*)self + 0x210);
    void* iface = BSRagdollUtils_GetNPRagdollInterface(rag);
    if (iface && *(void**)((char*)iface + 0x18)) {
        void* vt = *(void**)iface;
        void** v2 = (void**)vt;
        if (((bool(__fastcall*)(void*))v2[4])(iface)) {
            void* p = *(void**)((char*)iface + 0x18);
            *outWorld = *(void**)((char*)p + 0x18);
        }
    }
    *outBh = *(void**)((const char*)self + 0x3b8);
}
}   // namespace ns_BShkbAnimationGraph_GetRagdollPhysicsWorldImpl

// @f4 0x141627bb0
namespace ns_BShkbAnimationGraph_RagdollInstanceCreatedImpl {
// src: reasoned layout from this function's three offsets
struct Owner {
    char unk000[0x1c8];
    char first[0xd8];    // 1c8
    char second[0xe8];   // 2a0
    void* value;         // 388
};

void* ReplaceRagdoll_BShkbAnimationGraph(void* first, void* value, void* second);

// src: reasoned; ReplaceRagdoll_BShkbAnimationGraph on the +0x1c8 part with the +0x388 pointer and the +0x2a0 part. Name unknown.
void* BShkbAnimationGraph_RagdollInstanceCreatedImpl(Owner* owner)
{
    return ReplaceRagdoll_BShkbAnimationGraph(owner->first, owner->value, owner->second);
}
}   // namespace ns_BShkbAnimationGraph_RagdollInstanceCreatedImpl

// @f4 0x141627bd0
namespace ns_BShkbAnimationGraph_IsPhysicsDrivenImpl {
struct Object;
class Type1_210;

struct Object
{
	char pad00[0x210];
	Type1_210* p210;
	char pad218[0x1a0];
	unsigned __int64 u3b8;
};

class Type1_210
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned char V4();
};

unsigned __int64 BSRagdollUtils_GetNPRagdollInterface(Type1_210*);

unsigned char BShkbAnimationGraph_IsPhysicsDrivenImpl(Object* apThis)
{
	if (apThis->u3b8)
	{
	unsigned __int64 r0 = BSRagdollUtils_GetNPRagdollInterface(apThis->p210);
	if (r0)
	{
	unsigned char r1 = apThis->p210->V4();
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_BShkbAnimationGraph_IsPhysicsDrivenImpl

// @f4 0x141627c20
namespace ns_BShkbAnimationGraph_ReleaseRagdollImpl {
// src: PC_PDB_2019 0x141627c20

extern "C" __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;
extern "C" unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter::s_memoryRouter slot

class hkbRagdollInterface;
class hknpRagdollData;
class hkbnpRagdollInterface;

extern "C" {
hkbnpRagdollInterface* __cdecl BSRagdollUtils_GetNPRagdollInterface(void* p);
hknpRagdollData* __cdecl hkbnpRagdollInterface_getRagdollData(hkbnpRagdollInterface* p);
void __cdecl hknpBSWorld_markForWrite(void* p);
void __cdecl hknpBSWorld_unmarkForWrite(void* p);
void __cdecl hknpBSWorld_unmarkForRead(void* p);
void __cdecl hkbCharacter_setRagdollInterface(void* character, hkbRagdollInterface* iface);
}

struct PhysicsInterface
{
    char m_pad00[0x18];
    void* m_world;
};

class hkbnpRagdollInterface
{
public:
    char m_pad00[0x18];
    PhysicsInterface* m_physicsInterface;
};

class hkbnpSerializedRagdollInterface : public hkReferencedObject
{
};
extern "C" hkbnpSerializedRagdollInterface* __cdecl hkbnpSerializedRagdollInterface_ctor(void* mem, hknpRagdollData* data);

struct Character
{
    char m_pad00[0x48];
    void* m_physicsWorld;
};

class BShkbAnimationGraph
{
    char m_pad00[0x1c0];
public:
    Character m_character;
private:
    virtual void ReleaseRagdollImpl();
};

// src: PC_PDB_2019 0x141627c20
void BShkbAnimationGraph::ReleaseRagdollImpl()
{
    hkbnpRagdollInterface* iface = BSRagdollUtils_GetNPRagdollInterface(m_character.m_physicsWorld);
    if (!iface || !iface->m_physicsInterface)
        return;

    hknpRagdollData* data = hkbnpRagdollInterface_getRagdollData(iface);

    void* worldForLock = iface->m_physicsInterface->m_world;
    int mode = 1;

    if (!bhkAutoWorldMark_UseEmptyMarks)
    {
        if (worldForLock)
            hknpBSWorld_markForWrite(worldForLock);
    }
    else
    {
        worldForLock = 0;
        mode = 2;
    }

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator& allocator = router->heap();
    void* mem = 0;
    void* newIface = 0;
    if ((mem = allocator.blockAlloc(0x18)) != 0)
        newIface = hkbnpSerializedRagdollInterface_ctor(mem, data);

    hkbCharacter_setRagdollInterface(&m_character, (hkbRagdollInterface*)newIface);

    hkbnpSerializedRagdollInterface* ser = (hkbnpSerializedRagdollInterface*)newIface;
    if (ser->getMemorySizeAndFlags() != 0)
        ser->removeReference();

    if (worldForLock)
    {
        if (mode == 0)
            hknpBSWorld_unmarkForRead(worldForLock);
        else
            hknpBSWorld_unmarkForWrite(worldForLock);
    }
}
}   // namespace ns_BShkbAnimationGraph_ReleaseRagdollImpl

// @f4 0x141627d60
namespace ns_BShkbAnimationGraph_SetRagdollInWorldCacheValueImpl {
void* BSRagdollUtils_GetNPRagdollInterface(void* source);
void hkbnpRagdollInterface_setAddedToWorld(void* item, bool flag);

struct Object {
    char unk000[0x210];
    void* source;  // 210
};

// src: reasoned; hkbnpRagdollInterface_setAddedToWorld with the flag on what BSRagdollUtils_GetNPRagdollInterface finds for the +0x210 source. Name unknown.
void BShkbAnimationGraph_SetRagdollInWorldCacheValueImpl(const Object* object, bool flag)
{
    void* item = BSRagdollUtils_GetNPRagdollInterface(object->source);
    if (item) {
        hkbnpRagdollInterface_setAddedToWorld(item, flag);
    }
}
}   // namespace ns_BShkbAnimationGraph_SetRagdollInWorldCacheValueImpl

// @f4 0x141627da0
namespace ns_BShkbAnimationGraphHelpers_GetGraphFromContext {
class BShkbAnimationGraph;
class hkbBehaviorGraph { public: uint8_t pad[0x30]; BShkbAnimationGraph* m_userData; };
class hkbCharacter { public: uint8_t pad[0x80]; hkbBehaviorGraph* m_behaviorGraph; };
class hkbContext { public: hkbCharacter* m_character; hkbBehaviorGraph* m_behavior; };
namespace BShkbAnimationGraphHelpers {
// src: PC_PDB_2019 0x141627da0
BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext) {
hkbBehaviorGraph* p = arContext.m_behavior ? arContext.m_behavior : arContext.m_character->m_behaviorGraph; return p ? p->m_userData : 0;
}
}
}   // namespace ns_BShkbAnimationGraphHelpers_GetGraphFromContext

// @f4 0x141627dd0
namespace ns_BShkbAnimationGraphHelpers_GetGraphFromRootBehavior {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BShkbAnimationGraphHelpers_GetGraphFromRootBehavior(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_BShkbAnimationGraphHelpers_GetGraphFromRootBehavior

// @f4 0x141627de0
namespace ns_BShkbAnimationGraphHelpers_GetMinimumInterpolationDistance {
extern float fAnimInterpNearDistS_uValue_str;

float BShkbAnimationGraphHelpers_GetMinimumInterpolationDistance()
{
    return fAnimInterpNearDistS_uValue_str;
}
}   // namespace ns_BShkbAnimationGraphHelpers_GetMinimumInterpolationDistance

// @f4 0x141627df0
namespace ns_BShkbAnimationGraphHelpers_GetStringEventPayloadFromPayload {
void* BShkbAnimationGraphHelpers_GetStringEventPayloadFromPayload(void* value)
{
    return value;
}
}   // namespace ns_BShkbAnimationGraphHelpers_GetStringEventPayloadFromPayload

// @f4 0x141627ef0
namespace ns_FindRootRagdollBoneChain {
// Layout of the Havok 2014 skeleton and skeleton mapper (only the used fields are named).
class hkaSkeleton
{
public:
    char pad00[0x18];
    hkArray<short, hkContainerHeapAllocator> m_parentIndices; // 0x18
};

struct hkaSkeletonMapperData
{
    struct SimpleMapping
    {
        short m_boneA;
        short m_boneB;
        __m128 m_aFromBTransform[3];
    };

    const hkaSkeleton* m_skeletonA;                                      // 0x00
    const hkaSkeleton* m_skeletonB;                                      // 0x08
    char pad10[0x30];
    hkArray<SimpleMapping, hkContainerHeapAllocator> m_simpleMappings;   // 0x40
};

class hkaSkeletonMapper
{
public:
    char pad00[0x10];
    hkaSkeletonMapperData m_mapping; // 0x10
};

namespace BShkbUtils
{
    bool GetRootIndex(const hkaSkeleton& arSkeleton, short& arRootIdx);
}

class hkaSkeletonUtils
{
public:
    static hkBool getBoneChain(const hkaSkeleton& arSkeleton, short asStart, short asEnd,
                               hkArray<short, hkContainerHeapAllocator>& arBoneChain);
};

// Returns the bone that the first matching simple mapping assigns to asBone, or -1.
static inline short FindMappedBone(const hkaSkeletonMapperData& arData, short asBone)
{
    short sResult = -1;
    for (int i = 0; i < arData.m_simpleMappings.getSize() && sResult == -1; ++i)
    {
        if (arData.m_simpleMappings[i].m_boneA == asBone)
            sResult = arData.m_simpleMappings[i].m_boneB;
    }
    return sResult;
}

namespace
{
    // src: PC_PDB_2019 0x141627ef0
    bool FindRootRagdollBoneChain(const hkaSkeletonMapper& arRagdollToAnimMapper,
                                  hkArray<short, hkContainerHeapAllocator>& arBoneChainOutA)
    {
        short sragdollRootIdx = -1;
        short sAnimBone = -1;
        const hkaSkeletonMapperData& data = arRagdollToAnimMapper.m_mapping;
        if (!data.m_skeletonA || !data.m_skeletonB)
            return false;
        if (!BShkbUtils::GetRootIndex(*data.m_skeletonA, sragdollRootIdx) || sragdollRootIdx == -1)
            return false;
        sAnimBone = FindMappedBone(data, sragdollRootIdx);
        if (sAnimBone == -1)
            return false;
        const hkaSkeleton* pAnim = data.m_skeletonB;
        short sRoot = sAnimBone;
        for (short sParent = pAnim->m_parentIndices[sAnimBone]; sParent != -1; sParent = pAnim->m_parentIndices[sParent])
        {
            sRoot = sParent;
        }
        // Q14: explicit true/false returns instead of returning the hkBool conversion directly.
        if (hkaSkeletonUtils::getBoneChain(*pAnim, sRoot, sAnimBone, arBoneChainOutA))
            return true;
        return false;
    }
}
}   // namespace ns_FindRootRagdollBoneChain

// @f4 0x14162e070
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_5 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbAnimationGraph_5(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_5(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_5

// @f4 0x14162e100
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_6 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbAnimationGraph_6(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_6(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_6(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_6

// @f4 0x14162e190
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_7 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbAnimationGraph_7(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_7(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_7(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_7(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_7(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_7

// @f4 0x14162e220
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_8 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbAnimationGraph_8(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_8(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_8(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_8(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_8(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_8

// @f4 0x14162e2b0
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_9 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbAnimationGraph_9(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_9(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_9(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_9(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_9(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_9

// @f4 0x14162e340
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbAnimationGraph_10(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_10(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_10(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_10

// @f4 0x14162e3d0
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_11 {
struct MapEntry;
struct MapValue;

// Hash map keyed by a 64-bit key (BSTHashMap-style); only the entry table pointer is named.
struct KeyMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, int seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_11(KeyMap* map, MapEntry* entries, uint32_t hash, const uint64_t* key, MapValue* value, MapEntry** inserted);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_11(KeyMap* map);

// CRC32 of a 64-bit key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

// Inserts value under key, growing the table until the insert finds room; the new entry goes to inserted.
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_11(KeyMap* map, const uint64_t* key, MapValue* value, MapEntry** inserted)
{
    uint32_t hash = HashKey(*key);
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_11(map, map->entries, hash, key, value, inserted))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_11(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_11

// @f4 0x14162e460
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_12 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbAnimationGraph_12(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_12(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_12(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_12(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_12(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_12

// @f4 0x14162e4f0
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_13 {
struct HashEntry;
struct EntryValue;
struct InsertPolicy;

struct ScatterTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_13(ScatterTable* table, HashEntry* entries, uint32_t hash, const uint64_t& key,
                   const EntryValue& value, const InsertPolicy& policy);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_13(ScatterTable* table);

void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_13(ScatterTable* table, const uint64_t& key, const EntryValue& value, const InsertPolicy& policy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&computedHash, key, 0);
    const uint32_t hash = computedHash;

    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_13(table, table->entries, hash, key, value, policy))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_13(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_13

// @f4 0x14162e580
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_14 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BShkbAnimationGraph_14(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_14(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_14(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_14(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_14(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_14

// @f4 0x14162e610
namespace ns_BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf {
// CRC-32 of a 64-bit value.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& crc, uint64_t value, uint32_t seed);

// Scatter-table entry: key, value index, next in chain.
struct IndexEntry {
    uint64_t key;
    int32_t index;
    uint32_t unk0C;
    IndexEntry* next;
};

// Scatter table mapping keys to value indices.
struct IndexScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    IndexEntry* sentinel;
    void* allocator;
    IndexEntry* entries;

    bool Find(const uint64_t& key, IndexEntry*& result) {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        IndexEntry* found = 0;
        if (entries) {
            IndexEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            result = found;
        return ok;
    }
};

// Owner of the scatter table at +0x80.
struct IndexMapOwner {
    IndexScatterTable& GetTable() { return *reinterpret_cast<IndexScatterTable*>(reinterpret_cast<uint8_t*>(this) + 0x80); }
};

// Vector storage: slot indices at +0x10, 16-byte vectors at +0x20.
struct VectorStorage {
    void* unk00;
    void* unk08;
    int32_t* slots;
    void* unk18;
    __m128* vectors;
};

VectorStorage* BShkbUtils_GetCurrentVariableSetFromGraph(void* source);

struct VectorBinding {
    IndexMapOwner*& GetOwner() { return *reinterpret_cast<IndexMapOwner**>(reinterpret_cast<uint8_t*>(this) + 0x370); }
    void*& GetSource() { return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(this) + 0x378); }

    bool BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf(const uint64_t* key, const __m128* value);
};

// Writes value into the vector slot registered for key; false when the key or storage is missing.
bool VectorBinding::BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf(const uint64_t* key, const __m128* value) {
    VectorStorage* storage = BShkbUtils_GetCurrentVariableSetFromGraph(GetSource());
    if (!storage)
        return false;
    IndexScatterTable& table = GetOwner()->GetTable();
    IndexEntry* entry;
    if (table.Find(*key, entry)) {
        storage->vectors[storage->slots[entry->index]] = *value;
        return true;
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf

// @f4 0x14162e6f0
namespace ns_BShkbAnimationGraph_SetQuadVariableImplHelper_hkVector4f {
// src: PC_PDB_2019 0x14162e6f0
// BShkbAnimationGraph::SetQuadVariableImplHelper<hkVector4f>: look a behavior-graph
// variable up by name and, when the graph's current variable set knows it, store a
// four-float value into the set's quad array.

// Private stand-ins until include/ has these types (Q5).
// An interned string: the pool entry it names.  src: PC_PDB_2019
class BSFixedString
{
public:
    const void* pData;   // 0x00
};

// A four-float vector: one SSE register.  src: PC_PDB_2019
class hkVector4f
{
public:
    __m128 m_quad;   // 0x00
};

class hkbBehaviorGraph;

// A Havok array: the elements, then their count and capacity.  src: reasoned name
template <class T>
class hkArray
{
public:
    T& operator[](int aiIndex) { return m_pData[aiIndex]; }

    T* m_pData;       // 0x00
    int m_iSize;      // 0x08
    int m_iCapacity;  // 0x0c
};

// The values a behavior graph's variables hold: the 32-bit ones, then the
// four-float ones.  src: PC_PDB_2019
class hkbVariableValueSet
{
public:
    void* m_pVfTable;                   // 0x00
    unsigned int m_uiRefCount;          // 0x08
    unsigned int m_uiUnused0c;          // 0x0c
    hkArray<int> m_wordValues;          // 0x10
    hkArray<hkVector4f> m_quadValues;   // 0x20
};

// The CRC the engine's hash tables key their entries by.  src: PC_PDB_2019
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 ullKey, unsigned int uiSeed);
}

namespace BShkbHkxDB
{
    // One slot of the project's variable table: the interned variable name, the
    // variable's index, and the next slot of the same hash chain.  src: reasoned name
    struct VariableEntry
    {
        BSFixedString sName;     // 0x00
        int iVariable;           // 0x08
        VariableEntry* pNext;    // 0x10  null while the slot is free
    };

    // The variable table: a slot array, one chain per slot.  src: reasoned name
    struct VariableTable
    {
        unsigned int uiUnused00;         // 0x00
        unsigned int uiCapacity;         // 0x04  slot count, a power of two
        unsigned int uiFree;             // 0x08
        unsigned int uiLastFree;         // 0x0c
        VariableEntry* pChainEnd;        // 0x10  what the last slot of a chain points at
        unsigned __int64 uiUnused18;     // 0x18
        VariableEntry* pSlots;           // 0x20
    };

    // The project's variable database.  src: PC_PDB_2019
    class ProjectDBData
    {
    public:
        char m_unknown000[0x80];      // 0x000  the project's other tables
        VariableTable kVariableTable; // 0x080
    };
}

// The animation graph, as far as this helper reads it.  src: PC_PDB_2019
class BShkbAnimationGraph
{
private:
    template <class T>
    bool SetQuadVariableImplHelper(BSFixedString const& arVarName, T const& arVal);

    char m_unknown000[0x370];                       // 0x000  driver, refcount and event sources
    BShkbHkxDB::ProjectDBData* pProjectDBData;      // 0x370
    hkbBehaviorGraph* sphkbBehaviorGraph;           // 0x378
};

namespace BShkbUtils
{
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* apGraph);
}

template <class T>
bool BShkbAnimationGraph::SetQuadVariableImplHelper(BSFixedString const& arVarName, T const& arVal)
{
    hkbVariableValueSet* pValues = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (!pValues)
        return false;

    // The project database holds the table the graph's variable names live in.
    BShkbHkxDB::ProjectDBData* pDB = pProjectDBData;

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arVarName.pData, 0);

    BShkbHkxDB::VariableEntry* pFound = 0;
    if (pDB->kVariableTable.pSlots)
    {
        BShkbHkxDB::VariableEntry* pEntry =
            &pDB->kVariableTable.pSlots[(size_t)uiHash & (pDB->kVariableTable.uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            const void* pName = arVarName.pData;
            do
            {
                if (pEntry->sName.pData == pName)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pDB->kVariableTable.pChainEnd);
        }
    }

    bool bFound = pFound != 0;
    if (bFound)
    {
        int iVariable = pFound->iVariable;
        int iQuad = pValues->m_wordValues[iVariable];
        pValues->m_quadValues[iQuad].m_quad = arVal.m_quad;
        return true;
    }
    return bFound;
}

template bool BShkbAnimationGraph::SetQuadVariableImplHelper<hkVector4f>(
    BSFixedString const& arVarName, hkVector4f const& arVal);
}   // namespace ns_BShkbAnimationGraph_SetQuadVariableImplHelper_hkVector4f

// @f4 0x14162e7e0
namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_int {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool SetWordVariableImplHelper(const BSFixedString& arVarName, T aVal);
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162e7e0
template<> bool BShkbAnimationGraph::SetWordVariableImplHelper<int>(const BSFixedString& arVarName, int aVal)
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    set->words[index] = aVal;
    return true;
}
}   // namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_int

// @f4 0x14162e8c0
namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_float {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 aiData, unsigned int aiStart);
}

class hkbBehaviorGraph;

class hkbVariableValueSet {
public:
    uint8_t unk00[0x10];
    int32_t* m_wordVariableValues;     // 10
    int m_wordVariableValuesSize;      // 18

    void SetWordValue(int index, float value) { m_wordVariableValues[index] = *reinterpret_cast<const int32_t*>(&value); }
};

namespace BShkbUtils {
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* apGraph);
}

class BSFixedString {
public:
    const void* pData;
};

// Name to variable index scatter table.
struct VariableIndexTable {
    struct Entry {
        uint64_t key;
        int value;
        Entry* next;
    };

    uint32_t unk00;
    uint32_t capacity;     // 04
    uint32_t free;         // 08
    uint32_t lastFree;     // 0C
    Entry* sentinel;       // 10
    void* allocator;       // 18
    Entry* entries;        // 20

    bool Find(unsigned int crc, const uint64_t& key, Entry*& out) const
    {
        Entry* found = 0;
        if (entries) {
            Entry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            out = found;
        return ok;
    }
};

struct ProjectDBData {
    uint8_t unk00[0x80];
    VariableIndexTable VariableIndexMap;  // 80
};

class BShkbAnimationGraph {
private:
    template <class T>
    bool SetWordVariableImplHelper(const BSFixedString& arVarName, T aVal);

public:
    uint8_t unk000[0x370];
    ProjectDBData* pProjectDBData;           // 370
    hkbBehaviorGraph* sphkbBehaviorGraph;    // 378
};

// Writes a word variable of the current behavior graph by name.
// src: PC_PDB_2019 0x14162e8c0
template <>
bool BShkbAnimationGraph::SetWordVariableImplHelper<float>(const BSFixedString& arVarName, float aVal)
{
    hkbVariableValueSet* pSet = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (pSet) {
        const uint64_t& key = reinterpret_cast<const uint64_t&>(arVarName.pData);
        VariableIndexTable& table = pProjectDBData->VariableIndexMap;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        VariableIndexTable::Entry* pEntry;
        if (table.Find(crc, key, pEntry)) {
            int index = pEntry->value;
            if (index >= 0 && index < pSet->m_wordVariableValuesSize) {
                pSet->SetWordValue(index, aVal);
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_float

// @f4 0x14162e9b0
namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_bool {
// One entry of a scatter table keyed by a fixed string's data pointer.  src: modding community (BSTScatterTable)
struct NameIndexEntry {
    const char* key;
    int32_t index;
    NameIndexEntry* next;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const char* key, uint32_t seed);

// A position in the table; null is the end.
struct NameIndexIterator {
    NameIndexIterator(NameIndexEntry* entry) : entry(entry) {}
    bool operator!=(const NameIndexIterator& other) const { return entry != other.entry; }

    NameIndexEntry* entry;
};

// A scatter table from names to indices.
struct NameIndexTable {
    NameIndexIterator end() { return NameIndexIterator(nullptr); }

    NameIndexIterator find(const char* const& key) {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        NameIndexEntry* found = nullptr;
        NameIndexEntry* entry = entries ? &entries[hash & (capacity - 1)] : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return NameIndexIterator(found);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    NameIndexEntry* sentinel;
    uint64_t allocatorUnk20;
    NameIndexEntry* entries;
};

// An owner of the name table.
struct NameIndexOwner {
    uint8_t unk00[0x78];
    NameIndexTable names;
};

// The values the indices refer to.
struct IndexedValues {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t* values;
    int32_t count;
};

// Reads the index of key; returns whether the table has it.
inline bool GetNameIndex(NameIndexTable& names, const char* const& key, int32_t& index) {
    NameIndexIterator it = names.find(key);
    bool found = it != names.end();
    if (found) {
        index = it.entry->index;
    }
    return found;
}

struct IndexedValueSetter {
    bool BShkbAnimationGraph_SetWordVariableImplHelper_bool(const char* const& name, bool value);

    uint8_t unk000[0x370];
    NameIndexOwner* owner;
    void* source;
};

IndexedValues* BShkbUtils_GetCurrentVariableSetFromGraph(void* source);

// Looks up name and sets the value at its index; returns whether it was set.
bool IndexedValueSetter::BShkbAnimationGraph_SetWordVariableImplHelper_bool(const char* const& name, bool value) {
    IndexedValues* values = BShkbUtils_GetCurrentVariableSetFromGraph(source);
    if (values) {
        int32_t index;
        if (GetNameIndex(owner->names, name, index) && index >= 0 && index < values->count) {
            values->values[index] = value;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_bool

// @f4 0x14162ea90
namespace ns_SortedInsert_BShkbAnimationGraph {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_BShkbAnimationGraph(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert_u_int_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_BShkbAnimationGraph(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_BShkbAnimationGraph(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert_u_int_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo(entries, index, entry);
    return index;
}
}   // namespace ns_SortedInsert_BShkbAnimationGraph

// @f4 0x14162eaf0
namespace ns_BSVisit_TraverseScenegraphAVObjects_BShkbUtils_RemoveControllersFunctor {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int BShkbUtils_RemoveControllersFunctor_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_BShkbUtils_RemoveControllersFunctor(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = BShkbUtils_RemoveControllersFunctor_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_BShkbUtils_RemoveControllersFunctor(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_BShkbUtils_RemoveControllersFunctor

// @f4 0x14162ebc0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_48478ede {
struct Node;

struct Visitor {
    void* unk00;
};

class CollisionObject {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void* unkc8();

    uint8_t field08[0x10];
    uint16_t flags;
    uint16_t unk1a;
    uint32_t unk1c;
    void* boundObject;
};

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();

    uint8_t field08[0xf8];
    CollisionObject* collision;
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

// src: PC_PDB_2019 0x14162ebc0
int BSVisit_TraverseScenegraphNPCollision_lambda_48478ede(Object* object, Visitor* visitor)
{
    uint32_t index = 0;
    int result = 0;

    if (object) {
        CollisionObject* collision = object->collision;
        if (collision) {
            if (collision->unkc8() != 0 && collision->boundObject == visitor->unk00)
                collision->flags |= 0x400;
        }

        Node* node = object->unk20();
        if (node) {
            uint32_t count = node->count;
            for (; index < count; ++index) {
                if (result == 1)
                    break;
                Object* child = node->children[index];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_48478ede(child, visitor);
            }
        }
    }

    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_48478ede

// @f4 0x14162ec90
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_e1b71fb1_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_e1b71fb1_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1

// @f4 0x14162ed70
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e7b98a6f {
// src: PC_PDB_2019 0x14162ed70
// BSVisit::TraverseScenegraphNPCollision<lambda> (BSAnimation/BShkbAnimationGraph.cpp): depth-first walk over a scene
// graph, handing each object's Havok NP collision object to the visitor, until the visitor asks to stop. The lambda's
// own name cannot be spelled in source, so this instance is written as a plain function under its placeholder name.

class NiNode;
class bhkPhysicsSystem;

// src: PC_PDB_2019 (NiCollisionObject); slot 25 tells whether the object is in a physics world
class NiAVObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void* GetWorld();

    volatile long m_uiRefCount;      // 08
    NiAVObject* m_pkSceneObject;     // 10
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced: physics system and the body index inside it)
class bhkNPCollisionObject : public NiCollisionObject
{
public:
    char pad18[0x20 - 0x18];
    bhkPhysicsSystem* spSystem;      // 20 BSTSmartPointer<bhkPhysicsSystem>
    uint32_t uiSystemBodyIdx;        // 28
};

// src: RTTI / vtable layout; fields from PC_PDB_2019 (NiAVObject; slot 4 IsNode returns this in NiNode)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    char pad08[0x100 - 0x08];                     // NiObjectNET data, transforms, bounds: not used here
    bhkNPCollisionObject* m_spCollisionObject;    // 100 NiPointer<NiCollisionObject>
};

class NiNode : public NiAVObject
{
public:
    char pad108[0x128 - sizeof(NiAVObject)];   // NiAVObject tail and NiNode data before the children, not used here
    NiAVObject** m_children;                   // 128 NiTObjectArray<NiPointer<NiAVObject>>
    uint16_t m_childrenCapacity;               // 130
    uint16_t m_childrenSize;                   // 132
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1,
        kSkipChildren = 2
    };

    // The BShkbAnimationGraph.cpp lambda: finds the body index of the collision object that belongs to the given
    // physics system and scene object, and stops once one is known.
    struct FindSystemBodyFunctor
    {
        __forceinline BSVisitControl operator()(bhkNPCollisionObject* collision) const
        {
            if (!collision->GetWorld())
                return kContinue;
            if (collision->spSystem == pSystem && collision->m_pkSceneObject == pSceneObject)
                ruiBodyIdx = collision->uiSystemBodyIdx;
            return ruiBodyIdx != (uint32_t)-1 ? kStop : kContinue;
        }

        bhkPhysicsSystem* pSystem;
        NiAVObject* pSceneObject;
        uint32_t& ruiBodyIdx;
    };

    BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const FindSystemBodyFunctor& visitor)
    {
        uint32_t i = 0;
        BSVisitControl result = kContinue;
        if (apAVObject) {
            bhkNPCollisionObject* collision = apAVObject->m_spCollisionObject;
            if (collision)
                result = visitor(collision);
            if (result == kSkipChildren) {
                result = kContinue;
            } else {
                NiNode* node = apAVObject->IsNode();
                if (node) {
                    uint32_t count = node->m_childrenSize;
                    for (; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* child = node->m_children[i];
                        result = TraverseScenegraphNPCollision(child, visitor);
                    }
                }
            }
        }
        return result;
    }
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e7b98a6f

// @f4 0x14162eef0
namespace ns_hkMemoryAllocator_bufAlloc_float {
// Allocates a float buffer and returns its actual element capacity.
struct Allocator {
 virtual ~Allocator(); virtual void* AllocateMemoryBlock(int); virtual void ReleaseBlock(void*,int);
 virtual void* AllocateBufferWithSize(int&); virtual void ReturnMemory(void*,int);
 float* hkMemoryAllocator_bufAlloc_float(int& requested);
};
float* Allocator::hkMemoryAllocator_bufAlloc_float(int& requested) {
 int bytes=requested*4;
 void* p=AllocateBufferWithSize(bytes); requested=bytes/4; return static_cast<float*>(p);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_float

// @f4 0x14162ef30
namespace ns_hkMemoryAllocator_bufAlloc_hkQsTransformf {
struct Allocator {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* Allocate(int& bytes);
};
struct Elem { char data[0x30]; };
Elem* hkMemoryAllocator_bufAlloc_hkQsTransformf(Allocator* a, int& count) {
    int bytes = count * (int)sizeof(Elem);
    Elem* p = (Elem*)a->Allocate(bytes);
    count = bytes / (int)sizeof(Elem);
    return p;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkQsTransformf

// @f4 0x14162efc0
namespace ns_hkArrayUtil_constructWithArray_hkaSkeleton_LocalFrameOnBone {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14162efc0 {
    // Takes a reference.
    hkRefPtr_14162efc0(const hkRefPtr_14162efc0& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object with a 16-bit value.  src: reasoned
struct hkRefPtrWithValue {
    // Takes a reference, copies the value.
    hkRefPtrWithValue(const hkRefPtrWithValue& other) : object(other.object), value(other.value) {}
    hkRefPtr_14162efc0 object;
    uint16_t value;
};

// src: reasoned name (copy-constructs count elements in place, as hkArrayUtil does)
void CopyConstructHavokReferences(hkRefPtrWithValue* destination, int count, const hkRefPtrWithValue* source)
{
    for (int i = 0; i < count; i++)
        new (&destination[i]) hkRefPtrWithValue(source[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeleton_LocalFrameOnBone
