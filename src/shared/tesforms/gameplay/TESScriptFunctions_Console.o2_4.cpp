// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BSFixedString.h"
#include <type_traits>
#include <stdlib.h>
#include <string.h>

// @f4 0x140518080
namespace ns_Script_ToggleSafeZoneFunction {
// Always true (a trivial override).
bool Script_ToggleSafeZoneFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleSafeZoneFunction

// @f4 0x140518090
namespace ns_Script_ToggleSkyFunction {
class BGSLocalizedString {
    const char* pData;
};

class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    // Flag accessor names are inferred.
    bool ShowsSky() const { return (sCellFlags >> 7) & 1; }
    bool UsesExteriorLighting() const { return (sCellFlags >> 8) & 1; }

    unsigned short sCellFlags;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;
class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    void SetAtmosphere(TESObjectCELL* apCell);

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
};
extern TES* tes_2;

class Sky {
public:
    // Mode enumerator names inferred from the interior cell flags.
    enum SKY_MODE { None, Interior, InteriorSky, Full };
    static Sky* GetInstance();
    void SetMode(SKY_MODE aeMode);

    virtual ~Sky();
    // Partial layout: the members before 0x36C are placeholders (meaning unknown).
    uint64_t uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    uint64_t uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    uint64_t uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    uint64_t uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    uint64_t uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    uint64_t uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    uint64_t uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    uint64_t uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    uint64_t uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0;
    uint64_t uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210;
    uint64_t uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240;
    uint64_t uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270;
    uint64_t uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0;
    uint64_t uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8, uiUnknown2D0;
    uint64_t uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300;
    uint64_t uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330;
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint32_t uiUnknown368;  // meaning unknown
    // SetMode stores its argument here (name is a guess).
    SKY_MODE eMode;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_54;
extern __declspec(thread) bool Script_m_bSystemOutput;

struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

class Script {
public:
    static bool ToggleSkyFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140518090
bool Script::ToggleSkyFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Sky::SKY_MODE mode;
    if (Sky::GetInstance()->eMode == Sky::None) {
        TESObjectCELL* cell = tes_2->pInteriorCell;
        mode = Sky::Full;
        if (cell) {
            if (!cell->ShowsSky())
                mode = Sky::Interior;
            else if (!cell->UsesExteriorLighting())
                mode = Sky::InteriorSky;
        }
        Sky::GetInstance()->SetMode(mode);
        tes_2->SetAtmosphere(cell);
    } else {
        mode = Sky::None;
        Sky::GetInstance()->SetMode(mode);
    }

    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_54->PrintLine("Sky -> %s", mode == Sky::None ? "Off" : "On");
    return true;
}
}   // namespace ns_Script_ToggleSkyFunction

// @f4 0x140518170
namespace ns_Script_ToggleCollisionFunction {
uint64_t TES_ToggleCollision(uint64_t);
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t, uint64_t);
uint64_t TESObjectREFR_GetNoCollision(uint64_t);
uint64_t TESObjectREFR_SetNoCollision(uint64_t, bool);

extern uint64_t tes_2;
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern uint8_t TES_bCollisionDisable;
extern uint64_t BSTSingletonSDMBase_pinstanceS_54;
extern unsigned char string_241[];
extern unsigned char string_240[];
extern unsigned char string_285[];

uint8_t Script_ToggleCollisionFunction(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg3 == 0)) {
        const uint64_t callResult171 = TESObjectREFR_GetNoCollision(arg3);
        TESObjectREFR_SetNoCollision(arg3, static_cast<uint8_t>(callResult171) == 0);
    } else {
        const uint64_t value431 = tes_2;
        TES_ToggleCollision(value431);
        const uint8_t value791 = Script_m_bSystemOutput;
        if (!(value791 == 0)) {
            const uint8_t value851 = TES_bCollisionDisable;
            const uint64_t value921 = BSTSingletonSDMBase_pinstanceS_54;
            ConsoleLog_PrintLine(value921, reinterpret_cast<uintptr_t>(string_285), (value851 != 0) ? reinterpret_cast<uintptr_t>(string_241) : reinterpret_cast<uintptr_t>(string_240));
        }
    }
    return 1;
}
}   // namespace ns_Script_ToggleCollisionFunction

// @f4 0x140518200
namespace ns_Script_ToggleWireframeFunction {
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void ConsoleLog_PrintLine(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_54;
// Whether the console prints the results of its commands on this thread.  src: reasoned
extern __declspec(thread) bool Script_m_bSystemOutput;
// The words the console prints for a switch that is on and off.  src: reasoned
extern const char string_240[];
extern const char string_241[];

// A console script.  src: RTTI
class Script {
public:
    // Script::ToggleWireframeFunction  // src: modding community (Buffout 4 PDB)
    static bool ToggleWireframeFunction(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// The renderer's debug switches.  src: reasoned
struct RendererDebug {
    uint8_t pad000[0x226];
    bool wireframe;         // src: reasoned (+0x226)
    bool wireframeChanged;  // src: reasoned (+0x227)
};

// The renderer's debug switches.  src: reasoned
extern RendererDebug* BSShaderManager_St;

// The console command that turns wireframe drawing on or off.
bool Script::ToggleWireframeFunction(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, uint32_t&)
{
    RendererDebug* renderer = BSShaderManager_St;
    renderer->wireframeChanged = false;
    renderer->wireframe = !renderer->wireframe;
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("Wireframe -> %s", !renderer->wireframe ? string_241 : string_240);
    }
    return true;
}
}   // namespace ns_Script_ToggleWireframeFunction

// @f4 0x140518280
namespace ns_Script_ToggleDebugTextFunction {
// Always true (a trivial override).
bool Script_ToggleDebugTextFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleDebugTextFunction

// @f4 0x140518290
namespace ns_Script_ToggleEventLogFunction {
// Always true (a trivial override).
bool Script_ToggleEventLogFunction()
{
    return true;
}
}   // namespace ns_Script_ToggleEventLogFunction

// @f4 0x1405182a0
namespace ns_Script_SetDebugTextFunction {
// Always true (a trivial override).
bool Script_SetDebugTextFunction()
{
    return true;
}
}   // namespace ns_Script_SetDebugTextFunction

// @f4 0x1405182b0
namespace ns_Script_GetDebugTextFunction {
// Always true (a trivial override).
bool Script_GetDebugTextFunction()
{
    return true;
}
}   // namespace ns_Script_GetDebugTextFunction

// @f4 0x1405182c0
namespace ns_Script_RunMemoryPass {
// Always true (a trivial override).
bool Script_RunMemoryPass()
{
    return true;
}
}   // namespace ns_Script_RunMemoryPass

// @f4 0x1405182d0
namespace ns_Script_ToggleLiteBriteFunction {
extern uint8_t BSShaderManager_St_bLiteBrite;

uint8_t Script_ToggleLiteBriteFunction()
{
    const uint8_t value1 = BSShaderManager_St_bLiteBrite;
    BSShaderManager_St_bLiteBrite = static_cast<uint8_t>(value1 == 0);
    return 1;
}
}   // namespace ns_Script_ToggleLiteBriteFunction

// @f4 0x1405182f0
namespace ns_Script_ShowScenegraphFunction {
// Always true (a trivial override).
bool Script_ShowScenegraphFunction()
{
    return true;
}
}   // namespace ns_Script_ShowScenegraphFunction

// @f4 0x140518300
namespace ns_Script_ShowFullScenegraphFunction {
// Always true (a trivial override).
bool Script_ShowFullScenegraphFunction()
{
    return true;
}
}   // namespace ns_Script_ShowFullScenegraphFunction

// @f4 0x140518310
namespace ns_Script_ToggleLODLandFunction {
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class NiRTTI;
class NiStream;
class NiCloningProcess;
class NiObjectGroup;
class NiViewerStringsArray;
class NiUpdateData;
class NiCullingProcess;
class NiAVObject;
class BSFlattenedBoneTree;
class BSFlattenedBoneRef;

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;  // src: reasoned (NiPoint3's x, y, z plus w)
};

class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& arMat)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&arMat.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&arMat.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&arMat.m_pEntry[2].x));
    }
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];  // src: reasoned (Gamebryo NiMatrix3 rows)

};

class NiTransform
{
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsEffect();
    virtual void* IsLight();
    virtual void* IsNiCamera();
    virtual void* IsBoneNode();
    virtual void* IsParticleSystem();
    virtual void* IsLODNode();
    virtual void* IsBSLODTriShape();
    virtual void* IsFlattenedBoneTree();
    virtual void* IsShaderProperty();
    virtual void* IsAlphaProperty();
    virtual void* IsVertexDesc();
    virtual void* IsWaterObject();
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    virtual void LoadBinary(NiStream& arStream);
    virtual void LinkObject(NiStream& arStream);
    virtual bool RegisterStreamables(NiStream& arStream);
    virtual void SaveBinary(NiStream& arStream);
    virtual bool IsEqual(NiObject* apObject);
    virtual void ProcessClone(NiCloningProcess& arCloning);
    virtual void PostLinkObject(NiStream& arStream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* apGroup);
    virtual void* IsControllerManager();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(void* apOp);
    virtual void AttachProperty(void* apProperty);
    virtual void SetMaterialNeedsUpdate(bool abNeedsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool abFlag);
    virtual void SetSelectiveUpdateFlags(bool& arSelectiveUpdate, bool abSelectiveUpdateTransforms, bool& arRigid);
    virtual void SetSelectiveUpdatePropertyControllers(bool abFlag);
    virtual void SetAppCulled(bool abAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class NiCamera : public NiAVObject
{
};

class BSSceneGraph
{
public:
    std::aligned_storage<0x140, 8>::type sceneGraphData;  // src: reasoned (scene graph members preceding the camera)
    NiCamera* spCamera;
};

class TESObjectREFR;
class TESWorldSpace;
class TES;
class PlayerCharacter
{
public:
    std::aligned_storage<0x8b0, 8>::type playerData;  // src: reasoned (player members preceding the cached worldspace)
    TESWorldSpace* pCachedWorldSpace;  // src: reasoned (fallback worldspace of the player)
};

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
};

class BGSTerrainManager
{
public:
    struct CullState
    {
        bool bCullRoot;       // src: reasoned (set by "all")
        bool bCullLand;
        bool bCullTrees;
        bool bCullObjects;
        bool bCullInstanced;
    };

    enum UPDATE_TYPE
    {
        UPDATE_TYPE_0,
        UPDATE_TYPE_1,
        UPDATE_TYPE_2  // src: reasoned (value used for a forced update)
    };

    void SetCullState(const CullState& arState);
    void Update(const NiPoint3& arPos, const UPDATE_TYPE& arType, bool abFlag);

    std::aligned_storage<0x35, 1>::type terrainData;  // src: reasoned (terrain manager members preceding the cull state)
    CullState kActiveCullState;   // src: reasoned
    bool bHasActiveCullState;     // src: reasoned
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};


extern TES* tes_2;
extern PlayerCharacter* pPlayer_2;
extern const char* sWorldDefaultWorldSpace_G_uValue_str;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_54;
extern NiAVObject* BGSTerrainManager_spWaterNode;
extern BSSceneGraph* Main_spWorldRoot;
extern const char string_290[];

void BGSTerrainManager_RestoreCullState(BGSTerrainManager* apManager);
TESWorldSpace* TESForm_GetFormByEditorID_char(const char* apEditorID);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, ...);
    static bool ToggleLODLandFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140518310
bool Script::ToggleLODLandFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char param2[512];
    char param1[512];
    char param0[512];
    char input[512];
    param2[0] = 0;
    param1[0] = 0;
    param0[0] = 0;
    input[0] = 0;

    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
            apScript, apScriptLocals, input, param0, param1, param2))
    {
        return false;
    }

    TESWorldSpace* pWorld = tes_2->GetWorldSpace();
    if (!pWorld)
    {
        pWorld = pPlayer_2->pCachedWorldSpace;
        if (!pWorld)
        {
            pWorld = TESForm_GetFormByEditorID_char(sWorldDefaultWorldSpace_G_uValue_str);
        }
    }
    BGSTerrainManager* pManager = 0;
    if (pWorld)
    {
        pManager = pWorld->GetTerrainManager(false);
    }
    if (!pManager)
    {
        return true;
    }
    {
        bool bToggleWater = pManager->bHasActiveCullState;
        if (bToggleWater)
        {
            if (&pManager->kActiveCullState)
            {
                BSTSingletonSDMBase_pinstanceS_54->PrintLine("Re-enabling LOD.");
                BGSTerrainManager_RestoreCullState(pManager);
                goto finished;
            }
            bToggleWater = false;
        }
        else
        {
            bToggleWater = false;
        }
        {
            BGSTerrainManager::CullState cs;
            cs.bCullRoot = false;
            cs.bCullLand = false;
            cs.bCullTrees = false;
            cs.bCullObjects = false;
            cs.bCullInstanced = false;

            if (!input[0] || !strcmp(input, "all"))
            {
                BSTSingletonSDMBase_pinstanceS_54->PrintLine("Toggling all LOD.");
                bToggleWater = true;
                cs.bCullRoot = true;
            }
            if (!strcmp(input, "water"))
            {
                BSTSingletonSDMBase_pinstanceS_54->PrintLine("Toggling water.");
                bToggleWater = true;
            }
            if (!strcmp(input, "land"))
            {
                BSTSingletonSDMBase_pinstanceS_54->PrintLine("Toggling land.");
                cs.bCullLand = true;
            }
            if (!strcmp(input, "trees"))
            {
                BSTSingletonSDMBase_pinstanceS_54->PrintLine("Toggling trees.");
                cs.bCullTrees = true;
            }
            if (!strcmp(input, "objects") || !strcmp(input, "buildings"))
            {
                BSTSingletonSDMBase_pinstanceS_54->PrintLine("Toggling objects.");
                cs.bCullObjects = true;
            }
            if (!strcmp(input, "inst"))
            {
                BSTSingletonSDMBase_pinstanceS_54->PrintLine("Toggling instanced LOD.");
                cs.bCullInstanced = true;
            }

            if (!bToggleWater && !cs.bCullLand && !cs.bCullObjects && !cs.bCullTrees && !cs.bCullInstanced &&
                !cs.bCullRoot)
            {
                BSTSingletonSDMBase_pinstanceS_54->PrintLine(string_290);
            }
            else
            {
                if (BGSTerrainManager_spWaterNode && bToggleWater)
                {
                    BGSTerrainManager_spWaterNode->SetAppCulled(!(BGSTerrainManager_spWaterNode->m_uFlags & 1));
                }
                pManager->SetCullState(cs);
                BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_TYPE_2;
                pManager->Update(Main_spWorldRoot->spCamera->m_kWorld.translate, eType, false);
            }
        }
    }
finished:
    return true;
}
}   // namespace ns_Script_ToggleLODLandFunction

// @f4 0x140518e10
namespace ns_Script_CharacterLight {
struct LightingReference;
struct LightingNode;

struct LightingRefVTable {
    void* formSlots[58];
    const char* (*getEditorID)(LightingReference*);
    void* referenceSlots[80];
    LightingNode* (*get3DForView)(LightingReference*, bool firstPerson);
    LightingNode* (*get3D)(LightingReference*);
};

struct LightingReference {
    LightingRefVTable* methods;
    unsigned char referenceState[0xd8];
    LightingReference* baseObject;
};

struct LightingConsole {
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern LightingConsole* BSTSingletonSDMBase_pinstanceS_54;
extern LightingReference* pPlayer_2;
extern bool BSShaderManager_St_CharacterLightEnabled;
extern float BSShaderManager_St_CharacterLightParams_r;
extern float BSShaderManager_St_CharacterLightParams_g;
extern bool Script_ParseParameters(void*, void*, unsigned int*, LightingReference*, void*, void*, void*, ...);
extern void BSShaderProperty_SetFlagRecurse(LightingNode*, unsigned int, bool, bool, unsigned int);

bool Script_CharacterLight(void* params, void* scriptData, LightingReference* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned int* offset)
{
    char command[512], amount[512], thirdArg[512], fourthArg[512];
    command[0] = amount[0] = thirdArg[0] = fourthArg[0] = 0;
    if (params && !Script_ParseParameters(params, scriptData, offset, subject, containingRef, script, locals,
                                 command, amount, thirdArg, fourthArg))
        return false;
    if (!params || !command[0]) {
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("cl - character light. usage:");
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine(" cl [on|off|toggle] - enable/disable globally (currently %s)", BSShaderManager_St_CharacterLightEnabled ? "ON" : "OFF");
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine(" cl apply - apply character lighting to selected ref");
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine(" cl remove - remove character lighting from selected ref");
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine(" cl rim <amount> - alter rim brightness (currently %f)", BSShaderManager_St_CharacterLightParams_r);
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine(" cl fill <amount> - alter fill brightness (currently %f)", BSShaderManager_St_CharacterLightParams_g);
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine(" cl [fpon|fpoff] - enable/disable on player first person geometry");
    } else if (strcmp(command, "toggle") == 0) {
        BSShaderManager_St_CharacterLightEnabled = !BSShaderManager_St_CharacterLightEnabled;
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("Character lighting is now %s.", BSShaderManager_St_CharacterLightEnabled ? "ON" : "OFF");
    } else if (strcmp(command, "on") == 0) {
        BSShaderManager_St_CharacterLightEnabled = true;
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("Character lighting is now ON.");
    } else if (strcmp(command, "off") == 0) {
        BSShaderManager_St_CharacterLightEnabled = false;
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("Character lighting is now OFF.");
    } else if (strcmp(command, "apply") == 0) {
        if (subject && subject->methods->get3D(subject)) {
            BSShaderProperty_SetFlagRecurse(subject->methods->get3D(subject), 28, true, false, 54);
            LightingConsole* console = BSTSingletonSDMBase_pinstanceS_54;
            console->ConsoleLog_PrintLine("Added character lighting to %s (%s).",
                    subject->methods->getEditorID(subject), subject->baseObject->methods->getEditorID(subject->baseObject));
        } else {
            BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("Nothing selected.");
        }
    } else if (strcmp(command, "remove") == 0) {
        if (subject && subject->methods->get3D(subject)) {
            BSShaderProperty_SetFlagRecurse(subject->methods->get3D(subject), 28, false, false, 54);
            LightingConsole* console = BSTSingletonSDMBase_pinstanceS_54;
            console->ConsoleLog_PrintLine("Removed character lighting from %s (%s).",
                    subject->methods->getEditorID(subject), subject->baseObject->methods->getEditorID(subject->baseObject));
        } else {
            BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("Nothing selected.");
        }
    } else if (strcmp(command, "rim") == 0) {
        float previous = BSShaderManager_St_CharacterLightParams_r;
        BSShaderManager_St_CharacterLightParams_r = static_cast<float>(atof(amount));
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("Changed character light RIM strength from %f to %f", previous, BSShaderManager_St_CharacterLightParams_r);
    } else if (strcmp(command, "fill") == 0) {
        float previous = BSShaderManager_St_CharacterLightParams_g;
        BSShaderManager_St_CharacterLightParams_g = static_cast<float>(atof(amount));
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("Changed character light FILL strength from %f to %f", previous, BSShaderManager_St_CharacterLightParams_g);
    } else if (strcmp(command, "fpon") == 0) {
        BSShaderProperty_SetFlagRecurse(pPlayer_2->methods->get3DForView(pPlayer_2, true), 28, true, false, 54);
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("Character light ENABLED on player first person.");
    } else if (strcmp(command, "fpoff") == 0) {
        BSShaderProperty_SetFlagRecurse(pPlayer_2->methods->get3DForView(pPlayer_2, true), 28, false, false, 54);
        BSTSingletonSDMBase_pinstanceS_54->ConsoleLog_PrintLine("Character light DISABLED on player first person.");
    }
    return true;
}
}   // namespace ns_Script_CharacterLight
