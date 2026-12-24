// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>

// @f4 0x1407c0ec0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BGSTerrainManager_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiAVObject;

class BSFixedString {
public:
    BSFixedString(const char* pcText);
    ~BSFixedString();

    void* pData;
};

class NiAVObject : public NiRefObject {
public:
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();

    static void* operator new(size_t blocksize) {
        return MemoryManager::Instance().Allocate(blocksize, 0x10, true);
    }

    uint8_t unknown010[0x18];
    NiNode* m_pkParent;
    uint8_t unknown030[0x8c];
    float unknown0bc;
    uint8_t unknown0c0[0x48];
    uint64_t m_uFlags;
    uint8_t unknown110[0x10];
};

class NiNode : public NiAVObject {
public:
    NiNode(unsigned int auiNumChildren);

    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    uint8_t unknown120[0x20];
};

void NiObjectNET_SetName_NiObjectNET_2(NiAVObject* apObject, BSFixedString&& aName); // NiObjectNET::SetName

template <class T>
class NiPointer {
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            T* pOldObject = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& aOther) { return *this = aOther.pObject; }

    T* pObject;
};

class TESWorldSpace : public TESForm {
public:
    virtual const char* GetFormEditorID() const;
};

struct BGSTerrainSettings {
    ~BGSTerrainSettings() {}

    bool bHasLOD;
    uint8_t unknown001;
    short sMinX;
    short sMinY;
    uint8_t unknown006[2];
    unsigned int uiDimension;
    unsigned int uiMinLevelWithData;
    unsigned int uiMaxLevelWithData;
};

class BGSTerrainManager;
class BGSTerrainNode;

class BGSTerrainUtils {
public:
    static BGSTerrainSettings ReadSettingsFile(const char* pcFileName);
};

class BSPrecomputedVisibility {
public:
    class MultiCellVisibilityData {
    public:
        void RegisterDynamicObject(NiAVObject* apObject);
    };
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiReserve) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(static_cast<BSTArrayHeapAllocator*>(this));
        InitialReserve(functor, auiReserve, sizeof(T));
    }
};

enum MEM_CONTEXT {
    MC_51 = 0x51
};

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine) : m_ePreviousContext(static_cast<MEM_CONTEXT>(etMemContextS_2)) {
        etMemContextS_2 = memContext;
    }
    ~AutoMemContext() { etMemContextS_2 = m_ePreviousContext; }

    MEM_CONTEXT m_ePreviousContext;
};

struct TerrainLock {
    TerrainLock() : owningThread(0), lockCount(0) {}

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

class BGSTerrainManager {
public:
    struct CullState {
        CullState()
            : bCullRoot(false), unknown001(false), unknown002(false), bCullObjects(false), unknown004(false) {}

        bool bCullRoot;
        bool unknown001;
        bool unknown002;
        bool bCullObjects;
        bool unknown004;
    };

    struct QuickCullData {
        uint8_t unknown000[0x20];
    };

    BGSTerrainManager(TESWorldSpace* apWorld);

    bool bMapMode;
    uint8_t unknown001[7];
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
    unsigned int iTreeLevel;
    CullState SavedCullState;
    CullState ActiveCullState;
    bool bCullActive;
    bool bNeedsImmediateUpdate;
    bool bInitialUpdateDone;
    bool bHasLOD;
    uint8_t unknown03e[2];
    QuickCullData CullData;
    bool bStaticDataLoaded;
    uint8_t unknown061[7];
    BSTArray<BGSTerrainNode*> UpdateNodes;
    unsigned int uiNextUpdateNode;
    uint8_t unknown084[4];
    BSTArray<BGSTerrainNode*> ImmediateUpdates;
    TerrainLock ImmediateUpdateLock;
    bool bLockedLOD;
    uint8_t unknown0a9[3];
    unsigned int uiLockedTerrainLOD;
    unsigned int uiLockedObjectLOD;
    unsigned int uiTotalChildNodes;
    unsigned char* pChildNodeBufferStart;
    unsigned char* pChildNodeBufferCurr;
    unsigned char* pChildNodeBufferEnd;
    unsigned int uiNodeCount;
    unsigned int LoadedRectUpdateDelay;
    NiPoint3 InteriorAdjustedOffset;
    uint8_t unknown0e4[4];
    BSTArray<BGSTerrainNode*> FadeNodeA;

private:
    unsigned char* InitChildNodeBuffer();
};

class BGSTerrainNode {
public:
    BGSTerrainNode(BGSTerrainManager* apManager, BGSTerrainNode* apParent, short asCellX, short asCellY, unsigned int auiLevel);
    static void RefreshSettings();

    uint8_t unknown000[0x50];
};

struct SceneRootHolder {
    uint8_t unknown000[0x28];
    NiPointer<NiNode> spRootNode;
};

extern NiPointer<NiNode> BGSTerrainManager_spLODRoot; // BGSTerrainManager::spLODRoot (src: PC_PDB_2019)
extern NiPointer<NiNode> BGSTerrainManager_spLODLandRoot; // BGSTerrainManager::spLODLandRoot (src: PC_PDB_2019)
extern NiPointer<NiNode> BGSTerrainManager_spLODObjectRoot; // BGSTerrainManager::spLODObjectRoot (src: PC_PDB_2019)
extern NiPointer<NiNode> BGSTerrainManager_spLODLandRootPerLevel[4]; // BGSTerrainManager::spLODLandRootPerLevel (src: PC_PDB_2019)
extern NiPointer<NiNode> BGSTerrainManager_spLODObjectRootPerLevel[4]; // BGSTerrainManager::spLODObjectRootPerLevel (src: PC_PDB_2019)
extern BSTArray<BGSTerrainNode*>* BGSTerrainManager_pUpdateManager;
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_31;
extern SceneRootHolder* tes_2;

// src: PC_PDB_2019 0x1407c0ec0
BGSTerrainManager::BGSTerrainManager(TESWorldSpace* apWorld)
    : bMapMode(false), SavedCullState(), ActiveCullState(), bInitialUpdateDone(false), bStaticDataLoaded(false),
      UpdateNodes(), uiNextUpdateNode(0), ImmediateUpdates(), ImmediateUpdateLock(), uiTotalChildNodes(0),
      pChildNodeBufferStart(0), pChildNodeBufferCurr(0), pChildNodeBufferEnd(0), uiNodeCount(0),
      LoadedRectUpdateDelay(0), InteriorAdjustedOffset(NiPoint3::ZERO), FadeNodeA(16)
{
    AutoMemContext memContext(MC_51, false, 0, 0); // Q14: holds the previous memory context and restores it at exit (the PDB lists no such local); 1912 B with it, 1840 B without
    BGSTerrainNode::RefreshSettings();
    bHasLOD = false;
    bLockedLOD = false;
    bCullActive = false;
    pWorld = apWorld;

    BGSTerrainSettings settings = BGSTerrainUtils::ReadSettingsFile(apWorld->GetFormEditorID());
    iMinLevel = settings.uiMinLevelWithData;
    iSegmentedBlockLevel = 4;
    iMaxLevel = settings.uiMaxLevelWithData;
    iTreeLevel = 4;
    iRootLevel = settings.uiDimension;
    sMinCellX = settings.sMinX;
    sMinCellY = settings.sMinY;

    if (settings.bHasLOD) {
        unsigned char* pNodeMemory = InitChildNodeBuffer(); // Q14: holds the child-buffer memory (or null) for the fallback allocation and construction (the PDB lists no such local); 1912 B with it, 1921 B spelled through the node's allocation operator
        pRootNode = new (pNodeMemory ? pNodeMemory : static_cast<unsigned char*>(MemoryManager::Instance().Allocate(sizeof(BGSTerrainNode), 0, false))) BGSTerrainNode(this, 0, settings.sMinX, settings.sMinY, settings.uiDimension);
        bHasLOD = true;
    } else {
        pRootNode = 0;
    }

    if (!BGSTerrainManager_spLODRoot)
        BGSTerrainManager_spLODRoot = tes_2->spRootNode;

    if (BGSTerrainManager_spLODRoot) {
        NiNode* pLODRoot = BGSTerrainManager_spLODRoot; // Q14: holds the LOD root pointer for its two stores (the PDB lists no such local); 1912 B with it, 1921 B without
        pLODRoot->m_uFlags |= 0x800;
        pLODRoot->unknown0bc = 1.0f;
        NiNode* pParent = BGSTerrainManager_spLODRoot->m_pkParent; // Q14: holds the parent pointer for its two stores (the PDB lists no such local); 1912 B with it, 1928 B without
        pParent->m_uFlags |= 0x800;
        pParent->unknown0bc = 1.0f;
    }

    bNeedsImmediateUpdate = false;

    if (!BGSTerrainManager_spLODLandRoot && BGSTerrainManager_spLODRoot) {
        BGSTerrainManager_spLODLandRoot = new NiNode(0);
        NiObjectNET_SetName_NiObjectNET_2(BGSTerrainManager_spLODLandRoot, BSFixedString("Land"));
        BGSTerrainManager_spLODRoot->AttachChild(BGSTerrainManager_spLODLandRoot, true);

        for (unsigned int i = 0; i < 4; ++i) {
            BGSTerrainManager_spLODLandRootPerLevel[i] = new NiNode(0);
            BGSTerrainManager_spLODLandRoot->AttachChild(BGSTerrainManager_spLODLandRootPerLevel[i], true);
        }

        NiObjectNET_SetName_NiObjectNET_2(BGSTerrainManager_spLODLandRootPerLevel[0], BSFixedString("4"));
        NiObjectNET_SetName_NiObjectNET_2(BGSTerrainManager_spLODLandRootPerLevel[1], BSFixedString("8"));
        NiObjectNET_SetName_NiObjectNET_2(BGSTerrainManager_spLODLandRootPerLevel[2], BSFixedString("16"));
        NiObjectNET_SetName_NiObjectNET_2(BGSTerrainManager_spLODLandRootPerLevel[3], BSFixedString("32"));

        BGSTerrainManager_spLODObjectRoot = new NiNode(0);
        NiObjectNET_SetName_NiObjectNET_2(BGSTerrainManager_spLODObjectRoot, BSFixedString("Objects"));
        BGSTerrainManager_spLODRoot->AttachChild(BGSTerrainManager_spLODObjectRoot, true);

        for (unsigned int i = 0; i < 4; ++i) {
            BGSTerrainManager_spLODObjectRootPerLevel[i] = new NiNode(0);
            BGSTerrainManager_spLODObjectRoot->AttachChild(BGSTerrainManager_spLODObjectRootPerLevel[i], true);
        }

        NiObjectNET_SetName_NiObjectNET_2(BGSTerrainManager_spLODObjectRootPerLevel[0], BSFixedString("4"));
        NiObjectNET_SetName_NiObjectNET_2(BGSTerrainManager_spLODObjectRootPerLevel[1], BSFixedString("8"));
        NiObjectNET_SetName_NiObjectNET_2(BGSTerrainManager_spLODObjectRootPerLevel[2], BSFixedString("16"));
        NiObjectNET_SetName_NiObjectNET_2(BGSTerrainManager_spLODObjectRootPerLevel[3], BSFixedString("32"));
    }

    if (BSTSingletonSDMBase_pinstanceS_31) {
        BSTSingletonSDMBase_pinstanceS_31->RegisterDynamicObject(BGSTerrainManager_spLODObjectRoot);
        BSTSingletonSDMBase_pinstanceS_31->RegisterDynamicObject(BGSTerrainManager_spLODLandRoot);
    }

    if (!BGSTerrainManager_pUpdateManager) {
        BGSTerrainManager_pUpdateManager = new (MemoryManager::Instance().Allocate(sizeof(BSTArray<BGSTerrainNode*>), 0, false)) BSTArray<BGSTerrainNode*>();
    }
}
}   // namespace ns_BGSTerrainManager_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
