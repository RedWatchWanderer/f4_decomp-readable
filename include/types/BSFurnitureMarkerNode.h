// BSFurnitureMarkerNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiExtraData.h"

class BSFurnitureMarker;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSFurnitureMarkerNode : public NiExtraData
{
public:
    virtual ~BSFurnitureMarkerNode();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(BSFurnitureMarkerNode *, NiCloningProcess &);
    static NiObject *CreateObject();

    BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator> MarkersA;   // 0x18
};   // 0x30
