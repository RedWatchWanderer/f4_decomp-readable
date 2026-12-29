// ContainerObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ContainerItemExtra;
class TESBoundObject;

class ContainerObject
{
public:
    void Copy(ContainerObject *);

    int i_count;   // 0x0
    TESBoundObject *pObj;   // 0x8
    ContainerItemExtra *pItemExtra;   // 0x10
};   // 0x18
