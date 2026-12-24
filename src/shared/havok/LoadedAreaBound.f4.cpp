// Functions of shared/havok/LoadedAreaBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x140638cf0
namespace ns_LoadedAreaBound_GetBoundFromCell {
class hknpBSWorld;
class bhkWorld {
  public:
    char worldState[0x60];
    hknpBSWorld *spWorldNP;
};
class CellHfCollision {
  public:
    void CalcAabb(hkAabb &) const;
};
class ExtraDataList {
  public:
    CellHfCollision *GetCellHfCollision() const;
};
class TESObjectCELL {
  public:
    char formAndLocks[0x40];
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    ExtraDataList *spExtraList;
    bhkWorld *GetbhkWorld() const;
    bool GetMaxHeight(float &) const;
};
struct GridCell {
    bool IsAttached() const { return pCell && pCell->cCellState == 8; }
    TESObjectCELL *pCell;
};
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
class GridCellArray {
  public:
    char gridOrigin[0x10];
    unsigned int size;
    char gridAndAttachQueue[0x2c];
    class QueuedDetach {
      public:
        TESObjectCELL *pCell;
        unsigned long long detachData;
    };
    BSTArray<QueuedDetach, BSTArrayHeapAllocator> QueuedDetachA;
    GridCell *Get(unsigned int, unsigned int) const;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char bodyData[0x4c];
};
struct hknpBodyId {
    unsigned value;
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct hknpBodyManager {
    void *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
    char bodyState[0x40];
    unsigned m_peakBodyIndex;
    struct BodyIterator {
        const hknpBodyManager &manager;
        int index;
        BodyIterator(const hknpBodyManager &m) : manager(m), index(0) { next(); }
        void next() {
            while (++index <= static_cast<int>(manager.m_peakBodyIndex)) {
                if (manager.m_bodies[index].m_flags & 3)
                    return;
            }
            index = -1;
        }
        const hknpBody &getBody() const { return manager.m_bodies[index]; }
    };
};
class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
    char worldState[0x690 - 0x10 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void getBodyAabb(hknpBodyId, hkAabb &) const;
    hknpBodyManager::BodyIterator getBodyIterator() {
        struct ReadAccess {
            hknpThreadSafetyCheck &check;
            ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
            ~ReadAccess() { check.releaseReadAccess(); }
        } access(m_threadSafetyCheck);
        return hknpBodyManager::BodyIterator(m_bodyManager);
    }
};
class hknpBSWorld : public hknpWorld {
  public:
    char worldTail[0x6d0 - sizeof(hknpWorld)];
    bhkWorld *m_userData;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
class bhkWorldReadLock {
    hknpBSWorld *world;
    int mode;

  public:
    bhkWorldReadLock(bhkWorld *owner) : mode(0) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->spWorldNP : 0;
            if (world)
                hknpBSWorld_markForRead(world);
        } else {
            world = 0;
            mode = 2;
        }
    }
    ~bhkWorldReadLock() {
        if (world) {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};
extern const float real_43480000, real_c1f00000;
extern float fBS2HkScaleSC_LoadedAreaBound;
struct CellBoundUpdate {
    hkAabb &worldAabb;
    CellBoundUpdate(hkAabb &aabb) : worldAabb(aabb) {}
    __forceinline void operator()(TESObjectCELL *cell) const {
        CellHfCollision *collision = cell->spExtraList->GetCellHfCollision();
        if (collision)
            collision->CalcAabb(worldAabb);
        float height = 0;
        if (cell->GetMaxHeight(height)) {
            const float converted = height * fBS2HkScaleSC_LoadedAreaBound;
            worldAabb.m_max(2) = converted > worldAabb.m_max(2) ? converted : worldAabb.m_max(2);
        }
    }
};
// The queued detach visitor receives the same bound by reference as the grid walk.
extern BSContainer::ForEachResult BSTArray_ForEach_lambda_218a6d93(BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator> *,
                                                const CellBoundUpdate &);

class LoadedAreaBound : public NiRefObject {
    hkAabb LoadedBounds;
    TESObjectCELL *pCurrentCell;
    hknpBSWorld *pWorld;
    bool bRecomputeBounds;

  protected:
    bool GetBoundFromCell(TESObjectCELL *, GridCellArray *, hkAabb &);
};

// src: PC_PDB_2019 0x140638cf0
bool LoadedAreaBound::GetBoundFromCell(TESObjectCELL *apCell, GridCellArray *apCellGrid, hkAabb &arBound) {
    bhkWorld *world = apCell->GetbhkWorld();
    pWorld = world ? world->spWorldNP : 0;
    if (pWorld) {
        hkAabb worldAabb;
        worldAabb.setEmpty();
        if (apCell->sCellFlags & 1) {
            bhkWorldReadLock lock(pWorld->m_userData);
            hknpBodyManager::BodyIterator it = pWorld->getBodyIterator();
            for (; it.index != -1; it.next()) {
                unsigned flags = it.getBody().m_flags;
                if ((flags & 1) && !(flags & 16)) {
                    hkAabb bodyAabb;
                    hknpBodyId id = {static_cast<unsigned>(it.index)};
                    pWorld->getBodyAabb(id, bodyAabb);
                    worldAabb.includeAabb(bodyAabb);
                }
            }
        } else if (apCellGrid) {

            CellBoundUpdate cellBoundUpdate(worldAabb);
            CellBoundUpdate queuedUpdate = cellBoundUpdate;
            unsigned size = apCellGrid->size;
            for (unsigned x = 0; x < size; ++x) {
                for (unsigned y = 0; y < size; ++y) {
                    const GridCell &gridCell = *apCellGrid->Get(x, y);
                    TESObjectCELL *cell = gridCell.pCell;
                    if (gridCell.IsAttached()) {
                        cellBoundUpdate(cell);
                    }
                }
            }
            BSTArray_ForEach_lambda_218a6d93(&apCellGrid->QueuedDetachA, queuedUpdate);
            worldAabb.m_max(2) += real_43480000;
            worldAabb.m_min(2) += real_c1f00000;
        }
        arBound = worldAabb;
        return arBound.isValid();
    }
    return false;
}
}   // namespace ns_LoadedAreaBound_GetBoundFromCell

// @f4 0x14063acc0
namespace ns_hknpWorld_getBodyTransform {
struct hknpBodyId
{
    int m_value;
};

struct hkVector4f
{
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct hkRotationf
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hknpBody
{
    hkTransformf m_transform;
    unsigned char m_padding40_90[0x90 - 0x40];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    hkTransformf const& getBodyTransform(hknpBodyId bodyId) const;
};

// src: PC_PDB_2019 0x14063acc0
hkTransformf const& hknpWorld::getBodyTransform(hknpBodyId bodyId) const
{
    hknpReadAccessGuard guard1(m_threadSafetyCheck);
    hknpReadAccessGuard guard2(m_threadSafetyCheck);
    return m_bodyManager.m_bodies[bodyId.m_value].m_transform;
}
}   // namespace ns_hknpWorld_getBodyTransform

// @f4 0x14063ad70
namespace ns_hknpWorld_isBodyAdded {
// src: PC_PDB_2019 0x14063ad70  hknpWorld::isBodyAdded (Havok 2014.1, hknpWorld.inl)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
    __forceinline bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpBody
{
public:
    enum FlagsEnum { IS_STATIC = 1 << 0, IS_DYNAMIC = 1 << 1 };
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC); }
    __forceinline hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }

    hkUint8 m_pad0[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkUint8 m_pad44[0x6c - 0x44];
    hkUint32 m_broadPhaseId;
    hkUint8 m_pad70[0x90 - 0x70];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId id) const
    {
        return id.isValid() && (hkUint32)id.value() < (hkUint32)m_bodies.getCapacity() && m_bodies[id.value()].isValid();
    }
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
};

class hknpWorld
{
public:
    hkBool32 isBodyAdded(hknpBodyId bodyId) const;

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpBodyId id = bodyId;
        hknpReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(id);
    }

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

hkBool32 hknpWorld::isBodyAdded(hknpBodyId bodyId) const
{
    hknpReadScope scope(m_threadSafetyCheck);
    return isBodyValid(bodyId) && m_bodyManager.getBody(bodyId).isAddedToWorld();
}
}   // namespace ns_hknpWorld_isBodyAdded
