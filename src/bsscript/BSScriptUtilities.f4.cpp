// Functions of bsscript/BSScriptUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x14270e450
namespace ns_BSScript_Internal_ReadableStringTable_StringTableScrapPage_ReadStringIntoBuffer {
// src: PC_PDB_2019 (BSFixedString::BSFixedString(const char*), operator=)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;   // the first-use flags of the empty string below
extern BSFixedString BSFixedString_QEmptyString_empty;  // "empty"; src: PC_PDB_2019 data names
extern const char string_2[];   // ""
void __cdecl atexit_BSFixedString_QEmptyString_empty();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };
}

// src: PC_PDB_2019 (BSStorage); slot 4 reads raw bytes (name assumed)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual BSStorageDefs::ErrorCode Read(unsigned long long auiNumBytes, void* apBuffer) const;
};

namespace BSScript
{
    namespace Internal
    {
        class ReadableStringTable
        {
        public:
            // src: PC_PDB_2019 (ReadableStringTable::StringEntry)
            class StringEntry
            {
            public:
                const char* pOriginalData;      // 0x00
                BSFixedString ConvertedString;   // 0x08
            };

            // src: PC_PDB_2019 (ReadableStringTable::StringTableScrapPage)
            class StringTableScrapPage
            {
            public:
                bool ReadStringIntoBuffer(const BSStorage& aInput, unsigned int aLength, StringEntry& arNewString);

                char Buffer[0x1000];
                char* pCurr;      // 0x1000
                const char* pEnd; // 0x1008
            };
        };

        // Reads a string of the given length into the page; the entry points at it (or at nothing when the read fails).
        // src: PC_PDB_2019 0x14270e450
        bool ReadableStringTable::StringTableScrapPage::ReadStringIntoBuffer(const BSStorage& aInput, unsigned int aLength, StringEntry& arNewString)
        {
            const bool bRead = aInput.Read(aLength, pCurr) == BSStorageDefs::kSuccess;
            if (bRead)
            {
                pCurr[aLength] = 0;
                arNewString.pOriginalData = pCurr;
                arNewString.ConvertedString = QEmptyString();
                pCurr += aLength + 1;
            }
            else
            {
                arNewString.pOriginalData = 0;
                arNewString.ConvertedString = QEmptyString();
            }
            return bRead;
        }
    }
}
}   // namespace ns_BSScript_Internal_ReadableStringTable_StringTableScrapPage_ReadStringIntoBuffer

// @f4 0x14270e710
namespace ns_BSScript_Internal_WritableStringTable_AddToStringTable {
// BSScript::Internal::WritableStringTable::AddToStringTable (0x14270e710): gives a string an index in the table the
// first time it is written.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

// A string placed in the arena; built through the engine's BSFixedString copy constructor.
class ArenaString : public BSFixedString
{
public:
    explicit ArenaString(const BSFixedString& arString) { BSFixedString_ctor_BSFixedString(arString); }

    void BSFixedString_ctor_BSFixedString(const BSFixedString& arString);    // BSFixedString::BSFixedString(const BSFixedString&)
};

struct BSTObjectArenaScrapAlloc
{
};

namespace BSScript
{
    namespace Internal
    {
        class WritableStringTable;
    }
}

template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
private:
    friend class BSScript::Internal::WritableStringTable;

    void* Reserve();

public:
    char cPad00[0x38];
    unsigned int uiSize;    // 38
};

namespace BSScript
{
    namespace Internal
    {
        class WritableStringTable
        {
        public:
            void AddToStringTable(const BSFixedString& aString);

        private:
            BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& GetStringTable();
            BSTScrapHashMap<BSFixedString, unsigned int>& GetReferenceMap();

            void* spStringTable;            // 00
            void* spStrReferenceMap;        // 08
            const void* pStringIndex;       // 10
        };
    }
}

// src: PC_PDB_2019 0x14270e710
void BSScript::Internal::WritableStringTable::AddToStringTable(const BSFixedString& aString)
{
    const BSFixedString* const& rpString = &aString;
    BSTScrapHashMap<BSFixedString, unsigned int>& kMap = GetReferenceMap();
    if (!kMap.QContainsKey(*rpString))
    {
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& kTable = GetStringTable();
        unsigned int stringIndex = kTable.uiSize;
        new (kTable.Reserve()) ArenaString(*rpString);
        kMap.SetAt(*rpString, stringIndex);
    }
}
}   // namespace ns_BSScript_Internal_WritableStringTable_AddToStringTable

// @f4 0x14270ffd0
namespace ns_BSScript_Internal_WritableTypeTable_GetStructMap {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern unsigned int MemoryManager_Instance_uiinitFence;   // its initialisation state (2 = ready)

class ScrapHeap
{
public:
	void* Allocate(size_t auiSize, size_t auiAlignment);
};

class MemoryManager
{
public:
	__forceinline static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer;
	}
	ScrapHeap* GetThreadScrapHeap();

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript
{
	class StructTypeInfo;
	class ObjectTypeInfo;
}

template <class T, class R> class BSTSmartPointer
{
public:
	T* pPtr;
};

template <class K, class V> class BSTScrapHashMap
{
public:
	BSTScrapHashMap();

	__forceinline static void* operator new(size_t auiSize)
	{
		ScrapHeap* pHeap = MemoryManager::GetSingleton().GetThreadScrapHeap();
		ScrapHeap** pBlock = (ScrapHeap**)pHeap->Allocate(auiSize + 8, 8);
		if (pBlock)
		{
			*pBlock = pHeap;
			++pBlock;
		}
		return pBlock;
	}
	static void operator delete(void*) {}

	char pad[0x30];
};

namespace BSScript
{
	namespace Internal
	{
		class WritableTypeTable
		{
		public:
			BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >& GetStructMap();

			BSTScrapHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pObjTypeMap;
			BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pStructTypeMap;
		};

		// src: PC_PDB_2019 0x14270ffd0
		BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >& WritableTypeTable::GetStructMap()
		{
			if (!pStructTypeMap)
				pStructTypeMap = new BSTScrapHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >;
			return *pStructTypeMap;
		}
	}
}
}   // namespace ns_BSScript_Internal_WritableTypeTable_GetStructMap

// @f4 0x142710470
namespace ns_BSScript_Internal_NativeFunctionStub_GetVarNameForStackIndex {
extern "C" int __cdecl atexit(void (__cdecl* func)(void));

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* pString);
    BSFixedString& operator=(const BSFixedString& rhs);
    void* pData;
};

namespace BSScript {

struct VDescEntry_
{
    BSFixedString kName;
    uint64_t kType;
};

}

extern "C" uint32_t BSScript_Internal_VDescTable_QEmpty_local_static_guard;
extern "C" BSScript::VDescEntry_ BSScript_Internal_VDescTable_QEmpty_instance;
extern "C" void __cdecl atexit_BSScript_Internal_VDescTable_QEmpty_instance(void);
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" const char string_2[];
extern "C" void __cdecl atexit_BSFixedString_QEmptyString_empty(void);

namespace BSScript {

class IFunction
{
public:
    virtual ~IFunction();
    volatile long uiRefCount;
};

namespace Internal {

class NativeFunctionStub : public IFunction
{
public:
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const;
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    uint64_t kRetType;
    struct VDescTable_
    {
        const VDescEntry_& GetEntry(unsigned int idx) const;
        VDescEntry_* pEntries;
        uint16_t uiParamCount;
        uint16_t uiTotalEntries;
    } kDescTable;
};

inline const VDescEntry_& NativeFunctionStub::VDescTable_::GetEntry(unsigned int idx) const
{
    if (idx < uiTotalEntries)
        return pEntries[idx];
    if (!(BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1))
    {
        BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
        new (&BSScript_Internal_VDescTable_QEmpty_instance.kName) BSFixedString();
        BSScript_Internal_VDescTable_QEmpty_instance.kType = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Internal_VDescTable_QEmpty_instance.kType) = 0;
        atexit(atexit_BSScript_Internal_VDescTable_QEmpty_instance);
    }
    return BSScript_Internal_VDescTable_QEmpty_instance;
}

// src: PC_PDB_2019 0x142710470
bool NativeFunctionStub::GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const
{
    const bool bValid = auiIndex < kDescTable.uiTotalEntries;
    if (bValid)
    {
        asName = kDescTable.GetEntry(auiIndex).kName;
    }
    else
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        asName = BSFixedString_QEmptyString_empty;
    }
    return bValid;
}

} }
}   // namespace ns_BSScript_Internal_NativeFunctionStub_GetVarNameForStackIndex

// @f4 0x1427107c0
namespace ns_BSScript_StringAsType {
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *QString() const;
  bool operator==(const BSFixedString &rhs) const { return entry == rhs.entry; }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *held = ptr;
    if (held && !_InterlockedDecrement(&held->refCount))
      delete held;
  }
};
namespace BSScript {
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  long refCount;
  char metadata[0x5c];
  unsigned linkState;
};
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo();
  long refCount;
  char metadata[0x34];
  unsigned linkState : 2;
};
class TypeInfo {
public:
  enum RawType {
    None,
    Object,
    String,
    Integer,
    Float,
    Bool,
    Var,
    Struct,
    ObjectArray = 11,
    StringArray,
    IntegerArray,
    FloatArray,
    BoolArray,
    VarArray
  };
  union Data {
    unsigned __int64 bits;
    RawType raw;
    Data() : bits(0) {}
  };
  Data data;
  TypeInfo(RawType type = None) { data.raw = type; }

  TypeInfo(const BSTSmartPointer<ObjectTypeInfo> &, bool);
  TypeInfo(const BSTSmartPointer<StructTypeInfo> &, bool);
};
class IVirtualMachine {
public:
  struct Dispatch {
    void *first[8];
    bool (*objectType)(IVirtualMachine *, const BSFixedString &,
                       BSTSmartPointer<ObjectTypeInfo> &);
    void *beforeStruct[10];
    bool (*structType)(IVirtualMachine *, const BSFixedString &,
                       BSTSmartPointer<StructTypeInfo> &);
  } *vtable;
};
bool StringIsArrayType(const char *, BSFixedString &);
bool StringIsStructType(const char *, BSFixedString &);
bool StringAsType(const BSFixedString &, IVirtualMachine &, TypeInfo &);
} // namespace BSScript
extern BSFixedString sNoneTypeC_BSScriptUtilities, sStringTypeC_BSScriptUtilities, sIntTypeC_BSScriptUtilities, sFloatTypeC_BSScriptUtilities,
    sBoolTypeC_BSScriptUtilities, sVarTypeC_BSScriptUtilities;
// src: PC_PDB_2019 0x1427107c0
bool BSScript::StringAsType(const BSFixedString &asType, IVirtualMachine &arVM,
                            TypeInfo &arTypeInfo) {
  bool success = true;
  BSFixedString selementType(asType);
  bool array = StringIsArrayType(asType.QString(), selementType);
  if (selementType == sNoneTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo();
  else if (selementType == sStringTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo(array ? TypeInfo::StringArray : TypeInfo::String);
  else if (selementType == sIntTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo(array ? TypeInfo::IntegerArray : TypeInfo::Integer);
  else if (selementType == sFloatTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo(array ? TypeInfo::FloatArray : TypeInfo::Float);
  else if (selementType == sBoolTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo(array ? TypeInfo::BoolArray : TypeInfo::Bool);
  else if (selementType == sVarTypeC_BSScriptUtilities)
    arTypeInfo = TypeInfo(array ? TypeInfo::VarArray : TypeInfo::Var);
  else {
    BSFixedString sobjType(selementType);
    if (StringIsStructType(selementType.QString(), sobjType)) {
      BSTSmartPointer<StructTypeInfo> structType;
      if (arVM.vtable->structType(&arVM, selementType, structType) &&
          structType.ptr && structType.ptr->linkState == 3)
        arTypeInfo = TypeInfo(structType, array);
      else {
        arTypeInfo = TypeInfo();
        success = false;
      }
    } else {
      BSTSmartPointer<ObjectTypeInfo> objType;
      if (arVM.vtable->objectType(&arVM, sobjType, objType) && objType.ptr &&
          objType.ptr->linkState == 3)
        arTypeInfo = TypeInfo(objType, array);
      else {
        arTypeInfo = TypeInfo();
        success = false;
      }
    }
  }
  return success;
}
}   // namespace ns_BSScript_StringAsType

// @f4 0x1427114f0
namespace ns_lambda_7a04f86c_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kNone = 0
    };

    struct StreamBuffer
    {
        size_t Capacity;
        MemoryManager::AutoScrapBuffer Buffer;
        unsigned char* pHead;
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual int Seek(unsigned __int64, int) const = 0;
    virtual int Read(unsigned __int64, unsigned char*) const = 0;
    virtual int Write(unsigned __int64, const unsigned char*) = 0;

    unsigned int uiRefCount;                      // 0x08
    BSStorageDefs::StreamBuffer* upStreamBuffer;  // 0x10
    bool UseStreamBuffer;                         // 0x18

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
    template <class T> BSStorageDefs::ErrorCode Write(T akValue);

    template <class T> __forceinline int WriteData(T akValue)
    {
        int eError;
        if (UseStreamBuffer && upStreamBuffer) {
            eError = PrepareStreamBuffer(sizeof(T));
            if (!eError) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pHead) = akValue;
                pBuffer->pHead += sizeof(T);
            }
        } else {
            eError = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&akValue));
        }
        return eError;
    }
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(0)
    {
        Attach(arOther.pPtr);
    }

    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0) {
            delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

private:
    void Attach(T* const& pOther)
    {
        if (pPtr != pOther) {
            if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0) {
                delete pPtr;
            }
            pPtr = pOther;
            if (pPtr) {
                _InterlockedIncrement(&pPtr->iRefCount);
            }
        }
    }

    T* pPtr;
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class E> class BSTScatterTableScrapAllocator;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class K, class V, class Storage, class Hash, class Alloc, int N>
struct BSTScatterTableTraits;

extern char BSTScatterTableKernel_deadbeef_401[];   // scatter table sentinel

template <class Traits>
class BSTScatterTableBase
{
public:
    BSTScatterTableBase() :
        uiCapacity(0), uiFree(0), uiGood(0), pSentinel(BSTScatterTableKernel_deadbeef_401),
        pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0)
    {}

    unsigned int uiPad;      // 0x00
    unsigned int uiCapacity; // 0x04
    unsigned int uiFree;     // 0x08
    unsigned int uiGood;     // 0x0C
    const void* pSentinel;   // 0x10
    ScrapHeap* pScrapHeap;   // 0x18
    void* pEntries;          // 0x20

protected:
    ~BSTScatterTableBase();
};

struct BSTScrapHashMapPad
{
    unsigned __int64 uiPad;
};

template <class Key, class Value>
class BSTScrapHashMap :
    public BSTScrapHashMapPad,
    public BSTScatterTableBase<BSTScatterTableTraits<
        Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int>& arOutMemberVariableHash,
                             bool abIncludeParents) const;
        unsigned int GetVariableCount() const;
        bool IsLinked() const { return eLinkedValid == 3; }
        unsigned int GetOwnVariableCount() const { return uiVariableCount; }

        volatile long iRefCount;                         // 0x08
        BSFixedString sName;                             // 0x10
        BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo; // 0x18
        char pad20[0x20];                                // 0x20
        unsigned int eLinkedValid : 2;                   // 0x40
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
    };

    namespace Internal
    {
        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;
        };
    }
}

struct VariableTypeClosure
{
    VariableTypeClosure(const BSTSmartPointer<BSScript::ObjectTypeInfo>& arType) : apObjTypeInfo(arType) {}
    const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjTypeInfo;
};

// The fifth argument points to the variable type visitor captured on the stack.
extern bool BSScript_Internal_SortAndWriteVarEntries_lambda_70ad86ec(BSStorage& arOutput, const BSScript::Internal::WritableStringTable& arStrings,
                          const BSTScrapHashMap<BSFixedString, unsigned int>& arVariableHash,
                          unsigned int auiParentCount, const VariableTypeClosure& arGetType);

struct WriteTypeClosure
{
    bool& bSuccess;
    const BSScript::Internal::WritableStringTable& rStringTable;
    BSStorage& rStorage;
};

// The visitor receives its captures in the first argument, followed by the name and type.
// src: PC_PDB_2019 0x1427114f0
BSContainer::ForEachResult lambda_7a04f86c_operator_call(WriteTypeClosure* apClosure, const BSFixedString& asTypeName,
                                         const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjTypeInfo)
{
    apClosure->bSuccess = apClosure->bSuccess &&
        apClosure->rStringTable.WriteString(apClosure->rStorage, asTypeName);

    BSTSmartPointer<BSScript::ObjectTypeInfo> pParent = apObjTypeInfo->pParentTypeInfo;
    if (pParent.get()) {
        apClosure->bSuccess = apClosure->bSuccess &&
            apClosure->rStringTable.WriteString(apClosure->rStorage, pParent->sName);
    } else {
        apClosure->bSuccess = apClosure->bSuccess &&
            apClosure->rStringTable.WriteString(apClosure->rStorage, BSFixedString::QEmptyString());
    }

    if (apObjTypeInfo->IsLinked()) {
        apClosure->bSuccess = apClosure->bSuccess &&
            apClosure->rStorage.Write<unsigned int>(apObjTypeInfo->GetOwnVariableCount()) == BSStorageDefs::kNone;
        if (apClosure->bSuccess) {
            BSTScrapHashMap<BSFixedString, unsigned int> variableHash;
            apObjTypeInfo->GetVariableHash(variableHash, false);
            apClosure->bSuccess = BSScript_Internal_SortAndWriteVarEntries_lambda_70ad86ec(apClosure->rStorage, apClosure->rStringTable, variableHash,
                                                pParent.get() ? pParent->GetVariableCount() : 0,
                                                VariableTypeClosure(apObjTypeInfo));
        }
    } else {
        apClosure->bSuccess = apClosure->bSuccess && apClosure->rStorage.WriteData<unsigned int>(0) == 0;
    }
    return apClosure->bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_lambda_7a04f86c_operator_call

// @f4 0x142711780
namespace ns_lambda_0a851708_operator_call {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
struct StreamBuffer {
  size_t Capacity;
  MemoryManager::AutoScrapBuffer Buffer;
  unsigned char *pHead;
};
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual BSStorageDefs::ErrorCode Write(unsigned __int64, const unsigned char *) = 0;

  unsigned int uiRefCount;                     // 0x08
  BSStorageDefs::StreamBuffer *upStreamBuffer; // 0x10
  bool UseStreamBuffer;                        // 0x18

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  // header template (Write<unsigned int> kept out of line at 0x1404447e0; MSVC inlines it at one call here)
  template <class T> BSStorageDefs::ErrorCode Write(T akValue) {
    BSStorageDefs::ErrorCode eError;
    if (UseStreamBuffer && upStreamBuffer) {
      eError = PrepareStreamBuffer(sizeof(T));
      if (!eError) {
        BSStorageDefs::StreamBuffer *pBuffer = upStreamBuffer;
        *reinterpret_cast<T *>(pBuffer->pHead) = akValue;
        pBuffer->pHead += sizeof(T);
      }
    } else {
      eError = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&akValue));
    }
    return eError;
  }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class E> class BSTScatterTableScrapAllocator;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class K, class V, class Storage, class Hash, class Alloc, int N> struct BSTScatterTableTraits;

extern char BSTScatterTableKernel_deadbeef_401[]; // scatter table sentinel

template <class Traits> class BSTScatterTableBase {
public:
  BSTScatterTableBase()
      : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(BSTScatterTableKernel_deadbeef_401),
        pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}
  unsigned int uiPad;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  const void *pSentinel;
  ScrapHeap *pScrapHeap;
  void *pEntries;

protected:
  ~BSTScatterTableBase();
};
struct BSTScrapHashMapPad {
  unsigned __int64 uiPad;
};
template <class Key, class Value>
class BSTScrapHashMap
    : public BSTScrapHashMapPad,
      public BSTScatterTableBase<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

namespace BSScript {
// PDB: bsscript/bsscriptstructtypeinfo.h, 0x70 bytes (fields this function touches)
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int> &arOutMemberVariableHash) const;
  unsigned int iRefCount;                                    // BSIntrusiveRefCounted (IComplexType)
  BSFixedString sName;                                       // 0x10
  void *pContainingObjTypeInfo;                              // 0x18: BSTSmartPointer<ObjectTypeInfo>
  struct : BSTArrayHeapAllocator, BSTArrayBase {} Variables; // 0x20: BSTArray<StructVar> (nested type: layout only)
  char VarNameIndexMap[0x30];                                // 0x38: BSTHashMap<BSFixedString, unsigned int>
  int eLinkedValid;                                          // 0x68: LinkValidState (3 = linked)
};
namespace Internal {
class WritableStringTable {
public:
  bool WriteString(BSStorage &arOutput, const BSFixedString &aString) const;
};
}
}

template <class T> class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  T *pPtr;
};

// the inner lambda of SortAndWriteVarEntries<lambda_3074a605> captures the struct type by reference
struct VariableTypeClosure {
  const BSTSmartPointer<BSScript::StructTypeInfo> &apStructTypeInfo;
};
// BSScript::Internal::`anonymous namespace'::SortAndWriteVarEntries<lambda_3074a605>
extern bool BSScript_Internal_SortAndWriteVarEntries_lambda_3074a605(BSStorage &arOutput, const BSScript::Internal::WritableStringTable &arStrings,
                          const BSTScrapHashMap<BSFixedString, unsigned int> &arVariableHash, unsigned int auiParentCount,
                          const VariableTypeClosure &arGetType);

// captures of lambda_0a851708 (BSScriptUtilities.cpp), in capture order
struct WriteTypeClosure {
  bool &bSuccess;
  const BSScript::Internal::WritableStringTable &rStringTable;
  BSStorage &rStorage;
};

// <lambda_0a85170852a15ac57c5d1fca0283d6a4>::operator(), written as a plain function over its closure
// src: PC_PDB_2019 0x142711780
BSContainer::ForEachResult lambda_0a851708_operator_call(WriteTypeClosure *apClosure, const BSFixedString &asTypeName,
                                         const BSTSmartPointer<BSScript::StructTypeInfo> &apStructTypeInfo) {
  apClosure->bSuccess = apClosure->bSuccess && apClosure->rStringTable.WriteString(apClosure->rStorage, asTypeName);
  if (apStructTypeInfo->eLinkedValid == 3) {
    apClosure->bSuccess = apClosure->bSuccess &&
                          apClosure->rStorage.Write<unsigned int>(apStructTypeInfo->Variables.size) == BSStorageDefs::kNone;
    if (apClosure->bSuccess) {
      BSTScrapHashMap<BSFixedString, unsigned int> variableHash;
      apStructTypeInfo->GetVariableHash(variableHash);
      VariableTypeClosure getType = {apStructTypeInfo};
      apClosure->bSuccess = BSScript_Internal_SortAndWriteVarEntries_lambda_3074a605(apClosure->rStorage, apClosure->rStringTable, variableHash, 0, getType);
    }
  } else {
    apClosure->bSuccess = apClosure->bSuccess && apClosure->rStorage.Write<unsigned int>(0) == BSStorageDefs::kNone;
  }
  return apClosure->bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_lambda_0a851708_operator_call

// @f4 0x142711ef0
namespace ns_lambda_f85adb58_operator_call {
// <lambda_f85adb581cccb68194607cd78f76c131>::operator()
// src: PC_PDB_2019 0x142711ef0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pString;
};

class BSStorage;

namespace BSScript {

class TypeInfo
{
public:
    TypeInfo() : uiRawType(0) {}
    unsigned __int64 uiRawType;
};

bool TypeAsString(const TypeInfo& arType, BSFixedString& arString);

class ObjectTypeInfo
{
public:
    TypeInfo GetVariable(const BSFixedString& arName, bool abIncludeParents) const;
};

namespace Internal {
class WritableStringTable
{
public:
    bool WriteString(BSStorage& arStorage, const BSFixedString& arString) const;
};
}

}

template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct TypeHolder
{
    BSTSmartPointer<BSScript::ObjectTypeInfo> spType;
};

struct Lambda
{
    bool& rbSuccess;
    BSStorage& rStorage;
    TypeHolder* const& rpHolder;
    const BSScript::Internal::WritableStringTable& rStringTable;
    BSContainer::ForEachResult operator()(const BSFixedString& arName) const;
};

BSContainer::ForEachResult Lambda::operator()(const BSFixedString& arName) const
{
    BSScript::TypeInfo kType = rpHolder->spType->GetVariable(arName, true);
    const BSScript::Internal::WritableStringTable& kTable = rStringTable;
    BSStorage& kStorage = rStorage;
    bool bResult = kTable.WriteString(kStorage, arName);
    {
        BSFixedString kTypeName;
        BSScript::TypeAsString(kType, kTypeName);
        bResult = bResult && kTable.WriteString(kStorage, kTypeName);
    }
    rbSuccess = bResult;
    return rbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_lambda_f85adb58_operator_call

// @f4 0x142715290
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptUtilities_2 {
// src: PC_PDB_2019 0x142715290
// ~BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<SaveTypeInfo>>: releases the value's type info
// (freeing it from the scrap heap when the last reference goes) and then the key string.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};

class ScrapHeap
{
public:
    void Deallocate(void* apMem);
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_dtor(BSTArrayBase* apArray);  // BSTArrayBase::~BSTArrayBase

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static __forceinline void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
        {
            apObject->~T();
            T::operator delete(apObject);
        }
    }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    __forceinline ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }

    T* pPtr;
};

namespace BSScript
{
namespace Internal
{
namespace ReadableTypeTable
{
class SaveTypeInfo
{
public:
    static void operator delete(void* apMem)
    {
        ScrapHeap** ppHeap = static_cast<ScrapHeap**>(apMem) - 1;
        (*ppHeap)->Deallocate(ppHeap);
    }

    volatile long iRefCount;
    BSFixedString kName;
    BSScrapArray<uint32_t> kMembers;
};
}
}
}

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    K Key;
    V Value;
};

typedef BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> SaveTypeInfoPtr;

template <>
BSTScatterTableDefaultKVStorage<BSFixedString, SaveTypeInfoPtr>::~BSTScatterTableDefaultKVStorage()
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptUtilities_2

// @f4 0x142715460
namespace ns_BSTSmartPointer_dtor_BSScriptUtilities {
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

class ScrapHeap
{
public:
    void Deallocate(void* apMem);
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer();

    T* pObject;
};

template <class T, class Policy>
BSTSmartPointer<T, Policy>::~BSTSmartPointer()
{
    T* pTemp = pObject;
    if (pTemp)
    {
        if (pTemp->DecRef() == 0)
            delete pTemp;
    }
}

namespace BSScript {
namespace Internal {

class ReadableTypeTable
{
public:
    class SaveTypeInfo
    {
    public:
        unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

        void operator delete(void* apMem)
        {
            ScrapHeap** ppHeap = static_cast<ScrapHeap**>(apMem) - 1;
            (*ppHeap)->Deallocate(ppHeap);
        }

        volatile long uiRefCount;
        BSFixedString ParentType;
        BSScrapArray<void*> Variables;
    };
};

}
}

// src: PC_PDB_2019 0x142715460
template class BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount>;
}   // namespace ns_BSTSmartPointer_dtor_BSScriptUtilities

// @f4 0x142715670
namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_dtor {
// src: PC_PDB_2019 0x142715670
// BSScript::Internal::ReadableTypeTable::SaveTypeInfo::~SaveTypeInfo() (BSScript/BSScriptUtilities.cpp): frees the
// variable index list, then the parent type name.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;   // 00
};

namespace BSScript {
namespace Internal {

// src: PC_PDB_2019 (BSScript::Internal::ReadableTypeTable)
class ReadableTypeTable
{
public:
    // src: PC_PDB_2019 (BSScript::Internal::ReadableTypeTable::SaveTypeInfo)
    class SaveTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        ~SaveTypeInfo();

        BSFixedString asParentType;                   // 08
        BSScrapArray<unsigned int> VariableIndicies;  // 10
    };
};

ReadableTypeTable::SaveTypeInfo::~SaveTypeInfo()
{
}

}   // namespace Internal
}   // namespace BSScript
}   // namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_dtor

// @f4 0x1427159f0
namespace ns_BSTSmartPointer_operator_assign_BSScriptUtilities {
class ScrapHeap {
public:
    void Deallocate(void*);
};
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T> class BSScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase arrayBase;
public:
    ~BSScrapArray() {
        if (allocator.data) {
            allocator.Deallocate();
            arrayBase.size = 0;
        }
        BSTArrayBase_dtor(&arrayBase);
    }
};

class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

struct BSIntrusiveRefCounted {
    long refCount;
};

namespace BSScript {
namespace Internal {
class ReadableTypeTable {
public:
    class SaveTypeInfo : public BSIntrusiveRefCounted {
        BSFixedString asParentType;
        BSScrapArray<unsigned> VariableIndicies;
    public:
        static void operator delete(void* object) {
            ScrapHeap** header = static_cast<ScrapHeap**>(object) - 1;
            (*header)->Deallocate(header);
        }
    };
};
}
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
};
typedef BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> TypeInfoPointer;

template<>
// src: PC_PDB_2019 0x1427159f0
const TypeInfoPointer& TypeInfoPointer::operator=(const TypeInfoPointer& aRhs) {
    BSScript::Internal::ReadableTypeTable::SaveTypeInfo* next = aRhs.pPtr;
    BSScript::Internal::ReadableTypeTable::SaveTypeInfo* old = pPtr;
    if (next != old) {
        if (next)
            _InterlockedIncrement(&next->refCount);
        pPtr = next;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScriptUtilities

// @f4 0x142716430
namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_scalar_deleting_dtor {
struct BSFixedString
{
    void* data;
    ~BSFixedString();
};

struct BSScrapArrayAllocator
{
    void* unk00;
    void* data;
};

struct ScrapHeader
{
    void* heap;
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSScrapArray
{
    BSScrapArrayAllocator allocator;
    uint64_t unk10;
    BSTArrayBase base;

    ~BSScrapArray()
    {
        if (allocator.data != 0)
        {
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct SaveTypeInfo
{
    uint64_t unk00;
    BSFixedString parentType;
    BSScrapArray variables;

    void operator delete(void* p)
    {
        if (p)
        {
            ScrapHeader* header = reinterpret_cast<ScrapHeader*>(p) - 1;
            ScrapHeap_Deallocate(header->heap, header);
        }
    }
};

// src: PC_PDB_2019 0x142716430
void* BSScript_Internal_ReadableTypeTable_SaveTypeInfo_scalar_deleting_dtor(SaveTypeInfo* object, uint32_t flags)
{
    object->~SaveTypeInfo();
    if (flags & 1)
        SaveTypeInfo::operator delete(object);
    return object;
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_scalar_deleting_dtor

// @f4 0x1427169a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to BSFixedString_operator_assign_BSFixedString with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char string_2[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char string_3208[];   // the message format
const char* BSFixedString_QString(Owner* owner);
void BSFixedString_operator_assign_BSFixedString(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_GetErrorMsg(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), string_3208, BSFixedString_QString(owner));
        value->text = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(destination, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03f6be17_GetErrorMsg

// @f4 0x142716cd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_GetErrorMsg {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_GetErrorMsg: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to BSFixedString_operator_assign_BSFixedString with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char string_2[];   // an empty text

extern uint32_t BSFixedString_QEmptyString_local_static_guard;        // guard bit of the empty text
extern BSFixedString BSFixedString_QEmptyString_empty;   // the empty text
void atexit_BSFixedString_QEmptyString_empty();                  // its destructor, run at exit
int atexit_atonexit(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char string_3207[];   // the message format
const char* BSFixedString_QString(Owner* owner);
void BSFixedString_operator_assign_BSFixedString(Destination* destination, const BSFixedString* text);

void BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_GetErrorMsg(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), string_3207, BSFixedString_QString(owner));
        value->text = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(destination, &value->text);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9d7b298_GetErrorMsg

// @f4 0x1427174d0
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BSScript_Internal_ReadableTypeTable_SaveTypeInfo {
// src: PC_PDB_2019 0x1427174d0
// static void BSTSmartPointerIntrusiveRefCount<BSScript::Internal::ReadableTypeTable::SaveTypeInfo>::Release(SaveTypeInfo*)
// (BSScript/BSScriptUtilities.cpp): drops a reference; the last one destroys the type info and returns it to the scrap
// heap it came from.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (ScrapHeap)
class ScrapHeap
{
public:
    void Deallocate(void* apMemory);
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;   // 00
};

namespace BSScript {
namespace Internal {

// src: PC_PDB_2019 (BSScript::Internal::ReadableTypeTable)
class ReadableTypeTable
{
public:
    // src: PC_PDB_2019 (BSScript::Internal::ReadableTypeTable::SaveTypeInfo)
    class SaveTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        // Allocated from a scrap heap; the heap is recorded just before the object.
        static void operator delete(void* apMemory)
        {
            ScrapHeap** pBlock = (ScrapHeap**)apMemory - 1;
            (*pBlock)->Deallocate(pBlock);
        }

        BSFixedString asParentType;                   // 08
        BSScrapArray<unsigned int> VariableIndicies;  // 10
    };
};

}   // namespace Internal
}   // namespace BSScript

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

template struct BSTSmartPointerIntrusiveRefCount<BSScript::Internal::ReadableTypeTable::SaveTypeInfo>;
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BSScript_Internal_ReadableTypeTable_SaveTypeInfo
