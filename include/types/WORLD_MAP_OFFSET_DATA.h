// WORLD_MAP_OFFSET_DATA: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"


struct WORLD_MAP_OFFSET_DATA
{
public:
    float fMapScale;   // 0x0
    float fMapOffsetX;   // 0x4
    float fMapOffsetY;   // 0x8
    float fMapOffsetZ;   // 0xc
};   // size 0x10

static_assert(sizeof(WORLD_MAP_OFFSET_DATA) == 0x10, "sizeof(WORLD_MAP_OFFSET_DATA)");
static_assert(offsetof(WORLD_MAP_OFFSET_DATA, fMapScale) == 0x0, "offsetof(WORLD_MAP_OFFSET_DATA, fMapScale)");
static_assert(offsetof(WORLD_MAP_OFFSET_DATA, fMapOffsetX) == 0x4, "offsetof(WORLD_MAP_OFFSET_DATA, fMapOffsetX)");
static_assert(offsetof(WORLD_MAP_OFFSET_DATA, fMapOffsetY) == 0x8, "offsetof(WORLD_MAP_OFFSET_DATA, fMapOffsetY)");
static_assert(offsetof(WORLD_MAP_OFFSET_DATA, fMapOffsetZ) == 0xc, "offsetof(WORLD_MAP_OFFSET_DATA, fMapOffsetZ)");
