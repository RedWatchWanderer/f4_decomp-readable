#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include <float.h>
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "Workshop_ContextData.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"


// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer, the non-const handle overload); src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the dereference, getPtr, Acquire and Release)

// src: PDB 1.10.155 (the base)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::Entry
struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ab60 and 0x14000ac90; visible template bodies from L0582.
template <class TObject, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<TObject>& arSmartPointer)
    {
        const unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<TObject*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else arSmartPointer = 0;
        return arSmartPointer != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<TObject>& arSmartPointer)
    {
        const unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = rEntry.pObject;
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
                arSmartPointer = 0;
        }
        else arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

// the handle of the item being moved
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_CurrentPlacementItemData;
// the workshop reference's handle
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hCurrentWorkshop;

extern bool Workshop_bAdjustMode;
extern float Workshop_PlacementItemTranslLS;
extern float Workshop_PlacementItemTranslLS_y;
extern float Workshop_PlacementItemTranslLS_z;
extern float Workshop_CurrentPlacementItemData_SinkDepth;
extern float Workshop_CurrentPlacementItemData_ZOffset;
extern float Workshop_kLastGroundInfo_GroundHeight;
extern float Workshop_kLastGroundInfo_DepthSunk;

namespace Workshop
{
    bool IsLocationWithinBuildableArea(const TESObjectREFR& arRefr, const NiPoint3& arLocation);

    // src: PC_PDB_2019 0x14021ab90
    bool CheckFreeMovePosition(const ContextData& arContext)
    {
        bool bResult = true;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spitem(Workshop_CurrentPlacementItemData);
        if (spitem)
        {
        NiPoint3 rightVector = NiPoint3::UNIT_Z.UnitCross(arContext.LookDir);
        NiPoint3 upVector = !Workshop_bAdjustMode ? rightVector.UnitCross(arContext.LookDir) : NiPoint3::UNIT_Z;
        NiPoint3 forwardVector = !Workshop_bAdjustMode ? arContext.LookDir : rightVector.UnitCross(upVector);
        NiPoint3 loc = forwardVector * Workshop_PlacementItemTranslLS_y + arContext.LookPos + rightVector * Workshop_PlacementItemTranslLS + upVector * Workshop_PlacementItemTranslLS_z;
        const float fItemZ = spitem->data.Location.z;
        NiPoint3 workshopItemLoc = loc;
        const float fLowerZ = workshopItemLoc.z - Workshop_CurrentPlacementItemData_ZOffset;
        const float fItemLowerZ = fItemZ - Workshop_CurrentPlacementItemData_ZOffset;
        bool bValid = true;
        if (fLowerZ < fItemLowerZ)
        {
            if (Workshop_kLastGroundInfo_GroundHeight > -FLT_MAX)
            {
                if (Workshop_CurrentPlacementItemData_SinkDepth > 0.0f)
                {
                    if (Workshop_kLastGroundInfo_DepthSunk > 0.0f)
                    {
                        if (fLowerZ <= Workshop_kLastGroundInfo_GroundHeight &&
                            fLowerZ + Workshop_CurrentPlacementItemData_ZOffset + Workshop_CurrentPlacementItemData_SinkDepth > Workshop_kLastGroundInfo_GroundHeight)
                            bValid = true;
                        else
                            bValid = false;
                    }
                    else
                    {
                        bValid = true;
                    }
                }
                else
                {
                    bValid = fLowerZ >= Workshop_kLastGroundInfo_GroundHeight;
                }
            }
        }

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spworkshopRef(Workshop_hCurrentWorkshop);
        bResult = bValid && spworkshopRef && IsLocationWithinBuildableArea(*spworkshopRef, workshopItemLoc);

        }
        return bResult;
    }
}
