// Functions of game/interface/hud/HUDMarkerUtils in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

// @f4 0x140a3c260
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CalculateCompassMarkersFunctor_UpdateLocationMarkers {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESWorldSpace;
class MapMarkerData;
class PlayerCharacter : public TESObjectREFR
{
};
static inline bool TestFlag(const TESForm* form, unsigned bit)
{
    return (form->iFormFlags >> bit) & 1;
}
static inline float SquaredLength(const NiPoint3A& v)
{
    __m128 squares = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    squares = _mm_add_ss(squares, yz);
    return _mm_cvtss_f32(squares);
}

// SIMD arithmetic uses four aligned lanes from each position.
typedef __declspec(align(16)) NiPoint3A AlignedPoint;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T> class NiPointer
{
  public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object)
        {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

struct HandleEntry
{
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The mutable handle lookup clears a stale handle as well as the output pointer.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits)
    {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    }
    else
    {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T> class IndexArray : public BSTArray<T, BSTArrayHeapAllocator>
{
  public:
    bool empty() const { return this->size == 0; }
    T* entries() const { return static_cast<T*>(this->data); }
    struct IteratorBase
    {
        ~IteratorBase() {}
    };
    struct iterator : IteratorBase
    {
        T* value;
        iterator(T* p) : value(p) {}
        bool operator!=(const iterator& other) const { return value != other.value; }
    };
    iterator begin() const { return empty() ? 0 : entries(); }
    iterator end() const { return empty() ? 0 : entries() + this->size; }
    iterator erase(T* it)
    {
        unsigned index = static_cast<unsigned>(it - entries());
        unsigned remaining = this->size - index - 1;
        unsigned moved = remaining < 1 ? remaining : 1;
        MoveItems(this->data, index, this->size - moved, moved, sizeof(T));
        --this->size;
        if (!this->size)
            return 0;
        return entries() + index;
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
  public:
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    T* Get(unsigned i) { return static_cast<T*>(this->data) + i; }
};
typedef BSScrapArray<RefHandle> WorldLocations;

struct HUDMarkerArena
{
    char pad[0x30];
    unsigned uiCount;
    unsigned pad34;
};

class CompassLocationComparator
{
  public:
    WorldLocations* worldLocations;
    NiPoint3 playerLocation;
};

extern PlayerCharacter* pPlayer_2;
extern float fSurvivalCompassLocationMaxDist_uValue_str;
extern float fHUDCompassLocationMaxDist_uValue_str;

extern void PlayerCharacter_GetMapMarkerArray(const PlayerCharacter* self, WorldLocations& arMarkers);
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR* self);
enum DifficultyLevel : int;
extern DifficultyLevel PlayerCharacter_GetDifficultyLevel(const PlayerCharacter* self);
extern MapMarkerData* TESObjectREFR_GetMapMarkerData(TESObjectREFR* self);
extern bool MapMarkerData_GetHidden(const MapMarkerData* self);
extern unsigned AddUnique_unsigned_int_BSTArrayHeapAllocator(BSTArray<unsigned, BSTArrayHeapAllocator>& arArray, const unsigned& arValue);
extern unsigned ArrayPartitionRecursive_HUDMarkerUtils(BSTArray<unsigned, BSTArrayHeapAllocator>& arArray,
                              const CompassLocationComparator& arFunctor, unsigned aiLowIndex,
                              unsigned aiHighIndex);
extern void ArrayQuickSortRecursive_HUDMarkerUtils(BSTArray<unsigned, BSTArrayHeapAllocator>& arArray,
                          const CompassLocationComparator& arFunctor, unsigned aiLowIndex,
                          unsigned aiHighIndex);

enum MarkerIconTypes
{
    MARKER_ICON_LOCATION = 5
};
enum VisitAction
{
    Stop,
    Continue
};
struct LocationFilter
{
    WorldLocations& worldLocations;
    const NiPoint3& playerLocation;
    TESWorldSpace* const& pworldSpace;
    const float& locationMaxDistanceSq;
    const IndexArray<unsigned>::iterator& it;
    __forceinline VisitAction operator()(bool& remove) const
    {
        const unsigned idx = *it.value;
        bool sameWorld = false;
        float distSq = 0;
        if (idx < worldLocations.size)
        {
            NiPointer<TESObjectREFR> spmarker;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(*worldLocations.Get(idx), spmarker);
            if (spmarker.m_pObject)
            {
                AlignedPoint player(playerLocation);
                AlignedPoint diff;
                diff = _mm_sub_ps(spmarker.m_pObject->data.Location, _mm_load_ps(&player.x));
                distSq = SquaredLength(diff);
                sameWorld = pworldSpace == TESObjectREFR_GetWorldSpace(spmarker.m_pObject);
            }
        }
        remove = !sameWorld || distSq > locationMaxDistanceSq;
        return Continue;
    }
};
class CalculateCompassMarkersFunctor
{
  public:
    HUDMarkerArena HUDMarkerDataA;
    IndexArray<unsigned> CompassLocationIndices;
    unsigned uiLocationUpdateIndex;

    void UpdateLocationMarkers();
};

// The caller passes the local copy by address because the original handle has a copy constructor.
extern void CalculateCompassMarkersFunctor_CalculateCompassAngle(CalculateCompassMarkersFunctor* self, const RefHandle& ahCompassRef,
                          MarkerIconTypes auiMarkerFrame, bool abShowFloatingQuestMarker, bool abHostile);

// src: PC_PDB_2019 0x140a3c260
void CalculateCompassMarkersFunctor::UpdateLocationMarkers()
{
    WorldLocations worldLocations;
    PlayerCharacter_GetMapMarkerArray(pPlayer_2, worldLocations);
    const NiPoint3 playerLocation = pPlayer_2->data.Location;
    TESWorldSpace* const pworldSpace = TESObjectREFR_GetWorldSpace(pPlayer_2);
    const float maxDistance = PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6 ? fSurvivalCompassLocationMaxDist_uValue_str : fHUDCompassLocationMaxDist_uValue_str;
    const float locationMaxDistanceSq = maxDistance * maxDistance;

    IndexArray<unsigned>& indices = CompassLocationIndices;
    IndexArray<unsigned>::iterator it = indices.begin();
    LocationFilter visit = {worldLocations, playerLocation, pworldSpace, locationMaxDistanceSq, it};
    VisitAction action = Continue;
    while (it != indices.end() && action == Continue)
    {
        bool remove;
        action = visit(remove);
        if (remove)
            it = indices.erase(it.value);
        else
            ++it.value;
    }

    if (worldLocations.size)
    {
        for (size_t n = 10; n; --n)
        {
            uiLocationUpdateIndex = uiLocationUpdateIndex % worldLocations.size;
            NiPointer<TESObjectREFR> spmarker;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(*worldLocations.Get(uiLocationUpdateIndex), spmarker);
            if (spmarker.m_pObject)
            {
                MapMarkerData* marker = TESObjectREFR_GetMapMarkerData(spmarker.m_pObject);
                if (!TestFlag(spmarker.m_pObject, 11) && marker && !MapMarkerData_GetHidden(marker) &&
                    pworldSpace == TESObjectREFR_GetWorldSpace(spmarker.m_pObject))
                {
                    AlignedPoint player(playerLocation);
                    AlignedPoint diff;
                    diff = _mm_sub_ps(spmarker.m_pObject->data.Location, _mm_load_ps(&player.x));
                    if (!(SquaredLength(diff) > locationMaxDistanceSq))
                        AddUnique_unsigned_int_BSTArrayHeapAllocator(indices, uiLocationUpdateIndex);
                }
            }
            ++uiLocationUpdateIndex;
        }
    }

    CompassLocationComparator comparator = {&worldLocations, playerLocation};

    if (indices.size > 1)
    {
        // Recursive sorting checks its upper bound again after excluding empty and single-element arrays.
        const unsigned last = indices.size - 1;
        if (last)
        {
            const unsigned pivot = ArrayPartitionRecursive_HUDMarkerUtils(indices, comparator, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_HUDMarkerUtils(indices, comparator, 0, pivot - 1);
            if (pivot < indices.size - 1)
                ArrayQuickSortRecursive_HUDMarkerUtils(indices, comparator, pivot + 1, last);
        }
    }

    for (unsigned i = 0; i < CompassLocationIndices.size && i < 15 && HUDMarkerDataA.uiCount < 48; ++i)
    {
        const unsigned idx = CompassLocationIndices.entries()[i];
        NiPointer<TESObjectREFR> spmarker;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(*worldLocations.Get(idx), spmarker);
        if (spmarker.m_pObject && !TestFlag(spmarker.m_pObject, 11) && TESObjectREFR_GetMapMarkerData(spmarker.m_pObject))
        {
            RefHandle h = *worldLocations.Get(CompassLocationIndices.entries()[i]);
            CalculateCompassMarkersFunctor_CalculateCompassAngle(this, h, MARKER_ICON_LOCATION, false, false);
        }
    }
}
}   // namespace ns_CalculateCompassMarkersFunctor_UpdateLocationMarkers
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
