// Functions of Umbra/SceneBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428a8560
namespace ns_Umbra_SceneBounds_ctor {
namespace Umbra {

class QueryContext;
class IndexList;

// src: reasoned
class Vector3 {
public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float x, y, z;
};

// src: reasoned
class AABB {
public:
    AABB() : m_min(FLT_MAX, FLT_MAX, FLT_MAX), m_max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    Vector3 m_min;
    Vector3 m_max;
};

// src: PDB 1.10.155
class SceneBounds {
public:
    SceneBounds(QueryContext& ctx, const IndexList* list, const Vector3* points, int count);

    void init(QueryContext& ctx, const IndexList* list, const Vector3* points, int count);

    AABB m_bounds;  // src: reasoned
};

SceneBounds::SceneBounds(QueryContext& ctx, const IndexList* list, const Vector3* points, int count)
{
    init(ctx, list, points, count);
}

}
}   // namespace ns_Umbra_SceneBounds_ctor
