// Functions of game/ai/movement/MovementControllerNPC in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140f27f00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementControllerNPC_RetrieveIdleData {
// src: PC_PDB_2019 0x140f27f00
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t aFormID);
    uint8_t pad08[0x1a];
    uint8_t formType;
};
class TESIdleForm : public TESForm {};
class TESObjectREFR;
struct IdleMovementData;

class BSFixedString
{
public:
    void* pData;
    ~BSFixedString();
};

class IMovementSelectIdle
{
public:
    enum MOVEMENT_IDLE_TYPE
    {
        kPrimary
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        InitialReserve(functor, count, sizeof(T));
    }
    __forceinline ~BSTArray()
    {
        T* data = (T*)this->QBuffer();
        if (data)
        {
            uint32_t n = size;
            T* p = data;
            for (uint32_t i = 0; i < n; ++i, ++p)
                p->~T();
            this->Deallocate();
            size = 0;
        }
    }
};


namespace AnimationSystemUtils
{
    class UtilsClipData
    {
    public:
        ~UtilsClipData();
        uint8_t data[0x20];
    };
}

namespace InteractionUtils
{
    struct InteractionData
    {
        BSTArray<AnimationSystemUtils::UtilsClipData, BSScrapArrayAllocator> clips;
        uint64_t interaction;
        BSFixedString name;
        uint32_t flags;
    };
}

bool InteractionUtils_GetInteractionDataForIdle(TESObjectREFR* apRef, const TESIdleForm& arIdle, const BSFixedString& arName, BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>& arData);

bool MovementTweenerAnimationUtils_GetAnimationMovementData_MovementTweenerAnimationUtils(TESObjectREFR* apRef, const InteractionUtils::InteractionData* apData, IdleMovementData& arResult, bool abSecondary);

class MovementControllerNPC
{
public:
    virtual bool RetrieveIdleData(uint32_t aIdleFormIDC, BSFixedString const& arDynamicIdleNameC, IMovementSelectIdle::MOVEMENT_IDLE_TYPE const& arMovementType, IdleMovementData& arResultData) const;
    uint8_t pad08[0x58];
    TESObjectREFR* pActor;
};

bool MovementControllerNPC::RetrieveIdleData(uint32_t aIdleFormIDC, BSFixedString const& arDynamicIdleNameC, IMovementSelectIdle::MOVEMENT_IDLE_TYPE const& arMovementType, IdleMovementData& arResultData) const
{
    bool result = false;
    TESForm* form = TESForm::GetFormByNumericID(aIdleFormIDC);
    TESIdleForm* idle = (form && form->formType == 0x51) ? (TESIdleForm*)form : 0;
    BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator> interactionData(32);
    if (idle && InteractionUtils_GetInteractionDataForIdle(pActor, *idle, arDynamicIdleNameC, interactionData) && interactionData.size)
        result = MovementTweenerAnimationUtils_GetAnimationMovementData_MovementTweenerAnimationUtils(pActor, (InteractionUtils::InteractionData*)interactionData.QBuffer(), arResultData, arMovementType != IMovementSelectIdle::kPrimary);
    return result;
}
}   // namespace ns_MovementControllerNPC_RetrieveIdleData
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
