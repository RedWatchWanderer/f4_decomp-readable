// Functions of bsshader/BSShadowDirectionalLight in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiMatrix3.h"
#include <new>
#include <math.h>

// @f4 0x1428ca1b0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_BSShadowDirectionalLight_ctor {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS

template<class T, class Allocator=BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {};
class NiVisibleArray;
class BSCompoundFrustum;
class BSShaderAccumulator;
class BSPortalGraphEntry { public: BSPortalGraphEntry(); };
class NiCamera : public NiRefObject { public: NiCamera(); };

// src: CommonLibF4 NiCullingProcess and BSCullingProcess layouts
struct NiFrustum {
    float left,right,top,bottom,nearPlane,farPlane;
    bool orthographic;
};
struct CullingPlane { NiPoint3 normal; float constant; };
struct FrustumPlanes { CullingPlane planes[6]; unsigned int activePlanes; unsigned int pad64[3]; };
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    bool useVirtualAppend;
    NiVisibleArray* visibleSet;
    NiCamera* camera;
    NiFrustum frustum;
    FrustumPlanes planes, customCullPlanes;
    bool cameraRelatedUpdates, updateAccumulateFlag, ignorePreprocess, bCustomCullPlanes;
};
class BSCullingProcess : public NiCullingProcess {
public:
    BSCullingProcess(NiVisibleArray*);
    unsigned char roomSharedMap[0x30];
    BSPortalGraphEntry* portalGraphEntry;
    unsigned int cullMode, typeStack[10], CTStackIndex;
    BSCompoundFrustum* compoundFrustum;
    BSShaderAccumulator* accumulator;
    bool recurseToGeometry;
};
class NiAVObject;
class NiBound;
class BSGeometryListCullingProcess : public BSCullingProcess {
public:
    BSGeometryListCullingProcess(NiVisibleArray*);
    BSTArray<NiAVObject*> collectedGeometry;
    BSTArray<unsigned int> alphaGroupStartIndices,alphaGroupEndIndices;
    BSTArray<const NiBound*> alphaGroupBounds;
    BSTArray<bool> alphaGroupFlags;
    const NiBound* currentBound;
    unsigned int currentAccumulatorIndex;
};
namespace BSGraphics {
class RenderTargetManager {
public:
    unsigned int QShadowMapArrayDepthStencil();
};
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

template<class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void operator=(T* value) {
        T* old=m_pObject;
        if (old!=value) {
            if(value) value->IncRefCount();
            m_pObject=value;
            if(old) old->DecRefCount();
        }
    }
    T* m_pObject;
};
class NiLight;
class BSMultiBoundRoom;
class BSPortal;
class BSPortalGraph;
// src: CommonLibF4 (Fallout 4 Community Shaders), BSLight and shadow map layouts
class BSLight : public NiRefObject {
public:
    virtual ~BSLight();
    enum eShape { DIRECTIONAL=1 };
    void SetShape(eShape,float,float,float,float,float,float);
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight();
    float currentFade, luminance;
    unsigned int cullResult;
    unsigned char unk01C[0x44];
    NiMatrix3 rotation;
    unsigned char unk090[0x10];
    union {
        float angularExponent;
        struct { float center[3], halfExtents[3]; } box;
        struct { float exponent, cosineCutoff; unsigned char unk08[0x10]; } cone;
    };
    NiPointer<NiLight> light;
    void* associationHead;
    void* associationTail;
    unsigned int associationCount;
    void* associationAllocator;
    BSSpinLock associationLock;
    unsigned char unk0E8[8];
    BSTArray<BSMultiBoundRoom*> rooms;
    BSTArray<BSPortal*> portals;
    unsigned char unk120[0x18];
    BSPortalGraph* portalGraph;
    BSCullingProcess* cullingProcess;
    NiPointer<NiAVObject> spotConeGeometry;
    unsigned char unk150[8];
    void* projectedTexture;
    unsigned char unk160[0x11];
    bool specialList, field172, portalStrict;
    unsigned char unk174;
    bool field175, affectWater, field177, specular, attenuationOnly, zeroRoughness, suppressRim;
    unsigned char unk17C[2];
    bool excludeFromPointLuminance;
    unsigned int shape;
    unsigned char unk184[0xc];
};
class BSShadowLight : public BSLight {
public:
    BSShadowLight();
    virtual void SetShadowMapCount(unsigned int);
    struct ShadowMap {
        float worldToShadow[4][4];
        NiCamera* camera;
        BSShaderAccumulator* accumulator;
        unsigned int depthStencilTarget, arraySlice;
        FrustumPlanes clipPlanes;
        float worldUnitsPerTexel;
        int gridQuantizer;
        int viewport[4];
        BSCullingProcess* cullingProcess;
        unsigned char unkE8;
        bool isFirstMap, isLastMap;
    };

    unsigned int shadowMapCount;
    ShadowMap* shadowMapData;
    unsigned int shadowMapDataCapacity;
    unsigned char unk1A4[4];
    unsigned int shadowMapDataSize;
    unsigned char unk1AC[0xc];
    BSTArray<NiPointer<NiAVObject> > shadowCasters;
    float shadowDepthBias;
    unsigned char unk1D4[8];
    bool godrayEmitter;
    float godrayIntensity, godrayNearClip;
    unsigned int godrayGridResolution;
    unsigned char unk1EC[0x14];
};

class BSShadowDirectionalLight : public BSShadowLight {
public:
    BSShadowDirectionalLight(unsigned int aiSplitCount);
    __declspec(align(16)) NiPoint3A kSunVector, kLastSunVector;
    float fSunUpdate;
    __declspec(align(16)) NiPoint3A kLastViewVector, kLastViewPos;
    float fsplits[4];
    NiPoint3 splitbounds[4][2];
    NiPointer<NiCamera> spFullFrustumCamera;
    BSGeometryListCullingProcess* pFullFrustumCullProc;
    bool bClipSpacePlanesReady;
};

static_assert(sizeof(BSGeometryListCullingProcess)==0x228,"geometry list");
static_assert(sizeof(BSShadowLight)==0x200,"shadow light");
static_assert(offsetof(BSCullingProcess, ignorePreprocess)==0x11e,"culling preprocess");
static_assert(offsetof(BSCullingProcess, portalGraphEntry)==0x150,"portal graph");
static_assert(offsetof(BSCullingProcess, recurseToGeometry)==0x198,"geometry recursion");
static_assert(sizeof(BSShadowLight::ShadowMap)==0xf0,"shadow map");
static_assert(offsetof(BSShadowDirectionalLight, fsplits)==0x250,"splits");
static_assert(sizeof(BSShadowDirectionalLight)==0x2e0,"directional light");
extern __declspec(thread) unsigned int etMemContextS_2;
// The sun-angle cosine is initialized once, on construction of the first light.
static float fCosSunUpdateThreshold = -1.0f;
extern float fSunUpdateThreshold_uValue_str,DEG_TO_RAD_BSShadowDirectionalLight,fShadowBiasScale_uValue_str;
extern NiPoint3 NiPoint3_UNIT_X;
namespace {
inline float clampAngle(float v, const float& low, const float& high) { if (!(v>=low)) v=low; if (v>high) return high; return v; }
class ScopedLightMemory {
public:
    ScopedLightMemory() : previous(etMemContextS_2) { etMemContextS_2=27; }
    ~ScopedLightMemory() { etMemContextS_2=previous; }
private:
    unsigned int previous;
};
}

// src: PC_PDB_2019 0x1428ca1b0
BSShadowDirectionalLight::BSShadowDirectionalLight(unsigned int aiSplitCount) {

    ScopedLightMemory context;
    memset(fsplits,0,sizeof(fsplits));
    if (!(fCosSunUpdateThreshold>=0.0f)) {
        const float degrees=clampAngle(fSunUpdateThreshold_uValue_str,0.0f,90.0f);
        fCosSunUpdateThreshold=cosf(DEG_TO_RAD_BSShadowDirectionalLight*degrees);
    }
    SetShadowMapCount(aiSplitCount);
    for(unsigned int i=0;i<shadowMapCount;++i) {
        void* storage=MemoryManager::Instance().Allocate(0x1a0,0,false);
        shadowMapData[i].cullingProcess=storage ? new(storage) BSCullingProcess(0) : 0;
        shadowMapData[i].cullingProcess->ignorePreprocess=true;
        storage=MemoryManager::Instance().Allocate(0x148,0,false);
        shadowMapData[i].cullingProcess->portalGraphEntry=storage ? new(storage) BSPortalGraphEntry : 0;
        shadowMapData[i].isFirstMap=(i==0);
        shadowMapData[i].isLastMap=(i==shadowMapCount-1);
        ShadowMap& map=shadowMapData[i];
        map.depthStencilTarget=BSGraphics_gRenderTargetManager.QShadowMapArrayDepthStencil();
        shadowMapData[i].arraySlice=i;
    }
    fSunUpdate=0.0f;
    kSunVector=-NiPoint3::UNIT_Z;
    kLastSunVector=-NiPoint3::UNIT_Z;
    kLastViewVector=NiPoint3_UNIT_X;
    kLastViewPos=NiPoint3::ZERO;
    void* storage=MemoryManager::Instance().Allocate(0x228,0,false);
    BSGeometryListCullingProcess* cull=storage ? new(storage) BSGeometryListCullingProcess(0) : 0;
    pFullFrustumCullProc=cull;
    cull->recurseToGeometry=false;
    storage=MemoryManager::Instance().Allocate(0x1a0,16,true);
    spFullFrustumCamera=storage ? new(storage) NiCamera : 0;
    shadowDepthBias=fShadowBiasScale_uValue_str*60.0f;
    bClipSpacePlanesReady=false;
    SetShape(DIRECTIONAL,0,0,0,1,1,1);
}

}   // namespace ns_BSShadowDirectionalLight_ctor
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
