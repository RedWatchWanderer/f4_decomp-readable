#pragma once
#include "f4_common.h"

class BGSArtObject;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class NiAVObject;
class NiNode;
class NiPoint3;
class ReferenceEffect;
class TESEffectShader;
class TESObjectREFR;
// src: PC_PDB_2019 ReferenceEffectController
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
    virtual void HandleEvent(const BSFixedString &);
    virtual float GetElapsedTime() const;
    virtual float GetScale() const;
    virtual void SwitchAttachedRoot(NiNode *, NiNode *);
    virtual const NiPoint3 &GetSourcePosition() const;
    virtual bool GetUseSourcePosition() const;
    virtual bool GetNoInitialFlare() const;
    virtual bool GetEffectPersists() const;
    virtual bool GetGoryVisuals() const;
    virtual void RemoveHitEffect(ReferenceEffect *);
    virtual TESObjectREFR *GetTargetReference() const;
    virtual BGSArtObject *GetHitEffectArt() const;
    virtual TESEffectShader *GetHitEffectShader() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual NiAVObject *GetAttachRoot() const;
    virtual float GetParticleAttachExtent();
    virtual bool GetUseParticleAttachExtent() const;
    virtual bool GetDoParticles() const;
    virtual bool GetParticlesUseLocalSpace() const;
    virtual bool GetUseRootWorldRotate() const;
    virtual bool GetIsRootActor() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual bool EffectShouldFaceTarget() const;
    virtual TESObjectREFR *GetFacingTarget() const;
    virtual bool GetShaderUseParentCell() const;
    virtual bool EffectAttachesToCamera() const;
    virtual bool EffectRotatesWithCamera() const;
    virtual bool GetAllowTargetRoot() const;
    virtual bool IsReadyForAttach() const;
    virtual void SetWindPoint(const NiPoint3 &);
    virtual const NiPoint3 &GetWindPoint() const;
    virtual bool GetAllowNo3D() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
};
