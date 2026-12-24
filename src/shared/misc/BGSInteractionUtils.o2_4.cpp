// Functions of shared/misc/BGSInteractionUtils in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x14019b3f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_InteractionUtils_GetFurnitureExitTranslation_TESObjectREFR_TESRace_SEX_bool_TESObjectREFR_NiPoint3 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSFixedString_dtor(BSFixedString*) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();

template<class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    explicit BSScrapArray(unsigned reserve) {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserve, sizeof(T));
    }
    __forceinline ~BSScrapArray() throw() {
        if (data) {
            T* item = static_cast<T*>(data);
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~T();
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace AnimationSystemUtils {
struct UtilsClipData {
    void* clip;
    void* animation;
    float playbackParameters[3];
    ~UtilsClipData() throw();
};
}

struct EVENT_COLLECT_FILTER {
    unsigned __int64 flags;
    EVENT_COLLECT_FILTER() throw();
};
class TESRace;
class TESBoundObject;
enum SEX : int {};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct __declspec(align(16)) OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR {
public:
    char referenceState[0xc0];
    OBJ_REFR data;
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    bool IsFurniture() const throw();
    float GetScale() const throw();
};
namespace InteractionUtils {
struct InteractionData {
    BSScrapArray<AnimationSystemUtils::UtilsClipData> clips;
    unsigned __int64 subgraph;
    BSFixedString event;
    const void* idle;
    ~InteractionData() throw() { BSFixedString_dtor(&event); }
};
}
extern const NiPoint3 NiPoint3_ZERO_2;
extern bool TESFurniture_IsFirstOnly(const TESObjectREFR&) throw();
extern bool InteractionUtils_CollectInteractionData(const TESRace&, SEX, bool, int, unsigned, const TESObjectREFR*, const TESObjectREFR&,
                          const EVENT_COLLECT_FILTER*, BSScrapArray<InteractionUtils::InteractionData>&) throw();
extern bool AnimationSystemUtils_GetAnimationEndpoint(float, const BSScrapArray<AnimationSystemUtils::UtilsClipData>&, NiPoint3&, NiPoint3&,
                          float&, NiPoint3&, NiPoint3&, NiPoint3&, NiPoint3&) throw();
namespace InteractionUtils {
// src: PC_PDB_2019 0x14019b3f0
bool GetFurnitureExitTranslation(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace,
                                 SEX aInteractingSex, bool abForPlayer, TESObjectREFR& arInteractionRef,
                                 NiPoint3& arTranslationOUT) {
    bool result = false;
    BSScrapArray<InteractionData> exitData(9);
    TESBoundObject* furniture = arInteractionRef.IsFurniture() ? arInteractionRef.GetObjectReference() : 0;
    if (furniture) {
        EVENT_COLLECT_FILTER filter;
        InteractionUtils_CollectInteractionData(arInteractingRace, aInteractingSex, abForPlayer && furniture && TESFurniture_IsFirstOnly(arInteractionRef),
                      2, 0x8b, &arInteractingRef, arInteractionRef, &filter, exitData);
        if (exitData.size) {
            NiPoint3 endRotation(NiPoint3_ZERO_2.x, NiPoint3_ZERO_2.y, NiPoint3_ZERO_2.z);
            NiPoint3 startVelocity(NiPoint3_ZERO_2.x, NiPoint3_ZERO_2.y, NiPoint3_ZERO_2.z);
            NiPoint3 endVelocity(NiPoint3_ZERO_2.x, NiPoint3_ZERO_2.y, NiPoint3_ZERO_2.z);
            NiPoint3 startRotationSpeed(NiPoint3_ZERO_2.x, NiPoint3_ZERO_2.y, NiPoint3_ZERO_2.z);
            NiPoint3 endRotationSpeed(NiPoint3_ZERO_2.x, NiPoint3_ZERO_2.y, NiPoint3_ZERO_2.z);
            float fendTime = 0.0f;
            if (AnimationSystemUtils_GetAnimationEndpoint(arInteractingRef.GetScale(), static_cast<InteractionData*>(exitData.data)->clips,
                              arTranslationOUT, endRotation, fendTime, startVelocity, endVelocity,
                              startRotationSpeed, endRotationSpeed))
                result = true;
        }
    }
    return result;
}
}
}   // namespace ns_InteractionUtils_GetFurnitureExitTranslation_TESObjectREFR_TESRace_SEX_bool_TESObjectREFR_NiPoint3
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
