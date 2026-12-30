// BSShaderManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class BSFogProperty;
class BSReloadShaderI;
class BSShader;
class BSShaderAccumulator;
class NiAVObject;
class NiColor;
class NiTexture;
class ShadowSceneNode;
struct tagRECT;

class NiNode;
class BSShaderManager
{
public:
    static BSShader *GetShader(const int);
    static void Initialize();
    static void GarbageCollectorAdd(NiAVObject *);
    static void UpdateTimers(bool);
    static void SetInterior(bool);
    static unsigned int QTextureTransformBufferIndex();
    static ShadowSceneNode *GetShadowSceneNode(int);
    static void SetFogProperty(int, BSFogProperty *);
    static BSFogProperty *GetFogProperty(int);
    static void GetTexture(const char *, bool, NiPointer<NiTexture> &, bool, bool, bool);
    static void SetRenderMode(unsigned int);
    static void SetFlatAmbientColor(const NiColor &);
    static void RegisterShaderLoader(const char *, BSReloadShaderI *);
    static void SetLoadedRange(tagRECT *);
    static BSShaderAccumulator *GetCurrentAccumulator();
    static void ClearAllShaderPassStages();
    static void SetFOV(float);
    static bool StartMapForInstancing();
    static void FinishInstancing();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void Free(bool);
    static void Reinitialize();
    static void RegisterStreamables();
    static void *GetShaderErrorCallback();
    static bool QGarbageCollectorCallbackSet();
    static float GetTimer(int);
    static float GetTimer(bool);
    static bool GetInterior();
    static void SetEmittanceRecurse(NiAVObject *, const NiColor &);
    static void SetExternalEmittanceRecurse(NiAVObject *, NiColor *);
    static bool GetLiteBrite();
    static unsigned int QTextureTransformFlipMode();
    static void SetCurrentSceneGraph(unsigned char);
    static void SetShadowSceneNode(int, ShadowSceneNode *);
    static bool ReloadTexture(const char *);
    static bool IsDepthRenderMode(unsigned int);
    static bool IsSilhouetteRenderMode(unsigned int);
    static int GetDebugMode();
    static void SetDirectionalAmbientColors(void *, const NiColor &, float);
    static void GetDirectionalAmbientColors(void *, bool);
    static void SetLocalDirectionalAmbientColors(void *);
    static void GetLocalDirectionalAmbientColors(void *, bool);
    static void UpdateSLIMode();
    static void ReloadShaders(const char *);
    static void ReloadShaders(bool);
    static void UnregisterShaderLoader(const char *);
    static void ClearAllRenderPasses();
    static void SetCurrentAccumulator(BSShaderAccumulator *);
    static void RecursiveSetForcedDarkness(NiAVObject *, float);
    static void AddToMapForInstancing(NiNode *);
};   // 0x1
