#pragma once
#include "f4_common.h"

struct Vector3 {
    float x;
    float y;
    float z;
    Vector3 operator-(const Vector3& pt) const { Vector3 r; r.x = x - pt.x; r.y = y - pt.y; r.z = z - pt.z; return r; }
};
