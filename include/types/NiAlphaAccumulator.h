// NiAlphaAccumulator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBackToFrontAccumulator.h"

class BSGeometry;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiAlphaAccumulator : public NiBackToFrontAccumulator
{
public:
    virtual ~NiAlphaAccumulator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual bool RegisterObject(BSGeometry *);

    bool m_bObserveNoSortHint;   // 0x50
    bool m_bSortByClosestPoint;   // 0x51
    bool m_bInterfaceSort;   // 0x52
};   // 0x58
