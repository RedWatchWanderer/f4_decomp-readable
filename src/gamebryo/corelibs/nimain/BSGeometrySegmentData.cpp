// Functions of gamebryo/corelibs/nimain/BSGeometrySegmentData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <cstdint>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <float.h>
#include "NiObject.h"
#include <stddef.h>
#include <string.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NiBinaryStream.h"
#include "shared/RefCountedBlock.h"
#include "shared/VirtualObject.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSGeometrySegmentSharedData.h"
#include "types/ScrapHeap.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "layout/BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc.h"

// @f4 0x141b9a610  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1155
namespace ns_BSGeometrySegmentFlagData_EnableAll {
extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDefaultC[];
extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
extern "C" void BSFixedString_operator_assign(__int64, __int64);
extern "C" __declspec(noalias) void BSTScatterTableBase_ConditionalRemoveImpl_lambda_41e01226(__int64, __int64);
extern "C" __declspec(noalias) void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2(__int64, __int64);

static __forceinline void Help_1(__int64& v1019, __int64& v1003, __int64& v1020, __int64& v_lh0)
{
    v1019 = (__int64)(v1003 + (__int64)8);
    v1020 = (__int64)((__int64)&v_lh0);
}

void BSGeometrySegmentFlagData_EnableAll(__int64 self)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1019;

    __int64 v1022;
    __int64 v1023;
    __int64 v_lh0;
    v1002 = (__int64)((__int64)(*(__int64*)BSGeometrySegmentFlagData_SegmentBoneDisabledC));
    v1003 = (__int64)((__int64)(self));
    v1004 = (__int64)((__int64)(self) + (__int64)48);
    __int64 v1020;
    if ((__int64)*(__int64*)((char*)(v1004)) == v1002) {
        v1005 = (__int64)((__int64)BSGeometrySegmentFlagData_SegmentBoneDefaultC);
        BSFixedString_operator_assign((__int64)(v1004), (__int64)(v1005));
        Help_1(v1019, v1003, v1020, v_lh0);
        BSTScatterTableBase_ConditionalRemoveImpl_lambda_41e01226((__int64)(v1019), (__int64)(v1020));
        return;
    } else {
      v1022 = (__int64)(v1003 + (__int64)8);
      v1023 = (__int64)((__int64)&v_lh0);
      BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2((__int64)(v1022), (__int64)(v1023));
      return;
    }
}
}   // namespace ns_BSGeometrySegmentFlagData_EnableAll

// @f4 0x141b9a840  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1210
namespace ns_BSGeometrySegmentFlagData_GetAllSegmentsAreEnabled {
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }
    bool operator!=(const BSFixedString& arRHS) const { return pData != arRHS.pData; }
    const char* pData;
};
// A static BSFixedString (unnamed in the symbol map; the same one the segment functors compare against).
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;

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

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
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

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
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

public:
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

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// The GetAllSegmentsAreEnabled lambda (captures the result by reference): stop at the first disabled segment.
struct FindDisabledSegmentFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, const BSFixedString& arName) const
    {
        if (arName == BSGeometrySegmentFlagData_SegmentBoneDisabledC)
            rbResult = false;
        return rbResult ? BSContainer::kContinue : BSContainer::kStop;
    }
    bool& rbResult;
};

class BSGeometrySegmentFlagData
{
public:
    bool GetAllSegmentsAreEnabled() const;

    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> SegmentDeltas;
    BSFixedString BaseBoneName;
};

// src: PC_PDB_2019 0x141b9a840
bool BSGeometrySegmentFlagData::GetAllSegmentsAreEnabled() const
{
    bool bResult = BaseBoneName != BSGeometrySegmentFlagData_SegmentBoneDisabledC;
    if (bResult)
    {
        FindDisabledSegmentFunctor kFunctor = {bResult};
        SegmentDeltas.ForEachImpl(kFunctor);
    }
    return bResult;
}
}   // namespace ns_BSGeometrySegmentFlagData_GetAllSegmentsAreEnabled

// @f4 0x141b9a900  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1228
namespace ns_BSGeometrySegmentFlagData_ApplyTo {

class BSGeometrySegmentData {
public:
    struct Segment {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiChildCount;
        unsigned char ucDisabledCount;
    };
    char niObjectStorage[16];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    struct DrawData;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws, uiNumSegments, uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives, uiSegToZeroMap;
    bool bSegmentsChanged, bIgnoreSegments;

    void UpdateDrawData();
};

struct SegmentDeltaMap {
    char prefix[8];
    char table[40];
};

class BSGeometrySegmentFlagData {
public:
    SegmentDeltaMap SegmentDeltas;
    BSFixedString BaseBoneName;
    void ApplyTo(BSGeometrySegmentData& arData) const;
};

struct SegmentVisitor { BSGeometrySegmentData& data; };
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e(const void*, const SegmentVisitor&);
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_19397571(const void*, const SegmentVisitor&);
extern "C" BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;

// src: PC_PDB_2019 0x141b9a900
void BSGeometrySegmentFlagData::ApplyTo(BSGeometrySegmentData& arData) const
{
    if (BaseBoneName.pData != BSGeometrySegmentFlagData_SegmentBoneDisabledC.pData) {
        for (unsigned i = 0; i < arData.uiTotalNumSegments; ++i) {
            BSGeometrySegmentData::Segment& s = arData.pSegments[i];
            if (s.ucDisabledCount >= 1) {
                s.ucDisabledCount = 0;
                arData.bSegmentsChanged = true;
            }
        }
        SegmentVisitor visitor = { arData };
        BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e(SegmentDeltas.table, visitor);
    } else {
        for (unsigned i = 0; i < arData.uiTotalNumSegments; ++i) {
            BSGeometrySegmentData::Segment& s = arData.pSegments[i];
            const unsigned char previousCount = s.ucDisabledCount;
            if (previousCount == 0) {
                const unsigned char nextCount = s.ucDisabledCount + 1;
                s.ucDisabledCount = nextCount;
                if (s.ucDisabledCount > 0)
                    arData.bSegmentsChanged = true;

            }
        }
        SegmentVisitor visitor = { arData };
        BSTScatterTableBase_ForEachImpl_lambda_19397571(SegmentDeltas.table, visitor);
    }
    arData.UpdateDrawData();
}
}   // namespace ns_BSGeometrySegmentFlagData_ApplyTo

// @f4 0x141b9a9c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1262
namespace ns_BSGeometrySegmentFlagData_operator_assign {
void BSFixedString_operator_assign(unsigned __int64, unsigned __int64);
void BSTHashMapBase_CopyTo_uint_BSFixedString(unsigned __int64, unsigned __int64);

unsigned __int64 BSGeometrySegmentFlagData_operator_assign(unsigned __int64 auiArg0, unsigned __int64 arOther)
{
	BSFixedString_operator_assign(auiArg0 + 0x30, arOther + 0x30);
	BSTHashMapBase_CopyTo_uint_BSFixedString(arOther, auiArg0);
	return auiArg0;
}
}   // namespace ns_BSGeometrySegmentFlagData_operator_assign

// @f4 0x141b9bbb0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:21
namespace ns_BSGeometrySegmentData_CreateClone {
extern "C" {
void MemoryManager_UpdateInitState(void* a, void* b);
void* MemoryManager_Allocate(void* pool, uint32_t size, uint32_t arg3, uint32_t arg4);
void NiObject_ctor(void* obj);
void BSGeometrySegmentData_Init(void* obj, uint32_t a, uint32_t b);
void NiObject_CopyMembers(void* self, void* obj, void* arg);
void BSGeometrySegmentData_CopyFrom(void* obj, void* self);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char BSGeometrySegmentData_vftable;
__declspec(thread) extern int etMemContextS;
}

class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData {
    void* vptr;
    char pad08[8];
    BSGeometrySegmentSharedData* spSharedData_pPtr;
    void* pSegments;
    void* pSegmentDrawData;
    char pad28[0x10];
    uint32_t uiSegToZeroMap;
};

// Saves the thread-local state slot on entry and restores it on exit.
struct StateGuard {
    int saved;
    StateGuard() : saved(etMemContextS) { etMemContextS = 0x3b; }
    ~StateGuard() { etMemContextS = saved; }
};

void* BSGeometrySegmentData_CreateClone(BSGeometrySegmentData* self, void* kCloning)
{
    StateGuard guard;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSGeometrySegmentData* pkObject =
        (BSGeometrySegmentData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, 0);
    if (pkObject) {
        NiObject_ctor(pkObject);
        pkObject->vptr = &BSGeometrySegmentData_vftable;
        memset(&pkObject->spSharedData_pPtr, 0, sizeof(pkObject->spSharedData_pPtr));
        pkObject->pSegments = nullptr;
        pkObject->pSegmentDrawData = nullptr;
        pkObject->uiSegToZeroMap = 0;
        BSGeometrySegmentData_Init(pkObject, 0, 0);
    } else {
        pkObject = nullptr;
    }

    NiObject_CopyMembers(self, pkObject, kCloning);
    BSGeometrySegmentData_CopyFrom(pkObject, self);
    return pkObject;
}
}   // namespace ns_BSGeometrySegmentData_CreateClone

// @f4 0x141b9bcb0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:758
namespace ns_BSGeometrySegmentData_CopyMembers {
void NiObject_CopyMembers(void*, void*);
void BSGeometrySegmentData_CopyFrom(void*, void*);

void BSGeometrySegmentData_CopyMembers(void* apArg1, void* pkDest)
{
    NiObject_CopyMembers(apArg1, pkDest);
    BSGeometrySegmentData_CopyFrom(pkDest, apArg1);
}
}   // namespace ns_BSGeometrySegmentData_CopyMembers

// @f4 0x141b9c240  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:587
void NiObject_LinkObject();

void BSGeometrySegmentData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141b9c250  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:597
void NiObject_RegisterStreamables();

void BSGeometrySegmentData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141b9c260  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:604
namespace ns_BSGeometrySegmentData_SaveBinary {
// BSGeometrySegmentData_SaveBinary: 357 bytes, BSGeometrySegmentData, virtual function slot 30.
// Real name (PC_PDB_2019): BSGeometrySegmentData::SaveBinary
// src: PC_PDB_2019 0x141b9c260

class NiStream;

// The byte sink a NiStream writes through. The game calls its Write virtual at
// vtable offset 0x30 and accumulates the returned byte count in a 64-bit field
// at +0x8.
struct NiBinaryStream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual uint64_t DoWrite(const void* pvData, uint32_t uiSize);  // +0x30

    uint64_t m_uiAbsoluteCurrentPos;  // +0x8
    uint64_t Write(const void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoWrite(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

class NiStream {
public:
    uint8_t m_unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;  // +0x3a0
};

// One saved segment. The runtime size of the array elements is 0x14.
struct Segment {
    uint32_t uiStartIndex;     // +0x00
    uint32_t uiNumPrimitives;  // +0x04
    uint32_t uiParentArrayIndex;    // +0x08
    uint32_t uiChildCount;    // +0x0c
    uint32_t m_uiUnk10;          // +0x10
};

struct BSGeometrySegmentSharedData;

class NiObject {
public:
    virtual void SaveBinary(NiStream& kStream);
};

class BSGeometrySegmentData : public NiObject {
public:
    virtual void SaveBinary(NiStream& kStream);

private:
    void RemoveEmptySubSegments();

    uint8_t m_unknown008[8];                      // +0x08
    BSGeometrySegmentSharedData* spSharedData;      // +0x10
    Segment* pSegments;              // +0x18
    uint8_t m_unknown020[0x0c];                   // +0x20
    uint32_t uiNumSegments;                           // +0x2c
    uint32_t uiTotalNumSegments;                    // +0x30
    uint32_t uiTotalNumPrimitives;                           // +0x34
};

struct BSGeometrySegmentSharedData {
    void SaveBinary(NiStream& kStream);
};

void BSGeometrySegmentData::SaveBinary(NiStream& kStream) {
    RemoveEmptySubSegments();
    NiObject::SaveBinary(kStream);

    {
        NiBinaryStream* pWriter = kStream.m_pkOstr;
        pWriter->Write(&uiTotalNumPrimitives, 4);
    }
    {
        NiBinaryStream* pWriter = kStream.m_pkOstr;
        pWriter->Write(&uiNumSegments, 4);
    }
    {
        NiBinaryStream* pWriter = kStream.m_pkOstr;
        pWriter->Write(&uiTotalNumSegments, 4);
    }

    for (uint32_t uiarrayIndex = 0; uiarrayIndex < uiTotalNumSegments; ++uiarrayIndex) {
        Segment* rsegment = &pSegments[uiarrayIndex];
        {
            NiBinaryStream* pWriter = kStream.m_pkOstr;
            pWriter->Write(&rsegment->uiStartIndex, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkOstr;
            pWriter->Write(&rsegment->uiNumPrimitives, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkOstr;
            pWriter->Write(&rsegment->uiParentArrayIndex, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkOstr;
            pWriter->Write(&rsegment->uiChildCount, 4);
        }
    }

    if (spSharedData)
        spSharedData->SaveBinary(kStream);
}
}   // namespace ns_BSGeometrySegmentData_SaveBinary

// @f4 0x141b9c3d0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:686
void NiObject_IsEqual();

void BSGeometrySegmentData_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}

// @f4 0x141b9c4b0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:55
namespace ns_BSGeometrySegmentData_ctor {
// BSGeometrySegmentData vtable.  src: RTTI (??_7BSGeometrySegmentData@@6B@)
extern "C" char BSGeometrySegmentData_vftable[];

// The base constructor.  src: traced callee
extern "C" void NiObject_ctor(void* p);

// The segment initialiser.  src: traced callee
extern "C" void BSGeometrySegmentData_Init(void* p, int a2, int a3);

// The geometry segment data.  src: RTTI (BSGeometrySegmentData)
struct BSGeometrySegmentData {
    void* m_pVTable;       // +0x00
    uint8_t m_pad008[8];
    uint64_t spSharedData;   // +0x10
    uint64_t pSegments;   // +0x18
    uint64_t pSegmentDrawData;   // +0x20
    uint8_t m_pad028[0x10];
    uint32_t uiSegToZeroMap;   // +0x38
};

// Constructs the geometry segment data.  src: RTTI (BSGeometrySegmentData)
BSGeometrySegmentData* BSGeometrySegmentData_ctor(BSGeometrySegmentData* self)
{
    NiObject_ctor(self);
    self->m_pVTable = BSGeometrySegmentData_vftable;

    uint64_t* pField10 = &self->spSharedData;
    *pField10 = 0;
    self->pSegments = 0;
    self->pSegmentDrawData = 0;
    self->uiSegToZeroMap = 0;

    BSGeometrySegmentData_Init(self, 0, 0);
    return self;
}
}   // namespace ns_BSGeometrySegmentData_ctor

// @f4 0x141b9c500  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:35
namespace ns_BSGeometrySegmentData_ctor_BSTSmartPointer {
struct BSTSmartPointer_BSGeometrySegmentSharedData { BSGeometrySegmentSharedData* pPtr; };   // the members used here

extern "C" void NiObject_ctor(void* self);
extern "C" void BSGeometrySegmentData_Init(void* self, uint32_t a, uint32_t b);
extern "C" void BSGeometrySegmentSharedData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSGeometrySegmentData_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long uiRefCount;
};

class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData {
    void* vftable;
    uint8_t unk08[8];
    void* spSharedData;
    void* pSegments;
    void* pSegmentDrawData;
    uint8_t unk28[0x10];
    uint32_t uiSegToZeroMap;
};

extern "C" BSGeometrySegmentData* BSGeometrySegmentData_ctor_BSTSmartPointer(BSGeometrySegmentData* self, uint32_t auiNumSegments, uint32_t auiTotalPrimitives, BSTSmartPointer_BSGeometrySegmentSharedData* aspSharedData)
{
    NiObject_ctor(self);
    self->vftable = &BSGeometrySegmentData_vftable;
    void* p = aspSharedData->pPtr;
    self->spSharedData = p;
    RefCounted* q = reinterpret_cast<RefCounted*>(aspSharedData->pPtr);
    if (q != nullptr) {
        _InterlockedIncrement(&q->uiRefCount);
    }
    self->pSegments = nullptr;
    self->pSegmentDrawData = nullptr;
    self->uiSegToZeroMap = 0;
    BSGeometrySegmentData_Init(self, auiNumSegments, auiTotalPrimitives);
    RefCounted* r = reinterpret_cast<RefCounted*>(aspSharedData->pPtr);
    if (r != nullptr) {
        if (_InterlockedDecrement(&r->uiRefCount) == 0) {
            BSGeometrySegmentSharedData_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, r, false);
        }
    }
    return self;
}
}   // namespace ns_BSGeometrySegmentData_ctor_BSTSmartPointer

// @f4 0x141b9c5c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:46
namespace ns_BSGeometrySegmentData_ctor_uint {
extern "C" {
void NiObject_ctor(void* obj);
void BSGeometrySegmentData_Init(void* obj, uint32_t a, uint32_t b);
extern char BSGeometrySegmentData_vftable;
}

class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData {
    void* vptr;
    char pad08[8];
    BSGeometrySegmentSharedData* spSharedData_pPtr;
    void* pSegments;
    void* pSegmentDrawData;
    char pad28[0x10];
    uint32_t uiSegToZeroMap;
};

// Constructs a geometry segment record and registers it with the segment table.
BSGeometrySegmentData* BSGeometrySegmentData_ctor_uint(BSGeometrySegmentData* self, uint32_t auiNumSegments, uint32_t auiTotalPrimitives)
{
    NiObject_ctor(self);
    self->vptr = &BSGeometrySegmentData_vftable;
    memset(&self->spSharedData_pPtr, 0, sizeof(self->spSharedData_pPtr));
    self->pSegments = nullptr;
    self->pSegmentDrawData = nullptr;
    self->uiSegToZeroMap = 0;
    BSGeometrySegmentData_Init(self, auiNumSegments, auiTotalPrimitives);
    return self;
}
}   // namespace ns_BSGeometrySegmentData_ctor_uint

// @f4 0x141b9c620  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:144
namespace ns_BSGeometrySegmentData_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

void MemoryManager_UpdateInitState(void* manager, int* state);

inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

struct BSGeometrySegmentSharedData
{
    volatile long uiRefCount;
};

void BSGeometrySegmentSharedData_dtor(BSGeometrySegmentSharedData* shared) throw();

// src: RTTI (vtable ??_7BSGeometrySegmentData@@6B@)
class BSGeometrySegmentData : public NiRefObject
{
public:
    virtual ~BSGeometrySegmentData() throw();

    BSGeometrySegmentSharedData* spSharedData;   // 0x10
    void* pSegments;              // 0x18
    void* pSegmentDrawData;              // 0x20
};

BSGeometrySegmentData::~BSGeometrySegmentData() throw()
{
    Free(pSegments);
    Free(pSegmentDrawData);
    BSGeometrySegmentSharedData* p = spSharedData;
    if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
    {
        BSGeometrySegmentSharedData_dtor(p);
        Free(p);
    }
}
}   // namespace ns_BSGeometrySegmentData_dtor

// @f4 0x141b9c710  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:114
namespace ns_BSGeometrySegmentData_CopyFrom {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
struct SegmentAllocation {
  static void *operator new[](size_t size) { return GetMemoryManager().Allocate(size,0,false); }
  static void operator delete[](void *ptr) { GetMemoryManager().Deallocate(ptr,false); }
};
struct BSGeometrySegmentSharedData;
extern void *BSTSmartPointer_operator_assign_BSGeometrySegmentData(void *self, const void *aRhs);
class BSGeometrySegmentData {
  struct Segment : SegmentAllocation {
    unsigned uiStartIndex, uiNumPrimitives, uiParentArrayIndex, uiChildCount;
    bool ucDisabledCount;
    Segment() : uiStartIndex(0), uiNumPrimitives(0), uiParentArrayIndex(~0u), uiChildCount(0), ucDisabledCount(false) {}
  };
  struct DrawData : SegmentAllocation { unsigned uiStartIndex, uiNumPrimitives; };
  char niObject[16];
  BSGeometrySegmentSharedData *spSharedData;
  Segment *pSegments;
  DrawData *pSegmentDrawData;
  unsigned uiNumDraws,uiNumSegments,uiTotalNumSegments,uiTotalNumPrimitives,uiSegToZeroMap;
  bool bSegmentsChanged,bIgnoreSegments;
public:
  void CopyFrom(const BSGeometrySegmentData &arOther);
};
// src: PC_PDB_2019 0x141b9c710
void BSGeometrySegmentData::CopyFrom(const BSGeometrySegmentData &arOther) {
  BSTSmartPointer_operator_assign_BSGeometrySegmentData(&spSharedData,&arOther.spSharedData);
  if (arOther.uiTotalNumSegments != uiTotalNumSegments || arOther.uiNumSegments != uiNumSegments) {
    delete[] pSegments;
    delete[] pSegmentDrawData;
    pSegments=0;
    pSegmentDrawData=0;
    uiNumSegments=arOther.uiNumSegments;
    uiTotalNumSegments=arOther.uiTotalNumSegments;
    if (uiTotalNumSegments) {
      pSegments=new Segment[uiTotalNumSegments];
      pSegmentDrawData=new DrawData[uiTotalNumSegments];
    }
  }
  for (unsigned uiarrayIndex=0;uiarrayIndex<uiTotalNumSegments;++uiarrayIndex)
    pSegments[uiarrayIndex]=arOther.pSegments[uiarrayIndex];
  uiTotalNumPrimitives=arOther.uiTotalNumPrimitives;
  bIgnoreSegments=arOther.bIgnoreSegments;
  memset(pSegmentDrawData,0,sizeof(DrawData)*uiTotalNumSegments);
  uiNumDraws=0;
  bSegmentsChanged=true;
}
}   // namespace ns_BSGeometrySegmentData_CopyFrom

// @f4 0x141b9c940  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:872
namespace ns_BSGeometrySegmentData_AdjustSegmentData {
struct Segment {
    unsigned uiStartIndex, uiNumPrimitives, uiParentArrayIndex, uiChildCount, flags;
    void clear() {
        uiStartIndex = 0;
        uiNumPrimitives = 0;
    }
};

struct BSGeometrySegmentSharedData {
    void *metadata[3];
    unsigned *pSegmentStarts;
};

struct BSGeometrySegmentData {
    void *vtable;
    unsigned m_uiRefCount;
    BSGeometrySegmentSharedData *spSharedData;
    Segment *pSegments;
    void *pSegmentDrawData;
    unsigned uiNumDraws, uiNumSegments, uiTotalNumSegments, uiTotalNumPrimitives, uiSegToZeroMap;
    bool bSegmentsChanged;

    unsigned locate(unsigned segment, unsigned child = 0xff) const {
        segment = segment == uiSegToZeroMap ? 0u : segment;
        unsigned index = ~0u;
        if (segment < uiNumSegments) {
            if (spSharedData) {
                unsigned first = spSharedData->pSegmentStarts[segment];
                if (child == 0xff)
                    index = first;
                else if (pSegments[first].uiChildCount > child)
                    index = (1 + child) + first;
            } else if (child == 0xff)
                index = segment;
        }
        return index;
    }
    void AdjustSegmentData(unsigned segment, unsigned child, unsigned triangles, bool reset);
};

void BSGeometrySegmentData::AdjustSegmentData(unsigned auiSegmentIndex, unsigned auiSubSegmentIndex, unsigned auiNumPrimitives,
                                          bool abDisableAllOtherSegments) {
    bool bisChildSegment = auiSubSegmentIndex != 0xff;
    unsigned selected = locate(auiSegmentIndex, auiSubSegmentIndex);
    Segment &entry = pSegments[selected];
    unsigned parent = entry.uiParentArrayIndex;
    if (abDisableAllOtherSegments) {
        entry.uiStartIndex = 0;
        for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
            Segment &part = pSegments[i];
            if (i == selected || i == parent) {
                part.uiStartIndex = 0;
                part.uiNumPrimitives = auiNumPrimitives;
            } else
                part.clear();
        }
        if (entry.uiChildCount > 0)
            pSegments[locate(auiSegmentIndex) + 1].uiNumPrimitives = auiNumPrimitives;
    } else {
        unsigned delta = auiNumPrimitives - entry.uiNumPrimitives;
        entry.uiNumPrimitives = auiNumPrimitives;
        unsigned indices = 3 * delta;
        if (parent != ~0u) {
            Segment &owner = pSegments[parent];
            owner.uiNumPrimitives += delta;
            unsigned uiendArrayIndex = parent + 1 + owner.uiChildCount;
            for (unsigned i = selected + 1; i < uiendArrayIndex; ++i)
                pSegments[i].clear();
        }
        if (entry.uiChildCount) {
            unsigned uitargetEndPrimitive = entry.uiStartIndex / 3 + auiNumPrimitives;
            unsigned uistartArrayIndex = selected + 1;
            unsigned end = uistartArrayIndex + entry.uiChildCount;
            for (unsigned i = uistartArrayIndex; i < end; ++i) {
                Segment &part = pSegments[i];
                unsigned first = part.uiStartIndex / 3;
                unsigned stop = first + part.uiNumPrimitives;
                if (first >= uitargetEndPrimitive)
                    part.clear();
                else if (stop > uitargetEndPrimitive)
                    part.uiNumPrimitives = uitargetEndPrimitive - first;
            }
        }
        if (bisChildSegment || auiSegmentIndex < uiNumSegments - 1) {
            unsigned next = bisChildSegment ? selected + 1 : locate(auiSegmentIndex + 1);
            for (unsigned i = next; i < uiTotalNumSegments; ++i)
                pSegments[i].uiStartIndex += indices;
        }
    }
    bSegmentsChanged = true;
}
}   // namespace ns_BSGeometrySegmentData_AdjustSegmentData

// @f4 0x141b9cba0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:693
namespace ns_BSGeometrySegmentData_IsValid {
// Checks that the segment tree of a geometry is consistent: every parent and child index is in range, children
// follow their parent and fit inside it, and the shared sub-index table names only top-level segments.

// One segment of a geometry's index buffer.  src: reasoned name
struct Segment {
    uint32_t uiStartIndex;     // src: reasoned name
    uint32_t uiNumPrimitives;  // src: reasoned name
    uint32_t uiParentArrayIndex;    // src: reasoned name
    uint32_t uiChildCount;    // src: reasoned name
    uint32_t unk10;
};

// The per-geometry table of top-level segments.  src: reasoned name
struct BSGeometrySegmentSharedData {
    uint64_t unk00;
    uint64_t SSFFileName_pData;
    uint32_t uiNumSegments;  // src: reasoned name
    uint32_t uiTotalNumSegments;          // src: reasoned name
    uint32_t* pSegmentStarts;    // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class BSGeometrySegmentData {
public:
    enum {
        kNoParent = 0xFFFFFFFF  // src: reasoned name
    };

    bool IsValid() const;

    uint64_t unk00;
    uint64_t unk08;
    BSGeometrySegmentSharedData* spSharedData;  // src: reasoned name
    Segment* pSegments;              // src: reasoned name
    uint64_t pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;  // src: reasoned name
    uint32_t uiTotalNumSegments;          // src: reasoned name
};

// src: PC_PDB_2019 0x141b9cba0
bool BSGeometrySegmentData::IsValid() const
{
    if (uiNumSegments > uiTotalNumSegments) {
        return false;
    }
    if (uiNumSegments < uiTotalNumSegments && !spSharedData) {
        return false;
    }
    for (uint32_t uiarrayIndex = 0; uiarrayIndex < uiTotalNumSegments; ++uiarrayIndex) {
        const Segment& segment = pSegments[uiarrayIndex];
        if (segment.uiParentArrayIndex != kNoParent) {
            if (segment.uiParentArrayIndex >= uiTotalNumSegments || segment.uiChildCount != 0) {
                return false;
            }
        }
        if (segment.uiChildCount >= uiTotalNumSegments) {
            return false;
        }
        if (segment.uiParentArrayIndex != kNoParent) {
            const Segment& parent = pSegments[segment.uiParentArrayIndex];
            if (parent.uiNumPrimitives < segment.uiNumPrimitives) {
                return false;
            }
            if (segment.uiNumPrimitives != 0 && parent.uiStartIndex > segment.uiStartIndex) {
                return false;
            }
        }
        uint32_t firstChild = uiarrayIndex + 1;
        if (segment.uiChildCount != 0) {
            for (uint32_t child = firstChild; child < firstChild + segment.uiChildCount; ++child) {
                if (child >= uiTotalNumSegments || pSegments[child].uiParentArrayIndex != uiarrayIndex) {
                    return false;
                }
            }
        }
        if (spSharedData) {
            if (spSharedData->uiNumSegments != uiNumSegments || spSharedData->uiTotalNumSegments != uiTotalNumSegments) {
                return false;
            }
            for (uint32_t j = 0; j < uiNumSegments; ++j) {
                uint32_t index = spSharedData->pSegmentStarts[j];
                if (index >= uiTotalNumSegments || pSegments[index].uiParentArrayIndex != kNoParent) {
                    return false;
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSGeometrySegmentData_IsValid

// @f4 0x141b9cd00  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:151
struct BSGeometrySegmentData_EnableAllSegments_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spSharedData;
    uint64_t pSegments;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint32_t uiTotalNumSegments;
    uint32_t uiTotalNumPrimitives;
    uint32_t uiSegToZeroMap;
    uint8_t bSegmentsChanged;
};

extern "C" void BSGeometrySegmentData_EnableAllSegments(BSGeometrySegmentData_EnableAllSegments_Struct* self)
{
    uint32_t uiarrayIndex = 0;
    if (self->uiTotalNumSegments > 0) {
        do {
            uint8_t* entry = reinterpret_cast<uint8_t*>(self->pSegments) + static_cast<uint64_t>(uiarrayIndex) * 0x14;
            if (entry[0x10] >= 1) {
                entry[0x10] = 0;
                self->bSegmentsChanged = 1;
            }
            ++uiarrayIndex;
        } while (uiarrayIndex < self->uiTotalNumSegments);
    }
}

// @f4 0x141b9cd40  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:164

class BSGeometrySegmentData : public NiObject {
public:
    struct Segment {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiChildCount;
        unsigned char ucDisabledCount;
    };
    struct DrawData;

    void DisableAllSegments();
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

// src: PC_PDB_2019 0x141b9cd40
void BSGeometrySegmentData::DisableAllSegments()
{
    for (unsigned int uiarrayIndex = 0; uiarrayIndex < uiTotalNumSegments; ++uiarrayIndex) {
        unsigned char& count = pSegments[uiarrayIndex].ucDisabledCount;
        const unsigned char previous = count;
        if (count == 0) {
            ++count;
            if (previous == 0 && count > previous)
                bSegmentsChanged = true;
        }
    }
}

// @f4 0x141b9cd80  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1720
namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBone {
// One hashed name entry in the index table.  src: reasoned name
struct PerSegmentSharedData {
    char pad00[4];
    uint32_t uiBoneID;      // +0x04
    char pad08[0x20];
};

// The per-object index: a name-to-slot map and the entries it names.
// src: reasoned name
struct BSGeometrySegmentSharedData {
    char pad00[0x18];
    uint32_t* pSegmentStarts;       // +0x18
    PerSegmentSharedData* pPerSegmentSharedData;    // +0x20
};

// One object's range of entries: the count sits at 0xC of a 0x14-byte record.
// src: reasoned name
struct Segment {
    char pad00[0xC];
    uint32_t uiChildCount;        // +0x0C
    uint32_t extra;        // +0x10
};

// The stream object this lookup runs on.  src: reasoned name
struct BSGeometrySegmentData {
    char pad00[0x10];
    BSGeometrySegmentSharedData* spSharedData;      // +0x10
    Segment* pSegments;    // +0x18
    char pad20[0xC];
    uint32_t uiNumSegments;   // +0x2C
    char pad30[8];
    uint32_t uiSegToZeroMap;  // +0x38
    void GetSubSegmentIndicesForBone(uint32_t index, void* argument, void* context);
};

// Returns the name carried by the argument.  src: reasoned name
extern "C" const void* BSFixedString_QString(void* argument);

// Hashes the name into the caller's word.  src: reasoned name
extern "C" uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const void* name, int mode, int seed);

// Allocates the record that receives a matched slot.  src: reasoned name
extern "C" uint32_t* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(void* context);

// Looks the argument's name up among the object's entries, from the object's
// starting slot to the end of its range, and records the relative slot in a
// freshly allocated record.  src: reasoned name
void BSGeometrySegmentData::GetSubSegmentIndicesForBone(uint32_t index, void* arBoneName, void* arOutSubSegmentIndices)
{
    const void* name = BSFixedString_QString(arBoneName);
    uint32_t uitargetBoneID;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&uitargetBoneID, name, BSCRC32::FORCE_CASE_LOWER, 0);

    if (index == uiSegToZeroMap)
        index = 0;

    uint32_t slot = 0xFFFFFFFF;
    if (index < uiNumSegments)
        slot = spSharedData ? spSharedData->pSegmentStarts[index] : index;

    uint32_t uistartChildArrayIndex = slot + 1;
    uint32_t uiendChildArrayIndex = pSegments[slot].uiChildCount + uistartChildArrayIndex;

    for (uint32_t uichildArrayIndex = uistartChildArrayIndex; uichildArrayIndex < uiendChildArrayIndex; ++uichildArrayIndex)
    {
        if (spSharedData->pPerSegmentSharedData[uichildArrayIndex].uiBoneID == uitargetBoneID)
        {
            uint32_t* found = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(arOutSubSegmentIndices);
            if (found)
                *found = uichildArrayIndex - uistartChildArrayIndex;
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBone

// @f4 0x141b9ce60  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1743
namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBoneName {
struct BSFixedString {
  const char *pData;
};
struct SegmentNames {};
const char *BSGeometrySegmentFlagData_GetSegmentBoneName(SegmentNames *, unsigned);
void BSFixedString_ctor_char(BSFixedString *, const char *);
void BSFixedString_dtor(BSFixedString *);
extern const char *BSGeometrySegmentFlagData_SegmentBoneDefaultC;
struct BSGeometrySegmentSharedData {
  char geometry[0x18];
  unsigned *pSegmentStarts;
  void *pPerSegmentSharedData;
  SegmentNames names;
};
struct Segment {
  unsigned uiStartIndex, uiNumPrimitives, uiParentArrayIndex, uiChildCount, bone;
};
struct BSGeometrySegmentData {
  char header[0x10];
  BSGeometrySegmentSharedData *spSharedData;
  Segment *pSegments;
  char meshState[0xc];
  unsigned uiNumSegments;
  char indexState[8];
  unsigned uiSegToZeroMap;
};
void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);
struct BSTObjectArena_Page {
  unsigned cBuffer[32];
  BSTObjectArena_Page *pNext;
};
struct IndexIter {
  unsigned *position;
  BSTObjectArena_Page *block;
  IndexIter(unsigned *p, BSTObjectArena_Page *b) : position(p), block(b) {}
  IndexIter(const IndexIter &rhs) : position(rhs.position), block(rhs.block) {}
  void next() {
    ++position;
    if (position >= block->cBuffer + 32) {
      block = block->pNext;
      if (block)
        position = block->cBuffer;
    }
  }
};
struct BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32 {
  ScrapHeap *pScrapHeap;
  BSTObjectArena_Page *pHead, **ppTail, *pCurr, *pAvail;
  unsigned *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;
  IndexIter end() const {
    unsigned *p = pCurrAddPos;
    if (pCurr && p >= pCurr->cBuffer + 32 && pCurr->pNext)
      p = pCurr->pNext->cBuffer;
    return IndexIter(p, 0);
  }
  IndexIter begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : IndexIter(pHead ? pCurrHeadPos : 0, pHead);
  }
};
// src: REASONED, segment-name lookup and unique index collection.
void CollectMatchingSubsegments(BSGeometrySegmentData *geometry, unsigned aSegmentIndex,
                                const BSFixedString &arBoneName, BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32 *arOutSubSegmentIndices,
                                bool aAllowDefaultBipedPart) {
  unsigned index = aSegmentIndex == geometry->uiSegToZeroMap ? 0 : aSegmentIndex;
  unsigned mapped = ~0u;
  if (index < geometry->uiNumSegments)
    mapped = geometry->spSharedData ? geometry->spSharedData->pSegmentStarts[index] : index;
  unsigned subsegCount = geometry->pSegments[mapped].uiChildCount;
  for (unsigned i = 0; i < subsegCount; ++i) {
    BSFixedString boneName;
    BSFixedString_ctor_char(&boneName,
                  BSGeometrySegmentFlagData_GetSegmentBoneName(&geometry->spSharedData->names,
                                ((aSegmentIndex & 255) << 16) | ((i & 255) << 8)));
    if (boneName.pData == arBoneName.pData ||
        (aAllowDefaultBipedPart && boneName.pData == BSGeometrySegmentFlagData_SegmentBoneDefaultC)) {
      IndexIter it = arOutSubSegmentIndices->begin();
      IndexIter end = arOutSubSegmentIndices->end();
      bool found = false;
      for (; it.position != end.position; it.next())
        if (*it.position == i) {
          found = true;
          break;
        }
      if (!found) {
        if (!arOutSubSegmentIndices->pCurr || arOutSubSegmentIndices->pCurrAddPos == arOutSubSegmentIndices->pCurr->cBuffer + 32) {
          BSTObjectArena_Page *block = arOutSubSegmentIndices->pAvail;
          if (block)
            arOutSubSegmentIndices->pAvail = block->pNext;
          else
            block = static_cast<BSTObjectArena_Page *>(
                ScrapHeap_Allocate(arOutSubSegmentIndices->pScrapHeap, sizeof(BSTObjectArena_Page), 16));
          if (block) {
            block->pNext = 0;
            *arOutSubSegmentIndices->ppTail = block;
            arOutSubSegmentIndices->ppTail = &block->pNext;
          } else
            block = 0;
          arOutSubSegmentIndices->pCurr = block;
          arOutSubSegmentIndices->pCurrAddPos = reinterpret_cast<unsigned *>(block);
          if (!arOutSubSegmentIndices->pCurrHeadPos)
            arOutSubSegmentIndices->pCurrHeadPos = arOutSubSegmentIndices->pCurrAddPos;
        }
        ++arOutSubSegmentIndices->Size;
        new (arOutSubSegmentIndices->pCurrAddPos++) unsigned(i);
      }
    }
    BSFixedString_dtor(&boneName);
  }
}
}   // namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBoneName

// @f4 0x141b9d0a0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:769
namespace ns_BSGeometrySegmentData_SetSegmentData {
struct Segment {
    uint32_t uiStartIndex;
    uint32_t uiNumPrimitives;
    uint32_t uiParentArrayIndex;
    uint32_t uiChildCount;
    uint32_t unk10;
};

struct BSGeometrySegmentSharedData {
    void* unk00;
    void* SSFFileName;
    void* unk10;
    uint32_t* pSegmentStarts;
};

struct BSGeometrySegmentData {
    void* unk00;
    void* unk08;
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint32_t uiTotalNumSegments;
    uint32_t uiTotalNumPrimitives;
    uint32_t uiSegToZeroMap;
    uint8_t bSegmentsChanged;

    void BSGeometrySegmentData_SetSegmentData(uint32_t index, uint32_t part, uint32_t value, uint32_t length);
};

void BSGeometrySegmentData::BSGeometrySegmentData_SetSegmentData(uint32_t auiSegmentIndex, uint32_t auiSubSegmentIndex, uint32_t auiStartIndex, uint32_t auiNumPrimitives)
{
    if (auiSegmentIndex == uiSegToZeroMap)
        auiSegmentIndex = 0;
    uint32_t found = 0xffffffff;
    if (auiSegmentIndex < uiNumSegments) {
        if (spSharedData) {
            uint32_t first = spSharedData->pSegmentStarts[auiSegmentIndex];
            if (auiSubSegmentIndex == 0xff)
                found = first;
            else if (pSegments[first].uiChildCount > auiSubSegmentIndex)
                found = first + auiSubSegmentIndex + 1;
        } else if (auiSubSegmentIndex == 0xff) {
            found = auiSegmentIndex;
        }
    }
    Segment* entry = &pSegments[found];
    if (auiSubSegmentIndex == 0xff)
        uiTotalNumPrimitives += auiNumPrimitives - entry->uiNumPrimitives;
    entry->uiStartIndex = auiStartIndex;
    entry->uiNumPrimitives = auiNumPrimitives;
    bSegmentsChanged = 1;
}
}   // namespace ns_BSGeometrySegmentData_SetSegmentData

// @f4 0x141b9d130  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:792
struct EntryIndexMap
{
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    void* metadata;
    uint32_t* pSegmentStarts;
};

struct EntryHeader
{
    uint32_t uiStartIndex;
    uint32_t uiNumPrimitives;
};

struct SectionEntry
{
    EntryHeader header;
    uint32_t uiParentArrayIndex;
    uint32_t uiChildCount;
    uint32_t flags;

    void ClearHeader()
    {
        header.uiStartIndex = 0;
        header.uiNumPrimitives = 0;
    }
};

struct SectionTable
{
    void* dispatch;
    void* allocator;
    EntryIndexMap* spSharedData;
    SectionEntry* pSegments;
    uint32_t entryCapacity;
    uint32_t sectionCapacity;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint32_t uiTotalNumSegments;
    uint32_t uiTotalNumPrimitives;
    uint32_t uiSegToZeroMap;
    bool bSegmentsChanged;
};

void BSGeometrySegmentData_SetSegmentEmpty(SectionTable* table, uint32_t section, uint32_t child)
{
    const uint32_t wholeSection = 0xff;
    if (section == table->uiSegToZeroMap)
    {
        section = 0;
    }
    if (section >= table->uiNumSegments)
    {
        return;
    }

    EntryIndexMap* mapping = table->spSharedData;
    if (mapping)
    {
        section = mapping->pSegmentStarts[section];
        if (child != wholeSection)
        {
            if (table->pSegments[section].uiChildCount <= child)
            {
                return;
            }
            section = section + 1 + child;
        }
    }
    else if (child != wholeSection)
    {
        return;
    }

    if (section != UINT32_MAX)
    {
        SectionEntry& rsegment = table->pSegments[section];
        if (child == wholeSection)
        {
            table->uiTotalNumPrimitives -= rsegment.header.uiNumPrimitives;
        }
        rsegment.ClearHeader();
        table->bSegmentsChanged = true;
    }
}

// @f4 0x141b9d1b0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:817
namespace ns_BSGeometrySegmentData_SetAllSegmentsEmpty {
class BSGeometrySegmentData;

struct ClearSegmentFunctor
{
    BSGeometrySegmentData* __this;
    void BSGeometrySegmentData_lambda_dbb55ffc_operator_call(unsigned int index) const;
};

class BSGeometrySegmentData
{
public:
    void SetAllSegmentsEmpty(unsigned int segmentID);

private:
    static const unsigned int AllSegments = 0xffffffffu;
    static const unsigned int WholeSegment = 0xffu;

    struct SharedData
    {
        unsigned char sharedSegmentData[0x18];
        unsigned int* pSegmentStarts;
    };

    struct DrawRange
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
    };

    struct Segment
    {
        DrawRange range;
        unsigned int uiParentArrayIndex;
        unsigned int uiChildCount;
        unsigned int flags;
    };

    unsigned int GetSegmentIndex(unsigned int segmentID, unsigned int subSegmentID) const;
    void SetSegmentEmpty(unsigned int segmentID, unsigned int subSegmentID);

    unsigned char objectData[0x10];
    SharedData* spSharedData;
    Segment* pSegments;
    unsigned char drawData[0xc];
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
};

inline unsigned int BSGeometrySegmentData::GetSegmentIndex(unsigned int segmentID, unsigned int subSegmentID) const
{
    if (segmentID == uiSegToZeroMap) {
        segmentID = 0;
    }
    if (segmentID >= uiNumSegments) {
        return AllSegments;
    }
    if (spSharedData) {
        segmentID = spSharedData->pSegmentStarts[segmentID];
        if (subSegmentID != WholeSegment) {
            if (pSegments[segmentID].uiChildCount <= subSegmentID) {
                return AllSegments;
            }
            segmentID += 1 + subSegmentID;
        }
    } else if (subSegmentID != WholeSegment) {
        return AllSegments;
    }
    return segmentID;
}

inline void BSGeometrySegmentData::SetSegmentEmpty(unsigned int segmentID, unsigned int subSegmentID)
{
    const unsigned int index = GetSegmentIndex(segmentID, subSegmentID);
    if (index != AllSegments) {
        Segment& segment = pSegments[index];
        if (subSegmentID == WholeSegment) {
            uiTotalNumPrimitives -= segment.range.uiNumPrimitives;
        }
        segment.range.uiStartIndex = 0;
        segment.range.uiNumPrimitives = 0;
        bSegmentsChanged = true;
    }
}

// src: PC_PDB_2019 0x141b9d1b0
void BSGeometrySegmentData::SetAllSegmentsEmpty(unsigned int auiSegmentIndex)
{
    const ClearSegmentFunctor emptysegmentfn = { this };
    if (auiSegmentIndex != AllSegments) {
        emptysegmentfn.BSGeometrySegmentData_lambda_dbb55ffc_operator_call(auiSegmentIndex);
        return;
    }

    for (unsigned int i = 0; i < uiNumSegments; ++i) {
        const Segment& segment = pSegments[spSharedData ? spSharedData->pSegmentStarts[i] : i];
        for (unsigned int subSegmentID = 0; subSegmentID < segment.uiChildCount; ++subSegmentID) {
            SetSegmentEmpty(i, subSegmentID);
        }
        SetSegmentEmpty(i, WholeSegment);
    }
}
}   // namespace ns_BSGeometrySegmentData_SetAllSegmentsEmpty

// @f4 0x141b9d300  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:221
namespace ns_BSGeometrySegmentData_SetSegmentDisableCount {
class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData {
    uint8_t unk00[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    void* pSegments;
    uint8_t unk20[0xc];
    uint32_t uiNumSegments;
    uint8_t unk30[0x8];
    uint32_t uiSegToZeroMap;
};

extern "C" void BSGeometrySegmentData_SetSegmentDisableCount(BSGeometrySegmentData* self, uint32_t aSegmentIndex, uint32_t aSubSegmentIndex, uint8_t aCount)
{
    uint32_t idx = aSegmentIndex;
    if (idx == self->uiSegToZeroMap) {
        idx = 0;
    }
    if (idx >= self->uiNumSegments) {
        return;
    }
    void* p = self->spSharedData;
    if (p != nullptr) {
        uint32_t* table = *reinterpret_cast<uint32_t**>(static_cast<uint8_t*>(p) + 0x18);
        uint32_t v = table[idx];
        if (aSubSegmentIndex == 0xFF) {
            idx = v;
        } else {
            uint8_t* base = static_cast<uint8_t*>(self->pSegments);
            uint64_t off = static_cast<uint64_t>(v) * 5;
            if (*reinterpret_cast<uint32_t*>(base + off * 4 + 0xC) <= aSubSegmentIndex) {
                return;
            }
            idx = v + 1 + aSubSegmentIndex;
        }
    } else {
        if (aSubSegmentIndex != 0xFF) {
            return;
        }
    }
    if (idx == 0xFFFFFFFF) {
        return;
    }
    uint8_t* base = static_cast<uint8_t*>(self->pSegments);
    uint64_t off = static_cast<uint64_t>(idx) * 5;
    *(base + off * 4 + 0x10) = aCount;
}
}   // namespace ns_BSGeometrySegmentData_SetSegmentDisableCount

// @f4 0x141b9d370  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:180
namespace ns_BSGeometrySegmentData_EnableSegment {
// src: PC_PDB_2019 0x141b9d370

struct BSGeometrySegmentSharedData {
    uint8_t unk00[0x18];
    uint32_t* pSegmentStarts;
};

struct Segment {
    uint32_t uiStartIndex;
    uint32_t uiNumPrimitives;
    uint32_t uiParentArrayIndex;
    uint32_t uiChildCount;
    uint8_t ucDisabledCount;
    uint8_t unk11[3];
};

class BSGeometrySegmentData {
public:
    void EnableSegment(uint32_t seg, uint32_t sub, bool enable);

    uint8_t unk00[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    uint8_t unk20[0xc];
    uint32_t uiNumSegments;
    uint8_t unk30[8];
    uint32_t uiSegToZeroMap;
    uint8_t bSegmentsChanged;

    inline uint32_t getSegIdx(uint32_t seg, uint32_t sub) {
        if (seg == uiSegToZeroMap) {
            seg = 0;
        }
        if (seg >= uiNumSegments) {
            return (uint32_t)-1;
        }
        if (spSharedData) {
            uint32_t m = spSharedData->pSegmentStarts[seg];
            if (sub == 0xff) {
                return m;
            }
            if (pSegments[m].uiChildCount > sub) {
                return m + 1 + sub;
            }
            return (uint32_t)-1;
        }
        if (sub == 0xff) {
            return seg;
        }
        return (uint32_t)-1;
    }
};

void BSGeometrySegmentData::EnableSegment(uint32_t auiSegmentIndex, uint32_t auiSubSegmentIndex, bool abChildrenToo) {
    while (true) {
        uint32_t idx = getSegIdx(auiSegmentIndex, auiSubSegmentIndex);
        if (idx == (uint32_t)-1) {
            return;
        }
        Segment* rtargetSegment = &pSegments[idx];
        if (rtargetSegment->ucDisabledCount <= 0) {
            return;
        }
        rtargetSegment->ucDisabledCount = 0;
        bSegmentsChanged = 1;
        if (rtargetSegment->uiParentArrayIndex != (uint32_t)-1) {
            uint32_t numSub = pSegments[rtargetSegment->uiParentArrayIndex].uiChildCount;
            for (uint32_t j = 0; j < numSub; ++j) {
                uint32_t subIdx = getSegIdx(auiSegmentIndex, j);
                if (subIdx == (uint32_t)-1 || pSegments[subIdx].ucDisabledCount != 0) {
                    return;
                }
            }
            abChildrenToo = false;
            auiSubSegmentIndex = 0xff;
        } else {
            if (abChildrenToo && rtargetSegment->uiParentArrayIndex == (uint32_t)-1 && auiSubSegmentIndex == 0xff) {
                for (uint32_t uichildIndex = 0; uichildIndex < rtargetSegment->uiChildCount; ++uichildIndex) {
                    EnableSegment(auiSegmentIndex, uichildIndex, false);
                }
            }
            return;
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_EnableSegment

// @f4 0x141b9d510  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:233
namespace ns_BSGeometrySegmentData_DisableSegment {
struct BSGeometrySegmentSharedData
{
    uint64_t unk00;
    uint64_t SSFFileName;
    uint64_t unk10;
    uint32_t* pSegmentStarts;  // 18
};

struct Segment
{
    uint32_t uiStartIndex;
    uint32_t uiNumPrimitives;
    int32_t uiParentArrayIndex;       // 08
    uint32_t uiChildCount;  // 0C
    uint8_t ucDisabledCount;     // 10
    uint8_t pad11;
    uint16_t pad12;
};

struct BSGeometrySegmentData
{
    uint64_t unk00;
    uint64_t unk08;
    BSGeometrySegmentSharedData* spSharedData;          // 10
    Segment* pSegments;     // 18
    uint64_t pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;         // 2C
    uint64_t unk30;
    uint32_t uiSegToZeroMap;        // 38
    bool bSegmentsChanged;             // 3C

    uint32_t GetIndex(uint32_t id, uint32_t child) const
    {
        uint32_t index = (id == uiSegToZeroMap) ? 0 : id;
        if (index >= uiNumSegments)
            return 0xFFFFFFFF;
        if (spSharedData) {
            index = spSharedData->pSegmentStarts[index];
            if (child != 0xFF) {
                if (pSegments[index].uiChildCount <= child)
                    return 0xFFFFFFFF;
                index = index + 1 + child;
            }
        } else if (child != 0xFF) {
            return 0xFFFFFFFF;
        }
        return index;
    }

    void BSGeometrySegmentData_DisableSegment(uint32_t id, uint32_t child, bool includeChildren);
};

void BSGeometrySegmentData::BSGeometrySegmentData_DisableSegment(uint32_t auiSegmentIndex, uint32_t auiSubSegmentIndex, bool abChildrenToo)
{
    uint32_t index = GetIndex(auiSegmentIndex, auiSubSegmentIndex);
    if (index == 0xFFFFFFFF)
        return;
    Segment* entry = &pSegments[index];
    if (++entry->ucDisabledCount == 0)
        return;
    bSegmentsChanged = true;
    if (auiSubSegmentIndex != 0xFF) {
        uint32_t parentIndex = GetIndex(auiSegmentIndex, 0xFF);
        if (parentIndex != 0xFFFFFFFF && pSegments[parentIndex].ucDisabledCount == 0)
            BSGeometrySegmentData_DisableSegment(auiSegmentIndex, 0xFF, false);
    }
    if (abChildrenToo && entry->uiParentArrayIndex == -1) {
        for (uint32_t uichildIndex = 0; uichildIndex < entry->uiChildCount; ++uichildIndex)
            BSGeometrySegmentData_DisableSegment(auiSegmentIndex, uichildIndex, false);
    }
}
}   // namespace ns_BSGeometrySegmentData_DisableSegment

// @f4 0x141b9d650  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:850
namespace ns_BSGeometrySegmentData_GetSegmentEnabled {
// src: PC_PDB_2019 0x141b9d650
// BSGeometrySegmentData::GetSegmentEnabled (Gamebryo/CoreLibs/NiMain/BSGeometrySegmentData.cpp): looks up the
// segment (or one of its sub-segments) and reports whether it is drawn.

// src: PC_PDB_2019 (BSGeometrySegmentSharedData, reduced): where each segment starts in the segment table.
class BSGeometrySegmentSharedData
{
public:
    char unk00[0x18];
    unsigned int* pSegmentStarts;
};

// src: PC_PDB_2019 (BSTSmartPointer, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (NiObject, reduced)
// src: PC_PDB_2019 (BSGeometrySegmentData)
class BSGeometrySegmentData : public NiObject
{
public:
    enum
    {
        ALL_SUB_SEGMENTS = 0xff,
        INVALID_INDEX = 0xffffffff
    };

    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiChildCount;
        bool ucDisabledCount;
    };

    bool GetSegmentEnabled(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;

    unsigned int GetSegmentArrayIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
    {
        if (auiSegmentIndex == uiSegToZeroMap)
            auiSegmentIndex = 0;
        if (auiSegmentIndex < uiNumSegments)
        {
            if (spSharedData)
            {
                unsigned int uiIndex = spSharedData->pSegmentStarts[auiSegmentIndex];
                if (auiSubSegmentIndex == ALL_SUB_SEGMENTS)
                    return uiIndex;
                if (pSegments[uiIndex].uiChildCount > auiSubSegmentIndex)
                    return uiIndex + 1 + auiSubSegmentIndex;
            }
            else if (auiSubSegmentIndex == ALL_SUB_SEGMENTS)
            {
                return auiSegmentIndex;
            }
        }
        return INVALID_INDEX;
    }

    BSTSmartPointer<BSGeometrySegmentSharedData> spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

bool BSGeometrySegmentData::GetSegmentEnabled(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    unsigned int uiIndex = GetSegmentArrayIndex(auiSegmentIndex, auiSubSegmentIndex);
    return uiIndex != INVALID_INDEX && !pSegments[uiIndex].ucDisabledCount;
}
}   // namespace ns_BSGeometrySegmentData_GetSegmentEnabled

// @f4 0x141b9d6c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:860
namespace ns_BSGeometrySegmentData_GetSegmentEmpty {
// src: PC_PDB_2019 0x141b9d6c0

class BSGeometrySegmentSharedData
{
public:
    char pad00[0x18];
    unsigned int* pSegmentStarts;
};

class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiChildCount;
        unsigned char ucDisabledCount;
        unsigned char pad[3];
    };

    struct DrawData;

    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;

    unsigned int GetSegmentIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    bool GetSegmentEmpty(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
};

inline unsigned int BSGeometrySegmentData::GetSegmentIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    if (auiSegmentIndex == uiSegToZeroMap)
    {
        auiSegmentIndex = 0;
    }

    if (auiSegmentIndex >= uiNumSegments)
    {
        return (unsigned int)-1;
    }

    if (spSharedData)
    {
        auiSegmentIndex = spSharedData->pSegmentStarts[auiSegmentIndex];
        if (auiSubSegmentIndex != 0xFF)
        {
            if (pSegments[auiSegmentIndex].uiChildCount <= auiSubSegmentIndex)
            {
                return (unsigned int)-1;
            }
            auiSegmentIndex += auiSubSegmentIndex + 1;
        }
    }
    else
    {
        if (auiSubSegmentIndex != 0xFF)
        {
            return (unsigned int)-1;
        }
    }

    return auiSegmentIndex;
}

bool BSGeometrySegmentData::GetSegmentEmpty(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    unsigned int uiIndex = GetSegmentIndex(auiSegmentIndex, auiSubSegmentIndex);
    return (uiIndex == (unsigned int)-1) || (pSegments[uiIndex].uiNumPrimitives == 0);
}
}   // namespace ns_BSGeometrySegmentData_GetSegmentEmpty

// @f4 0x141b9d730  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:265
// BSGeometrySegmentData_GetStartIndex: resolves an entry of a table addressed by a two-level index.
// Unknown real name; kept as a placeholder.

// One 20-byte table entry. Only the result value and the sub-entry count are used.
struct TableEntry
{
    int           uiStartIndex;   // +0x00  value handed back for this entry
    int           uiNumPrimitives;   // +0x04
    int           uiParentArrayIndex;   // +0x08
    unsigned int  uiChildCount;   // +0x0c  number of sub-entries that follow
    int           unk10;   // +0x10
};

// Mapping from a top-level index to a first table entry.
struct TableIndexMap
{
    unsigned char pad00[0x18];
    unsigned int* pSegmentStarts;   // +0x18
};

// The owning table.
struct IndexTable
{
    unsigned char pad00[0x10];
    TableIndexMap* spSharedData;      // +0x10  optional index map
    TableEntry*    pSegments;  // +0x18
    unsigned char  pad20[0x0c];
    unsigned int   uiNumSegments;    // +0x2c  number of top-level indices
    unsigned char  pad30[0x08];
    unsigned int   uiSegToZeroMap;  // +0x38  index treated as 0
    unsigned char  pad3c[0x01];
    unsigned char  bIgnoreSegments;   // +0x3d  when set, nothing resolves
};

int BSGeometrySegmentData_GetStartIndex(IndexTable* table, unsigned int index, unsigned int sub)
{
    int result = 0;
    unsigned int id;

    if (table->bIgnoreSegments)
        goto done;
    if (index == table->uiSegToZeroMap)
        index = 0;
    if (index >= table->uiNumSegments)
        goto done;

    if (table->spSharedData)
    {
        id = table->spSharedData->pSegmentStarts[index];
        if (sub != 0xff)
        {
            if (table->pSegments[id].uiChildCount <= sub)
                goto done;
            id = id + 1 + sub;
        }
    }
    else
    {
        // Without a map only the entry itself can be selected.
        if (sub != 0xff)
            goto done;
        id = index;
    }

    if (id == 0xffffffffu)
        goto done;
    result = table->pSegments[id].uiStartIndex;
done:
    return result;
}

// @f4 0x141b9d7a0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:284
namespace ns_BSGeometrySegmentData_GetNumPrimitives {
class BSGeometrySegmentSharedData
{
public:
    virtual ~BSGeometrySegmentSharedData();
    uint32_t uiRefCount;
    uint32_t uiNumSegments;      // not read here; name guessed
    uint32_t* pSegmentStarts;    // not read here; name guessed
    uint32_t* pSegmentMap;
};

class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        uint32_t uiStartIndex;
        uint32_t uiNumPrimitives;
        uint32_t uiParentArrayIndex;   // not read here; name unknown
        uint32_t uiChildCount;
        uint32_t uiField10;   // not read here; name unknown
    };

    unsigned int GetNumPrimitives(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;

    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

// src: PC_PDB_2019 0x141b9d7a0
unsigned int BSGeometrySegmentData::GetNumPrimitives(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    unsigned int uiResult;
    if (!bIgnoreSegments)
    {
        uiResult = 0;
        if (auiSegmentIndex == uiSegToZeroMap)
            auiSegmentIndex = 0;
        if (auiSegmentIndex < uiNumSegments)
        {
            unsigned int uiIndex = auiSegmentIndex;
            if (spSharedData)
            {
                uiIndex = spSharedData->pSegmentMap[auiSegmentIndex];
                if (auiSubSegmentIndex != 0xff)
                {
                    if (pSegments[uiIndex].uiChildCount > auiSubSegmentIndex)
                        uiIndex = uiIndex + 1 + auiSubSegmentIndex;
                    else
                        uiIndex = 0xFFFFFFFF;
                }
            }
            else if (auiSubSegmentIndex != 0xff)
            {
                uiIndex = 0xFFFFFFFF;
            }

            if (uiIndex != 0xFFFFFFFF)
                uiResult = pSegments[uiIndex].uiNumPrimitives;
        }
    }
    else
    {
        uiResult = uiTotalNumPrimitives;
    }
    return uiResult;
}
}   // namespace ns_BSGeometrySegmentData_GetNumPrimitives

// @f4 0x141b9d810  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:350
struct BSGeometrySegmentData_GetSubSegmentCount_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* spSharedData;
    uint64_t pSegments;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint32_t uiTotalNumSegments;
    uint32_t uiTotalNumPrimitives;
    uint32_t uiSegToZeroMap;
};

extern "C" uint32_t BSGeometrySegmentData_GetSubSegmentCount(BSGeometrySegmentData_GetSubSegmentCount_Struct* self, uint32_t index)
{
    uint32_t idx = index;
    if (idx == self->uiSegToZeroMap) {
        idx = 0;
    }
    uint32_t result = 0xFFFFFFFF;
    if (idx < self->uiNumSegments) {
        void* p = self->spSharedData;
        if (p != nullptr) {
            uint32_t* table = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(p) + 0x18);
            result = table[idx];
        } else {
            result = idx;
        }
    }
    uint64_t offset = static_cast<uint64_t>(result) * 5;
    uint32_t* arr = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    return arr[offset + 3];
}

// @f4 0x141b9d860  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:307
namespace ns_BSGeometrySegmentData_GetUserIndex {
struct BSGeometrySegmentSharedData
{
    struct Row { unsigned uiUserIndex; unsigned unk04[9]; };
    char unk00[0x18];
    unsigned* pSegmentStarts;
    Row* pPerSegmentSharedData;
};
class BSGeometrySegmentData
{
public:
    struct Segment { unsigned uiStartIndex; unsigned uiNumPrimitives; unsigned uiParentArrayIndex; unsigned uiChildCount; unsigned unk10; };
    unsigned int GetUserIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    char unk00[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    char unk20[0x0c];
    unsigned uiNumSegments;
    char unk30[8];
    unsigned uiSegToZeroMap;
};
// src: PC_PDB_2019 0x141b9d860
unsigned int BSGeometrySegmentData::GetUserIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    BSGeometrySegmentSharedData* shared = spSharedData;
    if (shared)
    {
        unsigned seg = auiSegmentIndex;
        if (seg == uiSegToZeroMap)
            seg = 0;
        if (seg < uiNumSegments)
        {
            unsigned idx = shared->pSegmentStarts[seg];
            if (auiSubSegmentIndex == 0xff || pSegments[idx].uiChildCount > auiSubSegmentIndex)
            {
                if (auiSubSegmentIndex != 0xff)
                    idx += auiSubSegmentIndex + 1;
                if (idx != 0xffffffffu)
                    return shared->pPerSegmentSharedData[idx].uiUserIndex;
            }
        }
    }
    return 0xff;
}
}   // namespace ns_BSGeometrySegmentData_GetUserIndex

// @f4 0x141b9d8c0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:325
namespace ns_BSGeometrySegmentData_GetSubSegmentIndex {
// src: PC_PDB_2019 0x141b9d8c0

class BSGeometrySegmentData {
public:
    struct SubSegment {
        uint32_t uiUserIndex;
        uint32_t m_unk4[9];
    };

    struct Data {
        void* m_unk0[3];
        uint32_t* pSegmentStarts;
        SubSegment* pPerSegmentSharedData;
    };

    struct Segment {
        uint32_t m_unk0[3];
        uint32_t uiChildCount;
        uint32_t m_unk10;
    };

    void* m_unk0[2];
    Data* spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint32_t uiTotalNumSegments;
    uint32_t uiTotalNumPrimitives;
    uint32_t uiSegToZeroMap;

    unsigned int GetSubSegmentIndex(unsigned int aSegIdx, unsigned int aSubIdx) const;
};

unsigned int BSGeometrySegmentData::GetSubSegmentIndex(unsigned int auiSegmentIndex, unsigned int auiUserIndex) const {
    Data* data = spSharedData;
    if (data) {
        if (auiSegmentIndex == uiSegToZeroMap) {
            auiSegmentIndex = 0;
        }
        uint32_t idx = 0xffffffff;
        if (auiSegmentIndex < uiNumSegments) {
            idx = data->pSegmentStarts[auiSegmentIndex];
        }

        uint32_t uistartChildArrayIndex = idx + 1;
        uint32_t uiendChildArrayIndex = uistartChildArrayIndex + pSegments[idx].uiChildCount;
        for (uint32_t i = uistartChildArrayIndex; i < uiendChildArrayIndex; ++i) {
            if (data->pPerSegmentSharedData[i].uiUserIndex == auiUserIndex) {
                return i - uistartChildArrayIndex;
            }
        }
        return 0xff;
    }
    return 0xff;
}
}   // namespace ns_BSGeometrySegmentData_GetSubSegmentIndex

// @f4 0x141b9d950  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:447
namespace ns_BSGeometrySegmentData_IsSubSegmentCuttable {
struct BSGeometrySegmentData;

struct BSGeometrySegmentData
{
	char pad00[0x10];
	unsigned __int64 spSharedData;
    unsigned char IsSubSegmentCuttable(unsigned char auiArg1, unsigned char auiArg2);
};

extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
unsigned __int64 BSGeometrySegmentFlagData_GetSegmentBoneName(unsigned __int64, unsigned int);
unsigned char operator_ne_char_BSFixedString(unsigned __int64, void*);

unsigned char BSGeometrySegmentData::IsSubSegmentCuttable(unsigned char auiSegmentIndex, unsigned char auiSubSegmentIndex)
{
	unsigned __int64 u102 = spSharedData;
	if (u102)
	{
	unsigned __int64 segmentBoneName = BSGeometrySegmentFlagData_GetSegmentBoneName(u102 + 0x28, (((unsigned char)auiSegmentIndex << 8) | (unsigned char)auiSubSegmentIndex) << 8);
	return operator_ne_char_BSFixedString(segmentBoneName, BSGeometrySegmentFlagData_SegmentBoneDisabledC);

	}
	return 1;
}
}   // namespace ns_BSGeometrySegmentData_IsSubSegmentCuttable

// @f4 0x141b9d9a0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:538
namespace ns_BSGeometrySegmentData_GetSegmentIDFromTriIndex {
class BSGeometrySegmentSharedData {
public:
    unsigned char prefix[0x18];
    unsigned int* pSegmentStarts;
};

class BSGeometrySegmentData {
public:
    unsigned int GetSegmentIDFromTriIndex(unsigned int triangleIndex);

private:
    struct Segment {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiChildCount;
        unsigned char ucDisabledCount;
    };

    unsigned char objectHeader[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    unsigned char drawData[0xc];
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
};

// src: PC_PDB_2019 0x141b9d9a0
unsigned int BSGeometrySegmentData::GetSegmentIDFromTriIndex(unsigned int aTriIndex)
{
    const unsigned int noSubSegment = 0xff;
    const unsigned int invalidIndex = static_cast<unsigned int>(-1);
    unsigned int segmentID = 0xffff00;
    unsigned int subsegment = noSubSegment;

    for (unsigned int segmentIndex = 0; segmentIndex < uiNumSegments; ++segmentIndex) {
        const unsigned int index = spSharedData ? spSharedData->pSegmentStarts[segmentIndex] : segmentIndex;
        const Segment* rsegment = &pSegments[index];
        const unsigned int firstTriangle = rsegment->uiStartIndex / 3;
        if (aTriIndex >= firstTriangle && aTriIndex < firstTriangle + rsegment->uiNumPrimitives) {
            segmentID = segmentIndex;
            if (const unsigned int numSubSegments = rsegment->uiChildCount) {
                unsigned int subsegmentIndex = 0;
                do {
                    unsigned int index = segmentIndex;
                    if (index == uiSegToZeroMap)
                        index = 0;
                    if (index >= uiNumSegments) {
                        index = invalidIndex;
                    } else if (spSharedData) {
                        index = spSharedData->pSegmentStarts[index];
                        if (subsegmentIndex != noSubSegment) {
                            if (pSegments[index].uiChildCount > subsegmentIndex)
                                index = index + 1 + subsegmentIndex;
                            else
                                index = invalidIndex;
                        }
                    } else if (subsegmentIndex != noSubSegment) {
                        index = invalidIndex;
                    }

                    if (index != invalidIndex) {
                        const Segment* child = &pSegments[index];
                        const unsigned int firstTriangle = child->uiStartIndex / 3;
                        if (aTriIndex >= firstTriangle && aTriIndex < firstTriangle + child->uiNumPrimitives) {
                            subsegment = subsegmentIndex;
                            break;
                        }
                    }
                } while (++subsegmentIndex < numSubSegments);
            }
            break;
        }
    }

    return ((segmentID & 0xff) << 16) | ((subsegment & 0xff) << 8);
}
}   // namespace ns_BSGeometrySegmentData_GetSegmentIDFromTriIndex

// @f4 0x141b9dae0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1772
namespace ns_BSGeometrySegmentData_CalculateTotalNumPrimitives {
class BSGeometrySegmentSharedData
{
public:
    char unk00[0x18];
    unsigned int* pSegmentStarts;
};
class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiChildCount;
        unsigned int uiSubSegmentOffset;
    };
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
    void CalculateTotalNumPrimitives();
};
// src: PC_PDB_2019 0x141b9dae0
void BSGeometrySegmentData::CalculateTotalNumPrimitives()
{
    uiTotalNumPrimitives = 0;
    for (unsigned int i = 0; i < uiNumSegments; ++i)
    {
        unsigned int uiIndex;
        if (spSharedData)
            uiIndex = spSharedData->pSegmentStarts[i];
        else
            uiIndex = i;
        uiTotalNumPrimitives += pSegments[uiIndex].uiNumPrimitives;
    }
}
}   // namespace ns_BSGeometrySegmentData_CalculateTotalNumPrimitives

// @f4 0x141b9db40  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:464
namespace ns_BSGeometrySegmentData_SetValidCutOffset {
struct Segment
{
    uint8_t unknown000[0xc];
    uint32_t uiChildCount;
    uint8_t unknown010[0x4];
};

struct PerSegmentSharedData
{
    uint8_t unknown000[0x8];
    float unknown008[1];
};

struct BSGeometrySegmentSharedData
{
    uint8_t unknown000[0x18];
    uint32_t* pSegmentStarts;
    PerSegmentSharedData* pPerSegmentSharedData;
};

struct BSGeometrySegmentData
{
    uint8_t unknown000[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    uint8_t unknown020[0xc];
    uint32_t uiNumSegments;
    uint8_t unknown030[0x8];
    uint32_t uiSegToZeroMap;
    void SetValidCutOffset(uint32_t index, uint32_t value, uint32_t other, float data);
};

void BSGeometrySegmentData::SetValidCutOffset(uint32_t auiSegmentIndex, uint32_t auiSubSegmentIndex, uint32_t auiEntry, float afCutOffset)
{
    if (auiSegmentIndex == uiSegToZeroMap)
        auiSegmentIndex = 0;
    uint32_t mapped = -1;
    if (auiSegmentIndex < uiNumSegments)
    {
        BSGeometrySegmentSharedData* dataPtr = spSharedData;
        if (dataPtr)
        {
            uint32_t selected = dataPtr->pSegmentStarts[auiSegmentIndex];
            if (auiSubSegmentIndex == 0xff)
                mapped = selected;
            else if (pSegments[selected].uiChildCount > auiSubSegmentIndex)
                mapped = selected + auiSubSegmentIndex + 1;
        }
        else if (auiSubSegmentIndex == 0xff)
            mapped = auiSegmentIndex;
    }
    spSharedData->pPerSegmentSharedData->unknown008[(uint64_t)mapped * 10 + auiEntry] = afCutOffset;
}
}   // namespace ns_BSGeometrySegmentData_SetValidCutOffset

// @f4 0x141b9dbc0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:476
// BSGeometrySegmentData_GetValidCutOffset: looks up a float for (a_slot, a_sub, a_component): the slot (the default slot
// maps to 0) is mapped through the group table to a row - the group's own row for a_sub 0xFF,
// else row base + 1 + a_sub when the group has that many entries - and component a_component
// of that row (10 floats per row, after a 2-float header) is returned.

struct RowGroup
{
    unsigned char pad00[0xc];
    unsigned int uiChildCount;
    unsigned char pad10[0x4];
};

struct RowTables
{
    unsigned char pad00[0x18];
    unsigned int* pSegmentStarts;
    float* pPerSegmentSharedData;
};

struct RowLookup
{
    float BSGeometrySegmentData_GetValidCutOffset(unsigned int a_slot, unsigned int a_sub, unsigned int a_component) const;

    unsigned char pad00[0x10];
    RowTables* spSharedData;
    RowGroup* groups;
    unsigned char pad20[0xc];
    unsigned int uiNumSegments;
    unsigned char pad30[0x8];
    unsigned int defaultSlot;
};

float RowLookup::BSGeometrySegmentData_GetValidCutOffset(unsigned int a_slot, unsigned int a_sub, unsigned int a_component) const
{
    if (a_slot == defaultSlot) {
        a_slot = 0;
    }
    unsigned int row = 0xffffffff;
    if (a_slot < uiNumSegments) {
        if (spSharedData) {
            unsigned int base = spSharedData->pSegmentStarts[a_slot];
            if (a_sub == 0xff) {
                row = base;
            } else if (groups[base].uiChildCount > a_sub) {
                row = a_sub + 1 + base;
            }
        } else if (a_sub == 0xff) {
            row = a_slot;
        }
    }
    return spSharedData->pPerSegmentSharedData[static_cast<unsigned long long>(row) * 10 + a_component + 2];
}

// @f4 0x141b9dc40  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:486
namespace ns_BSGeometrySegmentData_FindClosestValidCutOffset {

struct QueueChunk;

// src: symbol ??1ChunkQueue@@QEAA@XZ: a chunked queue of indices in scrap memory.
struct ChunkQueue : public BSTObjectArenaScrapAllocBase
{
    ChunkQueue()
        : pHead(0), ppTail(&pHead), pTailChunk(0), pReadPos(0), uiCount(0)
    {
    }
    ~ChunkQueue() throw();

    QueueChunk* pHead;         // +0x08
    QueueChunk** ppTail;       // +0x10
    QueueChunk* pTailChunk;   // +0x18
    struct Cursor
    {
        Cursor() : pChunk(0), pPos(0) {}

        QueueChunk* pChunk;
        void* pPos;
    };
    Cursor kWrite;              // +0x20
    unsigned int* pReadPos;     // +0x30
    unsigned int uiCount;      // +0x38
};

// src: symbol ?CollectMatchingSubsegments@@YAXPEAUSegments@@IAEBUName@@PEAUIndexList@@_N@Z
struct Segments
{
};
struct Name;
struct IndexList : public ChunkQueue
{
};

void CollectMatchingSubsegments(Segments* pSegments, unsigned int uiKey, const Name& name, IndexList* pIndices, bool bAppend) throw();

// Visits every collected subsegment and keeps the value nearest to the target.
struct FindClosestValueFunctor
{
    Segments* __this;
    unsigned int* auiSegmentIndex;
    float* afCutOffset;
    float* flastdiff;
    float* fclosest;
};

void BSTObjectArena_ForEach_lambda_b81da4bb(IndexList* pIndices, FindClosestValueFunctor& functor) throw();  // IndexList::ForEach

// src: PDB
class BSGeometrySegmentData : public Segments
{
public:
    float FindClosestValidCutOffset(unsigned int auiSegmentIndex, const Name& arBoneName, float afCutOffset) const;
};

float BSGeometrySegmentData::FindClosestValidCutOffset(unsigned int auiSegmentIndex, const Name& arBoneName, float afCutOffset) const
{
    float fclosest = FLT_MAX;
    float flastdiff = FLT_MAX;
    IndexList subSegsPerBipedPartA;
    BSGeometrySegmentData* pThis = const_cast<BSGeometrySegmentData*>(this);
    CollectMatchingSubsegments(pThis, auiSegmentIndex, arBoneName, &subSegsPerBipedPartA, true);
    FindClosestValueFunctor functor = { pThis, &auiSegmentIndex, &afCutOffset, &flastdiff, &fclosest };
    BSTObjectArena_ForEach_lambda_b81da4bb(&subSegsPerBipedPartA, functor);
    return fclosest;
}
}   // namespace ns_BSGeometrySegmentData_FindClosestValidCutOffset

// @f4 0x141b9ddb0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1035
namespace ns_BSGeometrySegmentData_UpdateDrawData {
// BSGeometrySegmentSharedData  // src: PDB 1.10.155
struct BSGeometrySegmentSharedData
{
    char pad0[0x18];                  // 0x00
    unsigned int* pSegmentStarts;     // 0x18
};

// BSGeometrySegmentData  // src: PDB 1.10.155
struct BSGeometrySegmentData
{
    struct Segment
    {
        unsigned int uiStartIndex;       // 0x00
        unsigned int uiNumPrimitives;    // 0x04
        unsigned int uiParentArrayIndex; // 0x08
        unsigned int uiChildCount;       // 0x0c
        unsigned char ucDisabledCount;   // 0x10
    };

    struct DrawData
    {
        unsigned int uiStartIndex;    // 0x00
        unsigned int uiNumPrimitives; // 0x04
    };

    char niObjectBase[0x10];                          // 0x00 NiObject
    BSGeometrySegmentSharedData* spSharedData;        // 0x10
    Segment* pSegments;                               // 0x18
    DrawData* pSegmentDrawData;                       // 0x20
    unsigned int uiNumDraws;                          // 0x28
    unsigned int uiNumSegments;                       // 0x2c
    unsigned int uiTotalNumSegments;                  // 0x30
    unsigned int uiTotalNumPrimitives;                // 0x34
    unsigned int uiSegToZeroMap;                      // 0x38
    bool bSegmentsChanged;                            // 0x3c
    bool bIgnoreSegments;                             // 0x3d
    void UpdateDrawData();
};

void BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(__int64 thisPtr, unsigned int segmentIndex); // BSGeometrySegmentData::AddSegmentToDrawDataIfEnabled  // src: PDB 1.10.155
void BSGeometrySegmentData_AddRangeToDrawData(__int64 thisPtr, unsigned int startIndex, unsigned int numPrimitives); // BSGeometrySegmentData::AddRangeToDrawData  // src: PDB 1.10.155
void memset_2(__int64 dest, int value, __int64 size); // memset  // src: PDB 1.10.155

// BSGeometrySegmentData::UpdateDrawData  // src: PDB 1.10.155
void BSGeometrySegmentData::UpdateDrawData()
{
    if (bSegmentsChanged)
    {
        memset_2((__int64)pSegmentDrawData, 0, 8LL * uiTotalNumSegments);
        uiNumDraws = 0;

        for (unsigned int i = 0; i < uiNumSegments; ++i)
        {
            unsigned int segmentIndex = i;
            if (i == uiSegToZeroMap)
                segmentIndex = 0;

            unsigned int segmentStart = 0xFFFFFFFFu;
            if (segmentIndex < uiNumSegments)
            {
                BSGeometrySegmentSharedData* sharedData = spSharedData;
                if (sharedData != nullptr)
                    segmentStart = sharedData->pSegmentStarts[segmentIndex];
                else
                    segmentStart = segmentIndex;
            }

            BSGeometrySegmentData::Segment* segment = &pSegments[segmentStart];
            if (segment->ucDisabledCount != 0 || segment->uiNumPrimitives == 0)
            {
                unsigned int childCount = segment->uiChildCount;
                if (childCount != 0)
                {
                    unsigned int childIndex = segmentStart + 1;
                    unsigned int childEnd = childIndex + childCount;
                    for (; childIndex < childEnd; ++childIndex)
                        BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled((__int64)this, childIndex);
                }
            }
            else
            {
                BSGeometrySegmentData_AddRangeToDrawData((__int64)this, segment->uiStartIndex, segment->uiNumPrimitives);
            }
        }

        bSegmentsChanged = false;
    }
}
}   // namespace ns_BSGeometrySegmentData_UpdateDrawData

// @f4 0x141b9dea0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:964
namespace ns_BSGeometrySegmentData_ClearDrawData {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct BSGeometrySegmentData {
    char unk00[0x20];
    void** pSegmentDrawData;       // 20
    unsigned int uiNumDraws;   // 28
    unsigned int uiNumSegments;   // 2c
    unsigned int uiTotalNumSegments;    // 30
    void ClearDrawData();
};

// src: reasoned; clears every bucket and the element count. Name unknown.
void BSGeometrySegmentData::ClearDrawData()
{
    memset(pSegmentDrawData, 0, (unsigned long long)uiTotalNumSegments * 8);
    uiNumDraws = 0;
}
}   // namespace ns_BSGeometrySegmentData_ClearDrawData

// @f4 0x141b9ded0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1051
namespace ns_BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BSGeometrySegmentData
{
public:
    void BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(unsigned int auiArrayIndex);
    void AddRangeToDrawData(unsigned int start, unsigned int count);

    struct Segment
    {
        uint32_t uiStartIndex;
        uint32_t uiNumPrimitives;
        uint8_t unknown008[0x4];
        uint32_t uiChildCount;
        uint8_t ucDisabledCount;
        uint8_t unknown011[0x3];
    };

    uint8_t unknown000[0x18];
    Segment* pSegments;
};

void BSGeometrySegmentData::BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(unsigned int auiArrayIndex)
{
    if (!pSegments[auiArrayIndex].ucDisabledCount && pSegments[auiArrayIndex].uiNumPrimitives != 0)
    {
        AddRangeToDrawData(pSegments[auiArrayIndex].uiStartIndex, pSegments[auiArrayIndex].uiNumPrimitives);
        return;
    }
    unsigned int uichildCount = pSegments[auiArrayIndex].uiChildCount;
    if (uichildCount != 0)
    {
        unsigned int uistartChildArrayIndex = auiArrayIndex + 1;
        unsigned int uiendChildArrayIndex = uistartChildArrayIndex + uichildCount;
        for (unsigned int index = uistartChildArrayIndex; index < uiendChildArrayIndex; ++index)
            BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(index);
    }
}
}   // namespace ns_BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled

// @f4 0x141b9df50  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:996
namespace ns_BSGeometrySegmentData_AddRangeToDrawData {
class BSGeometrySegmentSharedData;

class BSGeometrySegmentData : public NiObject {
public:
    void AddRangeToDrawData(uint32_t startIndex, uint32_t numPrimitives);
    void MergeOverlappingDraws();

private:
    struct Segment;
    struct DrawData {
        uint32_t uiStartIndex;
        uint32_t uiNumPrimitives;
    };

    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    DrawData* pSegmentDrawData;
    uint32_t uiNumDraws;
};

inline void BSGeometrySegmentData::MergeOverlappingDraws()
{
    if (uiNumDraws > 1) {
        for (uint32_t index = uiNumDraws - 1; index > 0; --index) {
            const uint32_t currentStartIndex = pSegmentDrawData[index].uiStartIndex;
            const uint32_t currentStart = currentStartIndex / 3;
            const uint32_t previousEnd = pSegmentDrawData[index - 1].uiStartIndex / 3 + pSegmentDrawData[index - 1].uiNumPrimitives;
            if (previousEnd >= currentStart) {
                const uint32_t currentEnd = currentStart + pSegmentDrawData[index].uiNumPrimitives;
                DrawData& previous = pSegmentDrawData[index - 1];
                previous.uiStartIndex = previous.uiStartIndex < currentStartIndex ? previous.uiStartIndex : currentStartIndex;
                previous.uiNumPrimitives = (previousEnd > currentEnd ? previousEnd : currentEnd) - previous.uiStartIndex / 3;
                --uiNumDraws;
            }
        }
    }
}

// src: reasoned name (adds a triangle range to the draw list)
void BSGeometrySegmentData::AddRangeToDrawData(uint32_t auiStartIndex, uint32_t auiNumPrimitives)
{
    const uint32_t uinewStartPrimitive = auiStartIndex / 3;
    const uint32_t uinewEndPrimitive = uinewStartPrimitive + auiNumPrimitives;
    if (uiNumDraws != 0) {
        for (uint32_t uidrawIndex = 0; uidrawIndex < uiNumDraws; ++uidrawIndex) {
            DrawData& draw = pSegmentDrawData[uidrawIndex];
            const uint32_t drawStart = draw.uiStartIndex / 3;
            const uint32_t drawEnd = drawStart + draw.uiNumPrimitives;
            if ((uinewStartPrimitive >= drawStart && uinewStartPrimitive <= drawEnd) || (uinewEndPrimitive >= drawStart && uinewEndPrimitive <= drawEnd) ||
                (uinewStartPrimitive < drawStart && uinewEndPrimitive > drawEnd)) {
                if (uinewStartPrimitive >= drawStart && uinewEndPrimitive <= drawEnd) {
                    return;
                }
                const uint32_t firstIndex = draw.uiStartIndex < auiStartIndex ? draw.uiStartIndex : auiStartIndex;
                const uint32_t last = uinewEndPrimitive > drawEnd ? uinewEndPrimitive : drawEnd;
                draw.uiStartIndex = firstIndex;
                draw.uiNumPrimitives = last - firstIndex / 3;
                MergeOverlappingDraws();
                return;
            }
        }
    }
    ++uiNumDraws;
    DrawData& draw = pSegmentDrawData[uiNumDraws - 1];
    draw.uiStartIndex = auiStartIndex;
    draw.uiNumPrimitives = auiNumPrimitives;
}
}   // namespace ns_BSGeometrySegmentData_AddRangeToDrawData

// @f4 0x141b9e0b0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:971
namespace ns_BSGeometrySegmentData_MergeOverlappingDraws {
// Per-draw data: the first vertex index of the draw and its primitive count.
class BSGeometrySegmentData
{
public:
    struct DrawData
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
    };

    char pad0[0x20];
    DrawData* pSegmentDrawData; // 0x20
    unsigned int uiNumDraws;    // 0x28

    void MergeOverlappingDraws();
};

// src: PC_PDB_2019 0x141b9e0b0
void BSGeometrySegmentData::MergeOverlappingDraws()
{
    if (uiNumDraws <= 1)
        return;

    for (unsigned int uidrawIndex = uiNumDraws - 1; uidrawIndex > 0; uidrawIndex--)
    {
        unsigned int uicurrentStartPrimitive = pSegmentDrawData[uidrawIndex].uiStartIndex / 3;
        DrawData* rprevDrawData = &pSegmentDrawData[uidrawIndex - 1];
        unsigned int uiprevEndPrimitive = pSegmentDrawData[uidrawIndex - 1].uiStartIndex / 3 + rprevDrawData->uiNumPrimitives;

        if (uiprevEndPrimitive < uicurrentStartPrimitive)
            continue;

        unsigned int uicurrentEndPrimitive = uicurrentStartPrimitive + pSegmentDrawData[uidrawIndex].uiNumPrimitives;
        unsigned int start = rprevDrawData->uiStartIndex < pSegmentDrawData[uidrawIndex].uiStartIndex ? rprevDrawData->uiStartIndex : pSegmentDrawData[uidrawIndex].uiStartIndex;
        unsigned int end = uiprevEndPrimitive > uicurrentEndPrimitive ? uiprevEndPrimitive : uicurrentEndPrimitive;

        rprevDrawData->uiStartIndex = start;
        rprevDrawData->uiNumPrimitives = end - start / 3;
        uiNumDraws--;
    }
}
}   // namespace ns_BSGeometrySegmentData_MergeOverlappingDraws

// @f4 0x141b9e150  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1075
namespace ns_BSGeometrySegmentData_StoreSegmentState {
// src: PDB 1.10.155
struct BSGeometrySegmentData;

extern "C"
{
    extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDefaultC[]; // SegmentBoneDefaultC
    extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDisabledC[]; // SegmentBoneDisabledC
    void BSGeometrySegmentFlagData_SetSegmentBoneName(void* arFlagData, unsigned int nameIndex, const unsigned char* boneName);
}

// src: PDB 1.10.155
struct Segment
{
    char pad0[8];
    unsigned int uiParentArrayIndex;
    unsigned int uiChildCount;
    unsigned char ucDisabledCount;
    char pad11[3];
};

// src: PDB 1.10.155
class BSGeometrySegmentSharedData;
struct BSGeometrySegmentData
{
    char niObjectBase[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
    void StoreSegmentState(void* arFlagData);
};

// BSGeometrySegmentData::StoreSegmentState  // src: PDB 1.10.155
void BSGeometrySegmentData::StoreSegmentState(void* arFlagData)
{
    unsigned int uisegmentIndex = 0;
    int itopSegmentIndex = -1;
    int i = 0;

    for (uisegmentIndex = 0; uisegmentIndex < uiTotalNumSegments; ++uisegmentIndex)
    {
        unsigned int v8 = 0xFF;
        if (pSegments[uisegmentIndex].uiParentArrayIndex == 0xFFFFFFFFu)
        {
            i = 0;
            ++itopSegmentIndex;
        }
        else
        {
            v8 = (unsigned int)i;
            ++i;
        }
        if (pSegments[uisegmentIndex].uiChildCount == 0)
        {
            unsigned int uiSegToZeroMap;
            if (itopSegmentIndex == 0)
                uiSegToZeroMap = this->uiSegToZeroMap;
            else
                uiSegToZeroMap = (unsigned int)itopSegmentIndex;

            const unsigned char* boneName =
                (pSegments[uisegmentIndex].ucDisabledCount == 0) ? BSGeometrySegmentFlagData_SegmentBoneDefaultC : BSGeometrySegmentFlagData_SegmentBoneDisabledC;

            BSGeometrySegmentFlagData_SetSegmentBoneName(arFlagData, ((unsigned char)v8 | ((unsigned int)(unsigned char)uiSegToZeroMap << 8)) << 8, boneName);
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_StoreSegmentState

// @f4 0x141b9e210  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:63
namespace ns_BSGeometrySegmentData_Init {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(HeapManager *, unsigned *);
extern void *MemoryManager_Allocate(HeapManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(HeapManager *, void *, bool);
struct SegmentStorage {
  static void *operator new[](size_t bytes) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
  }
  static void operator delete[](void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
  }
};
struct Segment : SegmentStorage {
  unsigned uiStartIndex, uiNumPrimitives, uiParentArrayIndex, uiChildCount;
  bool ucDisabledCount;
  Segment() : uiStartIndex(0), uiNumPrimitives(0), uiParentArrayIndex(~0u), uiChildCount(0), ucDisabledCount(false) {}
};
struct DrawData : SegmentStorage {
  unsigned uiStartIndex, uiNumPrimitives;
};
struct BSGeometrySegmentData {
  char state[0x10];
  BSGeometrySegmentSharedData *spSharedData;
  Segment *pSegments;
  DrawData *pSegmentDrawData;
  unsigned uiNumDraws, uiNumSegments, uiTotalNumSegments, uiTotalNumPrimitives, uiSegToZeroMap;
  unsigned short flags;
  unsigned index(unsigned i) const {
    if (i == uiSegToZeroMap)
      i = 0;
    unsigned result = ~0u;
    if (i < uiNumSegments)
      result = spSharedData ? spSharedData->pSegmentStarts[i] : i;
    return result;
  }
    void Init(unsigned groups, unsigned triangles);
};
void BSGeometrySegmentData::Init(unsigned auiNumSegments,
                   unsigned auiTotalPrimitives) {
  delete[] pSegments;
  delete[] pSegmentDrawData;
  pSegments = 0;
  pSegmentDrawData = 0;
  uiNumSegments = auiNumSegments;
  uiTotalNumSegments = spSharedData ? spSharedData->uiTotalNumSegments : auiNumSegments;
  if (uiTotalNumSegments) {
    pSegments = new Segment[uiTotalNumSegments];
    for (unsigned i = 0; i < uiTotalNumSegments; ++i)
      pSegments[i].ucDisabledCount = true;
    for (unsigned uiparentSegmentIndex = 0; uiparentSegmentIndex < uiNumSegments; ++uiparentSegmentIndex) {
      unsigned id = index(uiparentSegmentIndex);
      Segment &s = pSegments[id];
      s.uiParentArrayIndex = ~0u;
      if (spSharedData) {
        unsigned next =
            uiparentSegmentIndex < uiNumSegments - 1 ? index(uiparentSegmentIndex + 1) : uiTotalNumSegments;
        unsigned numChildren = next - id - 1;
        s.uiChildCount = numChildren;
        unsigned begin = id + 1;
        unsigned uiendArrayIndex = begin + numChildren;
        for (unsigned j = begin; j < uiendArrayIndex; ++j) {
          Segment &child = pSegments[j];
          child.uiParentArrayIndex = id;
          child.uiChildCount = 0;
        }
      } else
        s.uiChildCount = 0;
    }
    pSegmentDrawData = new DrawData[uiTotalNumSegments];
    memset(pSegmentDrawData, 0, sizeof(DrawData) * uiTotalNumSegments);
    uiNumDraws = 0;
  }
  uiTotalNumPrimitives = auiTotalPrimitives;
  flags = 0;
}
}   // namespace ns_BSGeometrySegmentData_Init

// @f4 0x141b9e4d0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:627
namespace ns_BSGeometrySegmentData_RemoveEmptySubSegments {
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* memory, unsigned int* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class BSGeometrySegmentSharedData {
public:
    struct Segment {
        uint32_t userIndex;
        uint32_t material;
        float validCutOffsets[8];
    };

    ~BSGeometrySegmentSharedData();

    long uiRefCount;
    const char* SSFFileName;
    uint32_t uiNumSegments;
    uint32_t uiTotalNumSegments;
    uint32_t* pSegmentStarts;
    Segment* pPerSegmentSharedData;
};

class BSGeometrySegmentData : public NiObject {
    struct Segment {
        uint32_t uiStartIndex;
        uint32_t uiNumPrimitives;
        uint32_t uiParentArrayIndex;
        uint32_t uiChildCount;
        uint8_t ucDisabledCount;
    };

    struct DrawRange;

    void RemoveEmptySubSegments();

    uint32_t GetSegmentArrayIndex(uint32_t segmentIndex) const
    {
        if (segmentIndex == uiSegToZeroMap) {
            segmentIndex = 0;
        }
        uint32_t arrayIndex = UINT32_MAX;
        if (segmentIndex < uiNumSegments) {
            if (spSharedData) {
                arrayIndex = spSharedData->pSegmentStarts[segmentIndex];
            } else {
                arrayIndex = segmentIndex;
            }
        }
        return arrayIndex;
    }

    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    DrawRange* pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint32_t uiTotalNumSegments;
    uint32_t uiTotalNumPrimitives;
    uint32_t uiSegToZeroMap;
};

// src: PC_PDB_2019 0x141b9e4d0
void BSGeometrySegmentData::RemoveEmptySubSegments()
{
    if (!spSharedData) {
        return;
    }

    for (uint32_t uisegmentIndex = 0; uisegmentIndex < uiNumSegments; ++uisegmentIndex) {
        const uint32_t parentIndex = GetSegmentArrayIndex(uisegmentIndex);
        Segment& rparentSegment = pSegments[parentIndex];
        const uint32_t uistartChildArrayIndex = parentIndex + 1;
        const uint32_t endSubSegments = uistartChildArrayIndex + rparentSegment.uiChildCount;
        // Compaction brings the next child to the first slot. Only an empty prefix is removed.
        for (uint32_t checked = uistartChildArrayIndex; checked < endSubSegments; ++checked) {
            if (pSegments[uistartChildArrayIndex].uiNumPrimitives == 0) {
                --rparentSegment.uiChildCount;
                for (uint32_t nextSegment = uisegmentIndex + 1; nextSegment < uiNumSegments; ++nextSegment) {
                    const uint32_t nextParentIndex = GetSegmentArrayIndex(nextSegment);
                    const uint32_t firstChild = nextParentIndex + 1;
                    const uint32_t endChildren = firstChild + pSegments[nextParentIndex].uiChildCount;
                    for (uint32_t child = firstChild; child < endChildren; ++child) {
                        pSegments[child].uiParentArrayIndex = nextParentIndex - 1;
                    }
                    --spSharedData->pSegmentStarts[nextSegment];
                }

                for (uint32_t moved = uistartChildArrayIndex; moved < uiTotalNumSegments - 1; ++moved) {
                    const uint32_t source = moved + 1;
                    const Segment& sourceSegment = pSegments[source];
                    Segment& destinationSegment = pSegments[moved];
                    destinationSegment = sourceSegment;
                    const BSGeometrySegmentSharedData::Segment& sourceShared = spSharedData->pPerSegmentSharedData[source];
                    BSGeometrySegmentSharedData::Segment& destinationShared = spSharedData->pPerSegmentSharedData[moved];
                    destinationShared = sourceShared;
                }
                --uiTotalNumSegments;
                --spSharedData->uiTotalNumSegments;
            }
        }
    }

    // The shared data is no longer needed once every remaining entry is a parent segment.
    if (spSharedData->uiNumSegments == spSharedData->uiTotalNumSegments) {
        BSGeometrySegmentSharedData* oldSharedData = spSharedData;
        if (oldSharedData) {
            spSharedData = 0;
            if (_InterlockedDecrement(&oldSharedData->uiRefCount) == 0) {
                oldSharedData->~BSGeometrySegmentSharedData();
                MemoryManager::GetSingleton()->Deallocate(oldSharedData, false);
            }
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_RemoveEmptySubSegments

// @f4 0x141b9e950  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:819
namespace ns_BSGeometrySegmentData_lambda_dbb55ffc_operator_call {
struct Segment {
    unsigned int uiStartIndex;
    unsigned int uiNumPrimitives;
    unsigned int uiParentArrayIndex;
    unsigned int uiChildCount;
    unsigned int End_y;
};

struct SharedData {
    char unk00[0x18];
    unsigned int* pSegmentStarts;
};

struct SegmentData {
    char unk00[0x10];
    SharedData* spSharedData;
    Segment* pSegments;
    char unk20[0xC];
    unsigned int uiNumSegments;
    char unk30[4];
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;

    unsigned int GetIndex(unsigned int aSegment, unsigned int aSubSegment) const
    {
        unsigned int index;
        if (spSharedData) {
            index = spSharedData->pSegmentStarts[aSegment];
            if (aSubSegment != 0xFF) {
                if (pSegments[index].uiChildCount <= aSubSegment) {
                    return 0xFFFFFFFF;
                }
                index = index + 1 + aSubSegment;
            }
        } else {
            if (aSubSegment != 0xFF) {
                return 0xFFFFFFFF;
            }
            index = aSegment;
        }
        return index;
    }

    void Disable(unsigned int aSegment, unsigned int aSubSegment)
    {
        unsigned int segment = aSegment == uiSegToZeroMap ? 0 : aSegment;
        if (segment < uiNumSegments) {
            unsigned int index = GetIndex(segment, aSubSegment);
            if (index != 0xFFFFFFFF) {
                Segment& entry = pSegments[index];
                if (aSubSegment == 0xFF) {
                    uiTotalNumPrimitives -= entry.uiNumPrimitives;
                }
                *reinterpret_cast<unsigned __int64*>(&entry.uiStartIndex) = 0;
                bSegmentsChanged = true;
            }
        }
    }
};

struct Closure {
    SegmentData* __this;
};

// src: PC_PDB_2019 0x141b9e950
void BSGeometrySegmentData_lambda_dbb55ffc_operator_call(const Closure* closure, unsigned int aSegment)
{
    const Segment& segment = closure->__this->pSegments[closure->__this->GetIndex(aSegment, 0xFF)];
    for (unsigned int j = 0; j < segment.uiChildCount; ++j) {
        closure->__this->Disable(aSegment, j);
    }
    closure->__this->Disable(aSegment, 0xFF);
}
}   // namespace ns_BSGeometrySegmentData_lambda_dbb55ffc_operator_call

// @f4 0x141b9eb60  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1232
namespace ns_BSGeometrySegmentData_lambda_ca1f0a0e_operator_call {
struct Segment
{
    uint32_t uiStartIndex;
    uint32_t uiNumPrimitives;
    uint32_t uiParentArrayIndex;
    uint32_t uiChildCount;
    uint8_t ucDisabledCount;
};
struct BSGeometrySegmentSharedData
{
    void* allocator;
    void* SSFFileName;
    uint64_t countAndCapacity;
    uint32_t* pSegmentStarts;
};
struct BSGeometrySegmentData
{
    void* allocator;
    void* owner;
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    uint64_t pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint64_t activeBank;
    uint32_t uiSegToZeroMap;
};
struct ChannelHandle
{
    BSGeometrySegmentData* registry;
};

void BSGeometrySegmentData_DisableSegment(BSGeometrySegmentData* registry, uint32_t bank, uint32_t channel, uint32_t flags);

uint32_t BSGeometrySegmentData_lambda_ca1f0a0e_operator_call(ChannelHandle* handle, uint32_t aSegmentID)
{
    BSGeometrySegmentData* registry = handle->registry;
    uint32_t bank = static_cast<uint8_t>(aSegmentID >> 16);
    uint32_t channel = static_cast<uint8_t>(aSegmentID >> 8);
    uint32_t index = bank == registry->uiSegToZeroMap ? 0 : bank;

    if (index < registry->uiNumSegments)
    {
        if (registry->spSharedData)
        {
            index = registry->spSharedData->pSegmentStarts[index];
            if (channel != 0xff)
            {
                if (registry->pSegments[index].uiChildCount <= channel)
                    return BSContainer::Continue;
                index += 1 + channel;
            }
        }
        else if (channel != 0xff)
        {
            return BSContainer::Continue;
        }

        if (index != UINT32_MAX && !registry->pSegments[index].ucDisabledCount)
            BSGeometrySegmentData_DisableSegment(registry, bank, channel, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSGeometrySegmentData_lambda_ca1f0a0e_operator_call

// @f4 0x141b9ec10  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:1245
namespace ns_BSGeometrySegmentData_lambda_19397571_operator_call {
struct BSGeometrySegmentData_Segment
{
    uint8_t reserved0[0xc];
    uint32_t uiChildCount;
    uint8_t ucDisabledCount;
    uint8_t reserved1[3];
};

struct BSGeometrySegmentSharedData
{
    uint8_t reserved[0x18];
    uint32_t* pSegmentStarts; // first record of each group
};

struct BSGeometrySegmentData
{
    uint8_t reserved0[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    BSGeometrySegmentData_Segment* pSegments;
    uint8_t reserved1[0xc];
    uint32_t uiNumSegments;
    uint8_t reserved2[0x8];
    uint32_t uiSegToZeroMap;
};

struct RecordCursor
{
    BSGeometrySegmentData* set;

    int32_t BSGeometrySegmentData_lambda_19397571_operator_call(uint32_t packedId);
};

void BSGeometrySegmentData_EnableSegment(BSGeometrySegmentData* set, uint32_t group, uint32_t sub, uint32_t flags);

// Looks up the record named by a packed id (group in bits 16-23, sub-record in bits 8-15) and always returns 1;
// an unknown or enabled record is handed to the fallback routine.
int32_t RecordCursor::BSGeometrySegmentData_lambda_19397571_operator_call(uint32_t aSegmentID)
{
    BSGeometrySegmentData* recordSet = set;
    uint32_t group = (aSegmentID >> 16) & 0xff;
    uint32_t sub = (aSegmentID >> 8) & 0xff;
    uint32_t groupIndex = group == recordSet->uiSegToZeroMap ? 0 : group;
    bool found = false;
    uint32_t record = 0;
    if (groupIndex < recordSet->uiNumSegments)
    {
        if (recordSet->spSharedData)
        {
            record = recordSet->spSharedData->pSegmentStarts[groupIndex];
            if (sub == 0xff)
            {
                found = true;
            }
            else if (recordSet->pSegments[record].uiChildCount > sub)
            {
                record = record + 1 + sub;
                found = true;
            }
        }
        else if (sub == 0xff)
        {
            record = groupIndex;
            found = true;
        }
    }
    if (!found || record == 0xffffffff || recordSet->pSegments[record].ucDisabledCount)
    {
        BSGeometrySegmentData_EnableSegment(recordSet, group, sub, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSGeometrySegmentData_lambda_19397571_operator_call

// @f4 0x141b9ecc0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor {
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSFixedString_dtor(void* str);

struct BSFixedString {
    uint64_t pData;
    __forceinline BSFixedString& operator=(const BSFixedString& o) {
        BSFixedString_operator_assign(this, &o);
        return *this;
    }
    __forceinline ~BSFixedString() {
        BSFixedString_dtor(this);
    }
};

struct BSTScatterTableEntry_unsigned_int_BSFixedString {
    uint32_t Key;
    BSFixedString Value;
    BSTScatterTableEntry_unsigned_int_BSFixedString* pNext;

    __forceinline ~BSTScatterTableEntry_unsigned_int_BSFixedString() {
        pNext = 0;
    }
};

struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    BSFixedString* pValueStore;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_unsigned_int_BSFixedString* sentinel;

    bool ConditionalRemoveAt(BSTScatterTableEntry_unsigned_int_BSFixedString* entries, uint32_t hash, const uint32_t* key, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* pred);
};

// src: PC_PDB_2019 0x141b9ecc0
bool ScatterTable::ConditionalRemoveAt(BSTScatterTableEntry_unsigned_int_BSFixedString* apTable, uint32_t auiHashValue, const uint32_t* arKey, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* arFunctor) {
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSFixedString* pentry = &apTable[auiHashValue & (capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_unsigned_int_BSFixedString* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    *arFunctor->pValueStore = pentry->Value;
                    BSTScatterTableEntry_unsigned_int_BSFixedString* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == sentinel) {
                        if (pprev) {
                            pprev->pNext = sentinel;
                        }
                        pentry->~BSTScatterTableEntry_unsigned_int_BSFixedString();
                    } else {
                        pentry->~BSTScatterTableEntry_unsigned_int_BSFixedString();
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_unsigned_int_BSFixedString), pfree, sizeof(BSTScatterTableEntry_unsigned_int_BSFixedString));
                        pfree->pNext = 0;
                    }
                    ++freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor

// @f4 0x141b9edd0  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_41e01226 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern const char* BSGeometrySegmentFlagData_SegmentBoneDefaultC;
void* __fastcall BSFixedString_operator_assign(void* dst, const void* src);
void __fastcall BSFixedString_dtor(void* obj);
}

struct IterEntry {
    uint32_t key;
    uint32_t pad04;
    const char* val;
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // src: PC_PDB_2019 0x141b9edd0
    void PurgeMatchingEntries();
};

void IterScatterTable::PurgeMatchingEntries() {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        if (cur->val == BSGeometrySegmentFlagData_SegmentBoneDefaultC) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                cur->key = next->key;
                BSFixedString_operator_assign(&cur->val, &next->val);
                cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
            toFree->next = 0;
            BSFixedString_dtor(&toFree->val);
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_41e01226

// @f4 0x141b9ef40  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern const char* BSGeometrySegmentFlagData_SegmentBoneDisabledC;
void* __fastcall BSFixedString_operator_assign(void* dst, const void* src);
void __fastcall BSFixedString_dtor(void* obj);
}

struct IterEntry {
    uint32_t key;
    uint32_t pad04;
    const char* val;
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // src: PC_PDB_2019 0x141b9ef40
    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2();
};

void IterScatterTable::BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2() {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        if (cur->val == BSGeometrySegmentFlagData_SegmentBoneDisabledC) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                cur->key = next->key;
                BSFixedString_operator_assign(&cur->val, &next->val);
                cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
            toFree->next = 0;
            BSFixedString_dtor(&toFree->val);
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b87c4e2

// @f4 0x141b9f0b0  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_uint_BSFixedString {
// An interned engine string; only its destruction is needed here.
// src: RTTI (??1BSFixedString@@QEAA@XZ)
class BSFixedString {
public:
    ~BSFixedString();

    void* pData; // +0x00
};

// One entry of the string-keyed map: a hash word, the key and the value.
// src: reasoned name
struct MapEntry {
    uint64_t hash;     // +0x00
    BSFixedString key; // +0x08
    void* value;       // +0x10
};

// The map's counters and its entry array.  src: reasoned name
struct BSTDefaultScatterTable_unsigned_int_BSFixedString {
    uint32_t field00; // +0x00
    uint32_t uiSize;   // +0x04
    uint32_t uiFree; // +0x08
    uint32_t uiLastFree; // +0x0c
    uint8_t pad10[0x10];
    MapEntry* pTable;   // +0x20
};

// The object carrying the map.  src: reasoned name
struct MapHolder {
    uint8_t pad00[8];
    BSTDefaultScatterTable_unsigned_int_BSFixedString map; // +0x08
};

// Releases an entry's value and its key.  src: reasoned name
extern "C" void BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString(void* entry, void* key);

// Copies the source map's entries into the holder.  src: reasoned name
extern "C" void BSTScatterTableBase_ForEachImpl_uint_BSFixedString(BSTDefaultScatterTable_unsigned_int_BSFixedString* source, MapHolder** target);

// Empties the target map and then refills it from the source map.
// src: reasoned name
void AssignMap(MapHolder* source, MapHolder* arRhs)
{
    if (source == arRhs)
        return;

    if (arRhs->map.pTable != NULL) {
        MapEntry* entry = arRhs->map.pTable;
        uint32_t remaining = arRhs->map.uiSize;
        while (remaining != 0) {
            --remaining;
            if (entry->value != NULL) {
                BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString(entry, &entry->key);
                entry->value = NULL;
                entry->key.~BSFixedString();
            }
            ++entry;
        }
    } else {
        arRhs->map.uiSize = 0;
    }

    arRhs->map.uiFree = arRhs->map.uiSize;
    arRhs->map.uiLastFree = arRhs->map.uiSize;

    MapHolder* holder = arRhs;
    BSTScatterTableBase_ForEachImpl_uint_BSFixedString(&source->map, &holder);
}
}   // namespace ns_BSTHashMapBase_CopyTo_uint_BSFixedString

// @f4 0x141b9f380  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_uint_BSFixedString {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_BGSSaveLoadManager(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_uint_BSFixedString(void* tbl);
}

struct BSFixedString {
    uint8_t pData[8];
};

struct BSTScatterTableEntry_unsigned_int_BSFixedString {
    uint32_t Key;
    uint8_t pad_kv[4];
    BSFixedString Value;
    BSTScatterTableEntry_unsigned_int_BSFixedString* pNext;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    BSTScatterTableEntry_unsigned_int_BSFixedString* entries;

    void InsertOrGrow(const uint32_t& k, const BSFixedString& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_BGSSaveLoadManager(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_uint_BSFixedString(this);
            } while (!BSTScatterTableKernel_SetAt_BGSSaveLoadManager(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct BSTHashMapBase_CopyKV {
    Outer* pTarget;
};

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint64_t pad08[3];
    BSTScatterTableEntry_unsigned_int_BSFixedString* pTable;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x141b9f380
    void ForEachImpl(BSTHashMapBase_CopyKV* dst);
};

void BSTScatterTableBase::ForEachImpl(BSTHashMapBase_CopyKV* aFunctor)
{
    BSTScatterTableEntry_unsigned_int_BSFixedString* cur = NULL;
    BSTScatterTableEntry_unsigned_int_BSFixedString* end = NULL;
    if (pTable) {
        cur = pTable;
        end = pTable + uiSize;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    BSTScatterTableEntry_unsigned_int_BSFixedString* end2 = pTable ? pTable + uiSize : NULL;
    while (cur != end2) {
        aFunctor->pTarget->tbl.InsertOrGrow(cur->Key, cur->Value);
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_uint_BSFixedString

// @f4 0x141b9f4a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_19397571 {
struct BSTScatterTableEntry_unsigned_int_BSFixedString
{
    uint32_t Key;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry_unsigned_int_BSFixedString* pTable;
};

struct BSGeometrySegmentSharedData
{
    uint64_t unk00;
    uint64_t SSFFileName;
    uint64_t unk10;
    uint32_t* pSegmentStarts;
};

struct BSGeometrySegmentData_Segment
{
    uint32_t uiStartIndex;
    uint32_t uiNumPrimitives;
    uint32_t uiParentArrayIndex;
    uint32_t uiChildCount;
    uint8_t ucDisabledCount;
    uint8_t unk11;
    uint16_t unk12;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    BSGeometrySegmentSharedData* spSharedData;
    BSGeometrySegmentData_Segment* pSegments;
    uint64_t pSegmentDrawData;
    uint32_t uiNumDraws;
    uint32_t uiNumSegments;
    uint64_t unk30;
    uint32_t uiSegToZeroMap;
    uint32_t unk3c;
};

void BSGeometrySegmentData_EnableSegment(Context* context, uint32_t category, uint32_t slot, uint32_t flags);

// src: PC_PDB_2019 0x141b9f4a0
void BSTScatterTableBase_ForEachImpl_lambda_19397571(BSTScatterTableBase* container, Context** aFunctor)
{
    BSTScatterTableEntry_unsigned_int_BSFixedString* entry = 0;
    BSTScatterTableEntry_unsigned_int_BSFixedString* firstEnd = 0;
    if (container->pTable != 0)
    {
        entry = container->pTable;
        firstEnd = entry + container->uiSize;
        bool keepGoing = true;
        while (keepGoing)
        {
            if (entry >= firstEnd) break;
            if (entry->pNext != 0) break;
            ++entry;
        }
    }

    BSTScatterTableEntry_unsigned_int_BSFixedString* end = 0;
    if (container->pTable != 0)
        end = container->pTable + container->uiSize;
    else
        end = 0;

    if (entry == end)
        return;

    while (entry != end)
    {
        uint32_t code = entry->Key;
        uint32_t category = (code >> 16) & 0xFF;
        uint32_t slot = (code >> 8) & 0xFF;
        Context* context = *aFunctor;
        uint32_t index = category == context->uiSegToZeroMap ? 0 : category;
        uint32_t mapped = index;
        if (index >= context->uiNumSegments)
            goto issue;
        if (context->spSharedData != 0)
        {
            mapped = context->spSharedData->pSegmentStarts[index];
            if (slot != 0xFF)
            {
                if (context->pSegments[mapped].uiChildCount <= slot)
                    goto issue;
                mapped += slot + 1;
            }
        }
        else if (slot != 0xFF)
        {
            goto issue;
        }
        if (mapped == 0xFFFFFFFF)
            goto issue;
        if (context->pSegments[mapped].ucDisabledCount == 0)
            goto advance;
    issue:
        BSGeometrySegmentData_EnableSegment(context, category, slot, 0);
    advance:
        do
        {
            ++entry;
        } while (entry < firstEnd && entry->pNext == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_19397571

// @f4 0x141b9f5d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c5a5463f {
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

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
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

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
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

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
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

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pString == arRHS.pString; }
    const char* pString;
};
// A static BSFixedString (unnamed in the symbol map).
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;

// The lambda passed to ForEach (captures the result by reference): stop at the first matching name.
struct FindDisabledSegmentFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, const BSFixedString& arName) const
    {
        if (arName == BSGeometrySegmentFlagData_SegmentBoneDisabledC)
            rbResult = false;
        return rbResult ? BSContainer::kContinue : BSContainer::kStop;
    }
    bool& rbResult;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<FindDisabledSegmentFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x141b9f5d0
void BSTScatterTableBase_ForEachImpl_lambda_c5a5463f(const TargetTable* apTable, const FindDisabledSegmentFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c5a5463f

// @f4 0x141b9f660  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e {
struct Segment {
  unsigned uiFirstIndex, uiTriangles, uiParent, uiChildren;
  unsigned char ucDisabledCount;
};

struct BSGeometrySegmentSharedData {
  void *pMetadata[3];
  unsigned *pSegmentStarts;
};

struct BSGeometrySegmentData {
  void *vtable;
  unsigned uiRefCount;
  BSGeometrySegmentSharedData *pMap;
  Segment *pSegments;
  void *pMaterials;
  unsigned uiCapacity, uiSegmentCount, uiTotalCount, uiMaterialCount, uiDefaultSegment;
  bool bDirty;

  __forceinline unsigned GetFlatIndex(unsigned auiSegment, unsigned auiSubSegment) const {
    auiSegment = auiSegment == uiDefaultSegment ? 0u : auiSegment;
    unsigned uiIndex = ~0u;
    if (auiSegment < uiSegmentCount) {
      if (pMap) {
        unsigned uiFirst = pMap->pSegmentStarts[auiSegment];
        if (auiSubSegment == 0xff)
          uiIndex = uiFirst;
        else if (pSegments[uiFirst].uiChildren > auiSubSegment)
          uiIndex = (1 + auiSubSegment) + uiFirst;
      } else if (auiSubSegment == 0xff)
        uiIndex = auiSegment;
    }
    return uiIndex;
  }
  __forceinline bool IsSegmentEnabled(unsigned auiSegment, unsigned auiSubSegment) const {
    unsigned uiIndex = GetFlatIndex(auiSegment, auiSubSegment);
    return uiIndex != ~0u && !pSegments[uiIndex].ucDisabledCount;
  }
  void DisableSegment(unsigned auiSegment, unsigned auiSubSegment, bool abForce);
  // the compiler inlines one level of DisableSegment; its inner call stays out of line
  __forceinline void DisableSegmentInline(unsigned auiSegment, unsigned auiSubSegment) {
    unsigned uiIndex = GetFlatIndex(auiSegment, auiSubSegment);
    if (uiIndex != ~0u && ++pSegments[uiIndex].ucDisabledCount) {
      bDirty = true;
      if (auiSubSegment != 0xff && IsSegmentEnabled(auiSegment, 0xff))
        DisableSegment(auiSegment, 0xff, false);
    }
  }
};

struct BSTScatterTableEntry_unsigned_int_BSFixedString {
  unsigned Key;
  BSFixedString Value;
  BSTScatterTableEntry_unsigned_int_BSFixedString *pNext;
};

struct SegmentNameTable {
  unsigned uiPad;
  unsigned uiCapacity;
  char pad8[0x18];
  BSTScatterTableEntry_unsigned_int_BSFixedString *pTable;
};

struct SegmentNameIterator {
  BSTScatterTableEntry_unsigned_int_BSFixedString *pCurrent;
  BSTScatterTableEntry_unsigned_int_BSFixedString *pEnd;
  SegmentNameIterator() : pCurrent(0), pEnd(0) {}
  void Begin(BSTScatterTableEntry_unsigned_int_BSFixedString *apCurrent, BSTScatterTableEntry_unsigned_int_BSFixedString *apEnd) {
    pCurrent = apCurrent;
    pEnd = apEnd;
    while (!AtOccupiedOrEnd(pCurrent, pEnd))
      ++pCurrent;
  }
  static bool AtOccupiedOrEnd(const BSTScatterTableEntry_unsigned_int_BSFixedString *apEntry, const BSTScatterTableEntry_unsigned_int_BSFixedString *apEnd) {
    return apEntry >= apEnd || apEntry->pNext;
  }
  void operator++() {
    do
      ++pCurrent;
    while (pCurrent < pEnd && !pCurrent->pNext);
  }
};

// captures of the lambda, in order
struct DisableSegmentsLambda {
  BSGeometrySegmentData *pThis;
  __forceinline void operator()(unsigned auiKey, const BSFixedString &arName) const {
    unsigned uiSegment = (auiKey >> 16) & 0xff;
    unsigned uiSubSegment = (auiKey >> 8) & 0xff;
    if (pThis->IsSegmentEnabled(uiSegment, uiSubSegment))
      pThis->DisableSegmentInline(uiSegment, uiSubSegment);
  }
};

// src: PC_PDB_2019 0x141b9f660
// BSTScatterTableBase<...unsigned int, BSFixedString...>::ForEachImpl<lambda>
void BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e(const SegmentNameTable *self, const DisableSegmentsLambda &aFunctor) {
  SegmentNameIterator it;
  if (self->pTable)
    it.Begin(self->pTable, self->pTable + self->uiCapacity);
  BSTScatterTableEntry_unsigned_int_BSFixedString *pLast = self->pTable ? self->pTable + self->uiCapacity : 0;
  for (; it.pCurrent != pLast; ++it)
    aFunctor(it.pCurrent->Key, it.pCurrent->Value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e

// @f4 0x141b9f850  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_unsigned_short {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t source, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Read(uint64_t apBuffer, uint64_t auiBytes)
    {
        const uint64_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

void NiBinaryStreamLoad_unsigned_short(NiBinaryStream* is, uint64_t apValue, uint32_t auiNumEls)
{
    is->Read(apValue, (uint64_t)auiNumEls * 2);
}
}   // namespace ns_NiBinaryStreamLoad_unsigned_short

// @f4 0x141b9f870  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
// Stream helper: writes a run of 16-bit characters and advances the position.
struct CharStream
{
    virtual ~CharStream();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual void Vf5();
    virtual unsigned long long DoWrite(const void* data, unsigned long long byteCount);
    unsigned long long m_uiAbsoluteCurrentPos;
};
void NiBinaryStreamSave_unsigned_short(CharStream* os, const unsigned short* pValue, unsigned int uiNumEls)
{
    reinterpret_cast<NiBinaryStream*>(os)->Write(pValue, uiNumEls * 2u);
}

// @f4 0x141b9f890  gamebryo/corelibs/nimain/NiStream.inl:28
namespace ns_NiStreamLoadBinary_char_NiStream_uint {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.m_pkOstr, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.m_pkOstr, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<char>(NiStream& kStream, char* pValue, uint32_t uiNumEls)
{
    NiBinaryStreamLoad(*kStream.m_pkIstr, pValue, uiNumEls);
}
}   // namespace ns_NiStreamLoadBinary_char_NiStream_uint

// @f4 0x141b9f8c0  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_unsigned_short_BSGeometrySegmentData {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t value, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Read(uint64_t apBuffer, uint64_t auiBytes)
    {
        const uint64_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

struct NiStream
{
    uint8_t unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

void NiStreamLoadBinary_unsigned_short(NiStream* kStream, uint64_t value)
{
    NiBinaryStream* subObject = kStream->m_pkIstr;
    subObject->Read(value, 2);
}
}   // namespace ns_NiStreamLoadBinary_unsigned_short_BSGeometrySegmentData

// @f4 0x141b9f8f0  gamebryo/corelibs/nimain/NiStream.inl:28
namespace ns_NiStreamLoadBinary_unsigned_int_BSGeometrySegmentData {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.m_pkOstr, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.m_pkOstr, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<uint32_t>(NiStream& kStream, uint32_t* pValue, uint32_t uiNumEls)
{
    NiBinaryStreamLoad(*kStream.m_pkIstr, pValue, uiNumEls);
}
}   // namespace ns_NiStreamLoadBinary_unsigned_int_BSGeometrySegmentData

// @f4 0x141b9f920  gamebryo/corelibs/nimain/NiStream.inl:22
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* m_pkIstr;

    void NiStreamLoadBinary_bool_NiStream(void* value);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_bool_NiStream(void* value)
{
    Stream* s = m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 1);
}

// @f4 0x141b9f950  gamebryo/corelibs/nimain/NiStream.inl:55
namespace ns_NiStreamSaveBinary_char_NiStream_uint {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.m_pkOstr, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.m_pkOstr, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<char>(NiStream& arStream, char* apValue, uint32_t auiNumEls)
{
    NiBinaryStreamSave(*arStream.m_pkOstr, apValue, auiNumEls);
}
}   // namespace ns_NiStreamSaveBinary_char_NiStream_uint

// @f4 0x141b9f980  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_unsigned_short_BSGeometrySegmentData {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_unsigned_short(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_unsigned_short_BSGeometrySegmentData

// @f4 0x141b9f9b0  gamebryo/corelibs/nimain/NiStream.inl:55
namespace ns_NiStreamSaveBinary_unsigned_int_BSGeometrySegmentData {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.m_pkOstr, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.m_pkOstr, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint32_t>(NiStream& arStream, uint32_t* apValue, uint32_t auiNumEls)
{
    NiBinaryStreamSave(*arStream.m_pkOstr, apValue, auiNumEls);
}
}   // namespace ns_NiStreamSaveBinary_unsigned_int_BSGeometrySegmentData

// @f4 0x141b9fc70  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BSGeometrySegmentSharedData {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSGeometrySegmentSharedData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_BSGeometrySegmentSharedData(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSGeometrySegmentSharedData_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_BSGeometrySegmentSharedData

// @f4 0x141b9fcd0  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:124
namespace ns_BSGeometrySegmentSharedData_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableBase_dtor_uint_BSFixedString(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSGeometrySegmentSharedData {
    uint8_t unk00[8];
    uint8_t unk08[0x10];
    void* pSegmentStarts;
    void* pPerSegmentSharedData;
    uint8_t unk28[8];
    uint8_t unk30[0x28];
    uint8_t unk58[0x10];
};

extern "C" void BSGeometrySegmentSharedData_dtor(BSGeometrySegmentSharedData* self)
{
    void* p18 = self->pSegmentStarts;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p18, false);

    void* p20 = self->pPerSegmentSharedData;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p20, false);

    BSFixedString_dtor(&self->unk58);
    BSTScatterTableBase_dtor_uint_BSFixedString(&self->unk30);
    BSFixedString_dtor(&self->unk08);
}
}   // namespace ns_BSGeometrySegmentSharedData_dtor

// @f4 0x141b9fd90  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_uint_BSFixedString {
// Stand-in for BSFixedString; its copy constructor is BSFixedString_operator_assign.
class BSFixedString_operator_assign_
{
public:
    BSFixedString_operator_assign_(const BSFixedString_operator_assign_& other) throw();

    const char* pData;
};

struct BSTScatterTableEntry_unsigned_int_BSFixedString
{
    BSTScatterTableEntry_unsigned_int_BSFixedString(const BSTScatterTableEntry_unsigned_int_BSFixedString& other) throw();

    uint32_t Key;                            // 0x00
    BSFixedString_operator_assign_ Value;       // 0x08
    uint64_t pNext;                         // 0x10
};

BSTScatterTableEntry_unsigned_int_BSFixedString::BSTScatterTableEntry_unsigned_int_BSFixedString(const BSTScatterTableEntry_unsigned_int_BSFixedString& aRhs) throw() : Key(aRhs.Key), Value(aRhs.Value), pNext(aRhs.pNext)
{
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_uint_BSFixedString

// @f4 0x141b9fdd0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSGeometrySegmentData {
struct BSGeometrySegmentSharedData {
    uint32_t uiRefCount;
};

struct BSTSmartPointer_BSGeometrySegmentSharedData {
    BSGeometrySegmentSharedData* pPtr;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSGeometrySegmentSharedData_dtor(BSGeometrySegmentSharedData* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
BSTSmartPointer_BSGeometrySegmentSharedData* BSTSmartPointer_operator_assign_BSGeometrySegmentData(BSTSmartPointer_BSGeometrySegmentSharedData* handle, BSTSmartPointer_BSGeometrySegmentSharedData* aRhs)
{
    BSGeometrySegmentSharedData* incoming = aRhs->pPtr;
    BSGeometrySegmentSharedData* previous = handle->pPtr;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->uiRefCount);
        handle->pPtr = incoming;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0) {
            BSGeometrySegmentSharedData_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSGeometrySegmentData

// @f4 0x141b9fe50  bssystem/BSTSmartPointer.h:175
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSGeometrySegmentSharedData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSGeometrySegmentData_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSGeometrySegmentSharedData_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}

// @f4 0x141b9ff90  bscore/bsthashmap.h:435
void BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_uint_BSFixedString(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator(v1);
    return BSContainer::Continue;
}

// @f4 0x141b9ffb0  bscore/BSTScatterTable.h:137
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint_BSFixedString {
struct AlwaysMatchExtractValueFunctor { BSFixedString* pValueStore; };   // the members used here

void BSFixedString_operator_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint_BSFixedString(AlwaysMatchExtractValueFunctor* apArg1, void* apArg2, void* arValue)
{
    BSFixedString_operator_assign(apArg1->pValueStore, arValue);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint_BSFixedString

// @f4 0x141b9ffd0
namespace ns_BSGeometrySegmentData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSGeometrySegmentData;

void BSGeometrySegmentData_dtor(BSGeometrySegmentData* object);  // BSGeometrySegmentData's destructor

// src: RTTI (slot 0 of BSGeometrySegmentData's vtable, .?AVBSGeometrySegmentData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSGeometrySegmentData* object, unsigned int flags)
{
    BSGeometrySegmentData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSGeometrySegmentData_scalar_deleting_dtor

// @f4 0x141ba0030
namespace ns_BSGeometrySegmentSharedData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGeometrySegmentSharedData_dtor(void*, int);

void* BSGeometrySegmentSharedData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSGeometrySegmentSharedData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSGeometrySegmentSharedData_scalar_deleting_dtor

// @f4 0x141ba00a0  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData {
void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(void*, void*);

int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData(layout::BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc* apArg1, void* amValue)
{
    void* result = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(apArg1, amValue);
    if (result != 0)
    {
        *(int*)result = *(int*)amValue;
    }
    int value = apArg1->Size;
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData

// @f4 0x141ba00d0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData_2 {
void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(void*, void*);

int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData_2(layout::BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc* apArg1, void* arElem)
{
    void* result = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(apArg1, arElem);
    if (result != 0)
    {
        *(int*)result = *(int*)arElem;
    }
    int value = apArg1->Size;
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData_2

// @f4 0x141ba0100  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Begin {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Begin

// @f4 0x141ba0330  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:201
namespace ns_BSGeometrySegmentData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSGeometrySegmentData_ms_RTTI;

class BSGeometrySegmentData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSGeometrySegmentData::GetRTTI() const
{
    return &BSGeometrySegmentData_ms_RTTI;
}
}   // namespace ns_BSGeometrySegmentData_GetRTTI

// @f4 0x141ba0340  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:341
namespace ns_BSGeometrySegmentData_Segment_QEnabled {
struct BSGeometrySegmentData_Segment
{
    unsigned __int64 field00, field08;
    unsigned char ucDisabledCount;
};

// src: reasoned - reports whether the record byte is zero.
int IsRecordByteZero(const BSGeometrySegmentData_Segment* record)
{
    return record->ucDisabledCount == 0;
}
}   // namespace ns_BSGeometrySegmentData_Segment_QEnabled

// @f4 0x141ba0350  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:156
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* BSGeometrySegmentSharedData_QSegmentsEnabledData(UnkObject* self) {
    return &self->unk28;
}

// @f4 0x141ba0360  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSGeometrySegmentSharedData_Release {
class MemoryManager;

struct BSGeometrySegmentSharedData {
    volatile long uiRefCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSGeometrySegmentSharedData_dtor(BSGeometrySegmentSharedData* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(BSGeometrySegmentSharedData* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        BSGeometrySegmentSharedData_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSGeometrySegmentSharedData_Release

// @f4 0x141ba03b0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint_BSFixedString {
// BSTHashMapBase_RemoveAt_uint_BSFixedString: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint_BSFixedString(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint_BSFixedString(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_BSFixedString

// @f4 0x141ba0410  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSFixedString_BSTScatterTableHeapAllocator {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct BSTScatterTableKernel_AlwaysMatchExtractValueFunctor {
    void* pValueStore;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, BSTScatterTableKernel_AlwaysMatchExtractValueFunctor* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSFixedString_BSTScatterTableHeapAllocator(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* aValue)
{
    BSTScatterTableKernel_AlwaysMatchExtractValueFunctor functor;
    functor.pValueStore = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x141ba0440  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_Iterator {
extern "C" {
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, int seed);
    void BSFixedString_operator_assign(void* dst, const void* src);
    void BSFixedString_dtor(void* slot);
}

struct BSTScatterTableEntry_unsigned_int_BSFixedString {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSFixedString* pNext;
};

struct Iter {
    BSTScatterTableEntry_unsigned_int_BSFixedString* cur;
    BSTScatterTableEntry_unsigned_int_BSFixedString* end;
};

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry_unsigned_int_BSFixedString* pTerminator;
    uint64_t pad18;
    BSTScatterTableEntry_unsigned_int_BSFixedString* pTable;
    Iter RemoveAtImpl(Iter pos);
};

// Erases an occupied string-valued scatter-table entry and returns the next valid iterator.
// src: PC_PDB_2019 0x141ba0440
Iter BSTScatterTableBase::RemoveAtImpl(Iter aWhere) {
    BSTScatterTableEntry_unsigned_int_BSFixedString* cur = aWhere.cur;
    if (cur) {
        BSTScatterTableEntry_unsigned_int_BSFixedString* next = cur->pNext;
        if (next) {
            BSTScatterTableEntry_unsigned_int_BSFixedString* toFree;
            if (next == pTerminator) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->Key, 0);
                BSTScatterTableEntry_unsigned_int_BSFixedString* pprev = &pTable[h & (uiSize - 1)];
                if (pprev != cur) {
                    if (pprev->pNext != cur) {
                        do {
                            pprev = pprev->pNext;
                        } while (pprev->pNext != cur);
                    }
                    pprev->pNext = pTerminator;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->Key = next->Key;
                BSFixedString_operator_assign(&cur->Value, &next->Value);
                cur->pNext = next->pNext;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->pNext = 0;
            BSFixedString_dtor(&toFree->Value);
            ++uiFree;
        }
        bool go = true;
        BSTScatterTableEntry_unsigned_int_BSFixedString* end = aWhere.end;
        while (go) {
            if (cur >= end || cur->pNext) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = aWhere.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_Iterator

// @f4 0x141ba0540  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct BSTScatterTableBase { uint64_t unk00[4]; void* pTable; };
bool BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString(BSTScatterTableBase* self, const uint32_t& aKey, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(self, self->pTable, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x141ba05a0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve {
extern "C" void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t align);

struct BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32
{
    void* pScrapHeap;
    uint64_t pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;
    uint32_t Size;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32* self)
{
    void* node = self->pCurr;
    if (node != nullptr)
    {
        if (self->pCurrAddPos != (uint8_t*)node + 0x80)
        {
            goto have_node;
        }
    }

    {
        void* next = self->pAvail;
        if (next != nullptr)
        {
            self->pAvail = *(void**)((uint8_t*)next + 0x80);
            node = next;
        }
        else
        {
            node = ScrapHeap_Allocate(self->pScrapHeap, 0x88, 0x10);
        }

        if (node != nullptr)
        {
            void* link = (uint8_t*)node + 0x80;
            *(void**)link = nullptr;
            *(void**)(self->ppTail) = node;
            self->ppTail = link;
        }

        self->pCurr = node;
        self->pCurrAddPos = node;
        if (self->pCurrHeadPos == nullptr)
        {
            self->pCurrHeadPos = node;
        }
    }

have_node:
    void* presult = self->pCurrAddPos;
    ++self->Size;
    self->pCurrAddPos = (uint8_t*)presult + 4;
    return presult;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve

// @f4 0x141ba0690  bscore/BSTObjectArena.h:555
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x142aeea80  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:23
namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDefaultC {
class BSFixedString;

extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC();

// src: The initializer's string literal supplies the name.
void InitializeGenericFixedString()
{
    BSFixedString_ctor_char(&BSGeometrySegmentFlagData_SegmentBoneDefaultC, "Generic");
    atexit_atonexit(atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC);
}
}   // namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDefaultC

// @f4 0x142aeeab0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:24
namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDisabledC {
class BSFixedString;

extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSGeometrySegmentFlagData_SegmentBoneDisabledC()
{
    BSFixedString_ctor_char(&BSGeometrySegmentFlagData_SegmentBoneDisabledC, "Disabled");
    atexit_atonexit(atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC);
}
}   // namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDisabledC

// @f4 0x142aeeae0  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:19
namespace ns_init_BSGeometrySegmentData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGeometrySegmentData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGeometrySegmentData type by name.  src: STRING "BSGeometrySegmentData"
void init_BSGeometrySegmentData_ms_RTTI()
{
    NiRTTI_ctor(&BSGeometrySegmentData_ms_RTTI, "BSGeometrySegmentData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSGeometrySegmentData_ms_RTTI

// @f4 0x142bfdfd0
namespace ns_atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSGeometrySegmentFlagData_SegmentBoneDefaultC;
void BSFixedString_dtor(void *object);

void atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC() { BSFixedString_dtor(&BSGeometrySegmentFlagData_SegmentBoneDefaultC); }
}   // namespace ns_atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC

// @f4 0x142bfdfe0
namespace ns_atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC;
void BSFixedString_dtor(void *object);

void atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC() { BSFixedString_dtor(&BSGeometrySegmentFlagData_SegmentBoneDisabledC); }
}   // namespace ns_atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC
