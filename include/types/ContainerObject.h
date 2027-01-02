// ContainerObject: class, one entry of a container: how many, of what, with which extra data
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"

class ContainerItemExtra;
class TESBoundObject;
class TESForm;

class ContainerObject
{
public:
    ContainerObject();
    ~ContainerObject();
    void InitItem(TESForm *);
    bool Compare(ContainerObject *);
    void Copy(ContainerObject *);
    int i_count;   // 0x0
    TESBoundObject *pObj;   // 0x8
    ContainerItemExtra *pItemExtra;   // 0x10
};   // 0x18
