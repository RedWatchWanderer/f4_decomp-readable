// BSShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "types/NiShadeProperty.h"

class BSEffectShaderData;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class BSShaderMaterial;
class BSShaderPropertyLightData;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiPoint2;
class NiRTTI;
class NiStream;
class NiTexture;

class BSShaderProperty : public NiShadeProperty
{
public:
    virtual ~BSShaderProperty();
    virtual void *GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual void *GetRenderPasses_ShadowMapOrMask(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual void *GetRenderPasses_LocalMap(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual BSRenderPass *CreateVatsMaskRenderPass(BSGeometry *);
    virtual unsigned short GetNumberofPasses(BSGeometry *);
    virtual BSRenderPass *GetRenderDepthPass(BSGeometry *);
    virtual bool CanMerge(const BSShaderProperty *) const;
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha() const;
    virtual const BSFixedString &GetRootName() const;
    virtual void ForEachTexture();
    virtual int QShader() const;
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty *ClarifyShader(BSGeometry *, bool, bool);
    virtual NiTexture *GetBaseTexture() const;
    virtual void *GetWaterFogPassList(BSGeometry *);
    virtual bool AcceptsEffectData() const;
    virtual void PrecacheTextures();
    virtual unsigned int DetermineUtilityShaderDecl() const;
    virtual unsigned int GetMaterialType() const;
    virtual void DoClearRenderPasses();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSShaderProperty *, NiCloningProcess &);
    void LoadBinary(NiStream &, BSShaderMaterial *);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void PostLinkObject(NiStream &);
    virtual bool SetupGeometry(BSGeometry *);
    void *GetDebugRenderPasses(BSGeometry *, unsigned int);
    bool GetFlag(unsigned int) const;
    void SetFlag(unsigned int, bool);
    void SetAlpha(float);
    float GetAlpha() const;
    const BSFadeNode *QFadeNode() const;
    BSFadeNode *GetFadeNode() const;
    BSShaderPropertyLightData *QLightData();
    const BSShaderPropertyLightData *QLightData() const;
    void ClearRenderPasses();
    void SetMaterial(BSShaderMaterial *, bool);
    void SetTexCoordOffset(const NiPoint2 &);
    void SetTexCoordScale(const NiPoint2 &);
    static void SetMotionBlurRecurse(NiAVObject *, bool);
    static bool SetFlagRecurse(NiAVObject *, int, bool, bool, int);
    static int MakePassState(unsigned int, unsigned int);
    static bool ProcessFadingLODFeature(float, float, float, float, float &, int &);
    static bool ProcessFadingLODFeature(float, float, float, float &);
    static bool ProcessLODFeature(float, float, float, int &);

    float fAlpha;   // 0x28
    int iLastRenderPassState;   // 0x2c
    unsigned __int64 ulFlags;   // 0x30
    __declspec(align(8)) uint8_t kRenderPassList[0x8];   // BSShaderProperty::RenderPassArray, 0x38
    __declspec(align(8)) uint8_t kDebugRenderPassList[0x8];   // BSShaderProperty::RenderPassArray, 0x40
    BSFadeNode *pFadeNode;   // 0x48
    BSEffectShaderData *pEffectData;   // 0x50
    BSShaderMaterial *pMaterial;   // 0x58
    unsigned int uiLastAccumTime;   // 0x60
    float fLODFade;   // 0x64
    BSNonReentrantSpinLock ClearRenderPassesLock;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *GetSilhouetteRenderPass(BSGeometry *);
    void SetFlags(unsigned __int64);
    float GetFadeAlpha() const;
    const BSEffectShaderData *QEffectShaderData() const;
    void SetPreRegisteredMaterial(BSShaderMaterial *);
    BSShaderMaterial *GetWritableMaterial();
    static void ToggleMotionBlurRecurse(NiAVObject *);
    void SetLastAccumTime(unsigned int);
};   // 0x70
