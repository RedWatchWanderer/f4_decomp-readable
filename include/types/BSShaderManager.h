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
};   // 0x1
