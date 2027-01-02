// hknpCollisionCacheDestructReason: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"


struct hknpCollisionCacheDestructReason
{
public:
    enum Enum
    {
        AABBS_DONT_OVERLAP = 0,
        OBJECTS_TOO_FAR = 1,
        BODY_IS_INVALID = 2,
        SHAPE_TAG_CHANGED = 3,
        CACHE_DISABLED = 4,
        CACHE_DEACTIVATED = 5,
        CACHE_DELETED_BY_USER = 6,
        CACHE_DUPLICATED_ENTRY_FOUND = 7,
        BODY_MOTION_CHANGED = 8,
    };
};   // size 0x1

static_assert(sizeof(hknpCollisionCacheDestructReason) == 0x1, "sizeof(hknpCollisionCacheDestructReason)");
