// BGSCameraShot: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "types/TESImageSpaceModifiableForm.h"
#include "types/TESModel.h"

class NiAVObject;
class NiPoint3;
class TESFile;
class TESObjectREFR;

class BGSCameraShot : public TESForm, public TESModel, public TESImageSpaceModifiableForm
{
public:
    virtual ~BGSCameraShot();
    virtual bool Load(TESFile *);
    void InitCamera(TESObjectREFR *, TESObjectREFR *, float, int, float, float);
    bool IsInitialized() const;
    void FreeCamera();
    void SetCameraLocation(NiAVObject *);
    void SetCameraTarget(NiAVObject *);
    void SetCameraLocationRef(TESObjectREFR *);
    void SetCameraTargetRef(TESObjectREFR *);
    void Update(float, NiPoint3);
    NiPoint3 GetTargetPos();
    NiAVObject *GetLocationNode() const;
    NiAVObject *GetTargetNode() const;
    NiAVObject *GetImagespaceTarget() const;

    __declspec(align(8)) uint8_t Data[0x40];   // BGSCameraShot::CAMERA_SHOT_DATA, 0x60
    TESCondition Conditions;   // 0xa0
};   // 0xa8
