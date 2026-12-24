// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400baf60
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExtraReflectedRefs_Copy {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

template <class T, class HandleType>
class BSPointerHandle {
public:
    uint32_t handle;
};

template <int N, int M>
class BSUntypedPointerHandle {};

class TESObjectREFR;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void SetCapacity(uint32_t auiCap)
    {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), auiCap, sizeof(T));
    }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->QBuffer()) + index) T(item);
        return index;
    }
};

class ExtraReflectedRefs : public BSExtraData {
public:
    void ClearReferenceData();
    void Copy(BSExtraData* apCopy);

    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> RefList;
};

// src: PC_PDB_2019 0x1400baf60
void ExtraReflectedRefs::Copy(BSExtraData* apCopy)
{
    AutoMemContext memContext(0x5e);
    if (cEtype != apCopy->cEtype)
        return;

    ClearReferenceData();
    ExtraReflectedRefs* pSrc = static_cast<ExtraReflectedRefs*>(apCopy);
    uint32_t uiNeeded = RefList.size + pSrc->RefList.size;
    uint32_t uiCap = RefList.QAllocSize();
    RefList.SetCapacity(uiCap > uiNeeded ? uiCap : uiNeeded);
    for (uint32_t i = 0; i < pSrc->RefList.size; ++i) {
        const ObjectRefHandle* pData = static_cast<const ObjectRefHandle*>(pSrc->RefList.QBuffer());
        RefList.Add(pData[i]);
    }
}
}   // namespace ns_ExtraReflectedRefs_Copy
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400bb460
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExtraReflectorRefs_Copy {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

template <class T, class HandleType>
class BSPointerHandle {
public:
    uint32_t handle;
};

template <int N, int M>
class BSUntypedPointerHandle {};

class TESObjectREFR;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void SetCapacity(uint32_t auiCap)
    {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), auiCap, sizeof(T));
    }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->QBuffer()) + index) T(item);
        return index;
    }
};

class ExtraReflectorRefs : public BSExtraData {
public:
    void ClearReferenceData();
    void Copy(BSExtraData* apCopy);

    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> RefList;
};

// src: PC_PDB_2019 0x1400bb460
void ExtraReflectorRefs::Copy(BSExtraData* apCopy)
{
    AutoMemContext memContext(0x5e);
    if (cEtype != apCopy->cEtype)
        return;

    ClearReferenceData();
    ExtraReflectorRefs* pSrc = static_cast<ExtraReflectorRefs*>(apCopy);
    uint32_t uiNeeded = RefList.size + pSrc->RefList.size;
    uint32_t uiCap = RefList.QAllocSize();
    RefList.SetCapacity(uiCap > uiNeeded ? uiCap : uiNeeded);
    for (uint32_t i = 0; i < pSrc->RefList.size; ++i) {
        const ObjectRefHandle* pData = static_cast<const ObjectRefHandle*>(pSrc->RefList.QBuffer());
        RefList.Add(pData[i]);
    }
}
}   // namespace ns_ExtraReflectorRefs_Copy
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
