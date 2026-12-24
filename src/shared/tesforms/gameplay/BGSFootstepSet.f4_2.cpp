// Functions of shared/tesforms/gameplay/BGSFootstepSet in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <utility>

// @f4 0x1404aac10
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSFootstepSet_InitItemImpl {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BGSFootstep;
class BGSFootstepSet;
struct lambda_37a9c43331a83d894e0fd8b2f3d41a58;

void TESForm_SetInitialized(TESForm* apForm, bool abInitialized);              // TESForm::SetInitialized
TESFile* TESForm_GetFile(TESForm* apForm, int aiIndex);                 // TESForm::GetFile
void TESForm_AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);            // TESForm::AddCompileIndex
TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);                           // TESForm::GetFormByNumericID

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t idx = AddUninitialized(Functor(this), this->capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            T* p = static_cast<T*>(this->data) + idx;
            if (p)
                *p = arItem;
        }
        return idx;
    }

    void Swap(BSTArray& arOther)
    {
        std::swap(size, arOther.size);
        std::swap(this->capacity, arOther.capacity);
        std::swap(this->data, arOther.data);
    }

    // ForEach<lambda_37a9c43331a83d894e0fd8b2f3d41a58> (0x1404aaee0)
    BSContainer::ForEachResult ForEach(const lambda_37a9c43331a83d894e0fd8b2f3d41a58& aFunctor);
};

class BGSFootstep : public TESForm
{
public:
    virtual ~BGSFootstep();
};

// src: PC_PDB_2019 (BGSFootstepSet: a TESForm with five footstep arrays)
class BGSFootstepSet : public TESForm
{
public:
    virtual void InitItemImpl();

    BSTArray<BGSFootstep*, BSTArrayHeapAllocator> EntriesA[5];
};

// Closure passed to EntriesA[i].ForEach in InitItemImpl (0x1404aaee0).
struct lambda_37a9c43331a83d894e0fd8b2f3d41a58
{
    BSTArray<BGSFootstep*, BSTArrayHeapAllocator>& initArray;
    BGSFootstepSet* const pThis;
};

template <class T, class Allocator>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const lambda_37a9c43331a83d894e0fd8b2f3d41a58& aFunctor)
{
    BGSFootstep** begin = static_cast<BGSFootstep**>(this->data);
    BGSFootstep** end = begin + this->size;
    for (BGSFootstep** it = begin; it != end; ++it)
    {
        BGSFootstep* entry = *it;
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry));
        if (formID != 0 && aFunctor.pThis != 0)
        {
            TESFile* file = TESForm_GetFile(aFunctor.pThis, -1);
            TESForm_AddCompileIndex(formID, file);
            TESForm* form = TESForm_GetFormByNumericID(formID);
            entry = dynamic_cast<BGSFootstep*>(form);
            if (!entry)
                continue;
        }
        aFunctor.initArray.Add(entry);
    }
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x1404aac10
void BGSFootstepSet::InitItemImpl()
{
    if (!static_cast<bool>((iFormFlags >> 3) & 1))
    {
        for (uint32_t i = 0; i < 5; ++i)
        {
            BSTArray<BGSFootstep*, BSTArrayHeapAllocator> initArray(EntriesA[i].size);
            const lambda_37a9c43331a83d894e0fd8b2f3d41a58 kResolve = { initArray, this };
            EntriesA[i].ForEach(kResolve);
            initArray.Swap(EntriesA[i]);
        }
        TESForm_SetInitialized(this, true);
    }
}
}   // namespace ns_BGSFootstepSet_InitItemImpl
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
