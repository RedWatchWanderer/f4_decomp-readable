// Functions of game/ai/animation/BGSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "TESForm.h"

// @f4 0x140f91f80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSAnimationSystemUtils_SwapSubGraphContainers {
#define BSTARRAY_SPECIAL_MEMBERS

struct Item
{
    void* p;
};

typedef Item Elem;

struct SmallItemArray : BSTSmallArrayHeapAllocator<16>, BSTArrayBase
{
    __forceinline uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    __forceinline Elem* QBuffer()
    {
        return (QAllocFlags() & 0x80000000) ? reinterpret_cast<Elem*>(ExtendedBuffer + 8)
                                            : *reinterpret_cast<Elem**>(ExtendedBuffer + 8);
    }
    void Swap(SmallItemArray& b);
    __forceinline void PushBack(Elem const& value)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
            index = AddUninitialized(functor, QAllocFlags() & 0x7FFFFFFF, sizeof(Elem));
        }
        if (index != 0xFFFFFFFF)
        {
            Elem* slot = QBuffer() + index;
            if (slot)
                *slot = value;
        }
    }
};

template <class T>
__forceinline T BSMin(T x, T y)
{
    return x < y ? x : y;
}

template <class T>
__forceinline T BSMax(T x, T y)
{
    return x > y ? x : y;
}

void SmallItemArray::Swap(SmallItemArray& b)
{
    uint32_t minSize = BSMin(size, b.size);
    uint32_t maxSize = BSMax(size, b.size);

    for (uint32_t i = 0; i < minSize; ++i)
    {
        Elem* pB = b.QBuffer();
        Elem* pA = QBuffer();
        Elem tmp = pB[i];
        pB[i] = pA[i];
        pA[i] = tmp;
    }

    bool aBigger = size > b.size;
    for (uint32_t i = minSize; i < maxSize; ++i)
    {
        if (aBigger)
            b.PushBack(QBuffer()[i]);
        else
            PushBack(b.QBuffer()[i]);
    }

    for (uint32_t i = minSize; i < maxSize; ++i)
    {
        if (aBigger)
            --size;
        else
            --b.size;
    }
}
}   // namespace ns_BGSAnimationSystemUtils_SwapSubGraphContainers
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f937c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_338fdea3_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool IsLocal() const { return (capacityAndFlags >> 31) != 0; }

    union {
        void* pData;
        uint8_t aLocal[N];
    };
};

template <class T, uint32_t N = 1>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T* GetBuffer() {
        return IsLocal() ? reinterpret_cast<T*>(aLocal) : static_cast<T*>(pData);
    }

    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : GetBuffer()); }
    iterator end() { return iterator(empty() ? 0 : GetBuffer() + size); }

    void Clear() {
        if (IsLocal() || pData) {
            T* buf = GetBuffer();
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                buf[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    ~BSTSmallArray() {
        Clear();
    }
};

struct SubgraphIdentifier {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

struct SubGraphData {
    SubGraphData();
    ~SubGraphData() {
    }

    uint64_t unk00;
    BSTSmallArray<uint64_t, 1> array0;
    BSTSmallArray<uint64_t, 1> array1;
    BSTSmallArray<BSFixedString, 1> otherPaths;
    uint32_t unk50;
    uint32_t unk54;
    BSFixedString name;
    uint64_t unk60;
    uint16_t unk68;
    uint8_t unk6a;
    uint8_t unk6b;
    uint32_t unk6c;
};

class BGSSaveGameBuffer {
protected:
    void ExpandBuffer(uint32_t newSize);

public:
    void SaveString(const char* str, uint32_t len);

    void SaveData(const void* src, uint32_t len) {
        if (len == 1) {
            uint8_t val = *static_cast<const uint8_t*>(src);
            uint32_t newSize = size + 1;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            data[size] = val;
            size = newSize;
        } else if (len == 4) {
            uint32_t val = *reinterpret_cast<const uint32_t*>(src);
            uint32_t newSize = size + 4;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            *reinterpret_cast<uint32_t*>(data + size) = val;
            size = newSize;
        } else {
            uint32_t newSize = size + len;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            memcpy_s(data + size, capacity - size, src, len);
            size = newSize;
        }
    }

    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(uint32_t id, const SubgraphIdentifier& identifier, SubGraphData& out) const;
};

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_12;

struct AnimationRootSource {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

struct AnimationRootData {
    uint64_t unk00;
    uint64_t unk08;
    SubgraphIdentifier identifier;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct lambda_140f937c0 {
    BGSSaveGameBuffer** buffer;
    AnimationRootSource* source;

    ForEachResult operator()(const AnimationRootData* arRootData) const;
};

// src: PC_PDB_2019 0x140f937c0 (the save lambda without the role; sibling 0x140f939d0 also saves it)
ForEachResult lambda_140f937c0::operator()(const AnimationRootData* arRootData) const {
    SubGraphData dataToSave;
    BSTSingletonSDMBase_pinstanceS_12->RetrieveSubGraphData(source->formID, arRootData->identifier, dataToSave);

    (*buffer)->SaveString(dataToSave.name.QString(), 0);

    uint32_t numAnimationPaths = dataToSave.otherPaths.size;
    (*buffer)->SaveData(&numAnimationPaths, sizeof(numAnimationPaths));

    BSTSmallArray<BSFixedString, 1>::iterator it = dataToSave.otherPaths.begin();
    BSTSmallArray<BSFixedString, 1>::iterator end = dataToSave.otherPaths.end();
    for (; it != end; ++it) {
        (*buffer)->SaveString(it->QString(), 0);
    }

    (*buffer)->SaveData(&dataToSave.unk6a, sizeof(dataToSave.unk6a));

    return kContinue;
}
}   // namespace ns_lambda_338fdea3_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f939d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_d31be99f_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool IsLocal() const { return (capacityAndFlags >> 31) != 0; }

    union {
        void* pData;
        uint8_t aLocal[N];
    };
};

template <class T, uint32_t N = 1>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T* GetBuffer() {
        return IsLocal() ? reinterpret_cast<T*>(aLocal) : static_cast<T*>(pData);
    }

    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : GetBuffer()); }
    iterator end() { return iterator(empty() ? 0 : GetBuffer() + size); }

    void Clear() {
        if (IsLocal() || pData) {
            T* buf = GetBuffer();
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                buf[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    ~BSTSmallArray() {
        Clear();
    }
};

struct SubgraphIdentifier {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

struct SubGraphData {
    SubGraphData();
    ~SubGraphData() {
    }

    uint64_t unk00;
    BSTSmallArray<uint64_t, 1> array0;
    BSTSmallArray<uint64_t, 1> array1;
    BSTSmallArray<BSFixedString, 1> otherPaths;
    uint32_t unk50;
    uint32_t unk54;
    BSFixedString name;
    uint64_t unk60;
    uint16_t unk68;
    uint8_t unk6a;
    uint8_t unk6b;
    uint32_t unk6c;
};

class BGSSaveGameBuffer {
protected:
    void ExpandBuffer(uint32_t newSize);

public:
    void SaveString(const char* str, uint32_t len);

    void SaveData(const void* src, uint32_t len) {
        if (len == 1) {
            uint8_t val = *static_cast<const uint8_t*>(src);
            uint32_t newSize = size + 1;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            data[size] = val;
            size = newSize;
        } else if (len == 4) {
            uint32_t val = *reinterpret_cast<const uint32_t*>(src);
            uint32_t newSize = size + 4;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            *reinterpret_cast<uint32_t*>(data + size) = val;
            size = newSize;
        } else {
            uint32_t newSize = size + len;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            memcpy_s(data + size, capacity - size, src, len);
            size = newSize;
        }
    }

    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(uint32_t id, const SubgraphIdentifier& identifier, SubGraphData& out) const;
};

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_12;

struct AnimationRootSource {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

struct AnimationRootData {
    uint64_t unk00;
    uint64_t unk08;
    SubgraphIdentifier identifier;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct lambda_d31be99fbe2e481d5d3d6764fbbcd177 {
    BGSSaveGameBuffer** buffer;
    AnimationRootSource* source;

    ForEachResult operator()(const AnimationRootData* arRootData) const;
};

// src: PC_PDB_2019 0x140f939d0
ForEachResult lambda_d31be99fbe2e481d5d3d6764fbbcd177::operator()(const AnimationRootData* arRootData) const {
    SubGraphData dataToSave;
    BSTSingletonSDMBase_pinstanceS_12->RetrieveSubGraphData(source->formID, arRootData->identifier, dataToSave);

    uint32_t role = dataToSave.unk50;
    (*buffer)->SaveData(&role, sizeof(role));
    (*buffer)->SaveString(dataToSave.name.QString(), 0);

    uint32_t numAnimationPaths = dataToSave.otherPaths.size;
    (*buffer)->SaveData(&numAnimationPaths, sizeof(numAnimationPaths));

    BSTSmallArray<BSFixedString, 1>::iterator it = dataToSave.otherPaths.begin();
    BSTSmallArray<BSFixedString, 1>::iterator end = dataToSave.otherPaths.end();
    for (; it != end; ++it) {
        (*buffer)->SaveString(it->QString(), 0);
    }

    (*buffer)->SaveData(&dataToSave.unk6a, sizeof(dataToSave.unk6a));

    return kContinue;
}
}   // namespace ns_lambda_d31be99f_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f95530
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTObjectArena_ForEach_lambda_338fdea3 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
  ~BSFixedString();
  const char *QString() const;
  const char *pData;
};

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  void *QBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }

  unsigned int uiAllocSize : 31;
  unsigned int uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;
};

template <class T> struct SmallArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  ~SmallArray() {
    if (QBuffer()) {
      DestructItems(size);
      Deallocate();
      size = 0;
    }
  }
  void DestructItems(unsigned int auiCount) {
    T *pItem = static_cast<T *>(QBuffer());
    for (unsigned int i = 0; i < auiCount; ++i, ++pItem)
      pItem->~T();
  }
  T *begin() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer());
    return pItem;
  }
  T *end() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer()) + size;
    return pItem;
  }
};

class BGSKeyword;

struct SubgraphIdentifier {
  unsigned __int64 ulIdentifier;
};

struct SubGraphData {
  SubGraphData();

  SubgraphIdentifier Identifier;
  SmallArray<const BGSKeyword *> ActorKeywordA, TargetKeywordA;
  SmallArray<BSFixedString> AnimationPathA;
  unsigned int eRole;
  BSFixedString GraphName;
  unsigned int uiRank, uiOrder;
  unsigned short OwnedRaceIndex;
  bool bFirst;
};

struct BGSAnimationSubGraphDataSingleton {
  bool RetrieveSubGraphData(unsigned int auiRaceFormID, const SubgraphIdentifier &arIdentifier,
                            SubGraphData &arSubgraphData) const;
};

extern BGSAnimationSubGraphDataSingleton *BSTSingletonSDMBase_pinstanceS_12;

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveString(const char *apString, unsigned int aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int auiFlags);
  template <class T> __forceinline void Write(T aValue) {
    unsigned int uiEnd = iBufferPosition + sizeof(T);
    if (uiEnd > iBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + iBufferPosition) = aValue;
    iBufferPosition = uiEnd;
  }
  template <class T> __forceinline void SaveData(const T *apData, unsigned int auiSize = sizeof(T), unsigned int auiFlags = 0) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), auiFlags);
  }

protected:
  void ExpandBuffer(unsigned int auiMinSize);

public:
  char *pBuffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

struct BGSBehaviorRootData {
  void *pad00[2];
  SubgraphIdentifier Identifier;
  void *pad18;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct SaveRootDataFunctor {
  BGSSaveGameBuffer *&pBuffer;
  const TESForm *pRace;

  __forceinline BSContainer::ForEachResult operator()(const BGSBehaviorRootData &arData) const {
    SubGraphData data;
    BSTSingletonSDMBase_pinstanceS_12->RetrieveSubGraphData(pRace->iFormID, arData.Identifier, data);
    pBuffer->SaveString(data.GraphName.QString(), 0);
    unsigned int uiCount = data.AnimationPathA.size;
    pBuffer->SaveData(&uiCount);
    for (BSFixedString &path : data.AnimationPathA)
      pBuffer->SaveString(path.QString(), 0);
    pBuffer->SaveData(&data.bFirst);
    return BSContainer::kContinue;
  }
};

struct BehaviorRootArena {
  struct Page {
    char buffer[sizeof(BGSBehaviorRootData) * 32];
    Page *pNext;
  };

  void *pScrapHeap;
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::ForEach<lambda_338fdea3...>, as a plain function.
// src: PC_PDB_2019 0x140f95530
BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_338fdea3(const BehaviorRootArena *self, const SaveRootDataFunctor &aFunctor) {
  BehaviorRootArena::Page *pPage = self->pHead;
  unsigned int uiRemaining = self->Size;
  char *pPos = self->pCurrHeadPos;
  char *pPageEnd = pPage->buffer + sizeof(pPage->buffer);
  while (uiRemaining) {
    --uiRemaining;
    if (aFunctor(*reinterpret_cast<BGSBehaviorRootData *>(pPos)) == BSContainer::kStop)
      return BSContainer::kStop;
    pPos += sizeof(BGSBehaviorRootData);
    if (pPos >= pPageEnd) {
      pPage = pPage->pNext;
      if (pPage) {
        pPos = pPage->buffer;
        pPageEnd = pPage->buffer + sizeof(pPage->buffer);
      }
    }
  }
  return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_338fdea3
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f958b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTObjectArena_ForEach_lambda_d31be99f {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
  ~BSFixedString();
  const char *QString() const;
  const char *pData;
};

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  void *QBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }

  unsigned int uiAllocSize : 31;
  unsigned int uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;
};

template <class T> struct SmallArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  ~SmallArray() {
    if (QBuffer()) {
      DestructItems(size);
      Deallocate();
      size = 0;
    }
  }
  void DestructItems(unsigned int auiCount) {
    T *pItem = static_cast<T *>(QBuffer());
    for (unsigned int i = 0; i < auiCount; ++i, ++pItem)
      pItem->~T();
  }
  T *begin() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer());
    return pItem;
  }
  T *end() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer()) + size;
    return pItem;
  }
};

class BGSKeyword;

struct SubgraphIdentifier {
  unsigned __int64 ulIdentifier;
};

struct SubGraphData {
  SubGraphData();

  SubgraphIdentifier Identifier;
  SmallArray<const BGSKeyword *> ActorKeywordA, TargetKeywordA;
  SmallArray<BSFixedString> AnimationPathA;
  unsigned int eRole;
  BSFixedString GraphName;
  unsigned int uiRank, uiOrder;
  unsigned short OwnedRaceIndex;
  bool bFirst;
};

struct BGSAnimationSubGraphDataSingleton {
  bool RetrieveSubGraphData(unsigned int auiRaceFormID, const SubgraphIdentifier &arIdentifier,
                            SubGraphData &arSubgraphData) const;
};

extern BGSAnimationSubGraphDataSingleton *BSTSingletonSDMBase_pinstanceS_12;

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveString(const char *apString, unsigned int aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int auiFlags);
  template <class T> __forceinline void Write(T aValue) {
    unsigned int uiEnd = iBufferPosition + sizeof(T);
    if (uiEnd > iBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + iBufferPosition) = aValue;
    iBufferPosition = uiEnd;
  }
  template <class T> __forceinline void SaveData(const T *apData, unsigned int auiSize = sizeof(T), unsigned int auiFlags = 0) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), auiFlags);
  }

protected:
  void ExpandBuffer(unsigned int auiMinSize);

public:
  char *pBuffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

struct BGSBehaviorRootData {
  void *pad00[2];
  SubgraphIdentifier Identifier;
  void *pad18;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct SaveRootDataFunctor {
  BGSSaveGameBuffer *&pBuffer;
  const TESForm *pRace;

  __forceinline BSContainer::ForEachResult operator()(const BGSBehaviorRootData &arData) const {
    SubGraphData data;
    BSTSingletonSDMBase_pinstanceS_12->RetrieveSubGraphData(pRace->iFormID, arData.Identifier, data);
    unsigned int eRole = data.eRole;
    pBuffer->SaveData(&eRole);
    pBuffer->SaveString(data.GraphName.QString(), 0);
    unsigned int uiCount = data.AnimationPathA.size;
    pBuffer->SaveData(&uiCount);
    for (BSFixedString &path : data.AnimationPathA)
      pBuffer->SaveString(path.QString(), 0);
    pBuffer->SaveData(&data.bFirst);
    return BSContainer::kContinue;
  }
};

struct BehaviorRootArena {
  struct Page {
    char buffer[sizeof(BGSBehaviorRootData) * 32];
    Page *pNext;
  };

  void *pScrapHeap;
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::ForEach<lambda_d31be99f...>, as a plain function.
// src: PC_PDB_2019 0x140f958b0
BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_d31be99f(const BehaviorRootArena *self, const SaveRootDataFunctor &aFunctor) {
  BehaviorRootArena::Page *pPage = self->pHead;
  unsigned int uiRemaining = self->Size;
  char *pPos = self->pCurrHeadPos;
  char *pPageEnd = pPage->buffer + sizeof(pPage->buffer);
  while (uiRemaining) {
    --uiRemaining;
    if (aFunctor(*reinterpret_cast<BGSBehaviorRootData *>(pPos)) == BSContainer::kStop)
      return BSContainer::kStop;
    pPos += sizeof(BGSBehaviorRootData);
    if (pPos >= pPageEnd) {
      pPage = pPage->pNext;
      if (pPage) {
        pPos = pPage->buffer;
        pPageEnd = pPage->buffer + sizeof(pPage->buffer);
      }
    }
  }
  return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_d31be99f
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
