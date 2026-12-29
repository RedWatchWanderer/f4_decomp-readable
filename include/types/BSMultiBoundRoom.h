// BSMultiBoundRoom: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BSMultiBoundNode.h"

class BSLight;
class NiPoint3;
class NiRTTI;

class BSMultiBoundRoom : public BSMultiBoundNode
{
public:
    virtual ~BSMultiBoundRoom();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool QPointWithin(const NiPoint3 &);
    virtual void UpdateWorldBound();

    __declspec(align(8)) uint8_t kPortalList[0x18];   // NiTPointerList<BSPortal *>, 0x150
    __declspec(align(8)) uint8_t lOccluderList[0x18];   // NiTPointerList<BSOcclusionShape *>, 0x168
    __declspec(align(8)) uint8_t kJoinedMultiBoundList[0x18];   // NiTPointerList<NiPointer<BSMultiBound> >, 0x180
    BSTArray<BSLight *,BSTArrayHeapAllocator> kLights;   // 0x198
};   // 0x1b0
