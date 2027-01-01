// FurnitureAnimationFilterTypes
// src: PC_PDB_2019
#pragma once

enum FurnitureAnimationFilterTypes : unsigned int
{
    ANIMATION_FILTER_NONE,
    ANIMATION_FILTER_FRONT,
    ANIMATION_FILTER_REAR,
    ANIMATION_FILTER_RIGHT = 4,
    ANIMATION_FILTER_LEFT = 8,
    ANIMATION_FILTER_OTHER = 16,
    ANIMATION_FILTER_ALL = 0xffffffff,
};
