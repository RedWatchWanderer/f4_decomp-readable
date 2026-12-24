// Functions of bspathfinding/MovementPlannerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>

// @f4 0x14253b780
namespace ns_MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres {
struct PathVector {
    float x, y, z;
    PathVector() {}
    PathVector(float x, float y, float z) : x(x), y(y), z(z) {}
    PathVector(const PathVector& v) : x(v.x), y(v.y), z(v.z) {}
    PathVector operator-(const PathVector& v) const { return PathVector(x-v.x, y-v.y, z-v.z); }
    PathVector operator+(const PathVector& v) const { return PathVector(x+v.x, y+v.y, z+v.z); }
    float squaredLength() const { return y*y + x*x + z*z; }
    float dot(const PathVector& v) const { return x*v.x + y*v.y + z*v.z; }
};
struct MovingObstacle {
    PathVector position;
    float radius;
    PathVector velocity;
    void VelocityObstacle_ObstacleMovingSphere_dtor();
    bool VelocityObstacle_ObstacleMovingSphere_CheckVelocity(const PathVector&, const PathVector&, float&, float&) const;
};
struct ObstaclePage {
    MovingObstacle obstacles[32];
    ObstaclePage* next;
};
struct ObstacleIterator {
    const MovingObstacle* item;
    const ObstaclePage* page;
    ObstacleIterator(const MovingObstacle* p, const ObstaclePage* b) : item(p), page(b) {}
    void advance() {
        ++item;
        if (item >= page->obstacles + 32) {
            page = page->next;
            if (page) item = page->obstacles;
        }
    }
};
struct ObstacleList {
    void* allocator;
    ObstaclePage* firstPage;
    ObstaclePage** tailLink;
    ObstaclePage* lastPage;
    ObstaclePage* sparePages;
    MovingObstacle* finish;
    MovingObstacle* first;

    ObstacleIterator end() const {
        const MovingObstacle* p = finish;
        if (lastPage && p >= lastPage->obstacles + 32 && lastPage->next) p = lastPage->next->obstacles;
        return ObstacleIterator(p, 0);
    }
    ObstacleIterator begin() const {
        return first == finish ? end() : ObstacleIterator(firstPage ? first : 0, firstPage);
    }
};
extern float fMinMoveSpeedSqrS_MovementPlannerArbiter;
bool MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(const ObstacleList& obstacles, const PathVector& position,
                   const PathVector& velocity, bool movingOnly, float& time) {
    float earliest = FLT_MAX;
    bool clear = true;
    for (ObstacleIterator it = obstacles.begin(), end = obstacles.end(); it.item != end.item; it.advance()) {
        MovingObstacle obstacle = *it.item;
        float entry = FLT_MAX, exit = FLT_MAX;
        if ((!movingOnly || obstacle.velocity.squaredLength() >= fMinMoveSpeedSqrS_MovementPlannerArbiter) &&
            !obstacle.VelocityObstacle_ObstacleMovingSphere_CheckVelocity(position, velocity, entry, exit)) {
            if (entry <= 0.0f) {
                if ((obstacle.velocity + velocity).dot(obstacle.position - position) > 0.0f) {
                    clear = false;
                    earliest = 0.0f;
                }
            } else if (entry < earliest) {
                clear = false;
                earliest = entry;
            }
        }
        if (earliest <= 0.0f) {
            obstacle.VelocityObstacle_ObstacleMovingSphere_dtor();
            break;
        }
        obstacle.VelocityObstacle_ObstacleMovingSphere_dtor();
    }
    if (!clear) time = earliest;
    return clear;
}
}   // namespace ns_MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres
