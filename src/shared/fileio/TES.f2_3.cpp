// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1400f5d60
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace ns_TES_HandleQueuedLoadedAreaShift {
#define NIPOINT2_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class TESForm;
class TESWorldSpace;
class BGSLocation;

// src: PC_PDB_2019 (TESObjectCELL: TESForm at 0, TESFullName at 0x20; the members used here)
class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x140008880 (kept copy)
    TESWorldSpace* GetWorldSpace() const { return (sCellFlags & 1) ? 0 : pWorldSpace; }
    // src: reasoned name (cell states 6 to 8: attach queued, attaching, attached)
    bool IsAttached() const { int iState = cCellState; return iState >= 6 && iState <= 8; }
    void GetDataXandY(int& arX, int& arY) const;
    bool IsRefListLocked();

    char pad00[0x40];               // TESForm, TESFullName, GrassCreateLock, GrassTaskLock
    unsigned short sCellFlags;      // 0x40
    unsigned short sCellGameFlags;  // 0x42
    unsigned char cCellState;       // 0x44
    char pad45[0xc8 - 0x45];
    TESWorldSpace* pWorldSpace;     // 0xc8
};

// src: PC_PDB_2019 (GridArray: virtual table; slot 2 KillAll, slot 3 SetCenter from the map)
class GridArray {
public:
    virtual ~GridArray();
    virtual void Unk_01();
    virtual void KillAll();
    virtual bool SetCenter(int aiX, int aiY);
};

// src: PC_PDB_2019
class GridCellArray : public GridArray {
public:
    bool HasPendingAttachDetach() const;
    void PerformQueuedCellAttachDetach(bool abAll);
};

// src: PC_PDB_2019 (LoadedRectUpdateDelay at 0xd4)
class BGSTerrainManager {
public:
    enum UPDATE_TYPE {};
    void Update(const NiPoint3& aViewPos, const UPDATE_TYPE& aeUpdateType, bool abExteriorPreload);

    char pad00[0xd4];
    unsigned int LoadedRectUpdateDelay;   // 0xd4
};

class TESWorldSpace {
public:
    BGSTerrainManager* GetTerrainManager(bool abAllowCreate);
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& arCoord) const;
};

// src: PC_PDB_2019 (LoadedAreaBound: NiRefObject at 0, bRecomputeBounds at 0x40)
class LoadedAreaBound {
public:
    char pad00[0x40];
    bool bRecomputeBounds;   // 0x40
};

namespace BSPrecomputedVisibility {
    // src: PC_PDB_2019 (bIsPaused at 0x104)
    class MultiCellVisibilityData {
    public:
        void Update(bool abImmediate);
        void Pause();
        void Resume();

        char pad00[0x104];
        bool bIsPaused;   // 0x104
    };
}

// src: PC_PDB_2019 (iIOManagerThreadID at 0x1420)
class IOManager {
public:
    void Pause();
    void Resume();

    char pad00[0x1420];
    unsigned int iIOManagerThreadID;   // 0x1420
};

// src: PC_PDB_2019 (iGlobalFlags at 0x360)
class BGSSaveLoadGame {
public:
    char pad00[0x360];
    unsigned int iGlobalFlags;   // 0x360
};

class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char aeType, unsigned int auiIndex);
    void UnloadCell(TESObjectCELL* apCell);
};

class ExteriorCellLoader {
public:
    void PostProcessCompletedTasks();
    unsigned int TryCancelTasks();
    void WaitForTasks();
};

class BGSDynamicPersistenceManager {
public:
    void Pause();
    void Resume();
};

class BGSGrassManager {
public:
    void RemoveCellGrass(TESObjectCELL& arCell);
};

// src: reasoned layout (the singleton's first member is tested before the grass pass)
class ExteriorCellSingleton {
public:
    void* pFirst;
};

namespace BSTextureDB {
    void PurgeUnusedTextures(bool abFullFlush);
}

enum MODEL_COUNT_TYPE {};

// src: PC_PDB_2019 (BSTArray<T, Allocator>: the heap block, then the count)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
};

extern bool bPreemptivelyUnloadCells_uValue_str;
extern unsigned int iInteriorBufferSize_uValue_str;
extern unsigned int uGridsToLoad_uValue_str;
extern bool bMinimizeCachedExteriors_uValue_str;
extern unsigned int iExteriorBufferSize_uValue_str;
extern float QueuedGridShiftPosition_y;
extern float BSShaderManager_St_kOldGridArrayCenter_y;
extern float NiPoint2_ZERO_y;

extern const float real_3f800000;   // 1.0f, the floor's step of one (a shared float constant)

// Rounds down to a whole number.
inline float FloorFloat(float afValue)
{
    float fResult = (float)(int)afValue;
    if (afValue - fResult >= 0.0f)
        return fResult;
    return fResult - real_3f800000;
}

extern bool bQueuedGridShift_2;                                    // bQueuedGridShift
extern NiPoint3 QueuedGridShiftPosition_2;                                // QueuedGridShiftPosition
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_31;   // pinstanceS
extern BGSSaveLoadGame* pSaveLoadGame_2;                        // the save-load game singleton
extern bool TES_bLODFadeInProgress;
extern bool BSTaskThread_sDoUpdateSleep;
extern NiPoint2 BSShaderManager_St_kOldGridArrayCenter_x;
extern NiPoint2 BSShaderManager_St_kGridArrayCenter_x;
extern NiPoint2 NiPoint2_ZERO;
extern float BSShaderManager_St_fTimerValues_5;
extern float BSShaderManager_St_kfGriddArrayLerpStart;
extern bool BSShaderManager_St_bLODFadeInProgress;
extern ExteriorCellLoader* pExteriorCellLoader_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;                         // pinstanceS
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS;           // pInstanceS
extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;                  // pInstanceS
extern int BGSGrassManager_iGrassCellRadius;
extern BGSGrassManager* BSTSingletonSDMBase_pinstanceS_29;                        // pinstanceS
extern IOManager* pIOManager_2;
extern BSTArray<TESObjectCELL*, BSTArrayHeapAllocator> PreloadedExtCellA_2;   // PreloadedExtCellA

// src: PC_PDB_2019 0x140104a90 (kept copy)
template <class T, class Allocator, class Key>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& arArray, const Key& arItem)
{
    unsigned int uiFound = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size && uiFound == 0xFFFFFFFF; ++i) {
        // Q14: a sign-extended index gives the game's pointer walk in the inlined copy (an unsigned index keeps [base + i*8])
        if (static_cast<T*>(arArray.data)[(int)i] == arItem)
            uiFound = i;
    }
    if (uiFound != 0xFFFFFFFF) {
        unsigned int uiTail = arArray.size - uiFound - 1;
        unsigned int uiMove = uiTail < 1 ? uiTail : 1;
        arArray.MoveItems(arArray.data, uiFound, arArray.size - uiMove, uiMove, sizeof(T));
        --arArray.size;
    }
    return uiFound != 0xFFFFFFFF;
}

// src: PC_PDB_2019 (TES, 0x138 bytes)
class TES {
public:
    void HandleQueuedLoadedAreaShift();
    bool IsCellInLoadedArea(TESObjectCELL* apCell, bool abIncludeQueued);
    void InitGridCells(const NiPoint3& arPos, bool abFullReload);
    void ClearOldestBufferedExterior(bool abDownToQueued);
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);
    void ShowLoadingMenu(BGSLocation* apLoadLocation, bool abLoadingToInterior, bool abSimpleView);
    bool AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiX, int aiY);
    void SetWorldSpace(TESForm* apWorldSpace, bool abFlag);
protected:
    void GridArrayLoad();
    void UpdateEdgeCellVisibility();
    void HideUnneededLandPasses();
public:

    void* pEventSinks[2];               // BSTEventSink<StreamOpenedEvent>, BSTEventSink<PositionPlayerEvent>
    void* pGridDistantA;                // 0x10
    GridCellArray* pGridCellA;          // 0x18
    void* pObjRoot;                     // 0x20
    void* pLODLandRoot;                 // 0x28
    void* pObjLODWaterRoot;             // 0x30
    void* pObjLight;                    // 0x38
    void* pObjFog;                      // 0x40
    int iCurrentGridX;                  // 0x48
    int iCurrentGridY;                  // 0x4c
    int iCurrentQueuedX;                // 0x50
    int iCurrentQueuedY;                // 0x54
    TESObjectCELL* pInteriorCell;       // 0x58
    TESObjectCELL** pInteriorBuffer;    // 0x60
    TESObjectCELL** pExteriorBuffer;    // 0x68
    unsigned int iTempInteriorBufferSize;   // 0x70
    unsigned int iTempExteriorBufferSize;   // 0x74
    int iSaveGridX;                     // 0x78
    int iSaveGridY;                     // 0x7c
    char pad80[0xca - 0x80];
    bool bAllowUnusedPurge;             // 0xca
    float fCell_delta_x;                // 0xcc
    float fCell_delta_y;                // 0xd0
    TESWorldSpace* pWorldSpace;         // 0xd8
    char padE0[0x130 - 0xe0];
    LoadedAreaBound* spLoadedAreaBound; // 0x130 NiPointer<LoadedAreaBound>
};
extern TES* tes_2;

 // Is a cell inside a square of cells.
static inline bool SquareContains(int aiMinX, int aiMinY, int aiSize, int aiX, int aiY)
{
    return aiX >= aiMinX && aiX < aiMinX + aiSize && aiY >= aiMinY && aiY < aiMinY + aiSize;
}

 // src: PC_PDB_2019 0x1400f5d60
void TES::HandleQueuedLoadedAreaShift()
{
    if (bQueuedGridShift_2 || pGridCellA->HasPendingAttachDetach())
        BSTSingletonSDMBase_pinstanceS_31->Pause();
    if (pGridCellA->HasPendingAttachDetach())
        pGridCellA->PerformQueuedCellAttachDetach(false);
    else
        ClearOldestBufferedExterior(true);
    if (bQueuedGridShift_2) {
        bool bLoading = static_cast<bool>((pSaveLoadGame_2->iGlobalFlags >> 1) & 1);
        pGridCellA->PerformQueuedCellAttachDetach(true);
        if (iCurrentGridX == 0x7fffffff || iCurrentGridY == 0x7fffffff) {
            float fOne = real_3f800000;
            {
                float fValue = QueuedGridShiftPosition_2.x;
                float fTrunc = (float)(int)fValue;
                if (!(fValue - fTrunc >= 0.0f))
                    fTrunc -= fOne;
                iCurrentGridX = (int)fTrunc >> 12;
            }
            {
                float fValue = QueuedGridShiftPosition_y;
                float fTrunc = (float)(int)fValue;
                if (!(fValue - fTrunc >= 0.0f))
                    fTrunc -= fOne;
                iCurrentGridY = (int)fTrunc >> 12;
            }
            iCurrentQueuedX = iCurrentGridX;
            iCurrentQueuedY = iCurrentGridY;
            BGSLocation* pLocation = 0;
            if (pWorldSpace)
                pLocation = pWorldSpace->GetLocationForWorldCoord(QueuedGridShiftPosition_2);
            ShowLoadingMenu(pLocation, false, false);
            BSTSingletonExplicit_pInstanceS->Pause();
            IOManager* pIOManager = pIOManager_2;
            bool bIOPaused;
            if (GetCurrentThreadId() != pIOManager->iIOManagerThreadID) {
                pIOManager->Pause();
                bIOPaused = true;
            } else {
                bIOPaused = false;
            }
            InitGridCells(QueuedGridShiftPosition_2, false);
            if (bIOPaused)
                pIOManager_2->Resume();
            BSTSingletonExplicit_pInstanceS->Resume();
        } else {
            BSTaskThread_sDoUpdateSleep = false;
            int iX = (int)FloorFloat(QueuedGridShiftPosition_2.x) >> 12;
            int iY = (int)FloorFloat(QueuedGridShiftPosition_y) >> 12;
            if (bLoading && static_cast<bool>((pSaveLoadGame_2->iGlobalFlags >> 5) & 1)) {
                iX = iCurrentGridX;
                iY = iCurrentGridY;
            }
            iCurrentQueuedX = iX;
            iCurrentQueuedY = iY;
            int iDeltaX = iX - iCurrentGridX;
            iCurrentGridX = iX;
            int iDeltaY = iY - iCurrentGridY;
            iCurrentGridY = iY;
            BSShaderManager_St_kOldGridArrayCenter_x = BSShaderManager_St_kGridArrayCenter_x;
            BSShaderManager_St_kGridArrayCenter_x = NiPoint2((float(iCurrentGridX) + 0.5f) * 4096.0f, (float(iCurrentGridY) + 0.5f) * 4096.0f);
            if ((BSShaderManager_St_kOldGridArrayCenter_x.x == NiPoint2_ZERO.x && BSShaderManager_St_kOldGridArrayCenter_y == NiPoint2_ZERO_y) || abs(iDeltaX) > 1 || abs(iDeltaY) > 1)
                BSShaderManager_St_kOldGridArrayCenter_x = BSShaderManager_St_kGridArrayCenter_x;
            TES_bLODFadeInProgress = true;
            BSShaderManager_St_kfGriddArrayLerpStart = BSShaderManager_St_fTimerValues_5;
            BSShaderManager_St_bLODFadeInProgress = true;
            HideUnneededLandPasses();
            if (!pInteriorCell) {
                pExteriorCellLoader_2->PostProcessCompletedTasks();
                if (pExteriorCellLoader_2->TryCancelTasks())
                    pExteriorCellLoader_2->WaitForTasks();
            }
            if (!pInteriorCell || bLoading) {
                if (bPreemptivelyUnloadCells_uValue_str) {
                    unsigned int uiUnloaded = 0;
                    for (unsigned int i = 0; i < iInteriorBufferSize_uValue_str; ++i) {
                        if (pInteriorBuffer[i] && (!pInteriorCell || pInteriorBuffer[i] != pInteriorCell) &&
                            !pInteriorBuffer[i]->IsRefListLocked()) {
                            BSTSingletonSDMBase_pinstanceS_17->UnloadCell(pInteriorBuffer[i]);
                            ++uiUnloaded;
                            pInteriorBuffer[i] = 0;
                        }
                    }
                    if (uiUnloaded && bAllowUnusedPurge)
                        BSTextureDB::PurgeUnusedTextures(false);
                }
                if (!pWorldSpace)
                    SetWorldSpace(BSTSingletonSDMBase_pinstanceS_17->GetFormOfTypeAtIndex(0x4a, 0), true);
                pGridCellA->SetCenter(iX, iY);
                bool bPersistencePaused = false;
                if (!AllCellsInGridLoaded(pWorldSpace, iCurrentGridX, iCurrentGridY)) {
                    bPersistencePaused = true;
                    BSTSingletonExplicit_pInstanceS->Pause();
                }
                if (abs(iDeltaX) > 1 || abs(iDeltaY) > 1)
                    InitModelsToLoad(MODEL_COUNT_TYPE(0));
                GridArrayLoad();
                if (BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pFirst) {
                    int iOldY = iCurrentGridY - iDeltaY;
                    int iOldX = iCurrentGridX - iDeltaX;
                    int iRadius = BGSGrassManager_iGrassCellRadius;
                    for (int iCellY = iOldY - iRadius; iCellY <= iRadius + iOldY; ++iCellY) {
                        for (int iCellX = iOldX - iRadius; iCellX <= iRadius + iOldX; ++iCellX) {
                            if (abs(iCellY - iCurrentGridY) > iRadius || abs(iCellX - iCurrentGridX) > iRadius) {
                                TESObjectCELL* pCell = GetGridCellCell(iCellX, iCellY);
                                if (pCell)
                                    BSTSingletonSDMBase_pinstanceS_29->RemoveCellGrass(*pCell);
                            }
                        }
                    }
                }
                UpdateEdgeCellVisibility();
                if (bPersistencePaused)
                    BSTSingletonExplicit_pInstanceS->Resume();
            }
            if (bAllowUnusedPurge)
                BSTextureDB::PurgeUnusedTextures(false);
            if (!pInteriorCell && pWorldSpace && !bLoading) {
                pWorldSpace->GetTerrainManager(false)->LoadedRectUpdateDelay = 0xFFFFFFFF;
                pWorldSpace->GetTerrainManager(false)->Update(QueuedGridShiftPosition_2, BGSTerrainManager::UPDATE_TYPE(3), false);
            }
            BSTaskThread_sDoUpdateSleep = true;
        }
        BSTSingletonSDMBase_pinstanceS_31->Update(bLoading);
        if (spLoadedAreaBound)
            spLoadedAreaBound->bRecomputeBounds = true;
        bQueuedGridShift_2 = false;
    }
    // Q14: is the cell part of the current or the queued loaded area; the game has this test inline in the loop below
    auto IsCellInLoadedArea = [](TESObjectCELL* apCell) -> bool {
        TES* pTES = tes_2;
        if (pTES->pInteriorCell)
            return apCell == pTES->pInteriorCell;
        TESWorldSpace* pWorldSpace = tes_2->pWorldSpace;
        if (pWorldSpace == apCell->GetWorldSpace()) {
             int iX, iY;
            apCell->GetDataXandY(iX, iY);
            const int iHalf = uGridsToLoad_uValue_str >> 1;
            if (SquareContains(pTES->iCurrentGridX - iHalf, pTES->iCurrentGridY - iHalf, uGridsToLoad_uValue_str, iX, iY))
                return true;
            if (SquareContains(pTES->iCurrentQueuedX - iHalf, pTES->iCurrentQueuedY - iHalf, uGridsToLoad_uValue_str, iX, iY))
                return true;
         }
        return false;
    };
    if (bMinimizeCachedExteriors_uValue_str) {
        for (unsigned int i = 0; i < iExteriorBufferSize_uValue_str; ++i) {
            TESObjectCELL* pCell = pExteriorBuffer[i];
            if (pCell && !IsCellInLoadedArea(pCell) && !pCell->IsAttached()) {
                for (; i < iExteriorBufferSize_uValue_str - 1; ++i)
                    pExteriorBuffer[i] = pExteriorBuffer[i + 1];
                pExteriorBuffer[iExteriorBufferSize_uValue_str - 1] = 0;
                BSTSingletonSDMBase_pinstanceS_17->UnloadCell(pCell);
                RemoveFirstEqualFast(PreloadedExtCellA_2, pCell);
                i = iExteriorBufferSize_uValue_str;
            }
        }
    }
    if (!bQueuedGridShift_2 && BSTSingletonSDMBase_pinstanceS_31->bIsPaused && !pGridCellA->HasPendingAttachDetach()) {
        BSTSingletonSDMBase_pinstanceS_31->Resume();
        if (pWorldSpace)
            pWorldSpace->GetTerrainManager(false)->LoadedRectUpdateDelay = 3;
    }
}
}   // namespace ns_TES_HandleQueuedLoadedAreaShift
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
