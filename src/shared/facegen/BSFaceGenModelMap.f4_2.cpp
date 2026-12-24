// Functions of shared/facegen/BSFaceGenModelMap in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <intrin.h>

// @f4 0x14067ff10
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSFaceGenModelMap_SetAt_char_BSFaceGenModel {
// BSFaceGenModelMap::SetAt
// src: PC_PDB_2019 (0x14067ff10)

#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);

// src: PC_PDB_2019
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019
class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        pLock->LockForWrite();
    }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019
namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t auiVal, unsigned int auiInit);
}

// src: PC_PDB_2019
class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) {
        _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects));
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }
    void DecRefCount() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0) {
            DeleteThis();
        }
    }

    static unsigned int ms_uiObjects;
    unsigned int m_uiRefCount;
    unsigned char pad_000c[4];
};

// src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    NiPointer() {}
    NiPointer(T* apObject) : m_pObject(apObject) {
        m_pObject->IncRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019
class BSFaceGenModel : public NiRefObject {
public:
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return uiHash;
    }
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class EntryType>
struct BSTScatterTableHeapAllocator {
    EntryType* pEntries;
};

// src: PC_PDB_2019
template <
    class Key,
    class Value,
    class Storage,
    class HashPolicy,
    class Allocator,
    unsigned int MinSize
>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    struct AlwaysMatchFunctor {};
    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool ConditionalRemoveAt(
        typename Traits::entry_type* apEntries,
        unsigned int auiHash,
        const typename Traits::key_type& arKey,
        Functor& arFunctor);

    template <class Functor>
    bool SetAt(
        typename Traits::entry_type* apEntries,
        unsigned int auiHash,
        const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue,
        Functor& arFunctor);

    unsigned char pad_00[0x20];
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Traits::key_type& arKey) {
        unsigned int uiHash = Traits::hash_policy::Hash(arKey);
        typename Kernel::AlwaysMatchFunctor kFunctor;
        return this->ConditionalRemoveAt(kAllocator.pEntries, uiHash, arKey, kFunctor);
    }

    bool SetAt(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue) {
        unsigned int uiHash = Traits::hash_policy::Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kFunctor)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();

    typename Traits::allocator_type kAllocator;
};

// src: PC_PDB_2019
class BSFaceGenModelMap {
public:
    class Entry : public NiRefObject {
    public:
        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        Entry(BSFaceGenModel* apModel, uint64_t auiTime)
            : spModel(apModel)
            , uiTime(auiTime)
        {
        }

        virtual ~Entry();

        NiPointer<BSFaceGenModel> spModel;
        uint64_t uiTime;
    };

    typedef BSTScatterTableTraits<
        BSFixedString,
        NiPointer<Entry>,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<BSFixedString, NiPointer<Entry>, BSTScatterTableDefaultKVStorage>
        >,
        8
    > MapTraits;

    void SetAt(const char* apName, BSFaceGenModel* apModel);

    unsigned char pad_00[8];
    BSTScatterTableBase<MapTraits> kMap;
    BSReadWriteLock kLock;
};

// src: PC_PDB_2019 (0x14067ff10)
void BSFaceGenModelMap::SetAt(const char* apName, BSFaceGenModel* apModel)
{
    if (apName && *apName) {
        BSFixedString kName(apName);
        if (!apModel) {
            BSAutoWriteLock kLockGuard(kLock);
            kMap.RemoveAt(kName);
        } else {
            Entry* pEntry = new Entry(apModel, GetTickCount64());
            NiPointer<Entry> spEntry;
            spEntry.m_pObject = pEntry;
            if (pEntry) {
                pEntry->IncRefCount();
            }
            {
                BSAutoWriteLock kLockGuard(kLock);
                kMap.SetAt(kName, spEntry);
            }
            if (pEntry) {
                pEntry->DecRefCount();
            }
        }
    }
}
}   // namespace ns_BSFaceGenModelMap_SetAt_char_BSFaceGenModel
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
