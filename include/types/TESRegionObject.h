// TESRegionObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESRegionObjectBase.h"

class TESForm;
class TESRegionObjectList;

class TESRegionObject : public TESRegionObjectBase
{
public:
    virtual ~TESRegionObject();
    virtual int GetID() const;
    virtual TESForm *GetObjectA() const;
    bool SetMinSlopeDegrees(const unsigned char);
    float GetDimension(bool, bool) const;
    void ConstrainData();
    TESRegionObject *Copy(bool, TESRegionObject *) const;
    static int ValidObject(TESForm *);

    TESForm *pForm;   // 0x8
    __declspec(align(8)) uint8_t Data[0x2c];   // TESRegionObject::REGION_OBJECT_DATA, 0x10
    TESRegionObjectList *pChildren;   // 0x40
    TESRegionObject *pParent;   // 0x48
};   // 0x50
