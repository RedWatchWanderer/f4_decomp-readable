// Functions of shared/misc/BGSDecalManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x140180860
namespace ns_BGSDecalManager_AddDecal {
// src: PC_PDB_2019 0x140180860

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern const __m128 DirectX_g_XMInfinity;   // all lanes +infinity

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    NiPoint3A operator-(const NiPoint3A& arPoint) const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x)));
        return kResult;
    }
    float Length() const
    {
        __m128 kSq = _mm_load_ps(&x);
        kSq = _mm_mul_ps(kSq, kSq);
        __m128 kT = _mm_shuffle_ps(kSq, kSq, 0x66);
        kSq = _mm_add_ss(kSq, kT);
        kT = _mm_shuffle_ps(kT, kT, 0x55);
        kSq = _mm_add_ss(kSq, kT);
        kSq = _mm_shuffle_ps(kSq, kSq, 0);
        __m128 kLen = _mm_sqrt_ps(kSq);
        kLen = _mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, kLen), kLen);
        return _mm_cvtss_f32(kLen);
    }

    float x;
    float y;
    float z;
    float w;
};

class NiAVObject : public NiRefObject {
public:
    unsigned char pad010[0x108 - 0x10];
    uint64_t uiFlags;   // 0x108
};

class NiNode : public NiAVObject {
};

class BSFadeNode : public NiNode {
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);
};

class PlayerCharacter {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual NiAVObject* Get3D(bool abFirstPerson);

    unsigned char pad008[0xd0 - 8];
    NiPoint3A kLocation;   // 0xd0
};

extern PlayerCharacter* pPlayer_2;

class DECAL_CREATION_DATA {
public:
    unsigned char pad000[0x30];
    NiPoint3A pOrigin;                 // 0x30
    NiPoint3A pDirection;              // 0x40
    NiPoint3A pSurfaceNormal;          // 0x50
    uint32_t hObjRefr;                 // 0x60
    NiPointer<NiAVObject> spAVObj;     // 0x68
    unsigned char pad070[0xd3 - 0x70];
    bool bModelSpace;                  // 0xd3
    unsigned char pad0d4[4];
    unsigned int uiSceneGraphIndex;    // 0xd8
    float fDecalLifetime;              // 0xdc
    bool bDynamic;                     // 0xe0
    bool bUseGbufferNormal;            // 0xe1
};

class BGSDecalGroup {
public:
    void AddDecalID(unsigned int auiID);
};

template <class T, class Op>
class BSTSingletonSDM {
public:
    bool bInitialized;
};
class BSTSingletonSDMOpStaticBuffer;

extern SettingT<INISettingCollection> BGSDecalManager_bDecals;   // bDecals
extern SettingT<INISettingCollection> BGSDecalManager_bForceAllDecals;   // bForceAllDecals
extern SettingT<INIPrefSettingCollection> BGSDecalManager_iMaxDecalsPerFrame;   // iMaxDecalsPerFrame
extern SettingT<GameSettingCollection> fDecalLODStart;   // the decal distance

namespace {
    struct DoAddDecal {
        DoAddDecal(DECAL_CREATION_DATA& arData, unsigned int auiCount, bool abForce, bool abSceneGraph)
            : pData(&arData), uiCount(auiCount), uiAdded(0), bForce(abForce), bSceneGraph(abSceneGraph) {}

        DECAL_CREATION_DATA* pData;
        unsigned int uiCount;
        unsigned int uiAdded;
        bool bForce;
        bool bSceneGraph;
    };
}

void BSVisit_TraverseScenegraphAVObjects_DoAddDecal(NiAVObject* apObject, DoAddDecal& arFunctor);

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void AddDecal(DECAL_CREATION_DATA& arDecalData, bool abForceAdd, BGSDecalGroup* apDecalGroup);
    unsigned int InitializeNonSkinnedDecal(DECAL_CREATION_DATA& arDecalData, bool abForceAdd);

    unsigned int uiDecalsThisFrame;         // 0x4
    unsigned int uiSkinnedDecalsThisFrame;  // 0x8
    unsigned int uiDecalCount;              // 0xc
    unsigned int uiSkinnedDecalCount;       // 0x10
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_48;

void BGSDecalManager::AddDecal(DECAL_CREATION_DATA& arDecalData, bool abForceAdd, BGSDecalGroup* apDecalGroup)
{
    MemoryContextScope kContext(0x21);
    if (!BGSDecalManager_bDecals.uValue.b && !abForceAdd)
        return;
    NiPoint3A kDiff = arDecalData.pOrigin - pPlayer_2->kLocation;
    if (kDiff.Length() > fDecalLODStart.uValue.f && !arDecalData.bModelSpace && !abForceAdd)
        return;
    if (arDecalData.spAVObj && !arDecalData.bDynamic) {
        NiAVObject* p3D = pPlayer_2->Get3D(true);
        if (arDecalData.spAVObj != p3D) {
            DoAddDecal doAddDecalFunctor(arDecalData, uiSkinnedDecalsThisFrame, BGSDecalManager_bForceAllDecals.uValue.b | abForceAdd,
                                         arDecalData.uiSceneGraphIndex > 0);
            BSVisit_TraverseScenegraphAVObjects_DoAddDecal(arDecalData.spAVObj, doAddDecalFunctor);
        }
    } else if (uiDecalsThisFrame < BGSDecalManager_iMaxDecalsPerFrame.uValue.u || abForceAdd) {
        unsigned int uiID = BSTSingletonSDMBase_pinstanceS_48->InitializeNonSkinnedDecal(arDecalData, abForceAdd);
        if (uiID != (unsigned int)-1) {
            ++uiDecalsThisFrame;
            if (apDecalGroup)
                apDecalGroup->AddDecalID(uiID);
        }
    }
    BSFadeNode* pFadeNode = BSFadeNode::FindParentFadeNode(arDecalData.spAVObj);
    if (pFadeNode) {
        pFadeNode->IncRefCount();
        pFadeNode->uiFlags &= ~0x40000000ULL;
        pFadeNode->DecRefCount();
    }
}
}   // namespace ns_BGSDecalManager_AddDecal
