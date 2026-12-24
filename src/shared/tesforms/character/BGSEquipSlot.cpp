// Functions of shared/tesforms/character/BGSEquipSlot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <stddef.h>
#include <cstring>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405639a0
namespace ns_BGSEquipSlot_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);

template <class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&count);
    }
};

class TESForm {
public:
    TESForm();
    virtual ~TESForm();
    unsigned char formData[0x12];
    unsigned char formType;
    unsigned char padding[5];
};

class ActorValueInfo;
class BGSEquipSlot : public TESForm {
public:
    BGSEquipSlot();
    virtual ~BGSEquipSlot();
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> ParentSlotA;
    unsigned int uiFlags;
    ActorValueInfo* pConditionActorValue;
};
static_assert(sizeof(BGSEquipSlot) == 72, "equip slot size");

// src: PC_PDB_2019 0x1405639a0
BGSEquipSlot::BGSEquipSlot() : uiFlags(0), pConditionActorValue(nullptr)
{
    formType = 0x7c;
}
}   // namespace ns_BGSEquipSlot_ctor

// @f4 0x1405639f0
namespace ns_BGSEquipSlot_dtor {
// The thread's memory context id.
extern __declspec(thread) uint32_t etMemContextS;

extern const void* BGSEquipSlot_vftable[];

struct SavedContext {
    uint32_t value;
};

// BSTArray<T, BSTArrayHeapAllocator> with its two parts.
struct EquipSlotArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct BGSEquipSlot;
void TESForm_dtor(BGSEquipSlot* form);

// src: RTTI
struct BGSEquipSlot {
    const void* const* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    EquipSlotArray parentSlots;

    void BGSEquipSlot_dtor();
};

// Destructor body: frees the parent slot array under the form memory context, then tears down the array and the
// TESForm base.
void BGSEquipSlot::BGSEquipSlot_dtor()
{
    vtable = BGSEquipSlot_vftable;
    EquipSlotArray& slots = parentSlots;
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x62;
    slots.Clear();
    etMemContextS = saved.value;
    slots.Clear();
    BSTArrayBase_dtor(&slots.base);
    BSTArrayHeapAllocator_dtor(&slots.allocator);
    TESForm_dtor(this);
}
}   // namespace ns_BGSEquipSlot_dtor

// @f4 0x140563aa0
namespace ns_BGSEquipSlot_InitEquipSlots {
// src: PC_PDB_2019 0x140563aa0
// Initializes flag bit 2 on all BGSEquipSlot forms based on whether any base slot has bit 2 set.

class BGSEquipSlot;

struct EquipSlotFunctorA { uint8_t dummy; };
struct EquipSlotFunctorB { uint8_t dummy; };

extern int BGSEquipSlot_ForEachBaseSlot_lambda_f27a9df2_lambda_c9b743fe(BGSEquipSlot* apSlot, const EquipSlotFunctorB* apFunctorB, const EquipSlotFunctorA* apFunctorA);

struct EquipSlotArray
{
    BGSEquipSlot** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    struct const_iterator
    {
        BGSEquipSlot* const* ptr;
        explicit const_iterator(BGSEquipSlot* const* p) : ptr(p) {}
        BGSEquipSlot* operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : data);
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : data + size);
    }
};

class BGSEquipSlot
{
public:
    uint8_t pad00[0x20];
    EquipSlotArray ParentSlotA;
    unsigned int uiFlags;
    void* pConditionActorValue;

    int ForEachBaseSlot(const EquipSlotFunctorB& arFunctorB, const EquipSlotFunctorA& arFunctorA)
    {
        if (ParentSlotA.size != 0)
        {
            int result = 1;
            for (EquipSlotArray::const_iterator pit = ParentSlotA.begin(), pend = ParentSlotA.end(); pit != pend; ++pit)
            {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_f27a9df2_lambda_c9b743fe(*pit, &arFunctorB, &arFunctorA);
                if (result != 1)
                    break;
            }
            return result;
        }
        return (static_cast<uint8_t>(~(uiFlags >> 2)) & 1);
    }

    static void InitEquipSlots();
};

struct TESDataHandler
{
    uint8_t pad00[0xc08];
    EquipSlotArray equipSlots;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void BGSEquipSlot::InitEquipSlots()
{
    const EquipSlotArray& slots = BSTSingletonSDMBase_pinstanceS_TESDataHandler->equipSlots;
    for (EquipSlotArray::const_iterator it = slots.begin(), endIt = slots.end(); it != endIt; ++it)
    {
        BGSEquipSlot* pSlot = *it;
        if (!pSlot)
            continue;

        EquipSlotFunctorA functorA = {};
        EquipSlotFunctorB functorB = {};

        if (pSlot->ForEachBaseSlot(functorB, functorA) == 0)
            pSlot->uiFlags |= 4;
        else
            pSlot->uiFlags &= ~4u;
    }
}
}   // namespace ns_BGSEquipSlot_InitEquipSlots

// @f4 0x140563ba0
namespace ns_BGSEquipSlot_InitializeData {
// Gives the form its default data: no flags and no condition actor value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class ActorValueInfo;

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSEquipSlot); members after CommonLibF4 TESForms.h
class BGSEquipSlot : public TESForm
{
public:
    void InitializeData();   // InitializeData (src: CommonLibF4 TESForms.h, TESForm slot 07)

    unsigned char unknown020[0x18];          // parentSlots
    uint32_t flags;                          // 038
    ActorValueInfo* conditionActorValue;     // 040
};

void BGSEquipSlot::InitializeData()
{
    flags = 0;
    conditionActorValue = 0;
}
}   // namespace ns_BGSEquipSlot_InitializeData

// @f4 0x1405640f0
namespace ns_BGSEquipSlot_CheckForSlotConflict {
// The parent slots of an equip slot.
template <class T>
class SlotArray
{
public:
    unsigned int GetSize() const { return uiSize; }
    T operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
    T* GetData() const { return pData; }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0C;
    unsigned int uiSize;       // 0x10
};

// src: PC_PDB_2019 (BGSEquipSlot: parent slots at 0x20, flags at 0x38)
class BGSEquipSlot
{
public:
    enum
    {
        FLAG_USE_ALL_PARENTS = 1 << 1,
    };

    bool CheckForSlotConflict(const BGSEquipSlot* apSlot) const;

    // Whether this slot is the given slot or descends from it.
    bool UsesSlot(const BGSEquipSlot* apSlot, bool abCheckFlags) const
    {
        bool bUses = false;
        if (apSlot && !(abCheckFlags && (iFlags & FLAG_USE_ALL_PARENTS)))
        {
            if (this == apSlot)
                return true;
            for (unsigned int i = 0; !bUses && i < kParentSlots.GetSize(); ++i)
                bUses = kParentSlots[i]->UsesSlot(apSlot, abCheckFlags);
        }
        return bUses;
    }

    char cData00[0x20];
    SlotArray<BGSEquipSlot*> kParentSlots;   // 0x20
    unsigned int iFlags;                     // 0x38
};

// Whether the two slots overlap: one uses the other, or one of this slot's parents conflicts with it.
// src: PC_PDB_2019 0x1405640f0
bool BGSEquipSlot::CheckForSlotConflict(const BGSEquipSlot* apCheckSlot) const
{
    bool bConflict = false;
    if (apCheckSlot)
    {
        if (apCheckSlot->UsesSlot(this, false))
            bConflict = true;
        else
        {
            const unsigned int uiCount = kParentSlots.GetSize();
            for (unsigned int i = 0; !bConflict && i < uiCount; ++i)
            {
                const unsigned __int64 uiSlot = i;   // Q14: the index goes through a 64-bit copy, which gives the game's register choice
                bConflict = kParentSlots.GetData()[uiSlot]->CheckForSlotConflict(apCheckSlot);
            }
        }
    }
    return bConflict;
}
}   // namespace ns_BGSEquipSlot_CheckForSlotConflict

// @f4 0x1405641b0
namespace ns_BGSEquipSlot_UsesSlot {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class BGSEquipSlot : public TESForm {
    enum { kParentsOptional = 1 << 1 };
    BSTArray<BGSEquipSlot*> parentSlots;
    uint32_t flags;
    bool ParentsOptional() const { return (flags & kParentsOptional) != 0; }
public:
    bool UsesSlot(const BGSEquipSlot* slot, bool skipOptional) const;
};

// src: PC_PDB_2019 0x1405641b0
bool BGSEquipSlot::UsesSlot(const BGSEquipSlot* slot, bool skipOptional) const
{
    bool found = false;
    if (slot && !(skipOptional && ParentsOptional())) {
        if (this == slot) {
            found = true;
        } else {
            const uint32_t count = parentSlots.size;
            for (uint32_t i = 0; !found && i < count; ++i)
                found = parentSlots[i]->UsesSlot(slot, skipOptional);
        }
    }
    return found;
}
}   // namespace ns_BGSEquipSlot_UsesSlot

// @f4 0x140564240
namespace ns_BGSEquipSlot_GetBaseSlotCount {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

};

class ActorValueInfo;
class BGSEquipSlot;

// The filter lambda of GetBaseSlotCount: every base slot counts.
class lambda_66cf65372dc918686e805cfc236044ff
{
public:
    bool operator()(const BGSEquipSlot* apSlot) const { return true; }
};

// The counting lambda of GetBaseSlotCount.
class lambda_ca0843d6e0031d7967a0b62a5197786b
{
public:
    BSContainer::ForEachResult operator()(const BGSEquipSlot* apSlot) const
    {
        ++ruiCount;
        return BSContainer::Continue;
    }

    unsigned int& ruiCount;
};

// src: PC_PDB_2019 (BGSEquipSlot, 72 bytes)
class BGSEquipSlot
{
public:
    unsigned int GetBaseSlotCount() const;

    // BGSEquipSlot::ForEachBaseSlot<lambda_66cf..., lambda_ca08...>
    BSContainer::ForEachResult BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6(const lambda_66cf65372dc918686e805cfc236044ff& arFilter,
                                             const lambda_ca0843d6e0031d7967a0b62a5197786b& arFunctor) const;

    char cTESForm[0x20];
    BSTArray<BGSEquipSlot*> ParentSlotA;
    unsigned int uiFlags;
    unsigned int uiPad3C;
    ActorValueInfo* pConditionActorValue;
};

// How many base slots (slots without parents) this slot covers.
// src: PC_PDB_2019 0x140564240
unsigned int BGSEquipSlot::GetBaseSlotCount() const
{
    unsigned int uicount = 0;
    const lambda_ca0843d6e0031d7967a0b62a5197786b kCount = { uicount };
    const lambda_66cf65372dc918686e805cfc236044ff kFilter = {};
    if (ParentSlotA.size != 0)
    {
        for (BSTArray<BGSEquipSlot*>::const_iterator it = ParentSlotA.begin(), itEnd = ParentSlotA.end(); it != itEnd; ++it)
        {
            if ((*it)->BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6(kFilter, kCount) != BSContainer::Continue)
                break;
        }
    }
    else
        kCount(this);
    return uicount;
}
}   // namespace ns_BGSEquipSlot_GetBaseSlotCount

// @f4 0x1405642f0
namespace ns_BGSEquipSlot_GetBaseSlotIndex {
// addr: 0x1405642f0
// src: public PC_PDB_2019 0x1405642f0 BGSEquipSlot::GetBaseSlotIndex

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

class LocalBGSEquipSlot;

struct EquipSlotArray
{
    LocalBGSEquipSlot** pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;

    bool empty() const { return uiSize == 0; }
    LocalBGSEquipSlot** begin() const { return empty() ? 0 : pData; }
    LocalBGSEquipSlot** end() const { return empty() ? 0 : pData + uiSize; }
};

struct SlotFlag
{
    bool bValue;
};

struct BaseSlotIndexFunctor
{
    ForEachResult operator()(const LocalBGSEquipSlot* apSlot) const
    {
        ++*puiIndex;
        return apSlot != *ppEquipSlot ? kContinue : kStop;
    }

    unsigned int* puiIndex;
    const LocalBGSEquipSlot** ppEquipSlot;
};

ForEachResult BGSEquipSlot_ForEachBaseSlot_lambda_f155f76c_lambda_916b2bc9(const LocalBGSEquipSlot* apSlot, SlotFlag& arFlag, BaseSlotIndexFunctor& arFunctor);

class LocalBGSEquipSlot
{
public:
    char pad00[0x20];
    EquipSlotArray ParentSlotA;
    unsigned int uiFlags;
    void* pConditionActorValue;

    unsigned int BGSEquipSlot_GetBaseSlotIndex(const LocalBGSEquipSlot* apEquipSlot) const;

    ForEachResult ForEachBaseSlot(SlotFlag& arFlag, BaseSlotIndexFunctor& arFunctor) const
    {
        if (!ParentSlotA.empty())
        {
            ForEachResult eResult = kContinue;
            LocalBGSEquipSlot** it = ParentSlotA.begin();
            LocalBGSEquipSlot** itEnd = ParentSlotA.end();
            for (; it != itEnd; ++it)
            {
                eResult = BGSEquipSlot_ForEachBaseSlot_lambda_f155f76c_lambda_916b2bc9(*it, arFlag, arFunctor);
                if (eResult != kContinue)
                {
                    break;
                }
            }
            return eResult;
        }
        return arFunctor(this);
    }
};

unsigned int LocalBGSEquipSlot::BGSEquipSlot_GetBaseSlotIndex(const LocalBGSEquipSlot* apEquipSlot) const
{
    unsigned int uiindex = 0;
    BaseSlotIndexFunctor kFunctor;
    kFunctor.puiIndex = &uiindex;
    kFunctor.ppEquipSlot = &apEquipSlot;
    SlotFlag kFlag = SlotFlag();
    if (ForEachBaseSlot(kFlag, kFunctor) == kStop)
    {
        return uiindex - 1;
    }
    return static_cast<unsigned int>(-1);
}
}   // namespace ns_BGSEquipSlot_GetBaseSlotIndex

// @f4 0x1405643b0
namespace ns_BGSEquipSlot_GetBaseSlot {
// addr: 0x1405643b0
// src: public symbol name, PC_PDB_2019 0x1405643b0

// BGSEquipSlot::GetBaseSlot(auiSlotIndex)

class LocalBGSEquipSlot;

// array of parent slots
struct EquipSlotArray
{
    LocalBGSEquipSlot** pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;

    bool empty() const { return uiSize == 0; }
    LocalBGSEquipSlot** begin() const { return empty() ? 0 : pData; }
    LocalBGSEquipSlot** end() const { return empty() ? 0 : pData + uiSize; }
};

struct SlotFlag
{
    bool bValue;
};

// captures of the visitor: the result slot and the remaining index
struct BaseSlotFunctor
{
    LocalBGSEquipSlot** ppequipSlot;
    unsigned int* puicurrentSlotIndex;
};

// recursive visit of one parent slot
int BGSEquipSlot_ForEachBaseSlot_lambda_90a1e021_lambda_7dc701ee(LocalBGSEquipSlot* apSlot, SlotFlag& arFlag, BaseSlotFunctor& arFunctor);

class LocalBGSEquipSlot
{
public:
    char pad00[0x20];
    EquipSlotArray parentSlots;
    unsigned int uiFlags;
    void* pConditionActorValue;

    LocalBGSEquipSlot* BGSEquipSlot_GetBaseSlot(unsigned int auiSlotIndex);

    int ForEachBaseSlot(SlotFlag& arFlag, BaseSlotFunctor& arFunctor)
    {
        if (!parentSlots.empty())
        {
            LocalBGSEquipSlot** it = parentSlots.begin();
            LocalBGSEquipSlot** itEnd = parentSlots.end();
            for (; it != itEnd; ++it)
            {
                if (BGSEquipSlot_ForEachBaseSlot_lambda_90a1e021_lambda_7dc701ee(*it, arFlag, arFunctor) != 1)
                {
                    return 0;
                }
            }
            return 1;
        }
        *arFunctor.ppequipSlot = (*arFunctor.puicurrentSlotIndex == 0) ? this : 0;
        return 1;
    }
};

LocalBGSEquipSlot* LocalBGSEquipSlot::BGSEquipSlot_GetBaseSlot(unsigned int auiSlotIndex)
{
    LocalBGSEquipSlot* pequipSlot = 0;
    unsigned int uicurrentSlotIndex = auiSlotIndex;
    BaseSlotFunctor functor;
    functor.ppequipSlot = &pequipSlot;
    functor.puicurrentSlotIndex = &uicurrentSlotIndex;
    SlotFlag flag = SlotFlag();
    ForEachBaseSlot(flag, functor);
    return pequipSlot;
}
}   // namespace ns_BGSEquipSlot_GetBaseSlot

// @f4 0x140564470
namespace ns_BGSEquipSlot_GetSlotCount {
struct TreeNode;

struct LeafCounter
{
    uint32_t* count;  // 00
};

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TreeNode** begin() { return size == 0 ? 0 : static_cast<TreeNode**>(data); }
    TreeNode** end() { return size == 0 ? 0 : static_cast<TreeNode**>(data) + size; }
};

struct LeafFilter {};
int BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933(TreeNode* node, const LeafFilter& filter, LeafCounter& counter);

struct TreeNode
{
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    void* unk18;  // 18
    NodeArray children;  // 20
    uint32_t flags;  // 38

    uint32_t BGSEquipSlot_GetSlotCount();
};

// Visits the leaves below a node, stopping when a visit returns something other than 1.
inline int VisitLeaves(TreeNode* node, const LeafFilter& filter, LeafCounter& counter)
{
    int result = 1;
    if (node->children.size == 0 || (node->flags & 1))
        ++*counter.count;
    else
    {
        for (TreeNode* child : node->children)
        {
            result = BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933(child, filter, counter);
            if (result != 1)
                break;
        }
    }
    return result;
}

// Counts the leaves below this node; a node without children (or marked as a leaf) counts as one.
uint32_t TreeNode::BGSEquipSlot_GetSlotCount()
{
    uint32_t count = 0;
    LeafCounter counter = { &count };
    VisitLeaves(this, LeafFilter(), counter);
    return count;
}
}   // namespace ns_BGSEquipSlot_GetSlotCount

// @f4 0x140564530
namespace ns_BGSEquipSlot_GetSlotIndex {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

class BGSEquipSlot;

struct EquipSlotArray
{
    BGSEquipSlot** pData;
    uint8_t pad8[0x8];
    unsigned int uiSize;

    bool empty() const { return uiSize == 0; }
    BGSEquipSlot** begin() const { return empty() ? 0 : pData; }
    BGSEquipSlot** end() const { return empty() ? 0 : pData + uiSize; }
};

struct SlotFlag
{
    bool bValue;
};

struct BaseSlotIndexFunctor
{
    unsigned int* puiIndex;
    const BGSEquipSlot** ppEquipSlot;
};

extern "C" ForEachResult BGSEquipSlot_ForEachSlot_lambda_c73ec290_lambda_de18f641(const BGSEquipSlot* apSlot, SlotFlag& arFlag, BaseSlotIndexFunctor& arFunctor);

class BGSEquipSlot
{
public:
    uint8_t pad00[0x20];
    EquipSlotArray ParentSlotA;
    unsigned int uiFlags;

    unsigned int BGSEquipSlot_GetSlotIndex(const BGSEquipSlot* apEquipSlot) const;

    ForEachResult ForEachBaseSlot(SlotFlag& arFlag, BaseSlotIndexFunctor& arFunctor) const
    {
        if (ParentSlotA.uiSize != 0 && (uiFlags & 1) == 0)
        {
            ForEachResult eResult = kContinue;
            BGSEquipSlot** it = ParentSlotA.begin();
            BGSEquipSlot** itEnd = ParentSlotA.end();
            for (; it != itEnd; ++it)
            {
                eResult = BGSEquipSlot_ForEachSlot_lambda_c73ec290_lambda_de18f641(*it, arFlag, arFunctor);
                if (eResult != kContinue)
                {
                    break;
                }
            }
            return eResult;
        }
        arFunctor.puiIndex[0] = arFunctor.puiIndex[0] + 1;
        return this == *arFunctor.ppEquipSlot ? kStop : kContinue;
    }
};

unsigned int BGSEquipSlot::BGSEquipSlot_GetSlotIndex(const BGSEquipSlot* apEquipSlot) const
{
    unsigned int uiindex = 0;
    BaseSlotIndexFunctor kFunctor;
    kFunctor.puiIndex = &uiindex;
    kFunctor.ppEquipSlot = &apEquipSlot;
    SlotFlag kFlag = SlotFlag();
    if (ForEachBaseSlot(kFlag, kFunctor) == kStop)
    {
        return uiindex - 1;
    }
    return static_cast<unsigned int>(-1);
}
}   // namespace ns_BGSEquipSlot_GetSlotIndex

// @f4 0x1405645f0
namespace ns_BGSEquipSlot_GetSlot {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class BGSEquipSlot;
struct SlotTraversalCheck {};
struct SlotIndexVisitor {
 const BGSEquipSlot*& result;unsigned int& remaining;
};
BSContainer::ForEachResult BGSEquipSlot_ForEachSlot_lambda_ad2d04db_lambda_d85b8475(const BGSEquipSlot*,const SlotTraversalCheck&,const SlotIndexVisitor&);
template<class T>class BSTArray {
 BSTArrayHeapAllocator allocator;BSTArrayBase base;
public:
 unsigned int size()const{return base.size;}
 T* begin()const{if(base.size==0)return 0;return static_cast<T*>(allocator.data);}
 T* end()const{if(base.size==0)return 0;return static_cast<T*>(allocator.data)+base.size;}
};
class BGSEquipSlot {
 unsigned char formState[32];
public:
 BSTArray<BGSEquipSlot*> ParentSlotA;
 unsigned int uiFlags;
 const BGSEquipSlot* GetSlot(unsigned int)const;
 void Traverse(const SlotTraversalCheck& check,const SlotIndexVisitor& visitor)const {
  if(ParentSlotA.size()!=0 && !(uiFlags&1)) {
   for(BGSEquipSlot** it=ParentSlotA.begin(),**last=ParentSlotA.end();it!=last;++it) {
    if(BGSEquipSlot_ForEachSlot_lambda_ad2d04db_lambda_d85b8475(*it,check,visitor)!=BSContainer::Continue)break;
   }
  } else visitor.result=visitor.remaining--==0?this:0;
 }

};
// src: PC_PDB_2019 0x1405645f0
const BGSEquipSlot* BGSEquipSlot::GetSlot(unsigned int auiSlotIndex)const {
 const BGSEquipSlot* pequipSlot=0;
 unsigned int uicurrentSlotIndex=auiSlotIndex;
 SlotIndexVisitor visitor={pequipSlot,uicurrentSlotIndex};
 SlotTraversalCheck check={};
 Traverse(check,visitor);
 return pequipSlot;
}
}   // namespace ns_BGSEquipSlot_GetSlot

// @f4 0x140564860
namespace ns_BGSEquipSlot_lambda_5ff2689f_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BaseSlotFunctor {};
struct ParentSlotFunctor {};

class BGSEquipSlot
{
public:
    struct SlotArray
    {
        BGSEquipSlot** pData;
        uint32_t uiCapacity;
        uint32_t uiPad;
        uint32_t uiSize;

        BGSEquipSlot** begin() const
        {
            BGSEquipSlot** p = 0;
            if (uiSize)
                p = pData;
            return p;
        }
        BGSEquipSlot** end() const
        {
            BGSEquipSlot** p = 0;
            if (uiSize)
                p = pData + uiSize;
            return p;
        }
    };

    void* vtable;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    SlotArray ParentSlots;
    uint32_t uiFlags;

    bool GetFlag4() const { return (bool)((uiFlags >> 2) & 1); }
    void SetFlag4(bool abSet)
    {
        if (abSet)
            uiFlags |= 4u;
        else
            uiFlags &= ~4u;
    }
    template <class F>
    BSContainer::ForEachResult ForEachParent(F& f) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (BGSEquipSlot** it = ParentSlots.begin(), **e = ParentSlots.end(); it != e; ++it)
        {
            result = f(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
    BSContainer::ForEachResult ForEachBaseSlot(BaseSlotFunctor& a, ParentSlotFunctor& b);
};

struct Lambda
{
    BSContainer::ForEachResult BGSEquipSlot_lambda_5ff2689f_operator_call(BGSEquipSlot* apForm) const;
};

struct Inner
{
    BaseSlotFunctor* a;
    ParentSlotFunctor* b;
    BSContainer::ForEachResult operator()(BGSEquipSlot* p) const { return p->ForEachBaseSlot(*a, *b); }
};

// src: PC_PDB_2019 0x140564860
BSContainer::ForEachResult Lambda::BGSEquipSlot_lambda_5ff2689f_operator_call(BGSEquipSlot* apForm) const
{
    ParentSlotFunctor parentFunc = {};
    BaseSlotFunctor baseFunc = {};
    BSContainer::ForEachResult result;
    if (apForm->ParentSlots.uiSize)
    {
        Inner f = { &baseFunc, &parentFunc };
        result = apForm->ForEachParent(f);
    }
    else
    {
        result = (BSContainer::ForEachResult)!apForm->GetFlag4();
    }
    apForm->SetFlag4(result == BSContainer::kStop);
    return BSContainer::kContinue;
}
}   // namespace ns_BGSEquipSlot_lambda_5ff2689f_operator_call

// @f4 0x140564990
namespace ns_BGSEquipSlot_lambda_c24f0aca_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSEquipSlot_lambda_c24f0aca_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSEquipSlot_lambda_c24f0aca_operator_call

// @f4 0x140564a20
namespace ns_BGSEquipSlot_lambda_b1fb2975_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSEquipSlot_lambda_b1fb2975_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSEquipSlot_lambda_b1fb2975_operator_call

// @f4 0x140564a40
namespace ns_BGSEquipSlot_lambda_b1fb2975_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSEquipSlot_lambda_b1fb2975_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSEquipSlot_lambda_b1fb2975_helper_func_cdecl

// @f4 0x140564e10
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_38fb61b1 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachSlot_lambda_c73ec290_lambda_de18f641(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_38fb61b1(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachSlot_lambda_c73ec290_lambda_de18f641(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_38fb61b1

// @f4 0x140564e90
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_3afcc274 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_90a1e021_lambda_7dc701ee(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_3afcc274(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_90a1e021_lambda_7dc701ee(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_3afcc274

// @f4 0x140564f10
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_40b8edb0 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_40b8edb0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_40b8edb0

// @f4 0x140564f90
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_8ea59611 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_8ea59611(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_8ea59611

// @f4 0x140565010
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9566b870 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_f155f76c_lambda_916b2bc9(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9566b870(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_f155f76c_lambda_916b2bc9(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9566b870

// @f4 0x140565090
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a0319d7a {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachSlot_lambda_ad2d04db_lambda_d85b8475(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a0319d7a(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachSlot_lambda_ad2d04db_lambda_d85b8475(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a0319d7a

// @f4 0x140565110
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_cc6c94c6 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_12567d3f_lambda_abbd6c58(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_cc6c94c6(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_12567d3f_lambda_abbd6c58(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_cc6c94c6

// @f4 0x140565190
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_d6132355 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_f27a9df2_lambda_c9b743fe(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_d6132355(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_f27a9df2_lambda_c9b743fe(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_d6132355

// @f4 0x140565210
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_12567d3f_lambda_abbd6c58 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_12567d3f_lambda_abbd6c58(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_12567d3f_lambda_abbd6c58(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_12567d3f_lambda_abbd6c58

// @f4 0x1405652e0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6 {
struct Node;

struct NodeArray {
    Node** data;
    uint64_t capacity;
    uint32_t size;

    Node** begin() { return size == 0 ? 0 : data; }
    Node** end() { Node** p = 0; if (size) p = data + size; return p; }
};

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NodeArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t pad;

    int BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6(void* context, int** counter);
};

int Node::BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6(void* context, int** counter)
{
    if (ParentSlotA.size != 0) {
        int result = 1;
        Node** it = ParentSlotA.begin();
        Node** last = ParentSlotA.end();
        while (it != last) {
            result = (*it)->BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6(context, counter);
            if (result != 1)
                break;
            ++it;
        }
        return result;
    }
    ++**counter;
    return 1;
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6

// @f4 0x140565380
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_7dc701ee {
// An empty tag object.
struct Tag {
};
void BGSEquipSlot_ForEachBaseSlot_lambda_90a1e021_lambda_7dc701ee(void* a, const Tag& tag, void* b);

void BGSEquipSlot_ForEachBaseSlot_lambda_7dc701ee(void* a, void* b)
{
    BGSEquipSlot_ForEachBaseSlot_lambda_90a1e021_lambda_7dc701ee(a, Tag(), b);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_7dc701ee

// @f4 0x1405653a0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_90a1e021_lambda_7dc701ee {
struct Node;
struct NodeArray
{
    Node** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    bool Empty() const { return count == 0; }
    Node** Begin() const
    {
        Node** iterator = 0;
        if (count)
            iterator = entries;
        return iterator;
    }
    Node** End() const
    {
        Node** iterator = 0;
        if (count)
            iterator = entries + count;
        return iterator;
    }
};

struct Node
{
    uint8_t nodeState[0x20];
    NodeArray children;
};

struct Selection
{
    Node** selected;
    uint32_t* remaining;
};

struct TraversalFilter;

uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_90a1e021_lambda_7dc701ee(Node* node, TraversalFilter* filter, Selection* selection)
{
    uint32_t result = 0;
    if (!node->children.Empty())
    {
        result = 1;
        Node** current = node->children.Begin();
        Node** end = node->children.End();
        for (; current != end; ++current)
        {
            const uint32_t childResult = BGSEquipSlot_ForEachBaseSlot_lambda_90a1e021_lambda_7dc701ee(*current, filter, selection);
            result = childResult;
            if (childResult != 1)
                break;
        }
        return result;
    }
    else
    {
        if ((*selection->remaining)-- != 0)
            node = 0;
        *selection->selected = node;
        result = *selection->selected == 0 ? 1 : 0;
    }
    return result;
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_90a1e021_lambda_7dc701ee

// @f4 0x140565460
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_916b2bc9 {
struct BGSEquipSlot;
enum VisitResult { Stop, Continue };
struct CountSlot {
    unsigned int& count;
    const BGSEquipSlot* const& target;
    VisitResult operator()(const BGSEquipSlot* slot) const {
        ++count;
        return slot == target ? Stop : Continue;
    }
};
struct AlwaysVisit { bool operator()(const BGSEquipSlot*) const { return true; } };
struct Slots : BSTArrayHeapAllocator, BSTArrayBase {
    BGSEquipSlot* const* begin() const {
        BGSEquipSlot* const* first = 0;
        if (size) first = static_cast<BGSEquipSlot**>(data);
        return first;
    }
    BGSEquipSlot* const* end() const {
        BGSEquipSlot* const* last = 0;
        if (size) last = static_cast<BGSEquipSlot**>(data) + size;
        return last;
    }
};
struct BGSEquipSlot {
    char formData[0x20];
    Slots parents;
    VisitResult BGSEquipSlot_ForEachBaseSlot_lambda_f155f76c_lambda_916b2bc9(const AlwaysVisit&, const CountSlot&) const;
    VisitResult ForEachBaseSlot(const CountSlot&) const;
};
VisitResult BGSEquipSlot::ForEachBaseSlot(const CountSlot& visitor) const {
    AlwaysVisit accept = {};
    VisitResult result = Stop;
    if (parents.size) {
        VisitResult status = Continue;
        for (BGSEquipSlot* slot : parents) {
            status = slot->BGSEquipSlot_ForEachBaseSlot_lambda_f155f76c_lambda_916b2bc9(accept, visitor);
            if (status != Continue)
                break;
        }
        return status;
    } else {
        result = visitor(this);
    }
    return result;
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_916b2bc9

// @f4 0x140565510
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_c9b743fe {
// addr: 0x140565510
// src: reasoned PC_PDB_2019 0x140565510 BGSEquipSlot::ForEachBaseSlot

enum ForEachResult : int
{
    kStop = 0,
    kContinue = 1
};

struct EquipSlot;

struct SlotArray
{
    EquipSlot** pData;
    uint32_t uiCapacity;
    uint32_t unk0C;
    uint32_t uiSize;
    uint32_t unk14;
};

struct EquipSlot
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    SlotArray ParentSlotA;
    uint32_t uiFlags;
    void* pConditionActorValue;
};

struct Functor
{
    bool bFlag;
};

ForEachResult BGSEquipSlot_ForEachBaseSlot_lambda_f27a9df2_lambda_c9b743fe(EquipSlot* apSlot, Functor* apFunctor1, void const* apFunctor2);

ForEachResult BGSEquipSlot_ForEachBaseSlot_lambda_c9b743fe(EquipSlot const* apThis, void const* apFunctor)
{
    Functor kFunctor = {};
    if (apThis->ParentSlotA.uiSize != 0)
    {
        const SlotArray* pArray = &apThis->ParentSlotA;
        ForEachResult eResult = kContinue;
        EquipSlot* const* pBegin = 0;
        if (pArray->uiSize)
            pBegin = pArray->pData;
        EquipSlot* const* pIter = pBegin;
        EquipSlot* const* pLast = 0;
        if (pArray->uiSize)
            pLast = pArray->pData + pArray->uiSize;
        EquipSlot* const* pEnd = pLast;
        for (; pIter != pEnd; ++pIter)
        {
            eResult = BGSEquipSlot_ForEachBaseSlot_lambda_f27a9df2_lambda_c9b743fe(*pIter, &kFunctor, apFunctor);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
    bool bFlag = (apThis->uiFlags >> 2) & 1;
    return (ForEachResult)!bFlag;
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_c9b743fe

// @f4 0x1405655a0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_ca0843d6 {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct EquipSlot;

struct SlotArray
{
    EquipSlot** pData;
    uint32_t uiCapacity;
    uint32_t unk0C;
    uint32_t uiSize;
    uint32_t unk14;
};

struct EquipSlot
{
    uint8_t pad00[0x20];
    SlotArray ParentSlotA;
    uint32_t uiFlags;
    void* pConditionActorValue;
};

struct Functor
{
    bool bFlag;
};

ForEachResult BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6(EquipSlot* apSlot, Functor* apFunctor, void const* apOuter);

ForEachResult BGSEquipSlot_ForEachBaseSlot_lambda_ca0843d6(EquipSlot const* apThis, void const* apFunctor)
{
    Functor kFunctor = {};
    if (apThis->ParentSlotA.uiSize != 0)
    {
        const SlotArray* pArray = &apThis->ParentSlotA;
        ForEachResult eResult = kContinue;
        EquipSlot* const* pBegin = 0;
        if (pArray->uiSize)
            pBegin = pArray->pData;
        EquipSlot* const* pIter = pBegin;
        EquipSlot* const* pLast = 0;
        if (pArray->uiSize)
            pLast = pArray->pData + pArray->uiSize;
        EquipSlot* const* pEnd = pLast;
        for (; pIter != pEnd; ++pIter)
        {
            eResult = BGSEquipSlot_ForEachBaseSlot_lambda_66cf6537_lambda_ca0843d6(*pIter, &kFunctor, apFunctor);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
    uint32_t* pIndex = *(uint32_t**)apFunctor;
    ++*pIndex;
    return kContinue;
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_ca0843d6

// @f4 0x140565630
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_f155f76c_lambda_916b2bc9 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSEquipSlot;

struct CheckSlotFunctor
{
    bool operator()(const BGSEquipSlot*) const
    {
        return true;
    }
};

struct CountBaseSlotFunctor
{
    uint32_t& uiCount;
    const BGSEquipSlot* const& pTargetSlot;

    BSContainer::ForEachResult operator()(const BGSEquipSlot* apSlot) const
    {
        ++uiCount;
        return (apSlot != pTargetSlot) ? BSContainer::kContinue : BSContainer::kStop;
    }
};

class ParentSlotArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BGSEquipSlot* const* begin() const
    {
        BGSEquipSlot* const* p = 0;
        if (this->size)
        {
            p = static_cast<BGSEquipSlot* const*>(this->data);
        }
        return p;
    }

    BGSEquipSlot* const* end() const
    {
        BGSEquipSlot* const* p = 0;
        if (this->size)
        {
            p = static_cast<BGSEquipSlot* const*>(this->data) + this->size;
        }
        return p;
    }
};

class BGSEquipSlot
{
public:
    BSContainer::ForEachResult ForEachBaseSlot(const CheckSlotFunctor& arCheckSlotFunctor, const CountBaseSlotFunctor& arFunctor) const;

    uint8_t kTESFormData[0x20];
    ParentSlotArray ParentSlotA;
};

// src: PC_PDB_2019 0x140565630
BSContainer::ForEachResult BGSEquipSlot::ForEachBaseSlot(const CheckSlotFunctor& arCheckSlotFunctor, const CountBaseSlotFunctor& arFunctor) const
{
    if (ParentSlotA.size != 0)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        BGSEquipSlot* const* it = ParentSlotA.begin();
        BGSEquipSlot* const* last = ParentSlotA.end();
        for (; it != last; ++it)
        {
            if (arCheckSlotFunctor(*it))
            {
                eResult = (*it)->ForEachBaseSlot(arCheckSlotFunctor, arFunctor);
                if (eResult != BSContainer::kContinue)
                {
                    break;
                }
            }
        }
        return eResult;
    }

    return arFunctor(this);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_f155f76c_lambda_916b2bc9

// @f4 0x1405656e0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_f27a9df2_lambda_c9b743fe {
struct Node;

struct NodeArray
{
    Node** data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0C;
    uint32_t size;                  // 0x10

    bool empty() const { return size == 0; }
    Node** begin() { return size == 0 ? 0 : data; }
    Node** end() { return size == 0 ? 0 : data + size; }
};

struct Node
{
    char pad00[0x20];
    NodeArray children;   // 0x20
    uint32_t flags;                 // 0x38

    bool IsFlag4() const { return (flags >> 2) & 1; }
};

// A leaf passes unless it has flag 4; an inner node passes when every child passes (stops at the first other result).
int BGSEquipSlot_ForEachBaseSlot_lambda_f27a9df2_lambda_c9b743fe(Node* node, void* first, void* second)
{
    if (!node->children.empty())
    {
        int result = 1;
        Node** it = node->children.begin();
        Node** last = node->children.end();
        for (; it != last; ++it)
        {
            result = BGSEquipSlot_ForEachBaseSlot_lambda_f27a9df2_lambda_c9b743fe(*it, first, second);
            if (result != 1)
                break;
        }
        return result;
    }
    return !node->IsFlag4();
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_f27a9df2_lambda_c9b743fe

// @f4 0x140565780
namespace ns_TESDataHandler_ForEachFormOfType_lambda_5ff2689f {
struct GeometryEntry;
struct GeometryVisitor;

struct GeometryArray
{
    GeometryEntry** entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    GeometryEntry** GetIterator(uint32_t index, uint32_t length) const
    {
        GeometryEntry** position = 0;
        if (length)
        {
            position = entries + index;
        }
        return position;
    }
};

struct GeometryGroups
{
    void TESDataHandler_ForEachFormOfType_lambda_5ff2689f(int32_t group, GeometryVisitor* visitor);

    const GeometryArray& GetGroup(int32_t group) const
    {
        const size_t groupArrayOffset = 0x68;
        const uint8_t* storage = reinterpret_cast<const uint8_t*>(this);
        return reinterpret_cast<const GeometryArray*>(storage + groupArrayOffset)[group];
    }
};

int32_t BGSEquipSlot_lambda_5ff2689f_operator_call(GeometryVisitor* visitor, GeometryEntry* entry);

void GeometryGroups::TESDataHandler_ForEachFormOfType_lambda_5ff2689f(int32_t group, GeometryVisitor* visitor)
{
    const GeometryArray& entries = GetGroup(group);
    const uint32_t count = entries.count;
    GeometryEntry** position = entries.GetIterator(0, count);
    GeometryEntry** end = entries.GetIterator(count, count);
    for (; position != end; ++position)
    {
        GeometryEntry* entry = *position;
        if (entry && BGSEquipSlot_lambda_5ff2689f_operator_call(visitor, entry) == 0)
        {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_5ff2689f

// @f4 0x1405657f0
namespace ns_BGSEquipSlot_ForEachSlot_lambda_53fb3933 {
struct SceneElement;

struct ChildArray
{
    SceneElement** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    SceneElement** At(bool end) const
    {
        SceneElement** iterator = 0;
        if (count)
            iterator = entries + (end ? count : 0);
        return iterator;
    }
};

struct SceneElement
{
    uint8_t nodeState[0x20];
    ChildArray children;
    uint8_t flags;
};

struct CountLeaves
{
    uint32_t* count;
};

enum VisitResult
{
    kContinue = 1
};

VisitResult BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933(SceneElement* element, bool& traversalState, CountLeaves& visitor);

VisitResult BGSEquipSlot_ForEachSlot_lambda_53fb3933(SceneElement* element, CountLeaves& visitor)
{
    bool traversalState;
    memset(&traversalState, 0, sizeof(traversalState));
    if (element->children.count && !(element->flags & 1))
    {
        VisitResult result = kContinue;
        SceneElement** current = element->children.At(false);
        SceneElement** end = element->children.At(true);
        for (; current != end; ++current)
        {
            VisitResult childResult = BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933(*current, traversalState, visitor);
            result = childResult;
            if (childResult != kContinue)
                break;
        }
        return result;
    }
    ++*visitor.count;
    return kContinue;
}
}   // namespace ns_BGSEquipSlot_ForEachSlot_lambda_53fb3933

// @f4 0x140565890
namespace ns_BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933 {
struct Node;

struct NodeArray {
    Node** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    Node** begin() { return size == 0 ? 0 : data; }
    Node** end() { Node** p = 0; if (size) p = data + size; return p; }
};

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NodeArray children;
    uint8_t flags;

    int BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933(void* context, int** counter);
};

int Node::BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933(void* context, int** counter)
{
    if (children.size == 0 || (flags & 1)) {
        ++**counter;
        return 1;
    }
    int result = 1;
    Node** it = children.begin();
    Node** last = children.end();
    while (it != last) {
        result = (*it)->BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933(context, counter);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BGSEquipSlot_ForEachSlot_lambda_abe35598_lambda_53fb3933

// @f4 0x140565930
namespace ns_BGSEquipSlot_ForEachSlot_lambda_ad2d04db_lambda_d85b8475 {
// family_gen fg1: instantiated from verified 0x1405659f0 for the PDB-family member 0x140565930; positional 0; names aligned; plain

struct Node;

// One node's child list: the engine's dynamic array of pointers, kept as the
// shared allocator and count members so the layout is the game's.
struct NodeArray {
    BSTArrayHeapAllocator allocator;   // +0x00: data, capacity
    BSTArrayBase base;                 // +0x10: size

    Node** begin() const { return base.size == 0 ? 0 : static_cast<Node**>(allocator.data); }
    Node** end() const { return base.size == 0 ? 0 : static_cast<Node**>(allocator.data) + base.size; }
};

struct Node {
    uint8_t unk_00[0x20];
    NodeArray children;   // +0x20
    uint8_t flags;        // +0x38
};

// State carried down the walk: the output node and remaining count.
struct WalkState {
    Node** ppFirst;       // +0x00
    uint32_t* pCount;     // +0x08
};

// Walks the node and, depth first, every child under it.
uint32_t BGSEquipSlot_ForEachSlot_lambda_ad2d04db_lambda_d85b8475(Node* node, void* request, WalkState* state)
{
    if (node->children.base.size != 0 && (node->flags & 1) == 0) {
        uint32_t result = 1;
        for (Node* child : node->children) {
            result = BGSEquipSlot_ForEachSlot_lambda_ad2d04db_lambda_d85b8475(child, request, state);
            if (result != 1)
                break;
        }
        return result;
    }

    if ((*state->pCount)-- != 0)
        node = 0;

    *state->ppFirst = node;
    return *state->ppFirst == 0;
}
}   // namespace ns_BGSEquipSlot_ForEachSlot_lambda_ad2d04db_lambda_d85b8475

// @f4 0x1405659f0
namespace ns_BGSEquipSlot_ForEachSlot_lambda_c73ec290_lambda_de18f641 {
struct Node;

// One node's child list: the engine's dynamic array of pointers, kept as the
// shared allocator and count members so the layout is the game's.
struct NodeArray {
    BSTArrayHeapAllocator allocator;   // +0x00: data, capacity
    BSTArrayBase base;                 // +0x10: size

    Node** begin() const { return base.size == 0 ? 0 : static_cast<Node**>(allocator.data); }
    Node** end() const { return base.size == 0 ? 0 : static_cast<Node**>(allocator.data) + base.size; }
};

struct Node {
    uint8_t unk_00[0x20];
    NodeArray children;   // +0x20
    uint8_t flags;        // +0x38
};

// State carried down the walk: nodes visited so far, and the node the walk
// started from.
struct WalkState {
    uint32_t* pCount;     // +0x00
    Node** ppFirst;       // +0x08
};

// Walks the node and, depth first, every child under it.  Returns 1 when the
// whole subtree accepted the request, otherwise the first status that did not.
uint32_t BGSEquipSlot_ForEachSlot_lambda_c73ec290_lambda_de18f641(Node* node, void* request, WalkState* state)
{
    if (node->children.base.size != 0 && (node->flags & 1) == 0) {
        uint32_t result = 1;
        for (Node* child : node->children) {
            result = BGSEquipSlot_ForEachSlot_lambda_c73ec290_lambda_de18f641(child, request, state);
            if (result != 1)
                break;
        }
        return result;
    }
    ++*state->pCount;
    return node != *state->ppFirst;
}
}   // namespace ns_BGSEquipSlot_ForEachSlot_lambda_c73ec290_lambda_de18f641

// @f4 0x140565aa0
namespace ns_BGSEquipSlot_ForEachSlot_lambda_d85b8475 {
// An empty tag object.
struct Tag {
};
void BGSEquipSlot_ForEachSlot_lambda_ad2d04db_lambda_d85b8475(void* a, const Tag& tag, void* b);

void BGSEquipSlot_ForEachSlot_lambda_d85b8475(void* a, void* b)
{
    BGSEquipSlot_ForEachSlot_lambda_ad2d04db_lambda_d85b8475(a, Tag(), b);
}
}   // namespace ns_BGSEquipSlot_ForEachSlot_lambda_d85b8475

// @f4 0x140565ac0
namespace ns_BGSEquipSlot_ForEachSlot_lambda_de18f641 {
// An empty tag object.
struct Tag {
};
void BGSEquipSlot_ForEachSlot_lambda_c73ec290_lambda_de18f641(void* a, const Tag& tag, void* b);

void BGSEquipSlot_ForEachSlot_lambda_de18f641(void* a, void* b)
{
    BGSEquipSlot_ForEachSlot_lambda_c73ec290_lambda_de18f641(a, Tag(), b);
}
}   // namespace ns_BGSEquipSlot_ForEachSlot_lambda_de18f641

// @f4 0x140565ae0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ctor

// @f4 0x140565b00
namespace ns_ConcreteFormFactory_BGSEquipSlot_124_ctor {
// The form factory built here.  src: RTTI (ConcreteFormFactory<BGSEquipSlot,0x3fc>)
struct FormFactory {
    void* vtable;   // +0x00
    void* form;     // +0x08
};

// ConcreteFormFactory<BGSEquipSlot,0x3fc> vtable.  src: RTTI
extern "C" void* ConcreteFormFactory_BGSEquipSlot_124_vftable[];

void IFormFactory_RegisterFormFactory(char kind, void* self);

// Builds the equip-slot form factory.  src: reasoned name
FormFactory* ConcreteFormFactory_BGSEquipSlot_124_ctor(FormFactory* self, void* form)
{
    self->form = form;
    self->vtable = ConcreteFormFactory_BGSEquipSlot_124_vftable;
    IFormFactory_RegisterFormFactory(0x7c, self);
    return self;
}
}   // namespace ns_ConcreteFormFactory_BGSEquipSlot_124_ctor

// @f4 0x140565b70
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_dtor {
struct BGSEquipSlot;  // BGSEquipSlot
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator>
struct BGSEquipSlotPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSEquipSlotPtrArray::BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_dtor

// @f4 0x140565bb0
namespace ns_ConcreteFormFactory_BGSEquipSlot_124_dtor {
class TESForm;
class BGSEquipSlot;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSEquipSlot, 124>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(124);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSEquipSlot_124_dtor

// @f4 0x140565ca0
namespace ns_ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_scalar_deleting_dtor {
// ConcreteFormFactory<BGSEquipSlot, 124>'s scalar deleting destructor: unregisters the factory for its form type,
// runs the IFormFactory destructor and frees the object on the engine heap when asked.
// src: RTTI (??_7?$ConcreteFormFactory@VBGSEquipSlot@@$0HM@@@6B@)

enum ENUM_FORM_ID {};

class BGSEquipSlot;

extern uint8_t MemoryManager_Instance_cbuffer[];   // the engine heap
extern int32_t MemoryManager_Instance_uiinitFence;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
void IFormFactory_UnregisterFormFactory(uint8_t formType);   // clears the factory slot of a form type
class IFormFactory;
void IFormFactory_dtor(IFormFactory* factory);   // IFormFactory's destructor

class IFormFactory {
public:
    virtual void* Create();
};

template <class T, ENUM_FORM_ID FORM_ID>
class ConcreteFormFactory : public IFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(FORM_ID));
        IFormFactory_dtor(this);
    }

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
    }
};

template class ConcreteFormFactory<BGSEquipSlot, static_cast<ENUM_FORM_ID>(124)>;
}   // namespace ns_ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_scalar_deleting_dtor

// @f4 0x140565d10
namespace ns_BGSEquipSlot_scalar_deleting_dtor {
class BGSEquipSlot;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BGSEquipSlot_dtor(BGSEquipSlot* slot);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BGSEquipSlot* BGSEquipSlot_scalar_deleting_dtor(BGSEquipSlot* slot, uint32_t deletionFlags)
{
    BGSEquipSlot_dtor(slot);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, slot, false);
    }
    return slot;
}
}   // namespace ns_BGSEquipSlot_scalar_deleting_dtor

// @f4 0x140565d70
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_Clear {
struct BGSEquipSlot;  // BGSEquipSlot

// BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator>
struct BGSEquipSlotPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSEquipSlotPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_Clear

// @f4 0x140565e50
namespace ns_ConcreteFormFactory_BGSEquipSlot_124_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSEquipSlot;

const ENUM_FORM_ID kEQUP = static_cast<ENUM_FORM_ID>(0x7C);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSEquipSlot, kEQUP>*)
{
    return kEQUP;
}
}   // namespace ns_ConcreteFormFactory_BGSEquipSlot_124_GetFormID

// @f4 0x140565e60
namespace ns_ConcreteFormFactory_BGSEquipSlot_124_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSEquipSlot_124_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSEquipSlot_124_GetFormName

// @f4 0x140565e70
namespace ns_ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSEquipSlot;

const OBJECT_CATEGORY_TYPE kBGSEquipSlotObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSEquipSlot, static_cast<ENUM_FORM_ID>(0x7C),
    static_cast<OBJECT_TYPE>(81), kBGSEquipSlotObjectCategory> BGSEquipSlotObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSEquipSlotObjectFactory*)
{
    return kBGSEquipSlotObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_GetObjectCategory

// @f4 0x140565e80
namespace ns_ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_GetObjectName

// @f4 0x140565e90
namespace ns_ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSEquipSlot;

const OBJECT_TYPE kBGSEquipSlotObjectType = static_cast<OBJECT_TYPE>(81);
typedef ConcreteObjectFormFactory<
    BGSEquipSlot, static_cast<ENUM_FORM_ID>(0x7C),
    kBGSEquipSlotObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSEquipSlotObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSEquipSlotObjectFactory*)
{
    return kBGSEquipSlotObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_GetObjectType

// @f4 0x140565ea0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_MoveItems {
struct BGSEquipSlot;  // BGSEquipSlot

// BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator>
struct BGSEquipSlotPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSEquipSlotPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSEquipSlot*));
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_MoveItems

// @f4 0x140565ee0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_Remove {
void BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_Remove

// @f4 0x140565f60
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_SetSize

// @f4 0x1429d3aa0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSEquipSlot {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSEquipSlot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSEquipSlot()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSEquipSlot);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSEquipSlot

// @f4 0x1429d3ab0
namespace ns_init_sEquipSlotFactory {
extern void* sEquipSlotFactory;
extern void* ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sEquipSlotFactory();
int atexit_atonexit(void (*apFunc)());

void init_sEquipSlotFactory()
{
	IFormFactory_RegisterFormFactory(0x7c, &sEquipSlotFactory);
	sEquipSlotFactory = ConcreteObjectFormFactory_BGSEquipSlot_124_81_5_vftable;
	atexit_atonexit(atexit_sEquipSlotFactory);
}
}   // namespace ns_init_sEquipSlotFactory

// @f4 0x142b6d2d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSEquipSlot {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSEquipSlot()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSEquipSlot
