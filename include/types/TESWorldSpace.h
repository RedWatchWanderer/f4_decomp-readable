// TESWorldSpace: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not written, because a type in it has no shared header yet: 8 x member as padding, 5 x function: template without a shared header, 1 x virtual function with a type that has no header, 1 x function: function pointer.
#pragma once
#include "f4_common.h"
#include "NiPoint2.h"
#include "TESForm.h"
#include "types/TESFullName.h"
#include "types/TESTexture.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "types/WORLD_MAP_DATA.h"
#include "types/WORLD_MAP_OFFSET_DATA.h"
#include "types/BGSLargeRefData.h"

class BGSEncounterZone;
class BGSLargeRefData;
class BGSLightingTemplate;
class BGSLoadGameBuffer;
class BGSLocalizedString;
class BGSLocation;
class BGSMusicType;
class BGSSaveGameBuffer;
class BGSTerrainManager;
class BSFixedString;
class BSPortalGraph;
class BSSpinLock;
class NiNode;
class NiPoint3;
class TESClimate;
class TESFile;
class TESObjectCELL;
class TESObjectREFR;
class TESRegion;
class TESWaterForm;
struct WORLD_MAP_DATA;

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    struct CellDims;
    struct OFFSET_DATA;
    struct ShortPoint;
    enum PARENT_USE_FLAG
    {
        PU_LAND = 0,
        PU_LOD = 1,
        PU_MAP = 2,
        PU_WATER = 3,
        PU_CLIMATE = 4,
        PU_UNUSED = 5,
        PU_SKYCELL = 6,
        PU_COUNT = 7,
    };
    struct CellDims
    {
    public:
        CellDims();
        bool IsDefault() const;
        short sMinCellX;   // 0x0
        short sMinCellY;   // 0x2
        short sMaxCellX;   // 0x4
        short sMaxCellY;   // 0x6
    };   // size 0x8
    struct OFFSET_DATA
    {
    public:
        OFFSET_DATA();
        unsigned int * pCellFileOffsets;   // 0x0
        unsigned int * pCellFileSizes;   // 0x8
        NiPoint2 OffsetMinCoords;   // 0x10
        NiPoint2 OffsetMaxCoords;   // 0x18
        unsigned int iFileOffset;   // 0x20
    };   // size 0x28
    struct ShortPoint
    {
    public:
        ShortPoint();
        short sX;   // 0x0
        short sY;   // 0x2
    };   // size 0x4
    // virtual functions of this class in vftable order
    virtual ~TESWorldSpace();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual bool LoadPartial(TESFile *);
    virtual void Slot12();   // TESForm * CreateDuplicateForm(bool, BSTHashMap<TESForm *,TESForm *,BSTDefaultScatterTable> *)
    virtual bool FindInFileFast(TESFile *);
    virtual void InitItemImpl();
    virtual const char * GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *);
    virtual bool IsParentForm();
    virtual bool IsFormTypeChild(unsigned char);
    TESWorldSpace();
    bool FindCellInFile(TESFile *, int, int);
    void PrefetchCellData(int, int, unsigned int);
    int GetIndexForCellCoord(TESFile *, int, int);
    void AdjustCellOffsets(TESFile *, int);
    TESObjectCELL * LoadCell(int, int);
    void UnLoadCell(TESObjectCELL *);
    bool GetExtCellDataFromFileByEditorID(const char *, int &, int &);
    void FreeLoadedWorldData();
    bool FindLandDataInFile(int, int, TESFile *&, unsigned int &);
    void GetMinimumCellCoord(int &, int &);
    void GetMaximumCellCoord(int &, int &);
    float GetMinimumXCoord();
    float GetMinimumYCoord();
    float GetMaximumXCoord();
    float GetMaximumYCoord();
    short QFixedCenterX() const;
    short QFixedCenterY() const;
    bool GetFixedWorld() const;
    void SetFixedWorld(bool);
    bool IsCoordValidForFixedWorld(const NiPoint3 &) const;
    TESClimate * GetClimate() const;
    void SetClimate(TESClimate *);
    BGSTerrainManager * GetTerrainManager(bool);
    bool GetSmallWorld() const;
    void SetSmallWorld(bool);
    bool CantTravelFrom() const;
    void SetCantTravelFrom(bool);
    bool GetCantWaitHere() const;
    void SetCantWaitHere(bool);
    bool PlayerFollowersCantWarpHere() const;
    void SetPlayerFollowersCantWarpHere(bool);
    bool GetHasBorderRegion() const;
    void SetHasBorderRegion(bool);
    TESRegion * GetBorderRegion(bool) const;
    bool GetNoLODWater() const;
    void SetNoLODWater(bool);
    bool GetNoLand() const;
    void SetNoLand(bool);
    bool GetNoSky() const;
    void SetNoSky(bool);
    bool GetNoGrass() const;
    void SetNoGrass(bool);
    BGSLightingTemplate * QLightingTemplate();
    float GetDefaultLandHeight();
    void SetDefaultLandHeight(float);
    float GetDefaultWaterHeight();
    void SetDefaultWaterHeight(float);
    BGSEncounterZone * GetEncounterZone() const;
    void SetEncounterZone(BGSEncounterZone *);
    const char * GetCanopyShadowTextureName();
    const BSFixedString & GetWaterEnvMapName() const;
    bool GetWaterHeight(const NiPoint3 &, float &);
    void SetParentUseFlag(TESWorldSpace::PARENT_USE_FLAG, bool);
    bool GetParentUseFlag(TESWorldSpace::PARENT_USE_FLAG) const;
    TESWorldSpace * GetParentWorld(TESWorldSpace::PARENT_USE_FLAG) const;
    TESWorldSpace * GetParentWorldSimple() const;
    void SetParentWorld(TESWorldSpace *);
    WORLD_MAP_DATA * GetWorldMapData();
    bool GetHideMapMarkers();
    const char * GetWorldMapTextureName();
    float GetWorldMapScale();
    void SetWorldMapScale(float);
    float GetWorldMapOffsetX();
    void SetWorldMapOffsetX(float);
    float GetWorldMapOffsetY();
    void SetWorldMapOffsetY(float);
    float GetWorldMapOffsetZ();
    void SetWorldMapOffsetZ(float);
    void AdjustMapMarkerCoord(NiPoint3 &, bool);
    void ClearSharableData();
    BGSLocation * GetLocation() const;
    TESWaterForm * GetWaterType() const;
    void SetWaterType(TESWaterForm *);
    TESWaterForm * GetLODWaterType() const;
    void SetLODWaterType(TESWaterForm *);
    float GetLODWaterHeight();
    void SetLODWaterHeight(float);
    float QDistantLODMult() const;
    void SetDistantLODMult(float);
    BGSMusicType * GetMusicType();
    void SetMusicType(BGSMusicType *);
    const BGSLocalizedString & GetMapNameForLocation(const NiPoint3 &) const;
    static int GetKeyForCellCoord(int, int);
    static void GetCellCoordForKey(unsigned int, int &, int &);
    static int GetKeyForWorldCoord(const NiPoint3 &);
    TESObjectCELL * GetCellFromWorldCoord(const NiPoint3 &) const;
    TESObjectCELL * GetCellFromCellCoord(int, int) const;
    TESObjectCELL * GetCellFromKey(unsigned int) const;
    TESObjectCELL * GetCellByIndex(unsigned int) const;
    unsigned int GetCellCount() const;
    bool AddCell(TESObjectCELL *);
    void ReleaseCell(TESObjectCELL *);
    void ClearCellMap();
    BGSLargeRefData & QLargeRefData();
    void UpdateLargeRefData();
    void AddMultiBoundRef(TESObjectREFR *);
    void ClearMultiBoundRefs();
    BSPortalGraph * GetPortalGraph();
    BSPortalGraph * CreatePortalGraph();
    void ClearPortalGraph();
    void AttachPortalGraph();
    void DetachPortalGraph();
    void AttachMultiBoundNodes();
    static bool IsFixedRef(TESObjectREFR *);
    void AddToPersistentRefData(TESObjectREFR *);
    void RemoveFromPersistentRefData(TESObjectREFR *);
    void ClearPersistentRefData();
    TESObjectREFR * FindClosestLandingZone(const NiPoint3 &, bool, bool);
    void FindClosestLandingZones(const NiPoint3 &, TESObjectREFR *&, TESObjectREFR *&);
    TESObjectREFR * FindClosestPerch(const NiPoint3 &);
    void AddPersistentRef(TESObjectREFR *);
    void RemovePersistentRef(TESObjectREFR *);
    TESObjectCELL * GetPersistentCell() const;
    TESObjectCELL * CreatePersistentCell();
    void AssignPersistentRefsToCells();
    void AssignPersistentRefsToCell(TESObjectCELL *);
    void BuildMapMarkerList(BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator> &, bool);
    void AddMapMarkersToList(BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator> &);
    BGSLocation * GetLocationForWorldCoord(const NiPoint3 &) const;
    void SetLocationForCellKey(unsigned int, BGSLocation *);
    void AddToSky(TESObjectREFR *);
    void RemoveFromSky(TESObjectREFR *);
    TESObjectCELL * GetSkyCell();
    static void PutAllFullLODRefsInSky();
    static void SaveAllSkyCellIDs(BGSSaveGameBuffer *);
    static void LoadAllSkyCellIDs(BGSLoadGameBuffer *);
    void CalcCurrentVisitableDims(short &, short &, short &, short &, bool, int) const;
    static int QMinLowResMaxHeight();
    void LoadLowResMaxHeightData();
    void ReleaseLowResMaxHeightData();
    bool QHasMaxHeightData() const;
    bool GetMaxHeightAtPoint(const NiPoint3 &, float &) const;
    bool GetFlightMaxHeightAtPoint(const NiPoint3 &, float, float &) const;
    int RemoveDuplicateReferences();
    static bool IsFormTypeWorldChild(unsigned char);
    bool IsPointInBorderRegion(const NiPoint3 &);
    void SetNorthRotation(float);
    float GetNorthRotation() const;
    unsigned int GetDefaultLevelForCell(int, int) const;
    bool QHasDefaultLeveledData() const;
protected:
    TESWorldSpace::OFFSET_DATA * GetOffsetData(TESFile *);
    TESWorldSpace::OFFSET_DATA * CreateOffsetData(TESFile *);
    void FreeOffsetData();
    const TESWorldSpace::CellDims * GetMaxHeightCellDims() const;
    const unsigned int * GetMaxHeightData() const;
public:
    static const unsigned int uiTypeID;
    static BSSpinLock PersistentDataLock;
    static int iMinLowResMaxHeight;
    char pad040[0x30];   // BSTHashMap<int,TESObjectCELL *,BSTDefaultScatterTable> CellMap
    TESObjectCELL * pPersistentCell;   // 0x70
    BGSTerrainManager * pTerrainManager;   // 0x78
    TESClimate * pClimate;   // 0x80
    unsigned char cFlags;   // 0x88
    unsigned short sParentUseFlags;   // 0x8a
    unsigned char cWorldFlags;   // 0x8c
    TESWorldSpace::ShortPoint FixedCenter;   // 0x8e
    char pad098[0x30];   // BSTHashMap<unsigned int,BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> *,BSTDefaultScatterTable> FixedPersistentRefMap
    BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> MobilePersistentRefs;   // 0xc8
    char pad0e0[0x30];   // BSTHashMap<unsigned int,BSSimpleList<TESObjectREFR *> *,BSTDefaultScatterTable> OverlappedMultiboundMap
    TESObjectCELL * pSkyCell;   // 0x110
    char pad118[0x30];   // BSTHashMap<unsigned int,BGSLocation *,BSTDefaultScatterTable> LocationMap
    BSTArray<TESObjectREFR *,BSTArrayHeapAllocator> TeleportDoorCache;   // 0x148
    NiPointer<BSPortalGraph> spPortalGraph;   // 0x160
    char pad168[0x8];   // BSTHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTDefaultScatterTable> *pMultiboundRefMap
    char pad170[0x8];   // BSTHashMap<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTDefaultScatterTable> *pRefMultiboundMap
    NiPointer<NiNode> spMultiboundNode;   // 0x178
    NiPointer<NiNode> spPortalSharedNode;   // 0x180
    TESWorldSpace * pParentWorld;   // 0x188
    BGSLightingTemplate * pLightingTemplate;   // 0x190
    TESWaterForm * pWorldWater;   // 0x198
    TESWaterForm * pLODWater;   // 0x1a0
    float fLODWaterHeight;   // 0x1a8
    WORLD_MAP_DATA WorldMapData;   // 0x1ac
    WORLD_MAP_OFFSET_DATA WorldMapOffsetData;   // 0x1bc
    BGSMusicType * pMusicType;   // 0x1d0
    NiPoint2 MinimumCoords;   // 0x1d8
    NiPoint2 MaximumCoords;   // 0x1e0
    char pad1e8[0x20];   // NiTMap<TESFile *,TESWorldSpace::OFFSET_DATA *> OffsetDataMap
    char pad208[0x10];   // BSStringT<char,-1,DynamicMemoryManagementPol> cEditorID
    float fDefaultLandHeight;   // 0x218
    float fDefaultWaterHeight;   // 0x21c
    float fDistantLODMult;   // 0x220
    BGSEncounterZone * pEncounterZone;   // 0x228
    BGSLocation * pLocation;   // 0x230
    TESTexture CanopyShadowTexture;   // 0x238
    TESTexture WaterEnvMap;   // 0x248
    BGSLargeRefData LargeRefData;   // 0x258
    float fNorthRotation;   // 0x2b8
    char LvlDataCellStartX;   // 0x2bc
    char LvlDataCellStartY;   // 0x2bd
    unsigned char LvlDataCellWidthX;   // 0x2be
    unsigned char LvlDataCellWidthY;   // 0x2bf
    unsigned char * pLvlDataCellA;   // 0x2c0
    unsigned char * pMaxHeightData;   // 0x2c8
};   // size 0x2d0

static_assert(sizeof(TESWorldSpace) == 0x2d0, "sizeof(TESWorldSpace)");
static_assert(offsetof(TESWorldSpace, pPersistentCell) == 0x70, "offsetof(TESWorldSpace, pPersistentCell)");
static_assert(offsetof(TESWorldSpace, pTerrainManager) == 0x78, "offsetof(TESWorldSpace, pTerrainManager)");
static_assert(offsetof(TESWorldSpace, pClimate) == 0x80, "offsetof(TESWorldSpace, pClimate)");
static_assert(offsetof(TESWorldSpace, cFlags) == 0x88, "offsetof(TESWorldSpace, cFlags)");
static_assert(offsetof(TESWorldSpace, sParentUseFlags) == 0x8a, "offsetof(TESWorldSpace, sParentUseFlags)");
static_assert(offsetof(TESWorldSpace, cWorldFlags) == 0x8c, "offsetof(TESWorldSpace, cWorldFlags)");
static_assert(offsetof(TESWorldSpace, FixedCenter) == 0x8e, "offsetof(TESWorldSpace, FixedCenter)");
static_assert(offsetof(TESWorldSpace, MobilePersistentRefs) == 0xc8, "offsetof(TESWorldSpace, MobilePersistentRefs)");
static_assert(offsetof(TESWorldSpace, pSkyCell) == 0x110, "offsetof(TESWorldSpace, pSkyCell)");
static_assert(offsetof(TESWorldSpace, TeleportDoorCache) == 0x148, "offsetof(TESWorldSpace, TeleportDoorCache)");
static_assert(offsetof(TESWorldSpace, spPortalGraph) == 0x160, "offsetof(TESWorldSpace, spPortalGraph)");
static_assert(offsetof(TESWorldSpace, spMultiboundNode) == 0x178, "offsetof(TESWorldSpace, spMultiboundNode)");
static_assert(offsetof(TESWorldSpace, spPortalSharedNode) == 0x180, "offsetof(TESWorldSpace, spPortalSharedNode)");
static_assert(offsetof(TESWorldSpace, pParentWorld) == 0x188, "offsetof(TESWorldSpace, pParentWorld)");
static_assert(offsetof(TESWorldSpace, pLightingTemplate) == 0x190, "offsetof(TESWorldSpace, pLightingTemplate)");
static_assert(offsetof(TESWorldSpace, pWorldWater) == 0x198, "offsetof(TESWorldSpace, pWorldWater)");
static_assert(offsetof(TESWorldSpace, pLODWater) == 0x1a0, "offsetof(TESWorldSpace, pLODWater)");
static_assert(offsetof(TESWorldSpace, fLODWaterHeight) == 0x1a8, "offsetof(TESWorldSpace, fLODWaterHeight)");
static_assert(offsetof(TESWorldSpace, WorldMapData) == 0x1ac, "offsetof(TESWorldSpace, WorldMapData)");
static_assert(offsetof(TESWorldSpace, WorldMapOffsetData) == 0x1bc, "offsetof(TESWorldSpace, WorldMapOffsetData)");
static_assert(offsetof(TESWorldSpace, pMusicType) == 0x1d0, "offsetof(TESWorldSpace, pMusicType)");
static_assert(offsetof(TESWorldSpace, MinimumCoords) == 0x1d8, "offsetof(TESWorldSpace, MinimumCoords)");
static_assert(offsetof(TESWorldSpace, MaximumCoords) == 0x1e0, "offsetof(TESWorldSpace, MaximumCoords)");
static_assert(offsetof(TESWorldSpace, fDefaultLandHeight) == 0x218, "offsetof(TESWorldSpace, fDefaultLandHeight)");
static_assert(offsetof(TESWorldSpace, fDefaultWaterHeight) == 0x21c, "offsetof(TESWorldSpace, fDefaultWaterHeight)");
static_assert(offsetof(TESWorldSpace, fDistantLODMult) == 0x220, "offsetof(TESWorldSpace, fDistantLODMult)");
static_assert(offsetof(TESWorldSpace, pEncounterZone) == 0x228, "offsetof(TESWorldSpace, pEncounterZone)");
static_assert(offsetof(TESWorldSpace, pLocation) == 0x230, "offsetof(TESWorldSpace, pLocation)");
static_assert(offsetof(TESWorldSpace, CanopyShadowTexture) == 0x238, "offsetof(TESWorldSpace, CanopyShadowTexture)");
static_assert(offsetof(TESWorldSpace, WaterEnvMap) == 0x248, "offsetof(TESWorldSpace, WaterEnvMap)");
static_assert(offsetof(TESWorldSpace, LargeRefData) == 0x258, "offsetof(TESWorldSpace, LargeRefData)");
static_assert(offsetof(TESWorldSpace, fNorthRotation) == 0x2b8, "offsetof(TESWorldSpace, fNorthRotation)");
static_assert(offsetof(TESWorldSpace, LvlDataCellStartX) == 0x2bc, "offsetof(TESWorldSpace, LvlDataCellStartX)");
static_assert(offsetof(TESWorldSpace, LvlDataCellStartY) == 0x2bd, "offsetof(TESWorldSpace, LvlDataCellStartY)");
static_assert(offsetof(TESWorldSpace, LvlDataCellWidthX) == 0x2be, "offsetof(TESWorldSpace, LvlDataCellWidthX)");
static_assert(offsetof(TESWorldSpace, LvlDataCellWidthY) == 0x2bf, "offsetof(TESWorldSpace, LvlDataCellWidthY)");
static_assert(offsetof(TESWorldSpace, pLvlDataCellA) == 0x2c0, "offsetof(TESWorldSpace, pLvlDataCellA)");
static_assert(offsetof(TESWorldSpace, pMaxHeightData) == 0x2c8, "offsetof(TESWorldSpace, pMaxHeightData)");
