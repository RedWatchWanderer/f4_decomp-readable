// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"

// @f4 0x140e63a00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace ns_SendAnimObjectEnterEvents {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* apAllocator) throw();   // BSScrapArrayAllocator::Deallocate; Q14: nothrow
bool BSTArrayBase_InitialReserve(BSTArrayBase* apThis, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize) throw();   // BSTArrayBase::InitialReserve; Q14: nothrow
void BSTArrayBase_ctor(BSTArrayBase* apThis) throw();   // BSTArrayBase::BSTArrayBase; Q14: nothrow
void BSTArrayBase_dtor(BSTArrayBase* apThis) throw();   // BSTArrayBase::~BSTArrayBase; Q14: nothrow
void BSFixedString_dtor(BSFixedString* apThis) throw();   // BSFixedString::~BSFixedString; Q14: nothrow

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    __forceinline ~BSScrapArray()
    {
        if (data)
        {
            T* p = (T*)data;
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i, ++p)
                p->~T();
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        BSTArrayBase_InitialReserve(this, kFunctor, auiCount, sizeof(T));
    }
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

class Actor;
class TESObjectREFR;
class HandleManager;
class ClipGeneratorData;
class BoundAnimationData;

template <class T, class M>
class BSPointerHandleManagerInterface {};

template <class T>
class NiPointer
{
public:
    T* get() const { return pObject; }
    T* pObject;
};

template <class M>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};

struct EnterEventFunctor
{
    Actor& rActor;
};

void ClipGeneratorData_ForEachEvent_lambda_2b9d4475(ClipGeneratorData* apThis, EnterEventFunctor& arFunctor) throw();    // ClipGeneratorData::ForEachEvent<lambda>; Q14: nothrow
void BoundAnimationData_ForEachEvent_lambda_2b9d4475(BoundAnimationData* apThis, EnterEventFunctor& arFunctor) throw();   // BoundAnimationData::ForEachEvent<lambda>; Q14: nothrow

namespace AnimationSystemUtils {
struct UtilsClipData
{
    ~UtilsClipData() throw();
    ClipGeneratorData* pClipGenerator;    // 00
    BoundAnimationData* pBoundAnimation;  // 08
    uint64_t unk10;
    uint64_t unk18;
};
}

namespace InteractionUtils {
struct InteractionData
{
    ~InteractionData() { BSFixedString_dtor(&kName); }
    BSScrapArray<AnimationSystemUtils::UtilsClipData> kClipsA;   // 00
    uint64_t unk20;
    BSFixedString kName;   // 28
    uint64_t unk30;
};
bool CollectActionIdlesAndInteractionData(const TESObjectREFR& arRef, const TESObjectREFR* apFurniture, uint32_t auiAction, bool abFlag, BSScrapArray<InteractionData>& arDataA) throw();   // Q14: nothrow
}

// src: PC_PDB_2019 0x140e63a00
void SendAnimObjectEnterEvents(Actor& arActor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& arspFurniture)
{
    BSScrapArray<InteractionUtils::InteractionData> actionIdlesA;
    actionIdlesA.Reserve(9);
    InteractionUtils::CollectActionIdlesAndInteractionData((const TESObjectREFR&)arActor, arspFurniture.get(), 0x8a, false, actionIdlesA);
    if (actionIdlesA.size)
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData>& kClipsA = actionIdlesA[0].kClipsA;
        AnimationSystemUtils::UtilsClipData* p = kClipsA.begin();
        AnimationSystemUtils::UtilsClipData* pEnd = kClipsA.size == 0 ? 0 : p + kClipsA.size;
        if (p != pEnd)
        {
            EnterEventFunctor kFunctor = { arActor };
            do
            {
                if (p->pClipGenerator)
                    ClipGeneratorData_ForEachEvent_lambda_2b9d4475(p->pClipGenerator, kFunctor);
                if (p->pBoundAnimation)
                    BoundAnimationData_ForEachEvent_lambda_2b9d4475(p->pBoundAnimation, kFunctor);
                ++p;
            } while (p != pEnd);
        }
    }
}
}   // namespace ns_SendAnimObjectEnterEvents
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
