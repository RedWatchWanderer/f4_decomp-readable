// BSFurnitureMarker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BGSKeyword;

class BSFurnitureMarker
{
public:
    NiPoint3 Position;   // 0x0
    BGSKeyword *pActorMustHaveKeyword;   // 0x10
    float Heading;   // 0x18
    unsigned int AllowedAnimations;   // 0x1c
};   // 0x20
