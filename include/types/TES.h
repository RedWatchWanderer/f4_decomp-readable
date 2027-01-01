// TES: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not written, because a type in it has no shared header yet: 3 x member as padding, 2 x function: enum without a header, 2 x function: type not in the record, 1 x function: function pointer, 1 x function: template without a shared header, 1 x static member.
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray_inst.h"
#include "enums/ENUM_LOD_MULT.h"
#include "BSScrapArray.h"

class BGSKeyword;
class BGSLoadGameBuffer;
class BGSLocalizedString;
class BGSLocation;
class BGSMaterialType;
class BGSSaveGameBuffer;
class BSCullingProcess;
class BSGeometry;
struct GridCell;
class GridCellArray;
class LoadedAreaBound;
class NavMeshInfoMap;
class NiAVObject;
class NiColorA;
class NiDirectionalLight;
class NiFogProperty;
class NiNode;
class NiPoint3;
class NiTexture;
struct PositionPlayerEvent;
class QueuedFile;
class QueuedReference;
struct RunAnimationsParams;
class Sky;
class TESActorBase;
class TESBoundObject;
class TESLandTexture;
class TESObject;
class TESObjectCELL;
class TESObjectREFR;
class TESRegion;
class TESWorldSpace;
class bhkPickData;
struct tagPOINT;
struct tagRECT;
namespace BSJobs { class JobList; }
namespace BSResource { namespace Archive2 { class StreamOpenedEvent; }}

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent>
{
public:
    class ParticleObjectCache;
    enum PICKWORLD_NODE
    {
        PICKWORLD_ACTORS = 1,
        PICKWORLD_MARKERS = 2,
        PICKWORLD_LAND = 4,
        PICKWORLD_STATIC = 8,
        PICKWORLD_ACTIVE = 0x10,
        PICKWORLD_ALL = 0x1f,
    };
    enum TACMode
    {
        All = 0,
        MainWorldOnly = 1,
        OtherWorldsOnly = 2,
        InteriorsOnly = 3,
        SpecifiedWorldOnly = 4,
    };
    enum TAC_CONTROL
    {
        TAC_STOP = -1,
        TAC_CONTINUE = 0,
        TAC_ALL_STANDARD = 1,
        TAC_INTERIORS_STANDARD = 2,
        TAC_START_IN_CURRENT_CELL = 3,
        TAC_ALL_SAVES = 4,
        TAC_ALL_SAVES_AFTER_CHANGING_OBJECTS = 5,
        TAC_ALL_RENDER_TEST = 6,
        TAC_INTERIORS_RENDER_TEST = 7,
        TAC_REGION_FILTER = 8,
        TAC_ALL_FILE_USAGE = 9,
        TAC_ALL_GRAPHICS_TEST = 10,
        TAC_ALL_GRAPHICS_TEST_LIMITED = 11,
    };
    class ParticleObjectCache
    {
    public:
        ParticleObjectCache();
        TES::ParticleObjectCache * QNext();
        void SetNext(TES::ParticleObjectCache *);
        NiPointer<NiAVObject> spModel;   // 0x0
        NiPointer<NiAVObject> * pspClones;   // 0x8
        TES::ParticleObjectCache * pNext;   // 0x10
    };   // size 0x18
    // virtual functions of this class in vftable order
    virtual ~TES();
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::StreamOpenedEvent &, BSTEventSource<BSResource::Archive2::StreamOpenedEvent> *);
    TES(const char *, NiNode *, NiNode *, Sky *, NiNode *);
    void InitVars();
    NiNode * GetRoot();
    NiNode * GetLODLandRoot();
    NiNode * GetLODWaterRoot();
    GridCell * GetGridCell(unsigned int, unsigned int);
    NiDirectionalLight * GetLight();
    NiFogProperty * GetFog();
    TESObjectCELL * GetCurrentCell();
    GridCellArray * GetGridCellA();
    TESObjectCELL * GetSkyCell() const;
    void InitializeWater();
    void FreeWater();
    bool LoadAndBufferExterior(int, int, TESWorldSpace *, unsigned int);
    bool LoadAndBufferInterior(TESObjectCELL *);
    void InitGridCells(const NiPoint3 &, bool);
    void UpdateCurrentGridCell(const NiPoint3 &, bool, TESObjectCELL *);
    void HandleQueuedLoadedAreaShift();
    void UpdateLoadedAreaBound(bool);
    void ResizeGrid(unsigned int);
    void CleanUpUnusedTextures(bool);
    void UpdateCellAnimations(BSJobs::JobList *);
    void UpdateCellMainThread();
    void SyncCellActorHavok();
    void ClearAllCells(bool, bool);
    bool ClearOldestBufferedCell();
    void ClearOldestBufferedExterior(bool);
    bool HasCellToFree();
    void DetachAllCells();
    void ClearTransitionCells();
    void PurgeBufferedCells();
    unsigned int GetBufferedInteriorCount() const;
    unsigned int GetBufferedExteriorCount() const;
    void ClearCellsForWorld(TESWorldSpace *);
    bool IsCoordInLoadedArea(const NiPoint3 &);
    bool IsCellInLoadedArea(TESObjectCELL *, bool);
    bool IsCellLoaded(TESObjectCELL *, bool);
    void MoveInteriorCellToBufferPosition(TESObjectCELL *, unsigned int);
    void GetLoadedAreaRect(tagRECT &, float);
    TESObjectCELL * LineIntersectsLoadedCells(const NiPoint3 &, const NiPoint3 &, NiPoint3 &, float);
    static bool LineVsRect(const tagRECT &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &);
    TESObjectCELL * GetInterior() const;
    void SetInterior(TESObjectCELL *);
    void ClearWorldSpace();
    TESWorldSpace * GetWorldSpace() const;
    void SetWorldSpace(TESWorldSpace *, bool);
    void GetSaveGridXY(tagPOINT &);
    void SetSaveGridXY(const tagPOINT &);
    void LoadInterior(TESObjectCELL *, const NiPoint3 *);
    void LeaveInterior(const NiPoint3 *);
    GridCell * FindFirstGridCellWithWater();
    TESObjectCELL * GetGridCellCell(int, int);
    GridCell * GetGridCellForCell(TESObjectCELL *);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL *, NiPoint3 *);
    TESObjectCELL * GetCellForPoint(NiPoint3);
    void RunReferenceMovement();
    void RunAnimations(RunAnimationsParams &) const;
    void SetAtmosphere(TESObjectCELL *);
    void SetTestAllCellsCallbackData(void *);
    void SetTestAllCellsRegionFilter(TESRegion *);
    void TestAllCells(short, unsigned short, unsigned short, unsigned short, const char *, const char *);
    void ReportCellResults(short, bool, bool);
    void TestSubmergedObjects();
    bool CellTestRunning();
    bool CellTestRunning2();
    bool CellGraphicsTestRunning();
    bool CellListGraphicsTestRunning();
    bool SumbergedObjectTestRunning();
    void SetCellTestRunning(bool);
    void SetCellTestRunning2(bool);
    void RunCellTest(unsigned int);
    void TestCell(TESObjectCELL *, unsigned int, unsigned __int64);
    void BuildCountString(NiNode *);
    int GetFaceCount(NiNode *, bool);
    int GetLightCount(NiNode *);
    void CreateTextureImage(const char *, NiPointer<NiTexture> &, bool, bool, bool);
    void LoadGridCell(int, int, int, int);
    void LoadGridCell(TESObjectCELL *);
    void CancelMasterFileLoads();
    void ResumeMasterFileLoads();
    void LoadAllGrass();
    void RemoveAllGrass();
    void ClearDeadCountList();
    unsigned short GetDeadCount(TESActorBase *);
    void ClearDeadCount(TESActorBase *);
    void AddDeadCount(TESActorBase *, unsigned short);
    void SetShowCollisionBounds(bool);
    bool GetShowCollisionBounds();
    void ShowCollisionBounds(bool, bool);
    void ShowCollisionBox(NiNode *);
    void ToggleCollisionGeometry();
    void ShowCollisionGeometry(bool);
    void ShowWaterCurrentGeometry(bool);
    void TogglePrimitives();
    void SaveWorld(const char *);
    void SetShowLandBorders(bool);
    bool GetShowLandBorders();
    void ShowLandBorders(bool);
    void ShowCellNode(int, bool, bool);
    bool GetLandHeight(const NiPoint3 &, float &);
    bool GetLandNormal(const NiPoint3 &, NiPoint3 &, NiPoint3 &);
    bool GetLandColor(const NiPoint3 &, NiColorA &);
    BSGeometry * GetLandGeometry(const NiPoint3 &);
    TESLandTexture * GetLandTexture(const NiPoint3 &);
    unsigned int GetLandMaterialType(const NiPoint3 &);
    float GetLandFrictionValue(const NiPoint3 &);
    float GetLandRestitutionValue(const NiPoint3 &);
    bool LineVsLand(const NiPoint3 &, const NiPoint3 &, NiPoint3 &, float);
    unsigned int GetMaterialType(const NiPoint3 &);
    BGSMaterialType * GetMaterial(const NiPoint3 &);
    bool CanAttach3D(TESObjectREFR *);
    void PreCloneMove(TESObjectREFR *);
    void AttachModel(TESObjectREFR *, TESObjectCELL *, QueuedReference *, bool, NiAVObject *);
    void CleanTemp3D(TESObjectREFR *);
    void UpdateGridLights();
    float GetWaterHeight(const NiPoint3 &);
    Sky * GetSky();
    void HideSky();
    void ShowSky();
    void UpdateSky(const NiPoint3 &);
    void ShowLoadingMenu(BGSLocation *, bool, bool);
    void HideLoadingMenu(BGSLocation *, bool, float, bool);
    void ShowLoadingAreaMessage(const char *);
    void CullMarkers(bool);
    void CullMultibounds(bool);
    void SortExteriorBuffer();
    void MoveToEndOfExteriorBuffer(TESObjectCELL *);
    void RemoveCellFromExteriorBuffer(TESObjectCELL *, bool);
    void RemoveCellFromInteriorBuffer(TESObjectCELL *);
    void ToggleLoadFade();
    static bool ProcessVisibleBounds(NiNode *, bool);
    NiAVObject * Pick(bhkPickData &, bool);
    NiAVObject * Pick(bhkPickData &);
    const BGSLocalizedString & GetMapNameForLocation(const NiPoint3 &, TESWorldSpace *) const;
    static bool QCollisionDisableFlag();
    static void SetCollisionDisableFlag(bool);
    void ToggleCollision();
    void SetCollisionState(bool);
    void ClearPersistentRef3DInLoadedCells();
    void PreloadWorld(TESWorldSpace *, int, int, bool);
    void PreloadInterior(TESObjectCELL *);
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
    bool IsHandleInQueuedRefArray(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >);
    void InitGridCellArray(bool);
    void InitExteriorBuffer();
    int GetCurrentGridX();
    int GetCurrentGridY();
    void SetCurrentGridX(int);
    void SetCurrentGridY(int);
    int QSaveGridX() const;
    int QSaveGridY() const;
    unsigned int GetExteriorBufferSize() const;
    TESObjectCELL * GetExteriorBufferCellByIndex(unsigned int);
    unsigned int GetInteriorBufferSize() const;
    TESObjectCELL * GetInteriorBufferCellByIndex(unsigned int);
    static const BSTArray<TESObjectCELL *,BSTArrayHeapAllocator> & QTransitionCellA();
    static const BSTArray<TESObjectCELL *,BSTArrayHeapAllocator> & QPreloadedExtCellA();
    void QueueReferencesForAttachedCells();
    void UpdateFadeNodesForAttachedCells();
    void PreloadAddonNodes();
    void UnloadAddonNodes();
    void PreloadDefaultModels();
    void UnloadDefaultModels();
    void PreloadForms();
    void UnPreloadForms();
    void SetupTemporaryParticleCache();
    void AddTemporaryParticleObjectToCache(NiAVObject *);
    unsigned int GetUnusedCachedParticleObject(NiAVObject *, NiPointer<NiAVObject> &);
    void CleanupTemporaryParticleCache();
    static bool GetSelectivePurgeUnusedOnFastTravel();
    void SetAllowUnusedPurge(bool);
    bool GetAllowUnusedPurge();
    NavMeshInfoMap * GetNavMeshInfoMap();
    void SetNavMeshInfoMap(NavMeshInfoMap *);
    static void InitSDM();
    static void KillSDM();
    static void ClearOptimizationData();
    void UpdateMultiBoundVisibility(BSCullingProcess *);
    void ResetAllMultiBoundNodes(BSCullingProcess *, bool, bool);
    void AddMultiBoundsToDebugLines(BSCullingProcess *);
    void SetForceUpdateMultiBoundExterior(bool);
    static void RangedNodeVisibilityChangedCB(NiNode *, bool);
    static unsigned int RecursiveGetVertexCount(NiNode *, bool);
    static ENUM_LOD_MULT GetLODMult(TESObject *);
    void InitDistantTextureBlending();
    void ActivateAllSubmergedReferencesIslands();
    void IncrementPlaceableWaterCount();
    void DecrementPlaceableWaterCount();
    unsigned int QPlaceableWaterCount();
    static void InitFadeOutMultipliers();
    static bool QLoadingMenuOpen();
    static bool QLoadingMenuDisabled();
    static void DisableLoadingMenu(bool);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    bool FindClosestReferenceOfBaseObjectWithinRadius(const TESBoundObject &, const NiPoint3 &, float, NiPointer<TESObjectREFR> &) const;
    bool FindRandomReferenceOfBaseObjectWithinRadius(const TESBoundObject &, const NiPoint3 &, float, NiPointer<TESObjectREFR> &) const;
    const NiPointer<LoadedAreaBound> & QLoadedAreaBound() const;
    bool AllCellsInGridLoaded();
    bool AllCellsInGridLoaded(TESWorldSpace *, int, int);
    void SetMenuLoadThreadPrefs(bool);
protected:
    void CullGridCells(bool, const NiPoint3 *);
    void ReloadGridCells(bool);
    void GridArrayLoad();
    void DetachGridCells();
    bool IsTransitionCellBuffered(TESObjectCELL &);
    void AddToTransitionCellBuffer(TESObjectCELL &);
    bool IsExtCellPreloaded(TESObjectCELL &);
    void AddToPreloadedExtCellBuffer(TESObjectCELL &);
    bool IsBuffered(TESObjectCELL *);
    bool IsInteriorBuffered(TESObjectCELL *);
    void AddToBuffer(TESObjectCELL *);
    void AddToInteriorBuffer(TESObjectCELL *);
    unsigned int FreeInteriorBuffer(bool);
    bool IsExteriorBuffered(TESObjectCELL *);
    void AddToExteriorBuffer(TESObjectCELL *);
    unsigned int FreeExteriorBuffer(bool, TESWorldSpace *);
    void UpdateEdgeCellVisibility();
    void HideUnneededLandPasses();
    void SetHideLandBlendPassForGridCell(int, int, bool);
public:
    static bool bCollisionDisable;
    static bool bAllowRefDynamicHavok;
    static const bool pLandPassMaskA[5][5];
    static bool bLODFadeInProgress;
    static bool bLoadingMenuOpen;
    static bool bLoadingMenuDisabled;
    char pad010[0x8];   // GridDistantArray *pGridDistantA
    GridCellArray * pGridCellA;   // 0x18
    NiNode * pObjRoot;   // 0x20
    NiNode * pLODLandRoot;   // 0x28
    NiNode * pObjLODWaterRoot;   // 0x30
    NiDirectionalLight * pObjLight;   // 0x38
    NiFogProperty * pObjFog;   // 0x40
    int iCurrentGridX;   // 0x48
    int iCurrentGridY;   // 0x4c
    int iCurrentQueuedX;   // 0x50
    int iCurrentQueuedY;   // 0x54
    TESObjectCELL * pInteriorCell;   // 0x58
    TESObjectCELL ** pInteriorBuffer;   // 0x60
    TESObjectCELL ** pExteriorBuffer;   // 0x68
    unsigned int iTempInteriorBufferSize;   // 0x70
    unsigned int iTempExteriorBufferSize;   // 0x74
    int iSaveGridX;   // 0x78
    int iSaveGridY;   // 0x7c
    void (*pfnTACCallbackFunc)(TESObjectCELL *, void *, void *);   // 0x80
    void * pTACCallbackData;   // 0x88
    TESRegion * pTACRegionFilter;   // 0x90
    Sky * pSky;   // 0x98
    char pad0a0[0x10];   // BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers
    unsigned int iTotalToLoad;   // 0xb0
    unsigned int iLoaded;   // 0xb4
    unsigned __int64 CellCaptureStartTime;   // 0xb8
    bool bDisablePercentageUpdate;   // 0xc0
    bool bShowLANDborders;   // 0xc1
    bool bFadeWhenLoading;   // 0xc2
    bool bForceUpdateMultiBoundExterior;   // 0xc3
    bool bCollisionBoxes;   // 0xc4
    bool bRunningCellTests;   // 0xc5
    bool bRunningCellTests2;   // 0xc6
    bool bRunningGraphicsTests;   // 0xc7
    bool bRunningCellListGraphicsTests;   // 0xc8
    bool bRunningSubmergedObjectTest;   // 0xc9
    bool bAllowUnusedPurge;   // 0xca
    float fCell_delta_x;   // 0xcc
    float fCell_delta_y;   // 0xd0
    TESWorldSpace * pWorldSpace;   // 0xd8
    char pad0e0[0x18];   // BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator> DeadCount
    NiPointer<QueuedFile> spPreloadedAddonNodes;   // 0xf8
    NiPointer<NiTexture> BloodDecalPreload1;   // 0x100
    NiPointer<QueuedFile> spPreloadedForms;   // 0x108
    NiPointer<QueuedFile> spPreloadedDefaultModels;   // 0x110
    TES::ParticleObjectCache * pParticleCacheHead;   // 0x118
    unsigned int iPlaceableWaterCount;   // 0x120
    NavMeshInfoMap * pNavMeshInfoMap;   // 0x128
    NiPointer<LoadedAreaBound> spLoadedAreaBound;   // 0x130
};   // size 0x138

static_assert(sizeof(TES) == 0x138, "sizeof(TES)");
static_assert(offsetof(TES, pGridCellA) == 0x18, "offsetof(TES, pGridCellA)");
static_assert(offsetof(TES, pObjRoot) == 0x20, "offsetof(TES, pObjRoot)");
static_assert(offsetof(TES, pLODLandRoot) == 0x28, "offsetof(TES, pLODLandRoot)");
static_assert(offsetof(TES, pObjLODWaterRoot) == 0x30, "offsetof(TES, pObjLODWaterRoot)");
static_assert(offsetof(TES, pObjLight) == 0x38, "offsetof(TES, pObjLight)");
static_assert(offsetof(TES, pObjFog) == 0x40, "offsetof(TES, pObjFog)");
static_assert(offsetof(TES, iCurrentGridX) == 0x48, "offsetof(TES, iCurrentGridX)");
static_assert(offsetof(TES, iCurrentGridY) == 0x4c, "offsetof(TES, iCurrentGridY)");
static_assert(offsetof(TES, iCurrentQueuedX) == 0x50, "offsetof(TES, iCurrentQueuedX)");
static_assert(offsetof(TES, iCurrentQueuedY) == 0x54, "offsetof(TES, iCurrentQueuedY)");
static_assert(offsetof(TES, pInteriorCell) == 0x58, "offsetof(TES, pInteriorCell)");
static_assert(offsetof(TES, pInteriorBuffer) == 0x60, "offsetof(TES, pInteriorBuffer)");
static_assert(offsetof(TES, pExteriorBuffer) == 0x68, "offsetof(TES, pExteriorBuffer)");
static_assert(offsetof(TES, iTempInteriorBufferSize) == 0x70, "offsetof(TES, iTempInteriorBufferSize)");
static_assert(offsetof(TES, iTempExteriorBufferSize) == 0x74, "offsetof(TES, iTempExteriorBufferSize)");
static_assert(offsetof(TES, iSaveGridX) == 0x78, "offsetof(TES, iSaveGridX)");
static_assert(offsetof(TES, iSaveGridY) == 0x7c, "offsetof(TES, iSaveGridY)");
static_assert(offsetof(TES, pfnTACCallbackFunc) == 0x80, "offsetof(TES, pfnTACCallbackFunc)");
static_assert(offsetof(TES, pTACCallbackData) == 0x88, "offsetof(TES, pTACCallbackData)");
static_assert(offsetof(TES, pTACRegionFilter) == 0x90, "offsetof(TES, pTACRegionFilter)");
static_assert(offsetof(TES, pSky) == 0x98, "offsetof(TES, pSky)");
static_assert(offsetof(TES, iTotalToLoad) == 0xb0, "offsetof(TES, iTotalToLoad)");
static_assert(offsetof(TES, iLoaded) == 0xb4, "offsetof(TES, iLoaded)");
static_assert(offsetof(TES, CellCaptureStartTime) == 0xb8, "offsetof(TES, CellCaptureStartTime)");
static_assert(offsetof(TES, bDisablePercentageUpdate) == 0xc0, "offsetof(TES, bDisablePercentageUpdate)");
static_assert(offsetof(TES, bShowLANDborders) == 0xc1, "offsetof(TES, bShowLANDborders)");
static_assert(offsetof(TES, bFadeWhenLoading) == 0xc2, "offsetof(TES, bFadeWhenLoading)");
static_assert(offsetof(TES, bForceUpdateMultiBoundExterior) == 0xc3, "offsetof(TES, bForceUpdateMultiBoundExterior)");
static_assert(offsetof(TES, bCollisionBoxes) == 0xc4, "offsetof(TES, bCollisionBoxes)");
static_assert(offsetof(TES, bRunningCellTests) == 0xc5, "offsetof(TES, bRunningCellTests)");
static_assert(offsetof(TES, bRunningCellTests2) == 0xc6, "offsetof(TES, bRunningCellTests2)");
static_assert(offsetof(TES, bRunningGraphicsTests) == 0xc7, "offsetof(TES, bRunningGraphicsTests)");
static_assert(offsetof(TES, bRunningCellListGraphicsTests) == 0xc8, "offsetof(TES, bRunningCellListGraphicsTests)");
static_assert(offsetof(TES, bRunningSubmergedObjectTest) == 0xc9, "offsetof(TES, bRunningSubmergedObjectTest)");
static_assert(offsetof(TES, bAllowUnusedPurge) == 0xca, "offsetof(TES, bAllowUnusedPurge)");
static_assert(offsetof(TES, fCell_delta_x) == 0xcc, "offsetof(TES, fCell_delta_x)");
static_assert(offsetof(TES, fCell_delta_y) == 0xd0, "offsetof(TES, fCell_delta_y)");
static_assert(offsetof(TES, pWorldSpace) == 0xd8, "offsetof(TES, pWorldSpace)");
static_assert(offsetof(TES, spPreloadedAddonNodes) == 0xf8, "offsetof(TES, spPreloadedAddonNodes)");
static_assert(offsetof(TES, BloodDecalPreload1) == 0x100, "offsetof(TES, BloodDecalPreload1)");
static_assert(offsetof(TES, spPreloadedForms) == 0x108, "offsetof(TES, spPreloadedForms)");
static_assert(offsetof(TES, spPreloadedDefaultModels) == 0x110, "offsetof(TES, spPreloadedDefaultModels)");
static_assert(offsetof(TES, pParticleCacheHead) == 0x118, "offsetof(TES, pParticleCacheHead)");
static_assert(offsetof(TES, iPlaceableWaterCount) == 0x120, "offsetof(TES, iPlaceableWaterCount)");
static_assert(offsetof(TES, pNavMeshInfoMap) == 0x128, "offsetof(TES, pNavMeshInfoMap)");
static_assert(offsetof(TES, spLoadedAreaBound) == 0x130, "offsetof(TES, spLoadedAreaBound)");
