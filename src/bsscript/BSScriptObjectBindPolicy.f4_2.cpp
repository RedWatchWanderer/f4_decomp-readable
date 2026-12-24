// Functions of bsscript/BSScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1426e3e90
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_ObjectBindPolicy_FillBoundInfoBuffer {
// src: PC_PDB_2019 0x1426e3e90
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t etMemContextS_2;

struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

struct StreamBuffer
{
    void* pStart;
    void* pEnd;
    char* pCurrent;
};
}

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual void v3();
    virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const char* apBytes);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteValue(T aValue)
    {
        BSStorageDefs::ErrorCode error;
        if (UseStreamBuffer && upStreamBuffer)
        {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
                memcpy(buffer->pCurrent, &aValue, sizeof(T));
                buffer->pCurrent += sizeof(T);
            }
        }
        else
            error = Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
        return error;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t auiNumBytes);

public:
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
class BoundScript
{
public:
    void ClearProperties();

    ~BoundScript() { ClearProperties(); }

    volatile long iRefCount;
    BSFixedString sClassName;
};
}

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
        {
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem[0] != arOther.pItem[0]; }

        T* pItem[1];
    };

    __forceinline ~BSTArray()
    {
        if (this->data)
        {
            T* items = static_cast<T*>(this->data);
            const uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
            {
                items->~T();
                ++items;
            }
            Allocator::Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size ? static_cast<T*>(this->data) + size : 0); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    __forceinline ~BSScrapArray() {}
};

namespace BSScript
{
struct IHandleReaderWriter
{
    virtual ~IHandleReaderWriter();
    virtual uint16_t GetHandleVersion() const;
};

class IObjectHandlePolicy
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual uint64_t EmptyHandle() const;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const;
};

class IVMObjectBindInterface;

class ObjectBindPolicy
{
public:
    virtual ~ObjectBindPolicy();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void FillAdditionalBoundInfo(uint64_t auiCObjHandle, const IHandleReaderWriter& akHandleReaderWriter, BSStorage& arkStorage) const;

    void FillBoundInfoBuffer(uint64_t auiCObjHandle, const IHandleReaderWriter& akHandleReaderWriter, BSStorage& arkStorage) const;
    void GetBoundInfoDiff(uint64_t auiCObjHandle, BSScrapArray<BSTSmartPointer<BoundScript> >& arBoundScripts) const;

protected:
    static bool WriteBoundInfo(BSStorage& arkStorage, const IHandleReaderWriter& akHandleReaderWriter, const BoundScript* apBoundScript);

public:
    IVirtualMachine* pVM;
    IVMObjectBindInterface* pBindInterface;
};

void ObjectBindPolicy::FillBoundInfoBuffer(uint64_t auiCObjHandle, const IHandleReaderWriter& akHandleReaderWriter, BSStorage& arkStorage) const
{
    if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle() && arkStorage.GetSize())
    {
        MemoryContextScope scope(0x16);
        BSScrapArray<BSTSmartPointer<BoundScript> > kboundScripts;
        GetBoundInfoDiff(auiCObjHandle, kboundScripts);
        arkStorage.WriteValue<uint16_t>(6);
        arkStorage.Write<uint16_t>(akHandleReaderWriter.GetHandleVersion());
        arkStorage.Write<uint16_t>((uint16_t)kboundScripts.size);
        for (BSScrapArray<BSTSmartPointer<BoundScript> >::iterator it = kboundScripts.begin(), itEnd = kboundScripts.end(); it != itEnd; ++it)
            WriteBoundInfo(arkStorage, akHandleReaderWriter, (*it).pPtr);
        if (arkStorage.GetPosition() < arkStorage.GetSize())
            FillAdditionalBoundInfo(auiCObjHandle, akHandleReaderWriter, arkStorage);
    }
}
}
}   // namespace ns_BSScript_ObjectBindPolicy_FillBoundInfoBuffer
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1426e40e0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("PAD")
namespace ns_BSScript_ObjectBindPolicy_LoadFromBoundInfoBuffer {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// Private BSFixedString: the shared header declares no members; the function
// calls its default constructor and destructor (out of line in the listing).
class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  const char *data;
};

// Private BSStorage: only the virtual slots this function calls are named.
class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual unsigned Seek(unsigned __int64, unsigned) const = 0;
  virtual unsigned Read(unsigned __int64 auiBytes, void *apBuffer) const = 0;
};

// Pads stand in for the virtual functions this function never calls, so the
// two used slots land at the game's vtable offsets (0x30 and 0x198).
namespace BSScript {
struct IHandleReaderWriter;
struct IObjectHandlePolicy {
  virtual ~IObjectHandlePolicy();
  virtual void Slot1() = 0;
  virtual void Slot2() = 0;
  virtual void Slot3() = 0;
  virtual void Slot4() = 0;
  virtual void Slot5() = 0;
  virtual unsigned __int64 EmptyHandle() const = 0;
};
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
#define PAD(n) virtual void Slot##n() = 0;
  PAD(1) PAD(2) PAD(3) PAD(4) PAD(5) PAD(6) PAD(7) PAD(8) PAD(9) PAD(10)
  PAD(11) PAD(12) PAD(13) PAD(14) PAD(15) PAD(16) PAD(17) PAD(18) PAD(19) PAD(20)
  PAD(21) PAD(22) PAD(23) PAD(24) PAD(25) PAD(26) PAD(27) PAD(28) PAD(29) PAD(30)
  PAD(31) PAD(32) PAD(33) PAD(34) PAD(35) PAD(36) PAD(37) PAD(38) PAD(39) PAD(40)
  PAD(41) PAD(42) PAD(43) PAD(44) PAD(45) PAD(46) PAD(47) PAD(48) PAD(49) PAD(50)
#undef PAD
  virtual IObjectHandlePolicy &GetObjectHandlePolicy() = 0;
};
} // namespace BSScript

// Callees declared by address. The two private handle-reader and scrap-array
// types are not modeled, so those parameters are untyped pointers (the listing
// passes plain addresses either way).
extern void BSScript_BoundScript_ClearProperties(void *self);
extern bool BSScript_ObjectBindPolicy_ReadBoundInfo(const BSStorage &aStorage, const void *aHandleReaderWriter,
                          unsigned short ausHandleVersion, void *arpBoundInfo);
extern void BSScript_ObjectBindPolicy_AddBoundInfo(void *self, unsigned __int64 auiCObjHandle,
                          const void *akBoundScripts);
extern void BSScript_IVirtualMachine_PostErrorToLogger_char_56_char_56_BSScript_ErrorLogger_Severity(void *self, void *aFunctorOrString, int aSeverity);
extern const char string_3165[56];
extern __declspec(thread) unsigned etMemContextS_2;

namespace BSScript {
class BoundScript {
public:
  long refCount;
  BSFixedString sType;
  ~BoundScript() { BSScript_BoundScript_ClearProperties(this); }
  static void operator delete(void *ptr) {
    MemoryManager::Instance().Deallocate(ptr, false);
  }
};
} // namespace BSScript

// Private BSTSmartPointer: the release is inlined in the listing (lock dec, then
// ~BoundScript and MemoryManager::Deallocate), so the body is written out.
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  __forceinline ~BSTSmartPointer() {
    T *previous = ptr;
    if (previous && _InterlockedDecrement(&previous->refCount) == 0)
      delete previous;
  }
  T *ptr;
};

// Private BSScrapArray<T>: the shared header has only the allocator. The
// constructor and destructor are inlined in the listing.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  __forceinline explicit BSScrapArray(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    size = 0; // the listing stores the count after the BSTArrayBase constructor
    if (InitialReserve(functor, count, sizeof(T)) && count) {
      T *items = static_cast<T *>(data);
      for (unsigned i = 0; i < count; ++i)
        new (&items[i]) T();
      size = count;
    }
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      T *items = static_cast<T *>(data);
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

typedef BSTSmartPointer<BSScript::BoundScript> BoundScriptPtr;

namespace BSScript {
class ObjectBindPolicy {
public:
  virtual ~ObjectBindPolicy();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void ReadExtraInfo(unsigned __int64 auiCObjHandle,
                             unsigned short ausHandleVersion,
                             const IHandleReaderWriter &akHandleReaderWriter,
                             const BSStorage &akStorage);

  void LoadFromBoundInfoBuffer(unsigned __int64 auiCObjHandle,
                               const IHandleReaderWriter &akHandleReaderWriter,
                               const BSStorage &akStorage);

  IVirtualMachine *pVM;
  void *pBindInterface;
  BSSpinLock kAttachedScriptsLock;
  char kAttachedScripts[48]; // hash map, untouched here: size only
};
} // namespace BSScript

template <class T> static __forceinline T ReadOrZero(const BSStorage &aStorage) {
  // The listing gives each read buffer its own 8-byte frame slot (the 2-byte
  // values would otherwise share one), so the buffer is an 8-byte union.
  union {
    T value;
    unsigned __int64 slot;
  } read;
  T result = 0;
  if (aStorage.Read(sizeof(T), &read.value) == 0)
    result = read.value;
  return result;
}

// src: PC_PDB_2019 0x1426e40e0
void BSScript::ObjectBindPolicy::LoadFromBoundInfoBuffer(
    unsigned __int64 auiCObjHandle,
    const IHandleReaderWriter &akHandleReaderWriter, const BSStorage &akStorage) {
  if (auiCObjHandle != pVM->GetObjectHandlePolicy().EmptyHandle() &&
      akStorage.GetSize()) {
    unsigned short usVersion = ReadOrZero<unsigned short>(akStorage);
    // Declared before the version test: the listing keeps the select and
    // compare (cmove, cmp) and uses the zero register as the loop offset;
    // with the index declared in the for statement the compiler threads the
    // version test past the select.
    unsigned i = 0;
    if (usVersion >= 5) {
      MemoryContext context(0x16);
      unsigned short usHandleVersion = ReadOrZero<unsigned short>(akStorage);
      unsigned short usCount = ReadOrZero<unsigned short>(akStorage);
      BSScrapArray<BoundScriptPtr> kattached(usCount);
      BSFixedString ktypeName;
      for (; i < usCount; ++i)
        BSScript_ObjectBindPolicy_ReadBoundInfo(akStorage, &akHandleReaderWriter, usHandleVersion,
                      &kattached[i]);
      if (akStorage.GetPosition() < akStorage.GetSize())
        ReadExtraInfo(auiCObjHandle, usHandleVersion, akHandleReaderWriter,
                      akStorage);
      if (kattached.size > 0)
        BSScript_ObjectBindPolicy_AddBoundInfo(this, auiCObjHandle, &kattached);
    } else {
      BSScript_IVirtualMachine_PostErrorToLogger_char_56_char_56_BSScript_ErrorLogger_Severity(pVM, const_cast<char *>(string_3165), 2);
    }
  }
}
}   // namespace ns_BSScript_ObjectBindPolicy_LoadFromBoundInfoBuffer
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("PAD")

// @f4 0x1426e59a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_ObjectBindPolicy_ReadPropertyValue {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual uint32_t Seek(uint64_t aOffset, uint32_t aMode) const = 0;
    virtual uint32_t Read(uint64_t aNumBytes, void* apBuffer) const = 0;

    template <class T>
    bool Read(T& arValue) const {
        T value;
        if (Read(sizeof(T), &value) == 0) {
            arValue = value;
            return true;
        }
        return false;
    }
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            T* p = static_cast<T*>(this->data);
            uint32_t count = this->size;
            if (count != 0) {
                size_t remaining = count;
                do {
                    p->~T();
                    ++p;
                } while (--remaining != 0);
            }
            this->Deallocate();
            this->size = 0;
        }
    }

    bool SetSize(uint32_t aNewSize);

    T& operator[](uint32_t aIndex) {
        return static_cast<T*>(this->data)[aIndex];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSScript {

struct IHandleReaderWriter;

class TypeInfo {
public:
    enum RawType {
        kNone = 0
    };
};

namespace BoundScript {

enum DiffType {
    kDiffNone = 0
};

class SimpleValue {
public:
    uint32_t eType : 16;
    DiffType eDiffType : 16;
    int64_t data[2];

    ~SimpleValue();
    void FromArray(const BSScrapArray<SimpleValue>& arArray);
};

}

class ObjectBindPolicy {
protected:
    static bool ReadString(const BSStorage& aStorage, BSFixedString& arsName);

private:
    static bool ReadSingleValue(TypeInfo::RawType aeRawType, const IHandleReaderWriter& aHandleReaderWriter,
                                unsigned short ausHandleVersion, const BSStorage& aStorage,
                                BoundScript::SimpleValue& arValue);
    static bool ReadPropertyValue(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter,
                                  unsigned short ausHandleVersion, BSFixedString& arsName,
                                  BoundScript::SimpleValue& arValue);
};

}

// src: PC_PDB_2019 0x1426e59a0
bool BSScript::ObjectBindPolicy::ReadPropertyValue(const BSStorage& aStorage,
                                                   const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                                                   unsigned short ausHandleVersion,
                                                   BSFixedString& arsName,
                                                   BSScript::BoundScript::SimpleValue& arValue) {
    uint8_t ucType = 0;
    bool bSuccess = ReadString(aStorage, arsName) && aStorage.Read(ucType);

    uint8_t ucDiffType = 0;
    bSuccess = bSuccess && aStorage.Read(ucDiffType);
    arValue.eDiffType = static_cast<BoundScript::DiffType>(ucDiffType);

    bool bRet = false;
    if (bSuccess) {
        if ((ucType >= 8 && ucType <= 10) || ucType >= 18) {
            bRet = false;
        } else {
            uint32_t uiType = ucType;
            if (uiType >= 11 && uiType <= 17) {
                TypeInfo::RawType eElemType = static_cast<TypeInfo::RawType>(uiType - 10);
                uint32_t uiCount = 0;
                bRet = aStorage.Read(uiCount);

                BSScrapArray<BoundScript::SimpleValue> arrayValue;
                arrayValue.SetSize(uiCount);

                for (uint32_t i = 0; bRet && i < uiCount; ++i) {
                    bRet = ReadSingleValue(eElemType,
                                           aHandleReaderWriter, ausHandleVersion, aStorage, arrayValue[i]);
                }

                arValue.FromArray(arrayValue);
            } else {
                bRet = bSuccess && ReadSingleValue(static_cast<TypeInfo::RawType>(uiType),
                                                   aHandleReaderWriter, ausHandleVersion, aStorage, arValue);
            }
        }
    }

    return bRet;
}
}   // namespace ns_BSScript_ObjectBindPolicy_ReadPropertyValue
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
