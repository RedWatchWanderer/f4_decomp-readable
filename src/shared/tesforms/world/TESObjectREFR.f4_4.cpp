// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x140402d50
namespace ns_TESObjectREFR_InitModHavok_bhkWorld {
class BGSObjectInstanceExtra {
public:
    unsigned int GetNumMods(bool includeDisabled) const;
};

class bhkNPWorld;
class hknpBSWorld;
class ScrapHeap;
class NiAVObject;
class NiCamera;
class NiCullingProcess;

class bhkWorld {
public:
    char worldBase[0x60];
    bhkNPWorld* world;
};

class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), camera(0), cullingProcess(0), flags(0) {}

    float time;
    NiCamera* camera;
    NiCullingProcess* cullingProcess;
    unsigned int flags;
};

struct NiAVObjectVTable {
    void* inheritedMethods[0x1b0 / sizeof(void*)];
    void (*UpdateTransforms)(NiAVObject*, NiUpdateData&);
};

class NiAVObject {
public:
    void UpdateTransforms(NiUpdateData& update) { methods->UpdateTransforms(this, update); }

private:
    const NiAVObjectVTable* methods;
};

struct hknpBodyId {
    explicit hknpBodyId(unsigned int id) : value(id) {}
    bool operator==(const hknpBodyId& other) const { return value == other.value; }
    bool isValid() const { return value != 0x7fffffff; }

    unsigned int value;
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    bool IsBodyStatic() const;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    explicit __forceinline hkLocalArray(int capacity) : localCapacity(capacity)
    {
        if (capacity) {
            this->m_data = static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(bufferSize(capacity)));
        } else {
            this->m_data = 0;
        }
        localData = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (localData == this->m_data) {
            this->m_size = 0;
        }
        void* buffer = localData;
        const int bytes = bufferSize(localCapacity);
        hkMemoryRouter::getInstance().stack().fastBlockFree(buffer, bytes);
    }

private:
    static __forceinline int bufferSize(int capacity) { return (capacity * static_cast<int>(sizeof(T)) + 127) & -128; }
    T* localData;
    int localCapacity;
};

namespace bhkUtilFunctions {
void AttachBodies(hknpBSWorld& world, hknpBodyId body, const hkLocalArray<hknpBodyId>& attachments);
}

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int, unsigned int);

struct CollisionPair {
    bhkNPCollisionObject* parent;
    bhkNPCollisionObject* child;
};

class CollisionPairArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    explicit CollisionPairArray(unsigned int count)
    {
        BSTArrayBase_ctor(this);
        BSTArrayBase_InitialReserve(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(CollisionPair));
    }
    ~CollisionPairArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    CollisionPair* begin() { return static_cast<CollisionPair*>(data); }
    CollisionPair& operator[](unsigned int index) { return begin()[index]; }
    unsigned int GetSize() const { return size; }
};

struct CollisionCountVisitor {
    CollisionCountVisitor(bhkNPCollisionObject*& firstCollision, unsigned int& count, bhkWorld*& world)
        : firstCollision(firstCollision), count(count), world(world)
    {}

    bhkNPCollisionObject*& firstCollision;
    unsigned int& count;
    bhkWorld*& world;
};

struct CollisionPairVisitor {
    CollisionPairVisitor(bhkWorld*& world, bhkNPCollisionObject*& firstCollision, NiAVObject*& scene,
                         CollisionPairArray& pairs)
        : world(world), firstCollision(firstCollision), scene(scene), pairs(pairs)
    {}

    bhkWorld*& world;
    bhkNPCollisionObject*& firstCollision;
    NiAVObject*& scene;
    CollisionPairArray& pairs;
};

extern bool DoAttachedModsHavePhysicsRec(NiAVObject* scene, bool inheritedMarker);
extern int BSVisit_TraverseScenegraphNPCollision_lambda_a848c772(NiAVObject* scene, const CollisionCountVisitor& visitor);
extern int BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4(NiAVObject* scene, const CollisionPairVisitor& visitor);
extern hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* collision);
extern void hknpBSWorld_markForWrite(bhkNPWorld* world);
extern void hknpBSWorld_unmarkForRead(bhkNPWorld* world);
extern void hknpBSWorld_unmarkForWrite(bhkNPWorld* world);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

enum WorldLockMode { ReadLock, WriteLock, NoLock };

static inline bhkNPWorld* LockWorld(bhkWorld* world, WorldLockMode& mode)
{
    if (!bhkAutoWorldMark_UseEmptyMarks) {
        if (world) {
            bhkNPWorld* lockedWorld = world->world;
            if (lockedWorld) {
                hknpBSWorld_markForWrite(lockedWorld);
            }
            return lockedWorld;
        }
    } else {
        mode = NoLock;
    }
    return 0;
}

static inline void UnlockWorld(bhkNPWorld* world, WorldLockMode mode)
{
    if (world) {
        if (mode == ReadLock) {
            hknpBSWorld_unmarkForRead(world);
        } else {
            hknpBSWorld_unmarkForWrite(world);
        }
    }
}

class TESObjectREFR {
public:
    static void InitModHavok(bhkWorld* world, NiAVObject* scene, const BGSObjectInstanceExtra* mods, bool isActor);
};

// src: PC_PDB_2019 0x140402d50
void TESObjectREFR::InitModHavok(bhkWorld* world, NiAVObject* scene, const BGSObjectInstanceExtra* mods, bool)
{
    if (!scene) {
        return;
    }
    if (!mods || !mods->GetNumMods(false) || !world || !DoAttachedModsHavePhysicsRec(scene, false)) {
        return;
    }

    WorldLockMode mode = WriteLock;
    bhkNPWorld* lockedWorld = LockWorld(world, mode);
    NiUpdateData update;
    scene->UpdateTransforms(update);

    unsigned int count = 0;
    bhkNPCollisionObject* firstCollision = 0;
    BSVisit_TraverseScenegraphNPCollision_lambda_a848c772(scene, CollisionCountVisitor(firstCollision, count, world));
    if (firstCollision) {
        hknpBSWorld* physicsWorld = bhkNPCollisionObject_AccessWorld(firstCollision);
        if (physicsWorld) {
            CollisionPairArray pairs(count);
            BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4(scene, CollisionPairVisitor(world, firstCollision, scene, pairs));

            hkLocalArray<hknpBodyId> attachments(pairs.GetSize());
            for (unsigned int i = 0; i < pairs.GetSize(); ++i) {
                attachments.clear();
                bhkNPCollisionObject* root = pairs[i].parent;
                if (!root) {
                    continue;
                }

                // Follow parent links to the root of this collision group.
                bool foundParent;
                do {
                    foundParent = false;
                    unsigned int j = 0;
                    if (j < pairs.GetSize()) {
                        const CollisionPair* entry = pairs.begin();
                        do {
                            if (foundParent) {
                                break;
                            }
                            if (root == entry->child) {
                                root = entry->parent;
                                foundParent = true;
                            }
                            ++j;
                            ++entry;
                        } while (j < pairs.GetSize());
                    }
                } while (foundParent);

                if (!root) {
                    continue;
                }
                const hknpBodyId rootId = root->GetBodyId();
                if (root->IsBodyStatic() || !rootId.isValid()) {
                    continue;
                }

                // Rescan to pick up descendants whose parents were found on a later pass.
                bool addedBody;
                do {
                    addedBody = false;
                    for (unsigned int j = 0; j < pairs.GetSize(); ++j) {
                        bhkNPCollisionObject* parent = pairs[j].parent;
                        if (parent && (parent == root || attachments.indexOf(parent->GetBodyId()) != -1)) {
                            if (!pairs[j].child->IsBodyStatic()) {
                                attachments.pushBack(pairs[j].child->GetBodyId());
                                addedBody = true;
                            }
                            pairs[j].parent = 0;
                        }
                    }
                } while (addedBody);
                bhkUtilFunctions::AttachBodies(*physicsWorld, rootId, attachments);
            }
        }
    }
    UnlockWorld(lockedWorld, mode);
}
}   // namespace ns_TESObjectREFR_InitModHavok_bhkWorld
