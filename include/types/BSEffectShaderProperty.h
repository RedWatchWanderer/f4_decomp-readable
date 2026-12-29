// BSEffectShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSShaderProperty.h"

class BSGeometry;
class BSParticleShaderCubeEmitter;
class BSRenderPass;
class BSShaderAccumulator;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiColor;
class NiObject;
class NiRTTI;
class NiStream;

class BSEffectShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSEffectShaderProperty();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void PostLinkObject(NiStream &);
    virtual bool SetupGeometry(BSGeometry *);
    virtual void *GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual BSRenderPass *CreateVatsMaskRenderPass(BSGeometry *);
    virtual void ClearUnusedMaterialValues();
    void LoadTextures(bool);
    static void SetBaseColorAlphaRecurse(NiAVObject *, const float);
    unsigned int DetermineTechniqueID(BSGeometry *, NiAlphaProperty *) const;

    BSParticleShaderCubeEmitter *pEnvCubeEmitter;   // 0x70
    const NiColor *pExternalEmitColor;   // 0x78
    unsigned int uiBaseTextureIndex;   // 0x80
};   // 0x88
