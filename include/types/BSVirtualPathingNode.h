// BSVirtualPathingNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"

class BSPathingLocation;
class BSPathingStreamWrite;

class BSVirtualPathingNode
{
public:
    void Write(BSPathingStreamWrite &) const;
    void SetLocation(BSPathingLocation &);
    BSPathingLocation &GetLocation();
    const BSPathingLocation &GetLocation() const;
    bool IsVirtualTeleportDoorNode() const;

    BSPathingLocation Location;   // 0x0
    __declspec(align(8)) uint8_t spActionAtNode[0x8];   // BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>, 0x30
};   // 0x38
