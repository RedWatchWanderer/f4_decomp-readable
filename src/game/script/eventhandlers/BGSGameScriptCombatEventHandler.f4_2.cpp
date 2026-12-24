// Functions of game/script/eventhandlers/BGSGameScriptCombatEventHandler in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1412ed270
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_HitFilterSet_Load {
// src: PC_PDB_2019 0x1412ed270
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSScript
{
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface() {}
    };

    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter() {}
    };

    struct IObjectHandlePolicy
    {
        virtual void vfunc00() = 0;
        virtual void vfunc08() = 0;
        virtual void vfunc10() = 0;
        virtual void vfunc18() = 0;
        virtual void vfunc20() = 0;
        virtual void vfunc28() = 0;
        virtual void* GetEmptyHandle() = 0;
    };

    class VirtualMachine
    {
    public:
        virtual void Release(int flags) = 0;
        long refCount;
        virtual void vfunc08() = 0;
        virtual void vfunc10() = 0;
        virtual void vfunc18() = 0;
        virtual void vfunc20() = 0;
        virtual void vfunc28() = 0;
        virtual void vfunc30() = 0;
        virtual void vfunc38() = 0;
        virtual void vfunc40() = 0;
        virtual void vfunc48() = 0;
        virtual void vfunc50() = 0;
        virtual void vfunc58() = 0;
        virtual void vfunc60() = 0;
        virtual void vfunc68() = 0;
        virtual void vfunc70() = 0;
        virtual void vfunc78() = 0;
        virtual void vfunc80() = 0;
        virtual void vfunc88() = 0;
        virtual void vfunc90() = 0;
        virtual void vfunc98() = 0;
        virtual void vfunca0() = 0;
        virtual void vfunca8() = 0;
        virtual void vfuncb0() = 0;
        virtual void vfuncb8() = 0;
        virtual void vfuncc0() = 0;
        virtual void vfuncc8() = 0;
        virtual void vfuncd0() = 0;
        virtual void vfuncd8() = 0;
        virtual void vfunce0() = 0;
        virtual void vfunce8() = 0;
        virtual void vfuncf0() = 0;
        virtual void vfuncf8() = 0;
        virtual void vfunc100() = 0;
        virtual void vfunc108() = 0;
        virtual void vfunc110() = 0;
        virtual void vfunc118() = 0;
        virtual void vfunc120() = 0;
        virtual void vfunc128() = 0;
        virtual void vfunc130() = 0;
        virtual void vfunc138() = 0;
        virtual void vfunc140() = 0;
        virtual void vfunc148() = 0;
        virtual void vfunc150() = 0;
        virtual void vfunc158() = 0;
        virtual void vfunc160() = 0;
        virtual void vfunc168() = 0;
        virtual void vfunc170() = 0;
        virtual void vfunc178() = 0;
        virtual void vfunc180() = 0;
        virtual void vfunc188() = 0;
        virtual void vfunc190() = 0;
        virtual IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
    };
}

class GameVM
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    BSScript::VirtualMachine* vm;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_45;

class BSStorage
{
public:
    virtual void vfunc00() = 0;
    virtual void vfunc08() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc18() = 0;
    virtual int Read(int size, uint32_t* out) const = 0;
};

template <class T>
class VMSmartPtr
{
public:
    T* pObject;

    VMSmartPtr(T* ptr) : pObject(0)
    {
        if (ptr)
        {
            pObject = ptr;
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~VMSmartPtr()
    {
        if (pObject)
        {
            if (_InterlockedDecrement(&pObject->refCount) == 0)
            {
                pObject->Release(1);
            }
        }
    }

    T* operator->() const { return pObject; }
};

namespace GameScript
{
    namespace
    {
        struct HitFilter
        {
            void* handlePolicy;
            uint64_t sourceHandle;
            uint64_t projectileHandle;
            uint64_t targetHandle;
            bool active;

            HitFilter()
                : sourceHandle(0)
                , projectileHandle(0)
                , targetHandle(0)
                , active(true)
            {
                VMSmartPtr<BSScript::VirtualMachine> vm(BSTSingletonSDMBase_pinstanceS_45->vm);
                handlePolicy = vm->GetObjectHandlePolicy()->GetEmptyHandle();
            }
        };

        struct FilterArray : BSTArrayHeapAllocator, BSTArrayBase
        {
            void Clear()
            {
                if (data)
                {
                    Deallocate();
                    size = 0;
                }
            }

            void PushBack(const HitFilter& element)
            {
                uint32_t position = AddUninitialized(
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                    capacity,
                    sizeof(HitFilter));
                if (position != 0xFFFFFFFF)
                {
                    HitFilter* dest = static_cast<HitFilter*>(data) + position;
                    if (dest)
                    {
                        *dest = element;
                    }
                }
            }
        };

        class HitFilterSet
        {
        public:
            uint64_t refCount;
            FilterArray filters;

            bool Load(const BSScript::IVMSaveLoadInterface& saveLoad,
                      const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                      const BSStorage& aStorage,
                      bool& newFilter);
        };
    }
}

bool GameScript_HitFilter_Load(void* element, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage);

// src: PC_PDB_2019 0x1412ed270
bool GameScript::HitFilterSet::Load(
    const BSScript::IVMSaveLoadInterface&,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    const BSStorage& aStorage,
    bool&)
{
    uint32_t count = 0;
    uint32_t out;
    int status = aStorage.Read(4, &out);
    if (status == 0)
    {
        count = out;
    }
    bool ok = (status == 0);

    filters.Clear();

    uint32_t index = 0;
    while (ok && index < count)
    {
        HitFilter element;
        ok = GameScript_HitFilter_Load(&element, aHandleReaderWriter, aStorage);
        if (ok)
        {
            filters.PushBack(element);
        }
        ++index;
    }
    return ok;
}
}   // namespace ns_GameScript_HitFilterSet_Load
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412f3800
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_AddToMapAndCall_BGSGameScriptCombatEventHandler {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (pPtr->DecRef() == 0)
                DeleteRefCounted(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<HitFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::HitFilterSet
class HitFilterSet {
public:
    HitFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // AddFilter
    void AddFilter(unsigned __int64 auiAggressor, const TESForm* apSource, const TESForm* apProjectile, int aiPowerFilter,
                       int aiSneakFilter, int aiBashFilter, int aiBlockFilter, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* GameScript_HitFilterSet_scalar_deleting_dtor(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(HitFilterSet* apSet)
{
    apSet->GameScript_HitFilterSet_scalar_deleting_dtor(1);
}

typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t BSTScatterTableKernel_deadbeef_284;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_2(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_2();

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_2(pEntries, auiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_2();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_2(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_3(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of HitRegistrationList's register call
struct AddFilterFunctor {
    __forceinline void operator()(HitFilterSet& arSet) const
    {
        arSet.AddFilter(rAggressor, rSource, rProjectile, rPowerFilter, rSneakFilter, rBashFilter, rBlockFilter, rMatch);
    }

    const unsigned __int64& rAggressor;
    const TESForm* const& rSource;
    const TESForm* const& rProjectile;
    const int& rPowerFilter;
    const int& rSneakFilter;
    const int& rBashFilter;
    const int& rBlockFilter;
    const bool& rMatch;
};

// src: PC_PDB_2019 0x1412f3800
void GameScript_AddToMapAndCall_BGSGameScriptCombatEventHandler(FilterSetMap& arMap, const ObjectPtr& arKeyToAdd, const AddFilterFunctor& aFunctor)
{
    FilterSetPtr pvalue;
    if (!arMap.GetAt(arKeyToAdd, pvalue) || !pvalue) {
        pvalue = new HitFilterSet;
        arMap.SetAt(arKeyToAdd, pvalue);
    }
    aFunctor(*pvalue);
}
}   // namespace ns_GameScript_AddToMapAndCall_BGSGameScriptCombatEventHandler
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412f3a10
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_AddToMapAndCall_BGSGameScriptCombatEventHandler_2 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (pPtr->DecRef() == 0)
                DeleteRefCounted(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<MagicEffectApplyFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::MagicEffectApplyFilterSet
class MagicEffectApplyFilterSet {
public:
    MagicEffectApplyFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // AddFilter
    void AddFilter(unsigned __int64 auiCaster, const TESForm* apEffect, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(MagicEffectApplyFilterSet* apSet)
{
    apSet->GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(1);
}

typedef BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t BSTScatterTableKernel_deadbeef_284;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_3(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_3();

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_3(pEntries, auiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_3();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_3(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_3(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of MagicEffectApplyRegistrationList's register call
struct AddFilterFunctor {
    void operator()(MagicEffectApplyFilterSet& arSet) const { arSet.AddFilter(rCaster, rEffect, rMatch); }

    const unsigned __int64& rCaster;
    const TESForm* const& rEffect;
    const bool& rMatch;
};

// src: PC_PDB_2019 0x1412f3a10
void GameScript_AddToMapAndCall_BGSGameScriptCombatEventHandler_2(FilterSetMap& arMap, const ObjectPtr& arKeyToAdd, const AddFilterFunctor& aFunctor)
{
    FilterSetPtr pvalue;
    if (!arMap.GetAt(arKeyToAdd, pvalue) || !pvalue) {
        pvalue = new MagicEffectApplyFilterSet;
        arMap.SetAt(arKeyToAdd, pvalue);
    }
    aFunctor(*pvalue);
}
}   // namespace ns_GameScript_AddToMapAndCall_BGSGameScriptCombatEventHandler_2
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412fa1e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_LoadMap_BGSGameScriptCombatEventHandler {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
class IHandleReaderWriter;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld) {
            if (pOld->DecRef() == 0)
                DeleteRefCounted(pOld);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<HitFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::HitFilterSet
class HitFilterSet {
public:
    HitFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // Load
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       const BSStorage& aStorage, bool& arbLoadOk);
    bool IsEmpty() const { return kFilters.size == 0; }
    // AddFilter
    void GameScript_HitFilterSet_AddFilter(unsigned __int64 auiAggressor, const TESForm* apSource, const TESForm* apProjectile, int aiPowerFilter,
                       int aiSneakFilter, int aiBashFilter, int aiBlockFilter, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* GameScript_HitFilterSet_scalar_deleting_dtor(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(HitFilterSet* apSet)
{
    apSet->GameScript_HitFilterSet_scalar_deleting_dtor(1);
}

typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t BSTScatterTableKernel_deadbeef_284;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_2(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_2();
    // BSTScatterTableBase::Reserve
    void BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler(uint32_t auiCount);

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_2(pEntries, auiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_2();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_2(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_3(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void reserve(uint32_t auiCount) { kTable.BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler(auiCount); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of the key-loading lambda
struct LoadKeyFunctor {
    // <lambda_83f71752c0811403acdf5c51a8803a42>::operator()
    bool lambda_83f71752_operator_call(ObjectPtr& arspKey, bool& arbLoadOk) const;
    bool operator()(ObjectPtr& arspKey, bool& arbLoadOk) const { return lambda_83f71752_operator_call(arspKey, arbLoadOk); }
};

// src: PC_PDB_2019 0x1412fa1e0
bool GameScript_LoadMap_BGSGameScriptCombatEventHandler(FilterSetMap& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid)
{
    uint32_t uiSize = 0;
    bool bretVal = aStorage.ReadValue(uiSize) == BSStorageDefs::kSuccess;
    aMapToLoad.reserve(uiSize);
    ObjectPtr spKey;

    for (uint32_t i = 0; bretVal && i < uiSize; ++i)
    {
        bool bLoadOk = true;
        bretVal = aLoadKeyFunctor(spKey, bLoadOk);
        if (bretVal)
        {
            FilterSetPtr spValue(new HitFilterSet);
            bretVal = spValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, bLoadOk);
            if (bretVal && bLoadOk && !spValue->IsEmpty())
                aMapToLoad.SetAt(spKey, spValue);
        }
        arDataValid = arDataValid && bLoadOk;
    }
    return bretVal;
}
}   // namespace ns_GameScript_LoadMap_BGSGameScriptCombatEventHandler
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412fa490
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_LoadMap_BGSGameScriptCombatEventHandler_2 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
class IHandleReaderWriter;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld) {
            if (pOld->DecRef() == 0)
                DeleteRefCounted(pOld);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<MagicEffectApplyFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::MagicEffectApplyFilterSet
class MagicEffectApplyFilterSet {
public:
    MagicEffectApplyFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // Load
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       const BSStorage& aStorage, bool& arbLoadOk);
    bool IsEmpty() const { return kFilters.size == 0; }
    // AddFilter
    void GameScript_HitFilterSet_AddFilter(unsigned __int64 auiAggressor, const TESForm* apSource, const TESForm* apProjectile, int aiPowerFilter,
                       int aiSneakFilter, int aiBashFilter, int aiBlockFilter, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(MagicEffectApplyFilterSet* apSet)
{
    apSet->GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(1);
}

typedef BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t BSTScatterTableKernel_deadbeef_284;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_3(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_3();
    // BSTScatterTableBase::Reserve
    void BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_2(uint32_t auiCount);

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_3(pEntries, auiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_BGSGameScriptCombatEventHandler_3();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::BSTScatterTableKernel_SetAt_BGSGameScriptCombatEventHandler_3(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = BSTScatterTableKernel_GetNewEntry_BGSGameScriptCombatEventHandler_3(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            BSTScatterTableKernel_ConstructEntry_BGSGameScriptCombatEventHandler_3(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void reserve(uint32_t auiCount) { kTable.BSTScatterTableBase_ReserveImpl_BGSGameScriptCombatEventHandler_2(auiCount); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of the key-loading lambda
struct LoadKeyFunctor {
    // <lambda_83f71752c0811403acdf5c51a8803a42>::operator()
    bool lambda_f271e37b_operator_call(ObjectPtr& arspKey, bool& arbLoadOk) const;
    bool operator()(ObjectPtr& arspKey, bool& arbLoadOk) const { return lambda_f271e37b_operator_call(arspKey, arbLoadOk); }
};

// src: PC_PDB_2019 0x1412fa1e0
bool GameScript_LoadMap_BGSGameScriptCombatEventHandler_2(FilterSetMap& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid)
{
    uint32_t uiSize = 0;
    bool bretVal = aStorage.ReadValue(uiSize) == BSStorageDefs::kSuccess;
    aMapToLoad.reserve(uiSize);
    ObjectPtr spKey;

    for (uint32_t i = 0; bretVal && i < uiSize; ++i)
    {
        bool bLoadOk = true;
        bretVal = aLoadKeyFunctor(spKey, bLoadOk);
        if (bretVal)
        {
            FilterSetPtr spValue(new MagicEffectApplyFilterSet);
            bretVal = spValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, bLoadOk);
            if (bretVal && bLoadOk && !spValue->IsEmpty())
                aMapToLoad.SetAt(spKey, spValue);
        }
        arDataValid = arDataValid && bLoadOk;
    }
    return bretVal;
}
}   // namespace ns_GameScript_LoadMap_BGSGameScriptCombatEventHandler_2
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
