// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSExtraData.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"

// @f4 0x1400b9330
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_ExtraUsedMarkers_GetMarkerUser {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class Actor;

struct BSPointerHandleEntry {
    uint32_t uiFlags;
    BSHandleRefObject* pPointer;
};

extern BSPointerHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct MarkerUsedData {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    unsigned int uiMarkerID;
    AITimeStamp TimeStamp;
};

class ExtraUsedMarkers : public BSExtraData {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerUser(unsigned int auiMarkerIndex) const;

    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> UsedMarkerArray;
};

static inline bool IsValidActorHandle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aHandle) {
    bool bValid = false;
    uint32_t uiIndex = aHandle.iBits & 0x1FFFFFu;
    const BSPointerHandleEntry& kEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    if ((kEntry.uiFlags & 0x04000000u) != 0 &&
        (kEntry.uiFlags & 0x03E00000u) == (aHandle.iBits & 0x03E00000u)) {
        bValid = (kEntry.pPointer->m_uiRefCount >> 11) == uiIndex;
    }
    return bValid;
}

// src: PC_PDB_2019 0x1400b9330
BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ExtraUsedMarkers::GetMarkerUser(unsigned int auiMarkerIndex) const {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hReturn;
    for (uint32_t i = 0; i < UsedMarkerArray.size; ++i) {
        const MarkerUsedData& rEntry = static_cast<const MarkerUsedData*>(UsedMarkerArray.data)[i];
        if (auiMarkerIndex == rEntry.uiMarkerID) {
            if (IsValidActorHandle(rEntry.hActor)) {
                hReturn = rEntry.hActor;
            }
            break;
        }
    }
    return hReturn;
}
}   // namespace ns_ExtraUsedMarkers_GetMarkerUser
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
