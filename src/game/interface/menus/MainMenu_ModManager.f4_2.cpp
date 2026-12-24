// Functions of game/interface/menus/MainMenu_ModManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x140b6f080
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ModManager_GetBlacklistCallbackFn {
#define BSTARRAY_SPECIAL_MEMBERS

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};
namespace BSPlatform {
enum BNetResult : int;
}
class DynamicMemoryManagementPol;
extern const char string_2[];
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short usLen, usMaxLen;
  const Char *c_str() const { return pString ? pString : string_2; }
  bool Set(const Char *, size_t);
  BSStringT(const BSStringT &rhs) : pString(0), usLen(0), usMaxLen(0) {
    Set(rhs.c_str(), 0);
  }
  int StrCmp(const BSStringT &other) const {
    const Char *rhs = other.c_str();
    const Char *lhs = c_str();
    int result = 0;
    if (rhs)
      result = _stricmp(lhs, rhs);
    else if (pString)
      result = 1;
    return result;
  }
  bool operator==(const BSStringT &other) const { return !StrCmp(other); }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *entries() const { return static_cast<T *>(data); }
  struct const_iterator {
    const T *current;
    const_iterator(const T *it) : current(it) {}
    const T &operator*() const { return *current; }
    bool operator!=(const const_iterator &rhs) const {
      return current != rhs.current;
    }
    const_iterator &operator++() {
      ++current;
      return *this;
    }
  };
  const_iterator begin() const { return size == 0 ? 0 : entries(); }
  const_iterator end() const { return size == 0 ? 0 : entries() + size; }
  void push_back(const T &value) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<Allocator> functor(this);
      index = AddUninitialized(functor, capacity, sizeof(T));
    }
    if (index != ~0u)
      new (entries() + index) T(value);
  }
};
struct AsyncModRequest {
  virtual ~AsyncModRequest();
  unsigned __int64 requestId;
  unsigned type;
  BSPlatform::BNetResult result;
};
extern BSReadWriteLock ModManager_AsyncLogLock;
extern BSTArray<AsyncModRequest *> ModManager_AsyncRequestLog;
extern BSTArray<BSString> ModManager_BlacklistedModsA;
namespace ModManager {
// src: PC_PDB_2019 0x140b6f080
void GetBlacklistCallbackFn(BSPlatform::BNetResult aeResult,
                            unsigned __int64 aRequestID,
                            const BSTArray<BSString> &arBlacklist) {
  ModManager_AsyncLogLock.LockForRead();
  const unsigned __int64 id = aRequestID;
  unsigned request = ~0u;
  for (unsigned i = 0, count = ModManager_AsyncRequestLog.size; i < count && request == ~0u;
       ++i)
    if (ModManager_AsyncRequestLog.entries()[i]->requestId == id)
      request = i;
  if (request != ~0u) {
    for (const BSString &item : arBlacklist) {
      unsigned found = ~0u;
      for (unsigned i = 0, count = ModManager_BlacklistedModsA.size;
           i < count && found == ~0u; ++i)
        if (ModManager_BlacklistedModsA.entries()[i] == item)
          found = i;
      if (found == ~0u)
        ModManager_BlacklistedModsA.push_back(item);
    }
    ModManager_AsyncRequestLog.entries()[request]->result = aeResult;
  }
  ModManager_AsyncLogLock.UnlockRead();
}
} // namespace ModManager
}   // namespace ns_ModManager_GetBlacklistCallbackFn
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b755a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform
{
    class BSUserContent
    {
    public:
        BSUserContent& operator=(const BSUserContent& other);

    private:
        unsigned char opaqueState[0x158];
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const;

    bool empty() const { return size == 0; }
    const T* begin() const { return empty() ? 0 : static_cast<const T*>(data); }
    const T* end() const { return empty() ? 0 : static_cast<const T*>(data) + size; }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    bool Reserve(uint32_t newCapacity)
    {
        if (capacity < newCapacity)
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            return SetAllocSize(functor, capacity, newCapacity, sizeof(T));
        }
        return true;
    }

    void Append(const T& value)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            index = AddUninitialized(functor, capacity, sizeof(T));
        }
        if (index != static_cast<uint32_t>(-1))
            ConstructItems<const T&>(index, 1, value);
    }

private:
    template <class Arg> void ConstructItems(uint32_t index, uint32_t count, Arg&& value);
};

// src: PC_PDB_2019 0x140b755a0
template <class T, class Allocator>
template <class U, class OtherAllocator>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const
{
    if (arDestArray.size >= this->size)
    {
        struct Iterator { const T* rz_it; };
        Iterator it = { this->begin() };
        const T* last = this->end();
        uint32_t copyIndex = 0;
        for (; it.rz_it != last; ++it.rz_it)
            arDestArray[copyIndex++] = *it.rz_it;
        arDestArray.SetSize(this->size);
        return true;
    }

    if (!arDestArray.Reserve(this->size))
        return false;

    const uint32_t destSize = arDestArray.size;
    struct Iterator2 { const T* rz_it; };
    Iterator2 it2 = { this->begin() };
    const T* last2 = this->end();
    uint32_t appendIndex = 0;
    for (; it2.rz_it != last2; ++it2.rz_it)
    {
        if (appendIndex < destSize)
            arDestArray[appendIndex++] = *it2.rz_it;
        else
            arDestArray.Append(*it2.rz_it);
    }
    return true;
}

template bool BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>::
    CopyTo<BSPlatform::BSUserContent, BSTArrayHeapAllocator>(
        BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace ns_BSTArray_CopyTo_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
