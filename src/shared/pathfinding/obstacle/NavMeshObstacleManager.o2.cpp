// Functions of shared/pathfinding/obstacle/NavMeshObstacleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14075ce50
namespace ns_NavMeshObstacleManager_UpdateObstacleActiveStatus {
// src: PC_PDB_2019 0x14075ce50

class bhkNPCollisionObject;

struct hkVector4f
{
    __m128 m_quad;

    hkVector4f operator-(const hkVector4f& akOther) const
    {
        hkVector4f kResult;
        kResult.m_quad = _mm_sub_ps(m_quad, akOther.m_quad);
        return kResult;
    }
};

struct hkMatrix3
{
    hkVector4f m_row[3];   // +0x00
};

struct hkAabb
{
    hkVector4f m_min;      // +0x00
    hkVector4f m_max;      // +0x10
};

class BSNavmeshObstacleData
{
public:
    void* m_vtable;                            // +0x000
    uint32_t m_refCount;                       // +0x008
    uint32_t m_unk00C;                         // +0x00C
    bhkNPCollisionObject* m_pCollisionObject;  // +0x010
    uint64_t m_unk018;                         // +0x018
    hkVector4f m_position;                     // +0x020
    hkVector4f m_rotation;                     // +0x030
    hkMatrix3 m_matrix40;                      // +0x040
    hkMatrix3 m_matrix70;                      // +0x070
    hkVector4f m_unk0A0;                       // +0x0A0
    hkVector4f m_unk0B0;                       // +0x0B0
    hkAabb m_localAabb;                        // +0x0C0
    hkAabb m_worldAabb;                        // +0x0E0
    uint64_t m_unk100;                         // +0x100
    uint64_t m_unk108;                         // +0x108
    uint64_t m_unk110;                         // +0x110
    uint32_t m_unk118;                         // +0x118
    float m_unk11C;                            // +0x11C
    bool m_bActive;                            // +0x120
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;   // +0x00
};

class NavMeshObstacleManager
{
private:
    static void UpdateObstacleActiveStatus(NiPointer<BSNavmeshObstacleData>& aspObstacle);
};

extern float fObstacleManagerMinHeightS_uValue_str;
extern float fObstacleManagerMinWidthS_uValue_str;

void NavMeshObstacleManager::UpdateObstacleActiveStatus(NiPointer<BSNavmeshObstacleData>& aspObstacle)
{
    BSNavmeshObstacleData* pObstacle = aspObstacle;
    const float fMinHeight = fObstacleManagerMinHeightS_uValue_str;
    const float fMinWidth = fObstacleManagerMinWidthS_uValue_str;
    hkVector4f kSize = pObstacle->m_worldAabb.m_max - pObstacle->m_worldAabb.m_min;

    if (kSize.m_quad.m128_f32[2] >= fMinHeight * 2.0f
        || (kSize.m_quad.m128_f32[2] >= fMinHeight
            && (kSize.m_quad.m128_f32[0] >= fMinWidth || kSize.m_quad.m128_f32[1] >= fMinWidth)))
    {
        pObstacle->m_bActive = true;
    }
    else
    {
        pObstacle->m_bActive = false;
    }
}
}   // namespace ns_NavMeshObstacleManager_UpdateObstacleActiveStatus

// @f4 0x14075ced0
namespace ns_NavMeshObstacleManager_FindFirstObstacleFor3D {
struct TargetState {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x10a];
    uint8_t flag122;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634(void* context, void** slot);

bool NavMeshObstacleManager_FindFirstObstacleFor3D(void* context, TargetState* target)
{
    void* slot = target;
    BSVisit_TraverseScenegraphNPCollision_lambda_ba8eb634(context, &slot);
    if (target->unk10 != 0 || target->flag122 != 0)
        return true;
    return false;
}
}   // namespace ns_NavMeshObstacleManager_FindFirstObstacleFor3D

// @f4 0x14075cf30
namespace ns_NavMeshObstacleManager_CheckTasks {
struct ScatterTable {
    uint64_t unk00;
};

extern uint8_t ValidateTask;
void BSTScatterTableBase_ForEachImpl_NavMeshObstacleManager(ScatterTable* table, const void* callback);

struct Object {
    uint64_t unk00;
};

struct Object5;
struct Object2;

struct Object4 {
    uint8_t unk00[0x40];
    uint8_t flag40;
    uint8_t unk41[0x87];
    Object5* world;

    void TESObjectCELL_GetDataXandY(int16_t* x, int16_t* y);
    Object2* TESObjectCELL_GetNavMeshArray();
};

struct Object5 {
    uint64_t unk00;
    Object4* TESWorldSpace_GetCellFromKey(uint32_t key);
};

extern Object* tes_2;
Object4* TES_GetCurrentCell(Object* tes);

struct RefObject {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct Task {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t kind;
    uint32_t unk14;
    RefObject* target;
};

struct NavMeshObstacle {
    virtual void unk00(uint32_t flags);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
    uint8_t unk34[0xf4];
    Task** tasks;
    uint64_t unk130;
    uint32_t taskCount;
};

struct Object2 {
    NavMeshObstacle** items;
    uint64_t unk08;
    uint32_t count;
};

struct Object3 {
    uint64_t unk00;
};

extern Object3 NavMeshArray_ArrayAccessLock;
void BSReadWriteLock_LockForRead(Object3* lock);
void BSReadWriteLock_UnlockRead(Object3* lock);

struct Object6 {
    uint64_t unk00;
    uint64_t unk08;
    ScatterTable table;
};

void NavMeshObstacleManager_CheckTasks(Object6* manager)
{
    BSTScatterTableBase_ForEachImpl_NavMeshObstacleManager(&manager->table, &ValidateTask);

    int16_t xValue;
    int16_t yValue;
    Object4* cell = TES_GetCurrentCell(tes_2);
    cell->TESObjectCELL_GetDataXandY(&xValue, &yValue);
    int16_t x = xValue;
    int16_t y = yValue;

    Object4* current = TES_GetCurrentCell(tes_2);
    if ((current->flag40 & 1) != 0)
        return;
    Object5* world = current->world;
    if (!world)
        return;

    for (int16_t cx = static_cast<int16_t>(x - 1); cx <= x + 1; ++cx)
    {
        for (int16_t cy = static_cast<int16_t>(y - 1); cy <= y + 1; ++cy)
        {
            uint32_t key = (static_cast<uint32_t>(cx) << 16) | static_cast<uint16_t>(cy);
            Object4* targetCell = world->TESWorldSpace_GetCellFromKey(key);
            if (!targetCell)
                continue;
            Object2* nav = targetCell->TESObjectCELL_GetNavMeshArray();
            if (!nav)
                continue;
            for (uint32_t i = 0; i < nav->count; ++i)
            {
                BSReadWriteLock_LockForRead(&NavMeshArray_ArrayAccessLock);
                NavMeshObstacle* obstacle;
                if (i >= nav->count)
                    obstacle = 0;
                else
                {
                    obstacle = nav->items[i];
                    if (obstacle)
                        _InterlockedIncrement(&obstacle->refCount);
                }
                BSReadWriteLock_UnlockRead(&NavMeshArray_ArrayAccessLock);

                for (uint32_t t = 0; t < obstacle->taskCount; ++t)
                {
                    Task* task = obstacle->tasks[t];
                    if (task->kind == 1 && task->target)
                    {
                        RefObject* ref = task->target;
                        _InterlockedIncrement(&ref->refCount);
                        long refRemaining = _InterlockedDecrement(&ref->refCount);
                        if (refRemaining == 0)
                            ref->unk08();
                    }
                }
                long obstacleRemaining = _InterlockedDecrement(&obstacle->refCount);
                if (obstacleRemaining == 0)
                    obstacle->unk00(1);
            }
        }
    }
}
}   // namespace ns_NavMeshObstacleManager_CheckTasks
