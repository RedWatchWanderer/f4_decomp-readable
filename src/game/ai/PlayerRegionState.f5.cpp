// Functions of game/ai/PlayerRegionState in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <new>
#include "types/TESRegionSound.h"
#include "types/TESWeather.h"
#include "types/TESRegionList.h"

// @f4 0x140f01e40  game/ai/PlayerRegionState.cpp:74
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

struct RegionContext {
    unsigned previous;
    RegionContext() : previous(etMemContextS) { etMemContextS = 102; }
    ~RegionContext() { etMemContextS = previous; }
};

class TESRegionPoint {
  public:
    float x, y;
    TESRegionPoint(float, float);
    TESRegionPoint(const NiPoint3 &);
};
extern void TESRegionPoint_ctor_NiPoint3(TESRegionPoint *, const NiPoint3 *);
inline TESRegionPoint::TESRegionPoint(const NiPoint3 &p) { TESRegionPoint_ctor_NiPoint3(this, &p); }
class TESRegionPointList {
  public:
    bool IsInsideRegion(const TESRegionPoint *) const;
};
class TESWorldSpace;
class TESRegion;
class TESObjectCELL {
  public:
    char formState[0x40];
    unsigned short sCellFlags;
    char cellData[0x86];
    TESWorldSpace *worldSpace;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    __forceinline TESWorldSpace *GetWorldSpace() const { return IsInterior() ? 0 : worldSpace; }
    void GetWorldXandY(float &, float &) const;
    TESRegionList *GetRegionList(bool);
};
template <class T> class RegionArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    struct iterator {
        T *p;
        iterator(T *it) : p(it) {}
        T &operator*() const { return *p; }
        iterator &operator++() {
            ++p;
            return *this;
        }
        bool operator!=(const iterator &other) const { return p != other.p; }
    };
    iterator begin() const { return !size ? 0 : static_cast<T *>(data); }
    iterator end() const { return !size ? 0 : static_cast<T *>(data) + size; }
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline void Reserve(unsigned count) {
        SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, count, sizeof(T));
    }
    __forceinline void Add(const T &value) {
        unsigned alloc = capacity;
        unsigned i =
            AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), alloc, sizeof(T));
        if (i != ~0u)
            new (static_cast<T *>(data) + i) T(value);
    }
};
class BGSMusicType {
  public:
    char musicData[0x2c];
    unsigned char ucPriority;
};
class TESRegionData {
  public:
    virtual ~TESRegionData();
    unsigned char bOverride, bIgnore, cPriority;
};
class TESRegionDataSound : public TESRegionData {
  public:
    BGSMusicType *pMusicType;
    RegionArray<TESRegionSound *> SoundsA;
};
enum REGION_DATA_ID { REGION_DATA_WEATHER_ID = 3, REGION_DATA_SOUND_ID = 7 };
class TESRegionDataList {
  public:
    TESRegionData *Find(REGION_DATA_ID);
};
typedef BSSimpleList<TESRegionPointList *> BoundList;
class TESRegion {
  public:
    char formHeader[16];
    unsigned iFormFlags;
    char formFields[12];
    TESRegionDataList *pDataList;
    BoundList *pPointLists;
    TESWorldSpace *pWorldSpace;
    TESWeather* pCurrentWeather;
    float EmittanceColor[3], LODDistanceModifier, OcclusionAccuracy;
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    bool IsBorder() const { return ((iFormFlags >> 6) & 1) != 0; }
};
class PlayerRegionState {
  public:
    struct Data {
        RegionArray<TESRegionSound *> RegionSoundsA;
        RegionArray<TESRegion *> BorderRegions;
        TESRegion *pLastKnownWeatherRegion;
        BGSMusicType *pLastKnownRegionMusic;
        float OcclusionAccuracy, LODMult;
        bool bPlayerCellFullyBorderContained, bLastTestInBorderRegion;
    };
    static void DetermineRegionStateFromLocation(TESObjectCELL &arCell, const NiPoint3 &arCoordinates,
                                                 Data &arTargetData);
};
// The call takes no threshold and returns the float stored in OcclusionAccuracy.
extern float BSPrecomputedVisibility_QDefaultAccurateOcclusionThreshold();
extern const float CELL_WIDTH_FLOAT;
// src: PC_PDB_2019 0x140f01e40
void PlayerRegionState::DetermineRegionStateFromLocation(TESObjectCELL &arCell, const NiPoint3 &arCoordinates,
                                                         Data &arTargetData) {
    RegionContext context;
    if (!arCell.IsInterior())
        arTargetData.pLastKnownWeatherRegion = 0;
    arTargetData.pLastKnownRegionMusic = 0;
    float flowX, flowY;
    arCell.GetWorldXandY(flowX, flowY);
    float fhighX = CELL_WIDTH_FLOAT + flowX, fhighY = CELL_WIDTH_FLOAT + flowY;
    TESRegionPoint sw(flowX, flowY), nw(flowX, fhighY), se(fhighX, flowY), ne(fhighX, fhighY);
    TESRegionPoint testPoint(arCoordinates);
    arTargetData.OcclusionAccuracy = BSPrecomputedVisibility_QDefaultAccurateOcclusionThreshold();
    arTargetData.LODMult = 1.0f;
    TESRegionDataSound *psoundOverrideRegion = 0;
    TESRegionList *list = arCell.GetRegionList(true);
    if (!list)
        return;
    for (BSSimpleList<TESRegion *> *pcurrentNode = list; pcurrentNode && pcurrentNode->m_item; pcurrentNode = pcurrentNode->m_pkNext) {
        TESRegion *pcurrentRegion = pcurrentNode->m_item;
        if (pcurrentRegion->IsDeleted() || (pcurrentRegion->pWorldSpace && pcurrentRegion->pWorldSpace != arCell.GetWorldSpace()))
            continue;
        BoundList *areas = pcurrentRegion->pPointLists;
        if (!areas || (!areas->m_pkNext && !areas->m_item))
            continue;
        bool inside = false;
        for (BoundList *area = areas; !inside && area && area->m_item; area = area->m_pkNext) {
            TESRegionPointList *pRPL = area->m_item;
            float accuracy = pcurrentRegion->OcclusionAccuracy;
            arTargetData.OcclusionAccuracy =
                arTargetData.OcclusionAccuracy > accuracy ? arTargetData.OcclusionAccuracy : accuracy;
            float lod = pcurrentRegion->LODDistanceModifier != 0.0f ? pcurrentRegion->LODDistanceModifier : 1.0f;
            arTargetData.LODMult = arTargetData.LODMult < lod ? arTargetData.LODMult : lod;
            if (!pRPL->IsInsideRegion(&testPoint))
                continue;
            TESRegionDataSound *sound = static_cast<TESRegionDataSound *>(pcurrentRegion->pDataList->Find(REGION_DATA_SOUND_ID));
            if (sound) {
                if (sound->bOverride &&
                    (!psoundOverrideRegion ||
                     (psoundOverrideRegion != sound && psoundOverrideRegion->cPriority < sound->cPriority))) {
                    arTargetData.RegionSoundsA.Clear();
                    psoundOverrideRegion = sound;
                    if (sound->pMusicType)
                        arTargetData.pLastKnownRegionMusic = sound->pMusicType;
                }
                if (!psoundOverrideRegion || psoundOverrideRegion == sound) {
                    arTargetData.RegionSoundsA.Reserve(arTargetData.RegionSoundsA.size + sound->SoundsA.size);
                    for (TESRegionSound *i : sound->SoundsA)
                        arTargetData.RegionSoundsA.Add(i);
                    BGSMusicType *music = sound->pMusicType;
                    if (music && (!arTargetData.pLastKnownRegionMusic ||
                                  music->ucPriority < arTargetData.pLastKnownRegionMusic->ucPriority))
                        arTargetData.pLastKnownRegionMusic = music;
                }
            }
            if (pcurrentRegion->IsBorder()) {
                arTargetData.bLastTestInBorderRegion = true;
                if (pRPL->IsInsideRegion(&sw) && pRPL->IsInsideRegion(&nw) &&
                    pRPL->IsInsideRegion(&se) && pRPL->IsInsideRegion(&ne))
                    arTargetData.bPlayerCellFullyBorderContained = true;
            }
            TESRegionData *weather = pcurrentRegion->pDataList->Find(REGION_DATA_WEATHER_ID);
            TESRegion *old = arTargetData.pLastKnownWeatherRegion;
            if (old) {
                TESRegionData *oldWeather = old->pDataList->Find(REGION_DATA_WEATHER_ID);
                if (weather && (!oldWeather || (weather->bOverride && !oldWeather->bOverride) ||
                                (weather->bOverride == oldWeather->bOverride &&
                                 weather->cPriority > oldWeather->cPriority)))
                    arTargetData.pLastKnownWeatherRegion = pcurrentRegion;
            } else if (weather)
                arTargetData.pLastKnownWeatherRegion = pcurrentRegion;
            inside = true;
        }
        if (pcurrentRegion->IsBorder())
            arTargetData.BorderRegions.Add(pcurrentRegion);
    }
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
