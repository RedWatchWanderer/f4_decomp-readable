// Functions of game/ai/combat/CombatState in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14108e0e0
namespace ns_CombatState_IsLocationUnreachable {
struct Cell;
struct WorldPoint
{
    float x;
    float y;
    float z;
    Cell* cell;
};

struct TimedPoint
{
    WorldPoint position;
    float time;
};

struct PointHistory
{
    TimedPoint* points;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void RemoveUnordered(uint32_t index);
};

struct PositionTracker
{
    PointHistory& History()
    {
        const size_t historyOffset = 0x98;
        return *reinterpret_cast<PointHistory*>(reinterpret_cast<char*>(this) + historyOffset);
    }
};

extern float AITimer_fTimer;
float BGSWorldLocation_GetDistanceSquared(const WorldPoint* left, const WorldPoint* right);
void BSTArrayBase_MoveItems(uint32_t* count, TimedPoint* points, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

inline void PointHistory::RemoveUnordered(uint32_t index)
{
    const uint32_t following = count - index - 1;
    const uint32_t moveCount = following < 1 ? following : 1;
    BSTArrayBase_MoveItems(&count, points, index, count - moveCount, moveCount, sizeof(TimedPoint));
    --count;
}

bool CombatState_IsLocationUnreachable(PositionTracker* tracker, const WorldPoint* position, float radius)
{
    if (radius == -1.0f)
        radius = 16384.0f;
    else
        radius *= radius;

    for (uint32_t index = 0; index < tracker->History().count; ++index)
    {
        TimedPoint& point = tracker->History().points[index];
        if (AITimer_fTimer - point.time > 10.0f)
        {
            tracker->History().RemoveUnordered(index);
            --index;
        }
        else if (!(BGSWorldLocation_GetDistanceSquared(&point.position, position) >= radius))
            return true;
    }
    return false;
}
}   // namespace ns_CombatState_IsLocationUnreachable
