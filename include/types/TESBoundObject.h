// TESBoundObject: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/TESObject.h"

class Actor;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class BSFixedString;
class NiAVObject;
class TBO_InstanceData;
class TESObjectREFR;

class TESBoundObject : public TESObject
{
public:
    virtual ~TESBoundObject();
    virtual TBO_InstanceData *CreateInstanceData(const TBO_InstanceData *) const;
    virtual const TBO_InstanceData *GetBaseInstanceData() const;
    virtual bool GetAttachedMarkersVisible(NiAVObject *) const;
    virtual void SetAttachedMarkersVisible(NiAVObject *, bool);
    virtual bool QSupportsCountPerInstance() const;
    virtual void SetObjectVoiceType(BGSVoiceType *);
    virtual BGSVoiceType *GetObjectVoiceType() const;
    virtual BGSSoundDescriptorForm *GetSoundForTag(const BSFixedString &) const;
    virtual void Clone3D(TESObjectREFR *, void *);   // NiPointer<NiAVObject> &
    virtual bool ReplaceModel(const char *);
    virtual bool GetActivateText(TESObjectREFR *, void *);   // BSStringT<char,-1,DynamicMemoryManagementPol> &
    virtual int CalculateDoFavor(Actor *, bool, TESObjectREFR *, float) const;
    virtual void HandleRemoveItemFromContainer(TESObjectREFR *);
    virtual void OnRemove3D(NiAVObject *);
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
};
