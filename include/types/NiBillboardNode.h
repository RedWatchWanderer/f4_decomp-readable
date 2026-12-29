// NiBillboardNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiTFlags.h"
#include "types/NiNode.h"

class NiCamera;
class NiPoint3;
class NiRTTI;
class NiUpdateData;

class NiBillboardNode : public NiNode
{
public:
    virtual ~NiBillboardNode();
    virtual const NiRTTI *GetRTTI() const;
    void SetMode(int);
    int GetMode() const;
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData *);
    void RotateToCamera(const NiCamera *);
    bool RotateToCenter(const NiCamera *, const NiPoint3 &, NiPoint3 &, NiPoint3 &, NiPoint3 &);

    NiTFlags<unsigned short,NiBillboardNode> m_uFlags;   // 0x140
};   // 0x150
