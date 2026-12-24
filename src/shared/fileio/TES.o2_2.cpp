// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "Setting.h"
#include "BSTEventSink.h"
#include <windows.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1400f70a0
namespace ns_TES_PurgeBufferedCells {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTSingletonImplicit_MemoryLevelManager_QInstance(void*);
void* lambda_089a2d41_operator_call(void*);
void* MemoryLevelManager_FreeReleasedObjects(void*);
void* MemoryLevelManager_BeginMemoryFree(void*, void*, int, unsigned char);
void* MemoryLevelManager_EndMemoryFree(void*, void*);
void MemoryManager_CleanCompactingStore(void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void TES_PurgeBufferedCells(void* apThis)
{
    {
        void* tmp;
        char tmp2;
        tmp = apThis;
        void* result = BSTSingletonImplicit_MemoryLevelManager_QInstance(apThis);
        MemoryLevelManager_BeginMemoryFree(result, &tmp2, 0, 1);
        lambda_089a2d41_operator_call(&tmp);
        MemoryLevelManager_FreeReleasedObjects(result);
        MemoryLevelManager_EndMemoryFree(result, &tmp2);
    }
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_CleanCompactingStore(MemoryManager_Instance_cbuffer, 0);
}
}   // namespace ns_TES_PurgeBufferedCells

// @f4 0x1400f7180
namespace ns_TES_ClearCellsForWorld {
extern "C" {
extern uint32_t iExteriorBufferSize_uValue_str;
void TES_RemoveCellFromExteriorBuffer(void* owner, void* entry, bool remove);
}

// src: reasoned name
void RemoveEntriesMatchingSource(void* owner, const void* source)
{
    uint32_t count = iExteriorBufferSize_uValue_str;
    for (uint32_t index = 0; index < count; ++index) {
        void** entries = *reinterpret_cast<void***>(
            static_cast<uint8_t*>(owner) + 0x68);
        uint8_t* entry = static_cast<uint8_t*>(entries[index]);
        if (entry) {
            const void* entrySource = (entry[0x40] & 1)
                ? 0
                : *reinterpret_cast<void* const*>(entry + 0xc8);
            if (entrySource == source) {
                TES_RemoveCellFromExteriorBuffer(owner, entry, true);
                count = iExteriorBufferSize_uValue_str;
                --index;
            }
        }
    }
}
}   // namespace ns_TES_ClearCellsForWorld

// @f4 0x1400f7200
namespace ns_TES_IsCoordInLoadedArea {
class TESObjectCELL;

extern unsigned int uGridsToLoad_uValue_str;   // uGridsToLoad: the loaded area is this many cells across

// Rounds toward negative infinity.
inline float FloorFloat(float afValue)
{
    float fResult = (float)(int)afValue;
    if (!(afValue - fResult >= 0.0f))
        fResult -= 1.0f;
    return fResult;
}

// src: PC_PDB_2019 (TES, reduced)
class TES
{
public:
    bool IsCoordInLoadedArea(const NiPoint3& aCoord);

    void* pSinks[2];                // 00 BSTEventSink<StreamOpenedEvent>, BSTEventSink<PositionPlayerEvent>
    void* pGridDistantA;            // 10
    void* pGridCellA;               // 18
    void* pObjRoot;                 // 20
    void* pLODLandRoot;             // 28
    void* pObjLODWaterRoot;         // 30
    void* pObjLight;                // 38
    void* pObjFog;                  // 40
    int iCurrentGridX;              // 48
    int iCurrentGridY;              // 4c
    int iCurrentQueuedX;            // 50
    int iCurrentQueuedY;            // 54
    TESObjectCELL* pInteriorCell;   // 58
};

// src: PC_PDB_2019 0x1400f7200 (Shared/FileIO/TES.cpp): an interior counts as loaded everywhere; outside, the coordinate's
// cell (4096 units a side) must lie in the uGridsToLoad square around the current grid centre.
bool TES::IsCoordInLoadedArea(const NiPoint3& aCoord)
{
    if (pInteriorCell)
        return true;

    int iCellX = (int)FloorFloat(aCoord.x) >> 12;
    int iCellY = (int)FloorFloat(aCoord.y) >> 12;
    int iMinX = iCurrentGridX - (int)(uGridsToLoad_uValue_str >> 1);
    int iMinY = iCurrentGridY - (int)(uGridsToLoad_uValue_str >> 1);
    if (iCellX >= iMinX && iCellX < (int)(uGridsToLoad_uValue_str + iMinX) && iCellY >= iMinY && iCellY < (int)(uGridsToLoad_uValue_str + iMinY))
        return true;
    return false;
}
}   // namespace ns_TES_IsCoordInLoadedArea

// @f4 0x1400f72b0
namespace ns_TES_IsCellInLoadedArea {
// src: PC_PDB_2019 0x1400f72b0

extern SettingT<INIPrefSettingCollection> uGridsToLoad;

struct TESObjectCELL
{
	uint8_t pad00[0x40];
	uint8_t flags;				// 0x40
	uint8_t pad41[0xC8 - 0x41];
	uintptr_t unkC8;			// 0xC8
	void GetDataXandY(int& outX, int& outY) const;
};

struct TES
{
	uint8_t pad00[0x48];
	int iCenterX;				// 0x48
	int iCenterY;				// 0x4C
	int iCenterX2;				// 0x50
	int iCenterY2;				// 0x54
	TESObjectCELL* unk58;	// 0x58
	uint8_t pad60[0xD8 - 0x60];
	uintptr_t unkD8;			// 0xD8
	bool IsCellInLoadedArea(TESObjectCELL* apCell, bool abIncludeQueued);
};

bool TES::IsCellInLoadedArea(TESObjectCELL* apCell, bool abIncludeQueued)
{
	if (!apCell)
		return false;
	if (this->unk58)
		return apCell == this->unk58 ? true : false;
	TESObjectCELL* cellLand;
	if (apCell->flags & 1)
		cellLand = 0;
	else
		cellLand = (TESObjectCELL*)apCell->unkC8;
	if (this->unkD8 != (uintptr_t)cellLand)
		return false;
	int icellx;
	int icelly;
	apCell->GetDataXandY(icellx, icelly);
	int minx;
	int miny;
	minx = this->iCenterX - (int)(uGridsToLoad.uValue.u >> 1);
	miny = this->iCenterY - (int)(uGridsToLoad.uValue.u >> 1);
	if (icellx >= minx && icellx < minx + (int)uGridsToLoad.uValue.u && icelly >= miny && icelly < miny + (int)uGridsToLoad.uValue.u)
		return true;
	if (abIncludeQueued)
	{
		int minx2 = this->iCenterX2 - (int)(uGridsToLoad.uValue.u >> 1);
		int miny2 = this->iCenterY2 - (int)(uGridsToLoad.uValue.u >> 1);
		if (icellx >= minx2 && icellx < minx2 + (int)uGridsToLoad.uValue.u && icelly >= miny2 && icelly < miny2 + (int)uGridsToLoad.uValue.u)
			return true;
	}
	return false;
}
}   // namespace ns_TES_IsCellInLoadedArea

// @f4 0x1400f73a0
namespace ns_TES_IsCellLoaded {
struct Item
{
    uint8_t pad00[0x44];
    uint8_t type;               // 0x44
};

struct Checker
{
    bool TES_IsCellLoaded(Item* item, bool flag);
};
bool Checker::TES_IsCellLoaded(Item* item, bool flag)
{
    bool result = false;
    if (item)
    {
        int type = item->type;
        switch (type)
        {
        case 3:
        case 4:
        case 5:
            result = !flag;
            break;
        case 6:
        case 7:
        case 8:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace ns_TES_IsCellLoaded

// @f4 0x1400f73d0
namespace ns_TES_MoveInteriorCellToBufferPosition {
extern uint32_t iInteriorBufferSize_uValue_str;

struct SlotTable
{
    uint8_t unk00[0x60];
    void** slots;
};

void TES_MoveInteriorCellToBufferPosition(SlotTable* table, void* value, uint32_t index)
{
    uint32_t count = iInteriorBufferSize_uValue_str;
    if (index >= count)
        return;

    if (table->slots[index] == value)
        return;

    for (uint32_t i = 0; i < count; ++i) {
        if (table->slots[i] == value) {
            if (i != index) {
                table->slots[i] = table->slots[index];
                table->slots[index] = value;
            }
            break;
        }
    }
}
}   // namespace ns_TES_MoveInteriorCellToBufferPosition

// @f4 0x1400f7450
namespace ns_TES_GetLoadedAreaRect {
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

namespace BSResource {
namespace Archive2 {
struct StreamOpenedEvent;
}
}
struct PositionPlayerEvent;
class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES
    : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>
    , public BSTEventSink<PositionPlayerEvent>
{
public:
    void GetLoadedAreaRect(tagRECT& aOutRect, float afOffsetInside);

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
};

// src: PC_PDB_2019 0x1400f7450
void TES::GetLoadedAreaRect(tagRECT& aOutRect, float afOffsetInside)
{
    int iHalfGrid = uGridsToLoad.uValue.u >> 1;
    int iMinX = iCurrentGridX - iHalfGrid;
    int iMinY = iCurrentGridY - iHalfGrid;
    int iMaxX = iCurrentGridX + iHalfGrid;
    int iMaxY = iCurrentGridY + iHalfGrid;
    int iOffset = (int)afOffsetInside;

    aOutRect.left = (iMinX << 12) + iOffset;
    aOutRect.bottom = (iMinY << 12) + iOffset;
    aOutRect.right = ((iMaxX + 1) << 12) - iOffset;
    aOutRect.top = ((iMaxY + 1) << 12) - iOffset;
}
}   // namespace ns_TES_GetLoadedAreaRect

// @f4 0x1400f74c0
namespace ns_TES_LineIntersectsLoadedCells {
struct Vec2 { float x; float y; };
struct Rect { int a; int b; int c; int d; };
struct Flag { char pad[0x58]; void* active; };
struct Obj { char pad0[0x48]; int cellX; int cellY; char pad1[0x88]; void* extra; };

extern Flag* tes_2;
extern int uGridsToLoad_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_17;

bool TES_LineVsRect(Rect* r, void* a, void* b, Vec2* pos);
void* TESDataHandler_GetCellFromWorldCoord(void* world, float x, float y, void* extra, uint8_t flag);

void* TES_LineIntersectsLoadedCells(Obj* self, void* a, void* b, Vec2* pos, float margin)
{
    if (tes_2->active)
        return 0;
    int m = (int)margin;
    int half = (unsigned)uGridsToLoad_uValue_str >> 1;
    Rect r;
    r.a = ((self->cellX - half) << 12) + m;
    r.d = ((self->cellY - half) << 12) + m;
    r.c = ((half + 1 + self->cellX) << 12) - m;
    r.b = ((half + 1 + self->cellY) << 12) - m;
    void* result = 0;
    if (TES_LineVsRect(&r, a, b, pos))
        result = TESDataHandler_GetCellFromWorldCoord(BSTSingletonSDMBase_pinstanceS_17, pos->x, pos->y, self->extra, 0);
    return result;
}
}   // namespace ns_TES_LineIntersectsLoadedCells

// @f4 0x1400f7a80
namespace ns_TES_GetWorldSpace {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* TES_GetWorldSpace(Object* obj)
{
    return obj->field;
}
}   // namespace ns_TES_GetWorldSpace

// @f4 0x1400f7a90
namespace ns_TES_SetWorldSpace {
struct BSFixedString
{
    void* __restrict data;
};

struct TESWorldSpace;
struct TESObjectCELL;
struct NiNode;
struct GridCellArray;
struct Sky;
struct BSPortalGraph;
struct BGSEncounterZone;

struct GridCellArray
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char bPreemptivelyUnloadCells_uValue_str;
extern unsigned int iInteriorBufferSize_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_17;
extern void* BSTSingletonSDMBase_pinstanceS_29;

void BSFixedString_ctor_void(void*);
void BSFixedString_dtor(void* object);
void BSFixedString_operator_assign_BSFixedString(void*, void*);
void TESWorldSpace_CreatePortalGraph(void*);
void TESWorldSpace_ReleaseLowResMaxHeightData(void*);
void TESWorldSpace_LoadLowResMaxHeightData(void*);
void TES_DetachGridCells(void*);
unsigned int TES_FreeExteriorBuffer(void*, uint8_t, TESWorldSpace*);
char TESObjectCELL_IsRefListLocked(void*);
void TESDataHandler_UnloadCell_TESObjectCELL(void*, void*);
void BSTextureDB_PurgeUnusedTextures(bool);
TESObjectCELL* TESWorldSpace_GetSkyCell(void*);
void TESObjectCELL_Detach(void*, bool, int);
bool TESObjectCELL_LoadAllTempData(void*);
void TESObjectCELL_ChangeWorldSpace(void*, TESWorldSpace*);
void TESObjectCELL_AttachToWorld(void*, NiNode*);
BSPortalGraph* TESWorldSpace_GetPortalGraph(void*);
void TESObjectCELL_SetPortalGraph(void*, BSPortalGraph*);
void TESObjectCELL_AttachToPortalGraph(void*);
void BGSGrassManager_Clear(void*);
void* TESWorldSpace_GetEncounterZone(void*);
void BGSEncounterZone_DetermineLevel(void*);
void GridCellArray_EnableQueuedCellAttachDetach(void*, bool);
void TESObjectLAND_ClearLandShaderBuffers();
void Sky_SetWetnessEnvMap(void*, const BSFixedString&);

struct TES
{
    void* __restrict base0;
    void* base8;
    void* pGridDistantA;
    GridCellArray* __restrict pGridCellA;
    NiNode* pObjRoot;
    void* pLODLandRoot;
    void* pObjLODWaterRoot;
    void* pObjLight;
    void* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** __restrict pInteriorBuffer;
    TESObjectCELL** __restrict pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* __restrict pfnTACCallbackFunc;
    void* __restrict pTACCallbackData;
    void* pTACRegionFilter;
    Sky* pSky;
    void* listActiveImageSpaceModifiers0;
    void* listActiveImageSpaceModifiers1;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    uint8_t bShowLANDborders;
    char bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    char bRunningCellTests2;
    bool bRunningGraphicsTests;
    uint8_t bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;

    void SetWorldSpace(TESWorldSpace* apWorldSpace, bool abInitPositionVars);
};

void TES::SetWorldSpace(TESWorldSpace* apWorldSpace, bool abInitPositionVars)
{
    BSFixedString WetnessEnvMapName;
    BSFixedString_ctor_void(&WetnessEnvMapName);
    if (apWorldSpace != 0 && this->pWorldSpace != apWorldSpace)
    {
        TESWorldSpace_CreatePortalGraph(apWorldSpace);
        if (this->pWorldSpace)
        {
            TESWorldSpace_ReleaseLowResMaxHeightData(this->pWorldSpace);
        }
        TESWorldSpace_LoadLowResMaxHeightData(apWorldSpace);
        int result = 0;
        if (bPreemptivelyUnloadCells_uValue_str != 0)
        {
            if (this->pInteriorCell != 0)
            {
                TES_DetachGridCells(this);
            }
            unsigned int freed = TES_FreeExteriorBuffer(this, true, this->pWorldSpace);
            if (this->pInteriorCell == 0)
            {
                int loaded = 0;
                unsigned int index = 0;
                if (index < iInteriorBufferSize_uValue_str)
                {
                    do
                    {
                        TESObjectCELL* cell = *(this->pInteriorBuffer + index);
                        if (0 != cell)
                        {
                            if (this->pInteriorCell == 0 || cell != this->pInteriorCell)
                            {
                                if (!TESObjectCELL_IsRefListLocked(cell))
                                {
                                    TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_17, this->pInteriorBuffer[index]);
                                    this->pInteriorBuffer[index] = 0;
                                    loaded = loaded + 1;
                                }
                            }
                        }
                        index = index + 1;
                    } while (index < iInteriorBufferSize_uValue_str);
                }
                freed = loaded + freed;
            }
            if (freed != 0 && this->bAllowUnusedPurge)
            {
                BSTextureDB_PurgeUnusedTextures(false);
            }
        }
        TESObjectCELL* oldSkyCell = 0;
        if (this->pWorldSpace != 0)
        {
            oldSkyCell = TESWorldSpace_GetSkyCell((this->pWorldSpace));
        }
        TESObjectCELL* newSkyCell = TESWorldSpace_GetSkyCell(apWorldSpace);
        if (oldSkyCell != newSkyCell)
        {
            if (0 != oldSkyCell)
            {
                TESObjectCELL_Detach(oldSkyCell, true, 0);
                TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_17, oldSkyCell);
            }
            if (0 != newSkyCell)
            {
                TESObjectCELL_LoadAllTempData(newSkyCell);
                TESObjectCELL_ChangeWorldSpace(newSkyCell, apWorldSpace);
                auto t3 = this->pObjRoot;
                TESObjectCELL_AttachToWorld(newSkyCell, t3);
            }
        }
        else if (newSkyCell != 0)
        {
            TESObjectCELL_ChangeWorldSpace(newSkyCell, apWorldSpace);
            TESObjectCELL_SetPortalGraph(newSkyCell, (TESWorldSpace_GetPortalGraph(apWorldSpace)));
            TESObjectCELL_AttachToPortalGraph(newSkyCell);
        }
        BGSGrassManager_Clear(BSTSingletonSDMBase_pinstanceS_29);
        this->pWorldSpace = apWorldSpace;
        BGSEncounterZone* zone;
        zone = (BGSEncounterZone*)TESWorldSpace_GetEncounterZone(apWorldSpace);
        if (0 != zone)
        {
            BGSEncounterZone_DetermineLevel(zone);
        }
        if (BSTSingletonSDMBase_pinstanceS_17 != 0)
        {
            GridCellArray* grid = this->pGridCellA;
            GridCellArray_EnableQueuedCellAttachDetach(grid, false);
            this->pGridCellA->vf1();
            TESObjectLAND_ClearLandShaderBuffers();
            GridCellArray_EnableQueuedCellAttachDetach(grid, true);
        }
        if (abInitPositionVars != 0)
        {
            this->iCurrentGridX = 0x7fffffff;
            this->iCurrentGridY = 0x7fffffff;
            this->iCurrentQueuedX = 0x7fffffff;
            this->iCurrentQueuedY = 0x7fffffff;
            this->iSaveGridX = 0x7fffffff;
            this->iSaveGridY = 0x7fffffff;
        }
        BSFixedString_operator_assign_BSFixedString(&WetnessEnvMapName, (uint8_t*)apWorldSpace + 0x250u);
    }
    if (0 != this->pSky)
    {
        auto t2 = this->pSky;
        Sky_SetWetnessEnvMap(t2, (const BSFixedString&)WetnessEnvMapName);
    }
    BSFixedString_dtor(&WetnessEnvMapName);
}
}   // namespace ns_TES_SetWorldSpace

// @f4 0x1401060e0
namespace ns_BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_dtor {
extern "C" void QueuedFile_QueueMe(void* ptr);
extern "C" void* BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_vftable;

typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct RefCounted {
    void** vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    volatile long refCount;
};

struct Object {
    void** vtable;
    RefCounted* ptr;
};

extern "C" void BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_dtor(Object* self)
{
    self->vtable = &BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_vftable;
    RefCounted* p = self->ptr;
    if (p != nullptr) {
        QueuedFile_QueueMe(p);
    }
    RefCounted* q = self->ptr;
    if (q != nullptr) {
        if (_InterlockedDecrement(&q->refCount) == 0) {
            FUN_VTABLE_DTOR dtor = reinterpret_cast<FUN_VTABLE_DTOR>(q->vtable[0]);
            dtor(q, 1);
        }
    }
}
}   // namespace ns_BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_dtor

// @f4 0x140106130
namespace ns_BSScrapArray_TESObjectCELL_dtor {
struct TESObjectCELL;  // TESObjectCELL
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESObjectCELL*, BSScrapArrayAllocator>
struct TESObjectCELLPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESObjectCELL_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectCELLPtrArrayScrap::BSScrapArray_TESObjectCELL_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESObjectCELL_dtor

// @f4 0x140106170
namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* memoryManager, int32_t* state);

// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct RefCounted {
    virtual void slot0();
    virtual void DeleteThis();   // +0x08
    int32_t refCount;            // +0x08
};

// A node of the intrusive list.  src: reasoned name
struct Node {
    char pad00[8];
    Node* next;      // +0x08
};

// The owner destroyed here.  src: reasoned name
struct Owner {
    RefCounted* object;   // +0x00
    Node* head;           // +0x08
};

// Frees one node block through the memory manager.  src: reasoned name
static __forceinline void FreeNode(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
}

// Destroys the node list and releases the reference-counted object.  src: reasoned name
void BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(Owner* self)
{
    while (self->head != NULL) {
        Node* next = self->head->next;
        self->head->next = NULL;

        Node* node = self->head;
        if (node != NULL) {
            BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor((Owner*)node);
            FreeNode(node);
        }

        self->head = next;
    }

    if (self->object != NULL) {
        RefCounted* object = self->object;
        self->object = NULL;
        long count = _InterlockedDecrement((long*)&object->refCount);
        if (count == 0)
            object->DeleteThis();
    }

    RefCounted* remaining = self->object;
    if (remaining != NULL && _InterlockedDecrement((long*)&remaining->refCount) == 0)
        remaining->DeleteThis();
}
}   // namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor

// @f4 0x140106230
namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCellAttachDetachEventPtrArray::BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140106270
namespace ns_BSTArray_dtor_TES {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TES();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::BSTArray_dtor_TES()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TES

// @f4 0x1401062b0
namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_dtor {
struct BGSDefaultObject;  // BGSDefaultObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDefaultObjectPtrArray::BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_dtor

// @f4 0x1401062f0
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESObjectCELL_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESObjectCELL_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_dtor

// @f4 0x140106320
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_dtor {
struct TESObjectCELL;  // TESObjectCELL
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectCELLPtrArray::BSTArray_TESObjectCELL_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_dtor

// @f4 0x140106360
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_dtor {
struct TESObjectREFR;  // TESObjectREFR
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESObjectREFR_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectREFRPtrArray::BSTArray_TESObjectREFR_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_dtor

// @f4 0x1401063a0
namespace ns_BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_dtor {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESActorBaseUshortArray::BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_dtor

// @f4 0x1401063e0
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_dtor {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    long referenceState;

    void Release()
    {
        const long remaining = _InterlockedDecrement(&referenceState);
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    HandleReference& Handle()
    {
        return *reinterpret_cast<HandleReference*>(reinterpret_cast<uint8_t*>(this) + 0x20);
    }
};

struct ReferenceArray
{
    void* allocator;
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSTArrayBase_dtor(uint32_t* count);
void BSScrapArrayAllocator_Deallocate(ReferenceArray* array);

void BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_dtor(ReferenceArray* array)
{
    ObjectReference** entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            for (size_t remaining = count; remaining; --remaining, ++entry)
            {
                ObjectReference* reference = *entry;
                if (reference)
                    reference->Handle().Release();
            }
        }
        BSScrapArrayAllocator_Deallocate(array);
        array->count = 0;
    }

    BSTArrayBase_dtor(&array->count);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_dtor

// @f4 0x140106520
namespace ns_BSTEventSource_CellAttachDetachEvent_dtor {
struct CellAttachDetachEventSink;  // BSTEventSink<CellAttachDetachEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct CellAttachDetachEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<CellAttachDetachEvent>
struct CellAttachDetachEventSource {
    BSSpinLock lock;
    CellAttachDetachEventSinkPtrArray sinks;
    CellAttachDetachEventSinkPtrArray pendingRegisters;
    CellAttachDetachEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_CellAttachDetachEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void CellAttachDetachEventSource::BSTEventSource_CellAttachDetachEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_CellAttachDetachEvent_dtor

// @f4 0x1401065c0
namespace ns_BSTEventSource_LoadingStatusChanged_Event_dtor {
struct LoadingStatusChanged_EventSink;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct LoadingStatusChanged_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<LoadingStatusChanged::Event>
struct LoadingStatusChanged_EventSource {
    BSSpinLock lock;
    LoadingStatusChanged_EventSinkPtrArray sinks;
    LoadingStatusChanged_EventSinkPtrArray pendingRegisters;
    LoadingStatusChanged_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_LoadingStatusChanged_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void LoadingStatusChanged_EventSource::BSTEventSource_LoadingStatusChanged_Event_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_LoadingStatusChanged_Event_dtor

// @f4 0x1401066e0
namespace ns_NiPointer_ImageSpaceModifierInstance_dtor {
// A reference-counted object that deletes itself through its second virtual function.
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis();

    long refCount;
};

// A counted reference; dropping the last one deletes the object.
struct RefPointer {
    ~RefPointer();

    RefObject* object;
};

RefPointer::~RefPointer()
{
    RefObject* released = object;
    if (released && _InterlockedDecrement(&released->refCount) == 0)
        released->DeleteThis();
}
}   // namespace ns_NiPointer_ImageSpaceModifierInstance_dtor

// @f4 0x140106700
namespace ns_NiPointer_LoadedAreaBound_dtor {
struct Ref { virtual void slot0();virtual void DeleteThis();long count; }; struct Handle { Ref* object;void NiPointer_LoadedAreaBound_dtor(); };void Handle::NiPointer_LoadedAreaBound_dtor(){ Ref* current=object; if(current && _InterlockedDecrement(&current->count)==0) current->DeleteThis(); }
}   // namespace ns_NiPointer_LoadedAreaBound_dtor

// @f4 0x140106720
namespace ns_NiPointer_NiDirectionalLight_dtor {
// Release a reference and delete the object when its count reaches zero.
struct RefObject271 {
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Pointer271 {
    RefObject271* ptr;
    void NiPointer_NiDirectionalLight_dtor();
};

void Pointer271::NiPointer_NiDirectionalLight_dtor()
{
    RefObject271* object = ptr;
    if (object && !InterlockedDecrement(&object->refCount))
        object->DeleteThis();
}
}   // namespace ns_NiPointer_NiDirectionalLight_dtor

// @f4 0x140106740
namespace ns_NiPointer_NiTexture_dtor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_NiTexture_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_NiTexture_dtor

// @f4 0x140106760
namespace ns_SettingT_INIPrefSettingCollection_dtor {
struct Object;
class Type;

struct Object
{
	void** pVtable;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*);
};

extern Type* SettingT_INIPrefSettingCollection_pCollection;
extern void* SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(Object*);

void SettingT_INIPrefSettingCollection_dtor(Object* apThis)
{
	apThis->pVtable = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->V2(apThis);
	Setting_dtor(apThis);
}
}   // namespace ns_SettingT_INIPrefSettingCollection_dtor

// @f4 0x1401067e0
namespace ns_GatherQueuedRefFunctor_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void GatherQueuedRefFunctor_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_GatherQueuedRefFunctor_dtor

// @f4 0x140106830
namespace ns_TES_ParticleObjectCache_dtor {
// src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        const long remaining = _InterlockedDecrement(&m_uiRefCount);
        if (!remaining) {
            DeleteThis();
        }
    }

private:
    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

// src: PC_PDB_2019 0x141b0f2e0, 0x141b0f450
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// src: reasoned name for access to the lazily initialized memory manager
inline MemoryManager* MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: modding community
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            T* previous = m_pObject;
            m_pObject = object;
            if (object) {
                object->IncRefCount();
            }
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140106830
class TES {
public:
    class ParticleObjectCache {
    public:
        ~ParticleObjectCache() throw();

    private:
        NiPointer<NiAVObject> spModel;
        NiPointer<NiAVObject>* pspClones;
        ParticleObjectCache* pNext;
    };
};

// src: reasoned name for the count stored before a dynamically allocated clone array
struct __declspec(align(8)) CloneArrayHeader {
    int count;
};

// src: PC_PDB_2019 0x140106830
TES::ParticleObjectCache::~ParticleObjectCache() throw()
{
    spModel = 0;
    if (pspClones) {
        CloneArrayHeader* allocation = reinterpret_cast<CloneArrayHeader*>(pspClones) - 1;
        int remaining = allocation->count;
        NiPointer<NiAVObject>* end = pspClones + remaining;
        while (--remaining >= 0) {
            (--end)->~NiPointer();
        }
        MemoryManager::GetSingleton()->Deallocate(allocation, false);
    }
}
}   // namespace ns_TES_ParticleObjectCache_dtor

// @f4 0x140106940
namespace ns_LoadedAreaBound_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* LoadedAreaBound_operator_new(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 16, true);
}
}   // namespace ns_LoadedAreaBound_operator_new

// @f4 0x1401069a0
namespace ns_BSTSmartPointer_operator_assign_TESModelDB_TESQueuedHandles {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_TESModelDB_TESQueuedHandles(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_TESModelDB_TESQueuedHandles(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESModelDB_TESQueuedHandles

// @f4 0x1401069e0
namespace ns_NiPointer_BSFadeNode_operator_assign_BSFadeNode {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSFadeNode_operator_assign_BSFadeNode(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSFadeNode_operator_assign_BSFadeNode

// @f4 0x140106a20
namespace ns_NiPointer_ImageSpaceModifierInstance_operator_assign_NiPointer_ImageSpaceModifierInstance {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_ImageSpaceModifierInstance_operator_assign_NiPointer_ImageSpaceModifierInstance(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_ImageSpaceModifierInstance_operator_assign_NiPointer_ImageSpaceModifierInstance

// @f4 0x140106a60
namespace ns_NiPointer_LoadedAreaBound_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_LoadedAreaBound_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_LoadedAreaBound_operator_assign

// @f4 0x140106aa0
namespace ns_NiPointer_NiAVObject_operator_assign_NiPointer_NiAVObject {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiAVObject_operator_assign_NiPointer_NiAVObject(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiAVObject_operator_assign_NiPointer_NiAVObject

// @f4 0x140106ae0
namespace ns_NiPointer_NiTexture_operator_assign_NiTexture {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiTexture_operator_assign_NiTexture(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiTexture_operator_assign_NiTexture

// @f4 0x140106b20
namespace ns_SettingT_INIPrefSettingCollection_operator_assign_u_int {
void SettingHandlerMap_SettingUpdated(void* object);

struct Object
{
    uint8_t unknown000[8];
    uint32_t value;
};

Object* SettingT_INIPrefSettingCollection_operator_assign_u_int(Object* object, uint32_t value)
{
    object->value = value;
    SettingHandlerMap_SettingUpdated(object);
    return object;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_operator_assign_u_int

// @f4 0x140106b40
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_TES {
struct RefPtr {
    void* pointee;
};

void BSFixedString_operator_assign_BSFixedString(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* BSResource_EntryDBTraits_CArgs_operator_assign_TES(FlaggedHolder* self, const FlaggedHolder* rhs)
{
    self->flag = rhs->flag;
    BSFixedString_operator_assign_BSFixedString(&self->ref, &rhs->ref);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_TES

// @f4 0x140106b70
namespace ns_Setting_operator_assign_u_int {
void SettingHandlerMap_SettingUpdated(void*, int);

void* Setting_operator_assign_u_int(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    SettingHandlerMap_SettingUpdated(apArg1, aArg2);
    return apArg1;
}
}   // namespace ns_Setting_operator_assign_u_int

// @f4 0x140106db0
namespace ns_BSAutoQueuedResourceCollection_operator_arrow_TES {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* TESModelDB_TESQueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner106db0
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_operator_arrow_TES();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner106db0::BSAutoQueuedResourceCollection_operator_arrow_TES()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? TESModelDB_TESQueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_operator_arrow_TES
