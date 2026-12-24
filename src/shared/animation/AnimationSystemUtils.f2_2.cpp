// Functions of shared/animation/AnimationSystemUtils in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <math.h>

// @f4 0x140801dc0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_AnimationSystemUtils_CalculateSpeedAdjustToSyncAnimationCycles {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// The index check rejects out-of-range values with an unsigned comparison.
enum SyncPointTypes : unsigned;

struct BSTObjectArenaScrapAllocBase {
    void *pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {};

template <class T, class A, unsigned N> class BSTObjectArena : public A {
  public:
    struct Page {
        T Data[N];
        Page *pNext;
    };
    struct Iterator {
        T *pEntry;
        Page *pPage;
        Iterator(T *apEntry, Page *apPage) : pEntry(apEntry), pPage(apPage) {}
        T &operator*() const { return *pEntry; }
        bool operator!=(const Iterator &arOther) const { return pEntry != arOther.pEntry; }
        Iterator &operator++() {
            ++pEntry;
            if (pEntry >= pPage->Data + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pEntry = pPage->Data;
            }
            return *this;
        }
    };
    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    T *pCurrAddPos;
    T *pCurrHeadPos;
    unsigned int Size;

    Iterator end() const {
        T *value = pCurrAddPos;
        Page *page = pCurr;
        if (page && value >= page->Data + N) {
            page = page->pNext;
            if (page)
                value = page->Data;
        }
        return Iterator(value, 0);
    }
    Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};

namespace AnimationSystemUtils {
struct SyncPoint {
    BSFixedString name;
    float time;
    unsigned eventData;
};
typedef BSTObjectArena<SyncPoint, BSTObjectArenaScrapAlloc, 32> SyncPointArena;
struct ActiveSyncInfo {
    SyncPointArena SyncPointA;
    float fCurrentTime, fTimeMultiplier, fDuration;
};
extern const float real_34000000; // Speed threshold (float epsilon).
extern const float real_7f7fffff; // Largest finite float indicates no matching event.
extern bool bApplyFootSyncVelocityChangeS_uValue_str;
extern float fMaxVelocityChangePercentS_uValue_str;
struct EventNames {
    unsigned capacity;
    union {
        BSFixedString *heap;
        unsigned char local[4 * sizeof(BSFixedString)];
    } names;
    const BSFixedString &operator[](unsigned i) const {
        return (capacity >> 31 ? reinterpret_cast<const BSFixedString *>(names.local) : names.heap)[i];
    }
};
extern EventNames SyncPointEventNames;
// src: PC_PDB_2019 0x140801dc0
bool CalculateSpeedAdjustToSyncAnimationCycles(float afRequestedSpeedC, float afCurrentDistToAnimC,
                                               const ActiveSyncInfo &arCurrentSyncInfoC,
                                               float afTimeBeforeTargetFootfallC,
                                               const SyncPointTypes &arClosestSyncC,
                                               float &arfReturnedSpeedDelta) {
    arfReturnedSpeedDelta = 0.0f;
    bool success = false;
    if (afRequestedSpeedC > real_34000000 && arClosestSyncC < 4 && bApplyFootSyncVelocityChangeS_uValue_str) {
        float travel = afCurrentDistToAnimC / afRequestedSpeedC;
        float phase = fmodf(travel / arCurrentSyncInfoC.fTimeMultiplier + arCurrentSyncInfoC.fCurrentTime,
                            arCurrentSyncInfoC.fDuration);
        const BSFixedString eventToCheckForC(SyncPointEventNames[arClosestSyncC]);
        float closest = real_7f7fffff;
        for (SyncPointArena::Iterator it = arCurrentSyncInfoC.SyncPointA.begin();
             it != arCurrentSyncInfoC.SyncPointA.end(); ++it) {
            if ((*it).name.pData == eventToCheckForC.pData) {
                float delta = (*it).time - afTimeBeforeTargetFootfallC;
                if (delta < 0.0f)
                    delta += arCurrentSyncInfoC.fDuration;
                delta -= phase;
                if (fabsf(delta) > arCurrentSyncInfoC.fDuration * 0.5f)
                    delta -= delta / fabsf(delta) * arCurrentSyncInfoC.fDuration;
                if (fabsf(delta) < fabsf(closest))
                    closest = delta;
            }
        }
        if (closest != real_7f7fffff) {
            arfReturnedSpeedDelta = afCurrentDistToAnimC / (travel + closest) - afRequestedSpeedC;
            float required = arfReturnedSpeedDelta;
            float limit = fMaxVelocityChangePercentS_uValue_str * afRequestedSpeedC;
            float low = -fMaxVelocityChangePercentS_uValue_str * afRequestedSpeedC;
            if (required > limit)
                arfReturnedSpeedDelta = limit;
            else if (required < low)
                arfReturnedSpeedDelta = low;
            success = required == arfReturnedSpeedDelta;
        }
    }
    return success;
}
}
}   // namespace ns_AnimationSystemUtils_CalculateSpeedAdjustToSyncAnimationCycles
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
