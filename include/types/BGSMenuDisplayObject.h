// BGSMenuDisplayObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class TESBoundObject;
class TESForm;

class BGSMenuDisplayObject : public BaseFormComponent
{
public:
    virtual ~BGSMenuDisplayObject();
    virtual TESBoundObject *GetMenuDisplayObject() const;
    static BGSMenuDisplayObject *GetFormAsMenuDisplayObject(TESForm *);

    TESBoundObject *pMenuDispObject;   // 0x8
};   // 0x10
