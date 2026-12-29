// NiGeometry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class BSMultiIndexTriShape;
class NiCloningProcess;
class NiGeometryData;
class NiMatrix3;
class NiPoint3;
class NiProperty;
class NiRTTI;
class NiSkinInstance;
class NiStream;

class NiGeometry : public NiAVObject
{
public:
    virtual ~NiGeometry();
    virtual BSMultiIndexTriShape *IsMultiIndexTriShape();
    virtual unsigned int GetRenderableTris(unsigned int);
    virtual void SetModelData(NiGeometryData *);
    virtual void ApplyTransform(const NiMatrix3 &, const NiPoint3 &, bool);
    virtual void CalculateNormals();
    virtual void CalculateConsistency(bool);
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void SetSelectiveUpdateFlags(bool &, bool, bool &);
    bool FixNormals(NiGeometry *, float, bool, bool);
    virtual void UpdateWorldBound();

    NiPointer<NiProperty> spProperties[2];   // 0x120
    NiPointer<NiGeometryData> m_spModelData;   // 0x130
    NiPointer<NiSkinInstance> m_spSkinInstance;   // 0x138
    void *pRendererData;   // 0x140
};   // 0x150
