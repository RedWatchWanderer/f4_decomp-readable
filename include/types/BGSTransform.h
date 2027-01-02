// BGSTransform: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"

class NiAVObject;
class TESFile;

class BGSTransform : public TESForm
{
public:
    struct TransformData;
    struct TransformData
    {
    public:
        TransformData();
        NiPoint3 Position;   // 0x0
        NiPoint3 Rotation;   // 0xc
        float fScale;   // 0x18
        float MinZoom;   // 0x1c
        float MaxZoom;   // 0x20
    };   // size 0x24
    // virtual functions of this class in vftable order
    virtual ~BGSTransform();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    BGSTransform();
    void ApplyTo3D(NiAVObject *);
    bool QRotateAroundOrigin() const;
    void SetRotateAroundOrigin(bool);
    const BGSTransform::TransformData * QData() const;
    static const unsigned int uiTypeID;
    BGSTransform::TransformData Data;   // 0x20
};   // size 0x48

static_assert(sizeof(BGSTransform) == 0x48, "sizeof(BGSTransform)");
static_assert(offsetof(BGSTransform, Data) == 0x20, "offsetof(BGSTransform, Data)");
