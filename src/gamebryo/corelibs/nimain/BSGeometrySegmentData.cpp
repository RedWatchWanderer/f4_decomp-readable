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

// @f4 0x141b9a610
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

void BSGeometrySegmentFlagData_EnableAll(__int64 a0)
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
    v1003 = (__int64)((__int64)(a0));
    v1004 = (__int64)((__int64)(a0) + (__int64)48);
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

// @f4 0x141b9a840
namespace ns_BSGeometrySegmentFlagData_GetAllSegmentsAreEnabled {
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pString == arRHS.pString; }
    bool operator!=(const BSFixedString& arRHS) const { return pString != arRHS.pString; }
    const char* pString;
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

struct BSTScatterTableDefaultKVStorage
{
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

// @f4 0x141b9a900
namespace ns_BSGeometrySegmentFlagData_ApplyTo {
class BSGeometrySegmentSharedData;

class BSGeometrySegmentData {
public:
    struct Segment {
        unsigned int startIndex;
        unsigned int triangleCount;
        unsigned int mapping;
        unsigned int childCount;
        unsigned char disableCount;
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
            if (s.disableCount >= 1) {
                s.disableCount = 0;
                arData.bSegmentsChanged = true;
            }
        }
        SegmentVisitor visitor = { arData };
        BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e(SegmentDeltas.table, visitor);
    } else {
        for (unsigned i = 0; i < arData.uiTotalNumSegments; ++i) {
            BSGeometrySegmentData::Segment& s = arData.pSegments[i];
            const unsigned char previousCount = s.disableCount;
            if (previousCount == 0) {
                const unsigned char nextCount = s.disableCount + 1;
                s.disableCount = nextCount;
                if (s.disableCount > 0)
                    arData.bSegmentsChanged = true;

            }
        }
        SegmentVisitor visitor = { arData };
        BSTScatterTableBase_ForEachImpl_lambda_19397571(SegmentDeltas.table, visitor);
    }
    arData.UpdateDrawData();
}
}   // namespace ns_BSGeometrySegmentFlagData_ApplyTo

// @f4 0x141b9a9c0
namespace ns_BSGeometrySegmentFlagData_operator_assign {
void BSFixedString_operator_assign(unsigned __int64, unsigned __int64);
void BSTHashMapBase_CopyTo_uint_BSFixedString(unsigned __int64, unsigned __int64);

unsigned __int64 BSGeometrySegmentFlagData_operator_assign(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSFixedString_operator_assign(auiArg0 + 0x30, auiArg1 + 0x30);
	BSTHashMapBase_CopyTo_uint_BSFixedString(auiArg1, auiArg0);
	return auiArg0;
}
}   // namespace ns_BSGeometrySegmentFlagData_operator_assign

// @f4 0x141b9bbb0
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

struct BSGeometrySegmentData {
    void* vptr;
    char pad08[8];
    void* field10;
    void* field18;
    void* field20;
    char pad28[0x10];
    uint32_t field38;
};

// Saves the thread-local state slot on entry and restores it on exit.
struct StateGuard {
    int saved;
    StateGuard() : saved(etMemContextS) { etMemContextS = 0x3b; }
    ~StateGuard() { etMemContextS = saved; }
};

void* BSGeometrySegmentData_CreateClone(void* self, void* arg)
{
    StateGuard guard;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSGeometrySegmentData* other =
        (BSGeometrySegmentData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, 0);
    if (other) {
        NiObject_ctor(other);
        other->vptr = &BSGeometrySegmentData_vftable;
        memset(&other->field10, 0, sizeof(other->field10));
        other->field18 = nullptr;
        other->field20 = nullptr;
        other->field38 = 0;
        BSGeometrySegmentData_Init(other, 0, 0);
    } else {
        other = nullptr;
    }

    NiObject_CopyMembers(self, other, arg);
    BSGeometrySegmentData_CopyFrom(other, self);
    return other;
}
}   // namespace ns_BSGeometrySegmentData_CreateClone

// @f4 0x141b9bcb0
namespace ns_BSGeometrySegmentData_CopyMembers {
void NiObject_CopyMembers(void*, void*);
void BSGeometrySegmentData_CopyFrom(void*, void*);

void BSGeometrySegmentData_CopyMembers(void* apArg1, void* apArg2)
{
    NiObject_CopyMembers(apArg1, apArg2);
    BSGeometrySegmentData_CopyFrom(apArg2, apArg1);
}
}   // namespace ns_BSGeometrySegmentData_CopyMembers

// @f4 0x141b9c240
namespace ns_BSGeometrySegmentData_LinkObject {
void NiObject_LinkObject();

void BSGeometrySegmentData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_BSGeometrySegmentData_LinkObject

// @f4 0x141b9c250
namespace ns_BSGeometrySegmentData_RegisterStreamables {
void NiObject_RegisterStreamables();

void BSGeometrySegmentData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_BSGeometrySegmentData_RegisterStreamables

// @f4 0x141b9c260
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
    virtual uint64_t Write(const void* pvData, uint32_t uiSize);  // +0x30

    uint64_t m_uiBytesWritten;  // +0x8
};

class NiStream {
public:
    uint8_t m_unknown000[0x3a0];
    NiBinaryStream* m_pkWriter;  // +0x3a0
};

// One saved segment. The runtime size of the array elements is 0x14.
struct BSGeometrySegment {
    uint32_t m_uiStartIndex;     // +0x00
    uint32_t m_uiNumPrimitives;  // +0x04
    uint32_t m_uiStartVertex;    // +0x08
    uint32_t m_uiNumVertices;    // +0x0c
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
    BSGeometrySegmentSharedData* m_pkShared;      // +0x10
    BSGeometrySegment* m_pkSegments;              // +0x18
    uint8_t m_unknown020[0x0c];                   // +0x20
    uint32_t m_uiUnk2C;                           // +0x2c
    uint32_t m_uiSegmentCount;                    // +0x30
    uint32_t m_uiUnk34;                           // +0x34
};

struct BSGeometrySegmentSharedData {
    void SaveBinary(NiStream& kStream);
};

void BSGeometrySegmentData::SaveBinary(NiStream& kStream) {
    RemoveEmptySubSegments();
    NiObject::SaveBinary(kStream);

    {
        NiBinaryStream* pWriter = kStream.m_pkWriter;
        pWriter->m_uiBytesWritten += pWriter->Write(&m_uiUnk34, 4);
    }
    {
        NiBinaryStream* pWriter = kStream.m_pkWriter;
        pWriter->m_uiBytesWritten += pWriter->Write(&m_uiUnk2C, 4);
    }
    {
        NiBinaryStream* pWriter = kStream.m_pkWriter;
        pWriter->m_uiBytesWritten += pWriter->Write(&m_uiSegmentCount, 4);
    }

    for (uint32_t i = 0; i < m_uiSegmentCount; ++i) {
        BSGeometrySegment* pSegment = &m_pkSegments[i];
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiStartIndex, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiNumPrimitives, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiStartVertex, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiNumVertices, 4);
        }
    }

    if (m_pkShared)
        m_pkShared->SaveBinary(kStream);
}
}   // namespace ns_BSGeometrySegmentData_SaveBinary

// @f4 0x141b9c3d0
namespace ns_BSGeometrySegmentData_IsEqual {
void NiObject_IsEqual();

void BSGeometrySegmentData_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_BSGeometrySegmentData_IsEqual

// @f4 0x141b9c4b0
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
    uint64_t m_uField10;   // +0x10
    uint64_t m_uField18;   // +0x18
    uint64_t m_uField20;   // +0x20
    uint8_t m_pad028[0x10];
    uint32_t m_uField38;   // +0x38
};

// Constructs the geometry segment data.  src: RTTI (BSGeometrySegmentData)
BSGeometrySegmentData* BSGeometrySegmentData_ctor(BSGeometrySegmentData* self)
{
    NiObject_ctor(self);
    self->m_pVTable = BSGeometrySegmentData_vftable;

    uint64_t* pField10 = &self->m_uField10;
    *pField10 = 0;
    self->m_uField18 = 0;
    self->m_uField20 = 0;
    self->m_uField38 = 0;

    BSGeometrySegmentData_Init(self, 0, 0);
    return self;
}
}   // namespace ns_BSGeometrySegmentData_ctor

// @f4 0x141b9c500
namespace ns_BSGeometrySegmentData_ctor_BSTSmartPointer {
extern "C" void NiObject_ctor(void* self);
extern "C" void BSGeometrySegmentData_Init(void* self, uint32_t a, uint32_t b);
extern "C" void BSGeometrySegmentSharedData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSGeometrySegmentData_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    void* vftable;
    uint8_t unk08[8];
    void* unk10;
    void* unk18;
    void* unk20;
    uint8_t unk28[0x10];
    uint32_t unk38;
};

extern "C" Cls* BSGeometrySegmentData_ctor_BSTSmartPointer(Cls* self, uint32_t a, uint32_t b, void** src)
{
    NiObject_ctor(self);
    self->vftable = &BSGeometrySegmentData_vftable;
    void* p = *src;
    self->unk10 = p;
    RefCounted* q = static_cast<RefCounted*>(*src);
    if (q != nullptr) {
        _InterlockedIncrement(&q->refCount);
    }
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->unk38 = 0;
    BSGeometrySegmentData_Init(self, a, b);
    RefCounted* r = static_cast<RefCounted*>(*src);
    if (r != nullptr) {
        if (_InterlockedDecrement(&r->refCount) == 0) {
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

// @f4 0x141b9c5c0
namespace ns_BSGeometrySegmentData_ctor_uint {
extern "C" {
void NiObject_ctor(void* obj);
void BSGeometrySegmentData_Init(void* obj, uint32_t a, uint32_t b);
extern char BSGeometrySegmentData_vftable;
}

struct BSGeometrySegmentData {
    void* vptr;
    char pad08[8];
    void* field10;
    void* field18;
    void* field20;
    char pad28[0x10];
    uint32_t field38;
};

// Constructs a geometry segment record and registers it with the segment table.
BSGeometrySegmentData* BSGeometrySegmentData_ctor_uint(BSGeometrySegmentData* self, uint32_t a, uint32_t b)
{
    NiObject_ctor(self);
    self->vptr = &BSGeometrySegmentData_vftable;
    memset(&self->field10, 0, sizeof(self->field10));
    self->field18 = nullptr;
    self->field20 = nullptr;
    self->field38 = 0;
    BSGeometrySegmentData_Init(self, a, b);
    return self;
}
}   // namespace ns_BSGeometrySegmentData_ctor_uint

// @f4 0x141b9c620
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

struct Shared
{
    volatile long refCount;
};

void BSGeometrySegmentSharedData_dtor(Shared* shared) throw();

// src: RTTI (vtable ??_7BSGeometrySegmentData@@6B@)
class BSGeometrySegmentData : public NiRefObject
{
public:
    virtual ~BSGeometrySegmentData() throw();

    Shared* shared;   // 0x10
    void* buffer1;              // 0x18
    void* buffer2;              // 0x20
};

BSGeometrySegmentData::~BSGeometrySegmentData() throw()
{
    Free(buffer1);
    Free(buffer2);
    Shared* p = shared;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
    {
        BSGeometrySegmentSharedData_dtor(p);
        Free(p);
    }
}
}   // namespace ns_BSGeometrySegmentData_dtor

// @f4 0x141b9c710
namespace ns_BSGeometrySegmentData_CopyFrom {
class MemoryManager {
public:
  void *Allocate(size_t size, unsigned alignment, bool aligned);
  void Deallocate(void *ptr, bool aligned);
};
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
    unsigned start, count, parent, children;
    bool enabled;
    Segment() : start(0), count(0), parent(~0u), children(0), enabled(false) {}
  };
  struct DrawData : SegmentAllocation { unsigned start, count; };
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
  for (unsigned i=0;i<uiTotalNumSegments;++i)
    pSegments[i]=arOther.pSegments[i];
  uiTotalNumPrimitives=arOther.uiTotalNumPrimitives;
  bIgnoreSegments=arOther.bIgnoreSegments;
  memset(pSegmentDrawData,0,sizeof(DrawData)*uiTotalNumSegments);
  uiNumDraws=0;
  bSegmentsChanged=true;
}
}   // namespace ns_BSGeometrySegmentData_CopyFrom

// @f4 0x141b9c940
namespace ns_BSGeometrySegmentData_AdjustSegmentData {
struct GeometrySegment {
    unsigned firstIndex, triangles, parent, children, flags;
    void clear() {
        firstIndex = 0;
        triangles = 0;
    }
};

struct SegmentMap {
    void *metadata[3];
    unsigned *indices;
};

struct BSGeometrySegmentData {
    void *vtable;
    unsigned references;
    SegmentMap *map;
    GeometrySegment *segments;
    void *materials;
    unsigned capacity, segmentCount, totalCount, materialCount, defaultSegment;
    bool dirty;

    unsigned locate(unsigned segment, unsigned child = 0xff) const {
        segment = segment == defaultSegment ? 0u : segment;
        unsigned index = ~0u;
        if (segment < segmentCount) {
            if (map) {
                unsigned first = map->indices[segment];
                if (child == 0xff)
                    index = first;
                else if (segments[first].children > child)
                    index = (1 + child) + first;
            } else if (child == 0xff)
                index = segment;
        }
        return index;
    }
    void AdjustSegmentData(unsigned segment, unsigned child, unsigned triangles, bool reset);
};

void BSGeometrySegmentData::AdjustSegmentData(unsigned segment, unsigned child, unsigned triangles,
                                          bool reset) {
    bool subsegment = child != 0xff;
    unsigned selected = locate(segment, child);
    GeometrySegment &entry = segments[selected];
    unsigned parent = entry.parent;
    if (reset) {
        entry.firstIndex = 0;
        for (unsigned i = 0; i < totalCount; ++i) {
            GeometrySegment &part = segments[i];
            if (i == selected || i == parent) {
                part.firstIndex = 0;
                part.triangles = triangles;
            } else
                part.clear();
        }
        if (entry.children > 0)
            segments[locate(segment) + 1].triangles = triangles;
    } else {
        unsigned delta = triangles - entry.triangles;
        entry.triangles = triangles;
        unsigned indices = 3 * delta;
        if (parent != ~0u) {
            GeometrySegment &owner = segments[parent];
            owner.triangles += delta;
            unsigned end = parent + 1 + owner.children;
            for (unsigned i = selected + 1; i < end; ++i)
                segments[i].clear();
        }
        if (entry.children) {
            unsigned last = entry.firstIndex / 3 + triangles;
            unsigned begin = selected + 1;
            unsigned end = begin + entry.children;
            for (unsigned i = begin; i < end; ++i) {
                GeometrySegment &part = segments[i];
                unsigned first = part.firstIndex / 3;
                unsigned stop = first + part.triangles;
                if (first >= last)
                    part.clear();
                else if (stop > last)
                    part.triangles = last - first;
            }
        }
        if (subsegment || segment < segmentCount - 1) {
            unsigned next = subsegment ? selected + 1 : locate(segment + 1);
            for (unsigned i = next; i < totalCount; ++i)
                segments[i].firstIndex += indices;
        }
    }
    dirty = true;
}
}   // namespace ns_BSGeometrySegmentData_AdjustSegmentData

// @f4 0x141b9cba0
namespace ns_BSGeometrySegmentData_IsValid {
// Checks that the segment tree of a geometry is consistent: every parent and child index is in range, children
// follow their parent and fit inside it, and the shared sub-index table names only top-level segments.

// One segment of a geometry's index buffer.  src: reasoned name
struct BSGeometrySegment {
    uint32_t startIndex;     // src: reasoned name
    uint32_t numPrimitives;  // src: reasoned name
    uint32_t parentIndex;    // src: reasoned name
    uint32_t numChildren;    // src: reasoned name
    uint32_t unk10;
};

// The per-geometry table of top-level segments.  src: reasoned name
struct BSGeometrySegmentSharedData {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t numTopLevelSegments;  // src: reasoned name
    uint32_t numSegments;          // src: reasoned name
    uint32_t* topLevelSegments;    // src: reasoned name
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
    BSGeometrySegmentSharedData* sharedData;  // src: reasoned name
    BSGeometrySegment* segments;              // src: reasoned name
    uint64_t unk20;
    uint32_t unk28;
    uint32_t numTopLevelSegments;  // src: reasoned name
    uint32_t numSegments;          // src: reasoned name
};

// src: PC_PDB_2019 0x141b9cba0
bool BSGeometrySegmentData::IsValid() const
{
    if (numTopLevelSegments > numSegments) {
        return false;
    }
    if (numTopLevelSegments < numSegments && !sharedData) {
        return false;
    }
    for (uint32_t i = 0; i < numSegments; ++i) {
        const BSGeometrySegment& segment = segments[i];
        if (segment.parentIndex != kNoParent) {
            if (segment.parentIndex >= numSegments || segment.numChildren != 0) {
                return false;
            }
        }
        if (segment.numChildren >= numSegments) {
            return false;
        }
        if (segment.parentIndex != kNoParent) {
            const BSGeometrySegment& parent = segments[segment.parentIndex];
            if (parent.numPrimitives < segment.numPrimitives) {
                return false;
            }
            if (segment.numPrimitives != 0 && parent.startIndex > segment.startIndex) {
                return false;
            }
        }
        uint32_t firstChild = i + 1;
        if (segment.numChildren != 0) {
            for (uint32_t child = firstChild; child < firstChild + segment.numChildren; ++child) {
                if (child >= numSegments || segments[child].parentIndex != i) {
                    return false;
                }
            }
        }
        if (sharedData) {
            if (sharedData->numTopLevelSegments != numTopLevelSegments || sharedData->numSegments != numSegments) {
                return false;
            }
            for (uint32_t j = 0; j < numTopLevelSegments; ++j) {
                uint32_t index = sharedData->topLevelSegments[j];
                if (index >= numSegments || segments[index].parentIndex != kNoParent) {
                    return false;
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSGeometrySegmentData_IsValid

// @f4 0x141b9cd00
namespace ns_BSGeometrySegmentData_EnableAllSegments {
struct BSGeometrySegmentData_EnableAllSegments_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t data;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c;
};

extern "C" void BSGeometrySegmentData_EnableAllSegments(BSGeometrySegmentData_EnableAllSegments_Struct* self)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            uint8_t* entry = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(i) * 0x14;
            if (entry[0x10] >= 1) {
                entry[0x10] = 0;
                self->unk3c = 1;
            }
            ++i;
        } while (i < self->count);
    }
}
}   // namespace ns_BSGeometrySegmentData_EnableAllSegments

// @f4 0x141b9cd40
namespace ns_BSGeometrySegmentData_DisableAllSegments {
class NiObject : public NiRefObject {};
class BSGeometrySegmentSharedData;

class BSGeometrySegmentData : public NiObject {
public:
    struct Segment {
        unsigned int startIndex;
        unsigned int numPrimitives;
        unsigned int parentIndex;
        unsigned int childCount;
        unsigned char disableCount;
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
    for (unsigned int i = 0; i < uiTotalNumSegments; ++i) {
        unsigned char& count = pSegments[i].disableCount;
        const unsigned char previous = count;
        if (count == 0) {
            ++count;
            if (previous == 0 && count > previous)
                bSegmentsChanged = true;
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_DisableAllSegments

// @f4 0x141b9cd80
namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBone {
// One hashed name entry in the index table.  src: reasoned name
struct NameEntry {
    char pad00[4];
    uint32_t hash;      // +0x04
    char pad08[0x20];
};

// The per-object index: a name-to-slot map and the entries it names.
// src: reasoned name
struct NameIndex {
    char pad00[0x18];
    uint32_t* slots;       // +0x18
    NameEntry* entries;    // +0x20
};

// One object's range of entries: the count sits at 0xC of a 0x14-byte record.
// src: reasoned name
struct RangeEntry {
    char pad00[0xC];
    uint32_t count;        // +0x0C
    uint32_t extra;        // +0x10
};

// The stream object this lookup runs on.  src: reasoned name
struct NameTable {
    char pad00[0x10];
    NameIndex* index;      // +0x10
    RangeEntry* ranges;    // +0x18
    char pad20[0xC];
    uint32_t rangeCount;   // +0x2C
    char pad30[8];
    uint32_t defaultSlot;  // +0x38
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
void BSGeometrySegmentData_GetSubSegmentIndicesForBone(NameTable* self, uint32_t index, void* argument, void* context)
{
    const void* name = BSFixedString_QString(argument);
    uint32_t hash;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, name, 1, 0);

    if (index == self->defaultSlot)
        index = 0;

    uint32_t slot = 0xFFFFFFFF;
    if (index < self->rangeCount)
        slot = self->index ? self->index->slots[index] : index;

    uint32_t first = slot + 1;
    uint32_t end = self->ranges[slot].count + first;

    for (uint32_t i = first; i < end; ++i)
    {
        if (self->index->entries[i].hash == hash)
        {
            uint32_t* found = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(context);
            if (found)
                *found = i - first;
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBone

// @f4 0x141b9ce60
namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBoneName {
struct Name {
  const char *value;
};
struct SegmentNames {};
const char *BSGeometrySegmentFlagData_GetSegmentBoneName(SegmentNames *, unsigned);
void BSFixedString_ctor_char(Name *, const char *);
void BSFixedString_dtor(Name *);
extern const char *BSGeometrySegmentFlagData_SegmentBoneDefaultC;
struct SegmentMapping {
  char geometry[0x18];
  unsigned *indices;
  void *segmentState;
  SegmentNames names;
};
struct Segment {
  unsigned first, start, flags, count, bone;
};
struct Segments {
  char header[0x10];
  SegmentMapping *mapping;
  Segment *segments;
  char meshState[0xc];
  unsigned count;
  char indexState[8];
  unsigned root;
};
struct ScrapHeap;
void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);
struct Block {
  unsigned values[32];
  Block *next;
};
struct IndexIter {
  unsigned *position;
  Block *block;
  IndexIter(unsigned *p, Block *b) : position(p), block(b) {}
  IndexIter(const IndexIter &rhs) : position(rhs.position), block(rhs.block) {}
  void next() {
    ++position;
    if (position >= block->values + 32) {
      block = block->next;
      if (block)
        position = block->values;
    }
  }
};
struct IndexList {
  ScrapHeap *heap;
  Block *head, **tailLink, *tail, *freeList;
  unsigned *write, *read;
  unsigned count;
  IndexIter end() const {
    unsigned *p = write;
    if (tail && p >= tail->values + 32 && tail->next)
      p = tail->next->values;
    return IndexIter(p, 0);
  }
  IndexIter begin() const {
    return read == write ? end() : IndexIter(head ? read : 0, head);
  }
};
// src: REASONED, segment-name lookup and unique index collection.
void CollectMatchingSubsegments(Segments *geometry, unsigned segment,
                                const Name &name, IndexList *out,
                                bool allowDefault) {
  unsigned index = segment == geometry->root ? 0 : segment;
  unsigned mapped = ~0u;
  if (index < geometry->count)
    mapped = geometry->mapping ? geometry->mapping->indices[index] : index;
  unsigned count = geometry->segments[mapped].count;
  for (unsigned i = 0; i < count; ++i) {
    Name bone;
    BSFixedString_ctor_char(&bone,
                  BSGeometrySegmentFlagData_GetSegmentBoneName(&geometry->mapping->names,
                                ((segment & 255) << 16) | ((i & 255) << 8)));
    if (bone.value == name.value ||
        (allowDefault && bone.value == BSGeometrySegmentFlagData_SegmentBoneDefaultC)) {
      IndexIter it = out->begin();
      IndexIter end = out->end();
      bool found = false;
      for (; it.position != end.position; it.next())
        if (*it.position == i) {
          found = true;
          break;
        }
      if (!found) {
        if (!out->tail || out->write == out->tail->values + 32) {
          Block *block = out->freeList;
          if (block)
            out->freeList = block->next;
          else
            block = static_cast<Block *>(
                ScrapHeap_Allocate(out->heap, sizeof(Block), 16));
          if (block) {
            block->next = 0;
            *out->tailLink = block;
            out->tailLink = &block->next;
          } else
            block = 0;
          out->tail = block;
          out->write = reinterpret_cast<unsigned *>(block);
          if (!out->read)
            out->read = out->write;
        }
        ++out->count;
        new (out->write++) unsigned(i);
      }
    }
    BSFixedString_dtor(&bone);
  }
}
}   // namespace ns_BSGeometrySegmentData_GetSubSegmentIndicesForBoneName

// @f4 0x141b9d0a0
namespace ns_BSGeometrySegmentData_SetSegmentData {
struct SlotEntry {
    uint32_t value;
    uint32_t length;
    uint32_t unk08;
    uint32_t limit;
    uint32_t unk10;
};

struct IndexMap {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t* indices;
};

struct SlotList_BSGeometrySegmentData_SetSegmentData {
    void* unk00;
    void* unk08;
    IndexMap* map;
    SlotEntry* slots;
    void* unk20;
    uint32_t unk28;
    uint32_t count;
    uint32_t unk30;
    uint32_t total;
    uint32_t emptyIndex;
    uint8_t dirty;

    void BSGeometrySegmentData_SetSegmentData(uint32_t index, uint32_t part, uint32_t value, uint32_t length);
};

void SlotList_BSGeometrySegmentData_SetSegmentData::BSGeometrySegmentData_SetSegmentData(uint32_t index, uint32_t part, uint32_t value, uint32_t length)
{
    if (index == emptyIndex)
        index = 0;
    uint32_t found = 0xffffffff;
    if (index < count) {
        if (map) {
            uint32_t first = map->indices[index];
            if (part == 0xff)
                found = first;
            else if (slots[first].limit > part)
                found = first + part + 1;
        } else if (part == 0xff) {
            found = index;
        }
    }
    SlotEntry* entry = &slots[found];
    if (part == 0xff)
        total += length - entry->length;
    entry->value = value;
    entry->length = length;
    dirty = 1;
}
}   // namespace ns_BSGeometrySegmentData_SetSegmentData

// @f4 0x141b9d130
namespace ns_BSGeometrySegmentData_SetSegmentEmpty {
struct EntryIndexMap
{
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    void* metadata;
    uint32_t* entryIndices;
};

struct EntryHeader
{
    uint32_t state;
    uint32_t weight;
};

struct SectionEntry
{
    EntryHeader header;
    uint32_t firstChild;
    uint32_t childCount;
    uint32_t flags;

    void ClearHeader()
    {
        header.state = 0;
        header.weight = 0;
    }
};

struct SectionTable
{
    void* dispatch;
    void* allocator;
    EntryIndexMap* mapping;
    SectionEntry* entries;
    uint32_t entryCapacity;
    uint32_t sectionCapacity;
    uint32_t entryCount;
    uint32_t sectionCount;
    uint32_t flags;
    uint32_t totalWeight;
    uint32_t defaultSection;
    bool dirty;
};

void BSGeometrySegmentData_SetSegmentEmpty(SectionTable* table, uint32_t section, uint32_t child)
{
    const uint32_t wholeSection = 0xff;
    if (section == table->defaultSection)
    {
        section = 0;
    }
    if (section >= table->sectionCount)
    {
        return;
    }

    EntryIndexMap* mapping = table->mapping;
    if (mapping)
    {
        section = mapping->entryIndices[section];
        if (child != wholeSection)
        {
            if (table->entries[section].childCount <= child)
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
        SectionEntry& entry = table->entries[section];
        if (child == wholeSection)
        {
            table->totalWeight -= entry.header.weight;
        }
        entry.ClearHeader();
        table->dirty = true;
    }
}
}   // namespace ns_BSGeometrySegmentData_SetSegmentEmpty

// @f4 0x141b9d1b0
namespace ns_BSGeometrySegmentData_SetAllSegmentsEmpty {
class BSGeometrySegmentData;

struct ClearSegmentFunctor
{
    BSGeometrySegmentData* self;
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
        unsigned int* segmentStarts;
    };

    struct DrawRange
    {
        unsigned int startIndex;
        unsigned int primitiveCount;
    };

    struct Segment
    {
        DrawRange range;
        unsigned int parentIndex;
        unsigned int subSegmentCount;
        unsigned int flags;
    };

    unsigned int GetSegmentIndex(unsigned int segmentID, unsigned int subSegmentID) const;
    void SetSegmentEmpty(unsigned int segmentID, unsigned int subSegmentID);

    unsigned char objectData[0x10];
    SharedData* sharedData;
    Segment* segments;
    unsigned char drawData[0xc];
    unsigned int segmentCount;
    unsigned int totalSegmentCount;
    unsigned int totalPrimitiveCount;
    unsigned int rootSegmentID;
    bool drawDataDirty;
};

inline unsigned int BSGeometrySegmentData::GetSegmentIndex(unsigned int segmentID, unsigned int subSegmentID) const
{
    if (segmentID == rootSegmentID) {
        segmentID = 0;
    }
    if (segmentID >= segmentCount) {
        return AllSegments;
    }
    if (sharedData) {
        segmentID = sharedData->segmentStarts[segmentID];
        if (subSegmentID != WholeSegment) {
            if (segments[segmentID].subSegmentCount <= subSegmentID) {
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
        Segment& segment = segments[index];
        if (subSegmentID == WholeSegment) {
            totalPrimitiveCount -= segment.range.primitiveCount;
        }
        segment.range.startIndex = 0;
        segment.range.primitiveCount = 0;
        drawDataDirty = true;
    }
}

// src: PC_PDB_2019 0x141b9d1b0
void BSGeometrySegmentData::SetAllSegmentsEmpty(unsigned int segmentID)
{
    const ClearSegmentFunctor clear = { this };
    if (segmentID != AllSegments) {
        clear.BSGeometrySegmentData_lambda_dbb55ffc_operator_call(segmentID);
        return;
    }

    for (unsigned int index = 0; index < segmentCount; ++index) {
        const Segment& segment = segments[sharedData ? sharedData->segmentStarts[index] : index];
        for (unsigned int subSegmentID = 0; subSegmentID < segment.subSegmentCount; ++subSegmentID) {
            SetSegmentEmpty(index, subSegmentID);
        }
        SetSegmentEmpty(index, WholeSegment);
    }
}
}   // namespace ns_BSGeometrySegmentData_SetAllSegmentsEmpty

// @f4 0x141b9d300
namespace ns_BSGeometrySegmentData_SetSegmentDisableCount {
struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xc];
    uint32_t field2c;
    uint8_t unk30[0x8];
    uint32_t field38;
};

extern "C" void BSGeometrySegmentData_SetSegmentDisableCount(Cls* self, uint32_t index, uint32_t a3, uint8_t value)
{
    uint32_t idx = index;
    if (idx == self->field38) {
        idx = 0;
    }
    if (idx >= self->field2c) {
        return;
    }
    void* p = self->ptr10;
    if (p != nullptr) {
        uint32_t* table = *reinterpret_cast<uint32_t**>(static_cast<uint8_t*>(p) + 0x18);
        uint32_t v = table[idx];
        if (a3 == 0xFF) {
            idx = v;
        } else {
            uint8_t* base = static_cast<uint8_t*>(self->ptr18);
            uint64_t off = static_cast<uint64_t>(v) * 5;
            if (*reinterpret_cast<uint32_t*>(base + off * 4 + 0xC) <= a3) {
                return;
            }
            idx = v + 1 + a3;
        }
    } else {
        if (a3 != 0xFF) {
            return;
        }
    }
    if (idx == 0xFFFFFFFF) {
        return;
    }
    uint8_t* base = static_cast<uint8_t*>(self->ptr18);
    uint64_t off = static_cast<uint64_t>(idx) * 5;
    *reinterpret_cast<uint8_t*>(base + off * 4 + 0x10) = value;
}
}   // namespace ns_BSGeometrySegmentData_SetSegmentDisableCount

// @f4 0x141b9d370
namespace ns_BSGeometrySegmentData_EnableSegment {
// src: PC_PDB_2019 0x141b9d370

struct SegmentMap {
    uint8_t unk00[0x18];
    uint32_t* indices;
};

struct Segment {
    uint32_t startIndex;
    uint32_t numTris;
    uint32_t parentIdx;
    uint32_t numSubSegments;
    uint8_t unk10;
    uint8_t unk11[3];
};

class BSGeometrySegmentData {
public:
    void EnableSegment(uint32_t seg, uint32_t sub, bool enable);

    uint8_t unk00[0x10];
    SegmentMap* map;
    Segment* segments;
    uint8_t unk20[0xc];
    uint32_t numSegments;
    uint8_t unk30[8];
    uint32_t specialIdx;
    uint8_t dirty;

    inline uint32_t getSegIdx(uint32_t seg, uint32_t sub) {
        if (seg == specialIdx) {
            seg = 0;
        }
        if (seg >= numSegments) {
            return (uint32_t)-1;
        }
        if (map) {
            uint32_t m = map->indices[seg];
            if (sub == 0xff) {
                return m;
            }
            if (segments[m].numSubSegments > sub) {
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

void BSGeometrySegmentData::EnableSegment(uint32_t seg, uint32_t sub, bool enable) {
    while (true) {
        uint32_t idx = getSegIdx(seg, sub);
        if (idx == (uint32_t)-1) {
            return;
        }
        Segment* s = &segments[idx];
        if (s->unk10 <= 0) {
            return;
        }
        s->unk10 = 0;
        dirty = 1;
        if (s->parentIdx != (uint32_t)-1) {
            uint32_t numSub = segments[s->parentIdx].numSubSegments;
            for (uint32_t j = 0; j < numSub; ++j) {
                uint32_t subIdx = getSegIdx(seg, j);
                if (subIdx == (uint32_t)-1 || segments[subIdx].unk10 != 0) {
                    return;
                }
            }
            enable = false;
            sub = 0xff;
        } else {
            if (enable && s->parentIdx == (uint32_t)-1 && sub == 0xff) {
                for (uint32_t j = 0; j < s->numSubSegments; ++j) {
                    EnableSegment(seg, j, false);
                }
            }
            return;
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_EnableSegment

// @f4 0x141b9d510
namespace ns_BSGeometrySegmentData_DisableSegment {
struct IndexMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t* indices;  // 18
};

struct NodeEntry
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t parent;       // 08
    uint32_t childCount;  // 0C
    uint8_t refCount;     // 10
    uint8_t pad11;
    uint16_t pad12;
};

struct NodeTable
{
    uint64_t unk00;
    uint64_t unk08;
    IndexMap* map;          // 10
    NodeEntry* entries;     // 18
    uint64_t unk20;
    uint32_t unk28;
    uint32_t count;         // 2C
    uint64_t unk30;
    uint32_t rootId;        // 38
    bool dirty;             // 3C

    uint32_t GetIndex(uint32_t id, uint32_t child) const
    {
        uint32_t index = (id == rootId) ? 0 : id;
        if (index >= count)
            return 0xFFFFFFFF;
        if (map) {
            index = map->indices[index];
            if (child != 0xFF) {
                if (entries[index].childCount <= child)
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

void NodeTable::BSGeometrySegmentData_DisableSegment(uint32_t id, uint32_t child, bool includeChildren)
{
    uint32_t index = GetIndex(id, child);
    if (index == 0xFFFFFFFF)
        return;
    NodeEntry* entry = &entries[index];
    if (++entry->refCount == 0)
        return;
    dirty = true;
    if (child != 0xFF) {
        uint32_t parentIndex = GetIndex(id, 0xFF);
        if (parentIndex != 0xFFFFFFFF && entries[parentIndex].refCount == 0)
            BSGeometrySegmentData_DisableSegment(id, 0xFF, false);
    }
    if (includeChildren && entry->parent == -1) {
        for (uint32_t i = 0; i < entry->childCount; ++i)
            BSGeometrySegmentData_DisableSegment(id, i, false);
    }
}
}   // namespace ns_BSGeometrySegmentData_DisableSegment

// @f4 0x141b9d650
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
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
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
        unsigned int uiNumSubSegments;
        bool bDisabled;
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
                if (pSegments[uiIndex].uiNumSubSegments > auiSubSegmentIndex)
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
    return uiIndex != INVALID_INDEX && !pSegments[uiIndex].bDisabled;
}
}   // namespace ns_BSGeometrySegmentData_GetSegmentEnabled

// @f4 0x141b9d6c0
namespace ns_BSGeometrySegmentData_GetSegmentEmpty {
// src: PC_PDB_2019 0x141b9d6c0

class BSGeometrySegmentSharedData
{
public:
    char pad00[0x18];
    unsigned int* pSegmentIndices;
};

class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int field_8;
        unsigned int uiSubSegmentCount;
        unsigned char uiDisableCount;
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
        auiSegmentIndex = spSharedData->pSegmentIndices[auiSegmentIndex];
        if (auiSubSegmentIndex != 0xFF)
        {
            if (pSegments[auiSegmentIndex].uiSubSegmentCount <= auiSubSegmentIndex)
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

// @f4 0x141b9d730
namespace ns_BSGeometrySegmentData_GetStartIndex {
// BSGeometrySegmentData_GetStartIndex: resolves an entry of a table addressed by a two-level index.
// Unknown real name; kept as a placeholder.

// One 20-byte table entry. Only the result value and the sub-entry count are used.
struct TableEntry
{
    int           value;   // +0x00  value handed back for this entry
    int           unk04;   // +0x04
    int           unk08;   // +0x08
    unsigned int  count;   // +0x0c  number of sub-entries that follow
    int           unk10;   // +0x10
};

// Mapping from a top-level index to a first table entry.
struct TableIndexMap
{
    unsigned char pad00[0x18];
    unsigned int* items;   // +0x18
};

// The owning table.
struct IndexTable
{
    unsigned char pad00[0x10];
    TableIndexMap* map;      // +0x10  optional index map
    TableEntry*    entries;  // +0x18
    unsigned char  pad20[0x0c];
    unsigned int   count;    // +0x2c  number of top-level indices
    unsigned char  pad30[0x08];
    unsigned int   special;  // +0x38  index treated as 0
    unsigned char  pad3c[0x01];
    unsigned char  locked;   // +0x3d  when set, nothing resolves
};

int BSGeometrySegmentData_GetStartIndex(IndexTable* table, unsigned int index, unsigned int sub)
{
    int result = 0;
    unsigned int id;

    if (table->locked)
        goto done;
    if (index == table->special)
        index = 0;
    if (index >= table->count)
        goto done;

    if (table->map)
    {
        id = table->map->items[index];
        if (sub != 0xff)
        {
            if (table->entries[id].count <= sub)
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
    result = table->entries[id].value;
done:
    return result;
}
}   // namespace ns_BSGeometrySegmentData_GetStartIndex

// @f4 0x141b9d7a0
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
        uint32_t uiField08;   // not read here; name unknown
        uint32_t uiNumSubSegments;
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
                    if (pSegments[uiIndex].uiNumSubSegments > auiSubSegmentIndex)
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

// @f4 0x141b9d810
namespace ns_BSGeometrySegmentData_GetSubSegmentCount {
struct BSGeometrySegmentData_GetSubSegmentCount_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
};

extern "C" uint32_t BSGeometrySegmentData_GetSubSegmentCount(BSGeometrySegmentData_GetSubSegmentCount_Struct* self, uint32_t index)
{
    uint32_t idx = index;
    if (idx == self->unk38) {
        idx = 0;
    }
    uint32_t result = 0xFFFFFFFF;
    if (idx < self->unk2c) {
        void* p = self->unk10;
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
}   // namespace ns_BSGeometrySegmentData_GetSubSegmentCount

// @f4 0x141b9d860
namespace ns_BSGeometrySegmentData_GetUserIndex {
struct BSGeometrySegmentSharedData
{
    struct Row { unsigned value; unsigned unk04[9]; };
    char unk00[0x18];
    unsigned* indices;
    Row* rows;
};
class BSGeometrySegmentData
{
public:
    struct Segment { unsigned unk00; unsigned unk04; unsigned unk08; unsigned count; unsigned unk10; };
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
            unsigned idx = shared->indices[seg];
            if (auiSubSegmentIndex == 0xff || pSegments[idx].count > auiSubSegmentIndex)
            {
                if (auiSubSegmentIndex != 0xff)
                    idx += auiSubSegmentIndex + 1;
                if (idx != 0xffffffffu)
                    return shared->rows[idx].value;
            }
        }
    }
    return 0xff;
}
}   // namespace ns_BSGeometrySegmentData_GetUserIndex

// @f4 0x141b9d8c0
namespace ns_BSGeometrySegmentData_GetSubSegmentIndex {
// src: PC_PDB_2019 0x141b9d8c0

class BSGeometrySegmentData {
public:
    struct SubSegment {
        uint32_t m_id;
        uint32_t m_unk4[9];
    };

    struct Data {
        void* m_unk0[3];
        uint32_t* m_segIndices;
        SubSegment* m_subSegments;
    };

    struct Segment {
        uint32_t m_unk0[3];
        uint32_t m_numSubSegments;
        uint32_t m_unk10;
    };

    void* m_unk0[2];
    Data* m_data;
    Segment* m_segments;
    void* m_unk20;
    uint32_t m_unk28;
    uint32_t m_numSegments;
    uint32_t m_unk30;
    uint32_t m_unk34;
    uint32_t m_sentinel;

    unsigned int GetSubSegmentIndex(unsigned int aSegIdx, unsigned int aSubIdx) const;
};

unsigned int BSGeometrySegmentData::GetSubSegmentIndex(unsigned int aSegIdx, unsigned int aSubIdx) const {
    Data* data = m_data;
    if (data) {
        if (aSegIdx == m_sentinel) {
            aSegIdx = 0;
        }
        uint32_t idx = 0xffffffff;
        if (aSegIdx < m_numSegments) {
            idx = data->m_segIndices[aSegIdx];
        }

        uint32_t start = idx + 1;
        uint32_t end = start + m_segments[idx].m_numSubSegments;
        for (uint32_t i = start; i < end; ++i) {
            if (data->m_subSegments[i].m_id == aSubIdx) {
                return i - start;
            }
        }
        return 0xff;
    }
    return 0xff;
}
}   // namespace ns_BSGeometrySegmentData_GetSubSegmentIndex

// @f4 0x141b9d950
namespace ns_BSGeometrySegmentData_IsSubSegmentCuttable {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
unsigned __int64 BSGeometrySegmentFlagData_GetSegmentBoneName(unsigned __int64, unsigned int);
unsigned char operator_ne_char_BSFixedString(unsigned __int64, void*);

unsigned char BSGeometrySegmentData_IsSubSegmentCuttable(Object* apThis, unsigned char auiArg1, unsigned char auiArg2)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned __int64 r0 = BSGeometrySegmentFlagData_GetSegmentBoneName(v0 + 0x28, (((unsigned char)auiArg1 << 8) | (unsigned char)auiArg2) << 8);
	return operator_ne_char_BSFixedString(r0, BSGeometrySegmentFlagData_SegmentBoneDisabledC);

	}
	return 1;
}
}   // namespace ns_BSGeometrySegmentData_IsSubSegmentCuttable

// @f4 0x141b9d9a0
namespace ns_BSGeometrySegmentData_GetSegmentIDFromTriIndex {
class BSGeometrySegmentSharedData {
public:
    unsigned char prefix[0x18];
    unsigned int* segmentIndices;
};

class BSGeometrySegmentData {
public:
    unsigned int GetSegmentIDFromTriIndex(unsigned int triangleIndex);

private:
    struct Segment {
        unsigned int startIndex;
        unsigned int primitiveCount;
        unsigned int parentIndex;
        unsigned int subSegmentCount;
        unsigned char flags;
    };

    unsigned char objectHeader[0x10];
    BSGeometrySegmentSharedData* sharedData;
    Segment* segments;
    unsigned char drawData[0xc];
    unsigned int segmentCount;
    unsigned int totalSegmentCount;
    unsigned int totalPrimitiveCount;
    unsigned int firstSegmentAlias;
};

// src: PC_PDB_2019 0x141b9d9a0
unsigned int BSGeometrySegmentData::GetSegmentIDFromTriIndex(unsigned int triangleIndex)
{
    const unsigned int noSubSegment = 0xff;
    const unsigned int invalidIndex = static_cast<unsigned int>(-1);
    unsigned int segmentID = 0xffff00;
    unsigned int subSegmentID = noSubSegment;

    for (unsigned int segmentIndex = 0; segmentIndex < segmentCount; ++segmentIndex) {
        const unsigned int index = sharedData ? sharedData->segmentIndices[segmentIndex] : segmentIndex;
        const Segment* segment = &segments[index];
        const unsigned int firstTriangle = segment->startIndex / 3;
        if (triangleIndex >= firstTriangle && triangleIndex < firstTriangle + segment->primitiveCount) {
            segmentID = segmentIndex;
            if (const unsigned int numSubSegments = segment->subSegmentCount) {
                unsigned int subSegment = 0;
                do {
                    unsigned int index = segmentIndex;
                    if (index == firstSegmentAlias)
                        index = 0;
                    if (index >= segmentCount) {
                        index = invalidIndex;
                    } else if (sharedData) {
                        index = sharedData->segmentIndices[index];
                        if (subSegment != noSubSegment) {
                            if (segments[index].subSegmentCount > subSegment)
                                index = index + 1 + subSegment;
                            else
                                index = invalidIndex;
                        }
                    } else if (subSegment != noSubSegment) {
                        index = invalidIndex;
                    }

                    if (index != invalidIndex) {
                        const Segment* child = &segments[index];
                        const unsigned int firstTriangle = child->startIndex / 3;
                        if (triangleIndex >= firstTriangle && triangleIndex < firstTriangle + child->primitiveCount) {
                            subSegmentID = subSegment;
                            break;
                        }
                    }
                } while (++subSegment < numSubSegments);
            }
            break;
        }
    }

    return ((segmentID & 0xff) << 16) | ((subSegmentID & 0xff) << 8);
}
}   // namespace ns_BSGeometrySegmentData_GetSegmentIDFromTriIndex

// @f4 0x141b9dae0
namespace ns_BSGeometrySegmentData_CalculateTotalNumPrimitives {
class BSGeometrySegmentSharedData
{
public:
    char unk00[0x18];
    unsigned int* pSegmentMap;
};
class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiNumSubSegments;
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
            uiIndex = spSharedData->pSegmentMap[i];
        else
            uiIndex = i;
        uiTotalNumPrimitives += pSegments[uiIndex].uiNumPrimitives;
    }
}
}   // namespace ns_BSGeometrySegmentData_CalculateTotalNumPrimitives

// @f4 0x141b9db40
namespace ns_BSGeometrySegmentData_SetValidCutOffset {
struct Entry
{
    uint8_t unknown000[0xc];
    uint32_t unknown00c;
    uint8_t unknown010[0x4];
};

struct FloatBlock
{
    uint8_t unknown000[0x8];
    float unknown008[1];
};

struct Data
{
    uint8_t unknown000[0x18];
    uint32_t* unknown018;
    FloatBlock* unknown020;
};

struct Object
{
    uint8_t unknown000[0x10];
    Data* unknown010;
    Entry* unknown018;
    uint8_t unknown020[0xc];
    uint32_t unknown02c;
    uint8_t unknown030[0x8];
    uint32_t unknown038;
};

void BSGeometrySegmentData_SetValidCutOffset(Object* object, uint32_t index, uint32_t value, uint32_t other, float data)
{
    if (index == object->unknown038)
        index = 0;
    uint32_t mapped = -1;
    if (index < object->unknown02c)
    {
        Data* dataPtr = object->unknown010;
        if (dataPtr)
        {
            uint32_t selected = dataPtr->unknown018[index];
            if (value == 0xff)
                mapped = selected;
            else if (object->unknown018[selected].unknown00c > value)
                mapped = selected + value + 1;
        }
        else if (value == 0xff)
            mapped = index;
    }
    object->unknown010->unknown020->unknown008[(uint64_t)mapped * 10 + other] = data;
}
}   // namespace ns_BSGeometrySegmentData_SetValidCutOffset

// @f4 0x141b9dbc0
namespace ns_BSGeometrySegmentData_GetValidCutOffset {
// BSGeometrySegmentData_GetValidCutOffset: looks up a float for (a_slot, a_sub, a_component): the slot (the default slot
// maps to 0) is mapped through the group table to a row - the group's own row for a_sub 0xFF,
// else row base + 1 + a_sub when the group has that many entries - and component a_component
// of that row (10 floats per row, after a 2-float header) is returned.

struct RowGroup
{
    unsigned char pad00[0xc];
    unsigned int count;
    unsigned char pad10[0x4];
};

struct RowTables
{
    unsigned char pad00[0x18];
    unsigned int* groupBase;
    float* rows;
};

struct RowLookup
{
    float BSGeometrySegmentData_GetValidCutOffset(unsigned int a_slot, unsigned int a_sub, unsigned int a_component) const;

    unsigned char pad00[0x10];
    RowTables* tables;
    RowGroup* groups;
    unsigned char pad20[0xc];
    unsigned int slotCount;
    unsigned char pad30[0x8];
    unsigned int defaultSlot;
};

float RowLookup::BSGeometrySegmentData_GetValidCutOffset(unsigned int a_slot, unsigned int a_sub, unsigned int a_component) const
{
    if (a_slot == defaultSlot) {
        a_slot = 0;
    }
    unsigned int row = 0xffffffff;
    if (a_slot < slotCount) {
        if (tables) {
            unsigned int base = tables->groupBase[a_slot];
            if (a_sub == 0xff) {
                row = base;
            } else if (groups[base].count > a_sub) {
                row = a_sub + 1 + base;
            }
        } else if (a_sub == 0xff) {
            row = a_slot;
        }
    }
    return tables->rows[static_cast<unsigned long long>(row) * 10 + a_component + 2];
}
}   // namespace ns_BSGeometrySegmentData_GetValidCutOffset

// @f4 0x141b9dc40
namespace ns_BSGeometrySegmentData_FindClosestValidCutOffset {
// src: symbol ??0BSTObjectArenaScrapAllocBase@@QEAA@XZ: grabs the calling thread's scrap heap.
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;  // +0x00
};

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
    Segments* pSegments;
    unsigned int* pKey;
    float* pTarget;
    float* pBestDistance;
    float* pResult;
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
    float fResult = FLT_MAX;
    float fBestDistance = FLT_MAX;
    IndexList indices;
    BSGeometrySegmentData* pThis = const_cast<BSGeometrySegmentData*>(this);
    CollectMatchingSubsegments(pThis, auiSegmentIndex, arBoneName, &indices, true);
    FindClosestValueFunctor functor = { pThis, &auiSegmentIndex, &afCutOffset, &fBestDistance, &fResult };
    BSTObjectArena_ForEach_lambda_b81da4bb(&indices, functor);
    return fResult;
}
}   // namespace ns_BSGeometrySegmentData_FindClosestValidCutOffset

// @f4 0x141b9ddb0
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
};

void BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(__int64 thisPtr, unsigned int segmentIndex); // BSGeometrySegmentData::AddSegmentToDrawDataIfEnabled  // src: PDB 1.10.155
void BSGeometrySegmentData_AddRangeToDrawData(__int64 thisPtr, unsigned int startIndex, unsigned int numPrimitives); // BSGeometrySegmentData::AddRangeToDrawData  // src: PDB 1.10.155
void memset_2(__int64 dest, int value, __int64 size); // memset  // src: PDB 1.10.155

// BSGeometrySegmentData::UpdateDrawData  // src: PDB 1.10.155
void BSGeometrySegmentData_UpdateDrawData(BSGeometrySegmentData* thisPtr)
{
    if (thisPtr->bSegmentsChanged)
    {
        memset_2((__int64)thisPtr->pSegmentDrawData, 0, 8LL * thisPtr->uiTotalNumSegments);
        thisPtr->uiNumDraws = 0;

        for (unsigned int i = 0; i < thisPtr->uiNumSegments; ++i)
        {
            unsigned int segmentIndex = i;
            if (i == thisPtr->uiSegToZeroMap)
                segmentIndex = 0;

            unsigned int segmentStart = 0xFFFFFFFFu;
            if (segmentIndex < thisPtr->uiNumSegments)
            {
                BSGeometrySegmentSharedData* sharedData = thisPtr->spSharedData;
                if (sharedData != nullptr)
                    segmentStart = sharedData->pSegmentStarts[segmentIndex];
                else
                    segmentStart = segmentIndex;
            }

            BSGeometrySegmentData::Segment* segment = &thisPtr->pSegments[segmentStart];
            if (segment->ucDisabledCount != 0 || segment->uiNumPrimitives == 0)
            {
                unsigned int childCount = segment->uiChildCount;
                if (childCount != 0)
                {
                    unsigned int childIndex = segmentStart + 1;
                    unsigned int childEnd = childIndex + childCount;
                    for (; childIndex < childEnd; ++childIndex)
                        BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled((__int64)thisPtr, childIndex);
                }
            }
            else
            {
                BSGeometrySegmentData_AddRangeToDrawData((__int64)thisPtr, segment->uiStartIndex, segment->uiNumPrimitives);
            }
        }

        thisPtr->bSegmentsChanged = false;
    }
}
}   // namespace ns_BSGeometrySegmentData_UpdateDrawData

// @f4 0x141b9dea0
namespace ns_BSGeometrySegmentData_ClearDrawData {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct Table {
    char unk00[0x20];
    void** buckets;       // 20
    unsigned int count;   // 28
    unsigned int unk2c;   // 2c
    unsigned int size;    // 30
};

// src: reasoned; clears every bucket and the element count. Name unknown.
void BSGeometrySegmentData_ClearDrawData(Table* table)
{
    memset(table->buckets, 0, (unsigned long long)table->size * 8);
    table->count = 0;
}
}   // namespace ns_BSGeometrySegmentData_ClearDrawData

// @f4 0x141b9ded0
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
        uint32_t first;
        uint32_t count;
        uint8_t unknown008[0x4];
        uint32_t numPrimitives;
        uint8_t enabled;
        uint8_t unknown011[0x3];
    };

    uint8_t unknown000[0x18];
    Segment* pSegments;
};

void BSGeometrySegmentData::BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(unsigned int auiArrayIndex)
{
    if (!pSegments[auiArrayIndex].enabled && pSegments[auiArrayIndex].count != 0)
    {
        AddRangeToDrawData(pSegments[auiArrayIndex].first, pSegments[auiArrayIndex].count);
        return;
    }
    unsigned int numPrimitives = pSegments[auiArrayIndex].numPrimitives;
    if (numPrimitives != 0)
    {
        unsigned int start = auiArrayIndex + 1;
        unsigned int end = start + numPrimitives;
        for (unsigned int index = start; index < end; ++index)
            BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled(index);
    }
}
}   // namespace ns_BSGeometrySegmentData_AddSegmentToDrawDataIfEnabled

// @f4 0x141b9df50
namespace ns_BSGeometrySegmentData_AddRangeToDrawData {
class BSGeometrySegmentSharedData;

class BSGeometrySegmentData : public NiObject {
public:
    void AddRangeToDrawData(uint32_t startIndex, uint32_t numPrimitives);
    void MergeOverlappingDraws();

private:
    struct Segment;
    struct DrawData {
        uint32_t startIndex;
        uint32_t numPrimitives;
    };

    BSGeometrySegmentSharedData* sharedData;
    Segment* segments;
    DrawData* drawData;
    uint32_t drawCount;
};

inline void BSGeometrySegmentData::MergeOverlappingDraws()
{
    if (drawCount > 1) {
        for (uint32_t index = drawCount - 1; index > 0; --index) {
            const uint32_t currentStartIndex = drawData[index].startIndex;
            const uint32_t currentStart = currentStartIndex / 3;
            const uint32_t previousEnd = drawData[index - 1].startIndex / 3 + drawData[index - 1].numPrimitives;
            if (previousEnd >= currentStart) {
                const uint32_t currentEnd = currentStart + drawData[index].numPrimitives;
                DrawData& previous = drawData[index - 1];
                previous.startIndex = previous.startIndex < currentStartIndex ? previous.startIndex : currentStartIndex;
                previous.numPrimitives = (previousEnd > currentEnd ? previousEnd : currentEnd) - previous.startIndex / 3;
                --drawCount;
            }
        }
    }
}

// src: reasoned name (adds a triangle range to the draw list)
void BSGeometrySegmentData::AddRangeToDrawData(uint32_t startIndex, uint32_t numPrimitives)
{
    const uint32_t start = startIndex / 3;
    const uint32_t end = start + numPrimitives;
    if (drawCount != 0) {
        for (uint32_t index = 0; index < drawCount; ++index) {
            DrawData& draw = drawData[index];
            const uint32_t drawStart = draw.startIndex / 3;
            const uint32_t drawEnd = drawStart + draw.numPrimitives;
            if ((start >= drawStart && start <= drawEnd) || (end >= drawStart && end <= drawEnd) ||
                (start < drawStart && end > drawEnd)) {
                if (start >= drawStart && end <= drawEnd) {
                    return;
                }
                const uint32_t firstIndex = draw.startIndex < startIndex ? draw.startIndex : startIndex;
                const uint32_t last = end > drawEnd ? end : drawEnd;
                draw.startIndex = firstIndex;
                draw.numPrimitives = last - firstIndex / 3;
                MergeOverlappingDraws();
                return;
            }
        }
    }
    ++drawCount;
    DrawData& draw = drawData[drawCount - 1];
    draw.startIndex = startIndex;
    draw.numPrimitives = numPrimitives;
}
}   // namespace ns_BSGeometrySegmentData_AddRangeToDrawData

// @f4 0x141b9e0b0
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

    for (unsigned int i = uiNumDraws - 1; i > 0; i--)
    {
        unsigned int curStart = pSegmentDrawData[i].uiStartIndex / 3;
        DrawData* pPrev = &pSegmentDrawData[i - 1];
        unsigned int prevEnd = pSegmentDrawData[i - 1].uiStartIndex / 3 + pPrev->uiNumPrimitives;

        if (prevEnd < curStart)
            continue;

        unsigned int curEnd = curStart + pSegmentDrawData[i].uiNumPrimitives;
        unsigned int start = pPrev->uiStartIndex < pSegmentDrawData[i].uiStartIndex ? pPrev->uiStartIndex : pSegmentDrawData[i].uiStartIndex;
        unsigned int end = prevEnd > curEnd ? prevEnd : curEnd;

        pPrev->uiStartIndex = start;
        pPrev->uiNumPrimitives = end - start / 3;
        uiNumDraws--;
    }
}
}   // namespace ns_BSGeometrySegmentData_MergeOverlappingDraws

// @f4 0x141b9e150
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
struct BSGeometrySegment
{
    char pad0[8];
    unsigned int uiParentArrayIndex;
    unsigned int uiChildCount;
    unsigned char ucDisabledCount;
    char pad11[3];
};

// src: PDB 1.10.155
struct BSGeometrySegmentData
{
    char niObjectBase[0x10];
    void* spSharedData;
    BSGeometrySegment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

// BSGeometrySegmentData::StoreSegmentState  // src: PDB 1.10.155
void BSGeometrySegmentData_StoreSegmentState(BSGeometrySegmentData* thisPtr, void* arFlagData)
{
    unsigned int v2 = 0;
    int v3 = -1;
    int i = 0;

    for (v2 = 0; v2 < thisPtr->uiTotalNumSegments; ++v2)
    {
        unsigned int v8 = 0xFF;
        if (thisPtr->pSegments[v2].uiParentArrayIndex == 0xFFFFFFFFu)
        {
            i = 0;
            ++v3;
        }
        else
        {
            v8 = (unsigned int)i;
            ++i;
        }
        if (thisPtr->pSegments[v2].uiChildCount == 0)
        {
            unsigned int uiSegToZeroMap;
            if (v3 == 0)
                uiSegToZeroMap = thisPtr->uiSegToZeroMap;
            else
                uiSegToZeroMap = (unsigned int)v3;

            const unsigned char* boneName =
                (thisPtr->pSegments[v2].ucDisabledCount == 0) ? BSGeometrySegmentFlagData_SegmentBoneDefaultC : BSGeometrySegmentFlagData_SegmentBoneDisabledC;

            BSGeometrySegmentFlagData_SetSegmentBoneName(arFlagData, ((unsigned char)v8 | ((unsigned int)(unsigned char)uiSegToZeroMap << 8)) << 8, boneName);
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_StoreSegmentState

// @f4 0x141b9e210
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
  unsigned start, count, parent, children;
  bool enabled;
  Segment() : start(0), count(0), parent(~0u), children(0), enabled(false) {}
};
struct SegmentRange : SegmentStorage {
  unsigned start, count;
};
struct SegmentMapping {
  char metadata[0x14];
  unsigned count;
  unsigned *ids;
};
struct BSGeometrySegmentData {
  char state[0x10];
  SegmentMapping *mapping;
  Segment *segments;
  SegmentRange *ranges;
  unsigned rangeCount, groupCount, totalCount, triangleCount, wrapIndex;
  unsigned short flags;
  unsigned index(unsigned i) const {
    if (i == wrapIndex)
      i = 0;
    unsigned result = ~0u;
    if (i < groupCount)
      result = mapping ? mapping->ids[i] : i;
    return result;
  }
};
void BSGeometrySegmentData_Init(BSGeometrySegmentData *data, unsigned groups,
                   unsigned triangles) {
  delete[] data->segments;
  delete[] data->ranges;
  data->segments = 0;
  data->ranges = 0;
  data->groupCount = groups;
  data->totalCount = data->mapping ? data->mapping->count : groups;
  if (data->totalCount) {
    data->segments = new Segment[data->totalCount];
    for (unsigned i = 0; i < data->totalCount; ++i)
      data->segments[i].enabled = true;
    for (unsigned i = 0; i < data->groupCount; ++i) {
      unsigned id = data->index(i);
      Segment &s = data->segments[id];
      s.parent = ~0u;
      if (data->mapping) {
        unsigned next =
            i < data->groupCount - 1 ? data->index(i + 1) : data->totalCount;
        unsigned numChildren = next - id - 1;
        s.children = numChildren;
        unsigned begin = id + 1;
        unsigned end = begin + numChildren;
        for (unsigned j = begin; j < end; ++j) {
          Segment &child = data->segments[j];
          child.parent = id;
          child.children = 0;
        }
      } else
        s.children = 0;
    }
    data->ranges = new SegmentRange[data->totalCount];
    memset(data->ranges, 0, sizeof(SegmentRange) * data->totalCount);
    data->rangeCount = 0;
  }
  data->triangleCount = triangles;
  data->flags = 0;
}
}   // namespace ns_BSGeometrySegmentData_Init

// @f4 0x141b9e4d0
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

    long referenceCount;
    const char* sourceName;
    uint32_t segmentCount;
    uint32_t totalSegmentCount;
    uint32_t* segmentIndices;
    Segment* segments;
};

class BSGeometrySegmentData : public NiObject {
    struct Segment {
        uint32_t startIndex;
        uint32_t numPrimitives;
        uint32_t parentIndex;
        uint32_t subSegmentCount;
        uint8_t disableCount;
    };

    struct DrawRange;

    void RemoveEmptySubSegments();

    uint32_t GetSegmentArrayIndex(uint32_t segmentIndex) const
    {
        if (segmentIndex == defaultSegmentIndex) {
            segmentIndex = 0;
        }
        uint32_t arrayIndex = UINT32_MAX;
        if (segmentIndex < segmentCount) {
            if (sharedData) {
                arrayIndex = sharedData->segmentIndices[segmentIndex];
            } else {
                arrayIndex = segmentIndex;
            }
        }
        return arrayIndex;
    }

    BSGeometrySegmentSharedData* sharedData;
    Segment* segments;
    DrawRange* drawRanges;
    uint32_t drawRangeCount;
    uint32_t segmentCount;
    uint32_t totalSegmentCount;
    uint32_t totalNumPrimitives;
    uint32_t defaultSegmentIndex;
};

// src: PC_PDB_2019 0x141b9e4d0
void BSGeometrySegmentData::RemoveEmptySubSegments()
{
    if (!sharedData) {
        return;
    }

    for (uint32_t segmentIndex = 0; segmentIndex < segmentCount; ++segmentIndex) {
        const uint32_t parentIndex = GetSegmentArrayIndex(segmentIndex);
        Segment& parent = segments[parentIndex];
        const uint32_t firstSubSegment = parentIndex + 1;
        const uint32_t endSubSegments = firstSubSegment + parent.subSegmentCount;
        // Compaction brings the next child to the first slot. Only an empty prefix is removed.
        for (uint32_t checked = firstSubSegment; checked < endSubSegments; ++checked) {
            if (segments[firstSubSegment].numPrimitives == 0) {
                --parent.subSegmentCount;
                for (uint32_t nextSegment = segmentIndex + 1; nextSegment < segmentCount; ++nextSegment) {
                    const uint32_t nextParentIndex = GetSegmentArrayIndex(nextSegment);
                    const uint32_t firstChild = nextParentIndex + 1;
                    const uint32_t endChildren = firstChild + segments[nextParentIndex].subSegmentCount;
                    for (uint32_t child = firstChild; child < endChildren; ++child) {
                        segments[child].parentIndex = nextParentIndex - 1;
                    }
                    --sharedData->segmentIndices[nextSegment];
                }

                for (uint32_t moved = firstSubSegment; moved < totalSegmentCount - 1; ++moved) {
                    const uint32_t source = moved + 1;
                    const Segment& sourceSegment = segments[source];
                    Segment& destinationSegment = segments[moved];
                    destinationSegment = sourceSegment;
                    const BSGeometrySegmentSharedData::Segment& sourceShared = sharedData->segments[source];
                    BSGeometrySegmentSharedData::Segment& destinationShared = sharedData->segments[moved];
                    destinationShared = sourceShared;
                }
                --totalSegmentCount;
                --sharedData->totalSegmentCount;
            }
        }
    }

    // The shared data is no longer needed once every remaining entry is a parent segment.
    if (sharedData->segmentCount == sharedData->totalSegmentCount) {
        BSGeometrySegmentSharedData* oldSharedData = sharedData;
        if (oldSharedData) {
            sharedData = 0;
            if (_InterlockedDecrement(&oldSharedData->referenceCount) == 0) {
                oldSharedData->~BSGeometrySegmentSharedData();
                MemoryManager::GetSingleton()->Deallocate(oldSharedData, false);
            }
        }
    }
}
}   // namespace ns_BSGeometrySegmentData_RemoveEmptySubSegments

// @f4 0x141b9e950
namespace ns_BSGeometrySegmentData_lambda_dbb55ffc_operator_call {
struct Segment {
    unsigned int startIndex;
    unsigned int numPrimitives;
    unsigned int parent;
    unsigned int numSubSegments;
    unsigned int unk10;
};

struct SharedData {
    char unk00[0x18];
    unsigned int* segmentStarts;
};

struct SegmentData {
    char unk00[0x10];
    SharedData* shared;
    Segment* segments;
    char unk20[0xC];
    unsigned int numSegments;
    char unk30[4];
    unsigned int numPrimitives;
    unsigned int wrapSegment;
    bool dirty;

    unsigned int GetIndex(unsigned int aSegment, unsigned int aSubSegment) const
    {
        unsigned int index;
        if (shared) {
            index = shared->segmentStarts[aSegment];
            if (aSubSegment != 0xFF) {
                if (segments[index].numSubSegments <= aSubSegment) {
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
        unsigned int segment = aSegment == wrapSegment ? 0 : aSegment;
        if (segment < numSegments) {
            unsigned int index = GetIndex(segment, aSubSegment);
            if (index != 0xFFFFFFFF) {
                Segment& entry = segments[index];
                if (aSubSegment == 0xFF) {
                    numPrimitives -= entry.numPrimitives;
                }
                *reinterpret_cast<unsigned __int64*>(&entry.startIndex) = 0;
                dirty = true;
            }
        }
    }
};

struct Closure {
    SegmentData* data;
};

// src: PC_PDB_2019 0x141b9e950
void BSGeometrySegmentData_lambda_dbb55ffc_operator_call(const Closure* closure, unsigned int aSegment)
{
    const Segment& segment = closure->data->segments[closure->data->GetIndex(aSegment, 0xFF)];
    for (unsigned int i = 0; i < segment.numSubSegments; ++i) {
        closure->data->Disable(aSegment, i);
    }
    closure->data->Disable(aSegment, 0xFF);
}
}   // namespace ns_BSGeometrySegmentData_lambda_dbb55ffc_operator_call

// @f4 0x141b9eb60
namespace ns_BSGeometrySegmentData_lambda_ca1f0a0e_operator_call {
struct ChannelRecord
{
    uint32_t id;
    uint32_t flags;
    uint32_t firstChild;
    uint32_t childCount;
    uint8_t disabled;
};
struct ChannelIndex
{
    void* allocator;
    void* keys;
    uint64_t countAndCapacity;
    uint32_t* recordIndices;
};
struct ChannelRegistry
{
    void* allocator;
    void* owner;
    ChannelIndex* index;
    ChannelRecord* records;
    uint64_t recordCapacity;
    uint32_t recordCount;
    uint32_t bankCount;
    uint64_t activeBank;
    uint32_t defaultBank;
};
struct ChannelHandle
{
    ChannelRegistry* registry;
};

void BSGeometrySegmentData_DisableSegment(ChannelRegistry* registry, uint32_t bank, uint32_t channel, uint32_t flags);

uint32_t BSGeometrySegmentData_lambda_ca1f0a0e_operator_call(ChannelHandle* handle, uint32_t packedChannel)
{
    ChannelRegistry* registry = handle->registry;
    uint32_t bank = static_cast<uint8_t>(packedChannel >> 16);
    uint32_t channel = static_cast<uint8_t>(packedChannel >> 8);
    uint32_t index = bank == registry->defaultBank ? 0 : bank;

    if (index < registry->bankCount)
    {
        if (registry->index)
        {
            index = registry->index->recordIndices[index];
            if (channel != 0xff)
            {
                if (registry->records[index].childCount <= channel)
                    return 1;
                index += 1 + channel;
            }
        }
        else if (channel != 0xff)
        {
            return 1;
        }

        if (index != UINT32_MAX && !registry->records[index].disabled)
            BSGeometrySegmentData_DisableSegment(registry, bank, channel, 0);
    }
    return 1;
}
}   // namespace ns_BSGeometrySegmentData_lambda_ca1f0a0e_operator_call

// @f4 0x141b9ec10
namespace ns_BSGeometrySegmentData_lambda_19397571_operator_call {
struct RecordEntry
{
    uint8_t reserved0[0xc];
    uint32_t subCount;
    uint8_t enabled;
    uint8_t reserved1[3];
};

struct GroupTable
{
    uint8_t reserved[0x18];
    uint32_t* firstEntry; // first record of each group
};

struct RecordSet
{
    uint8_t reserved0[0x10];
    GroupTable* groups;
    RecordEntry* entries;
    uint8_t reserved1[0xc];
    uint32_t groupCount;
    uint8_t reserved2[0x8];
    uint32_t defaultGroup;
};

struct RecordCursor
{
    RecordSet* set;

    int32_t BSGeometrySegmentData_lambda_19397571_operator_call(uint32_t packedId);
};

void BSGeometrySegmentData_EnableSegment(RecordSet* set, uint32_t group, uint32_t sub, uint32_t flags);

// Looks up the record named by a packed id (group in bits 16-23, sub-record in bits 8-15) and always returns 1;
// an unknown or enabled record is handed to the fallback routine.
int32_t RecordCursor::BSGeometrySegmentData_lambda_19397571_operator_call(uint32_t packedId)
{
    RecordSet* recordSet = set;
    uint32_t group = (packedId >> 16) & 0xff;
    uint32_t sub = (packedId >> 8) & 0xff;
    uint32_t groupIndex = group == recordSet->defaultGroup ? 0 : group;
    bool found = false;
    uint32_t record = 0;
    if (groupIndex < recordSet->groupCount)
    {
        if (recordSet->groups)
        {
            record = recordSet->groups->firstEntry[groupIndex];
            if (sub == 0xff)
            {
                found = true;
            }
            else if (recordSet->entries[record].subCount > sub)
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
    if (!found || record == 0xffffffff || recordSet->entries[record].enabled)
    {
        BSGeometrySegmentData_EnableSegment(recordSet, group, sub, 0);
    }
    return 1;
}
}   // namespace ns_BSGeometrySegmentData_lambda_19397571_operator_call

// @f4 0x141b9ecc0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor {
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSFixedString_dtor(void* str);

struct FixedStr {
    uint64_t data;
    __forceinline FixedStr& operator=(const FixedStr& o) {
        BSFixedString_operator_assign(this, &o);
        return *this;
    }
    __forceinline ~FixedStr() {
        BSFixedString_dtor(this);
    }
};

struct ScatterEntry {
    uint32_t key;
    FixedStr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    FixedStr* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x141b9ecc0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, ExtractFunctor* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor

// @f4 0x141b9edd0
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

// @f4 0x141b9ef40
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

// @f4 0x141b9f0b0
namespace ns_BSTHashMapBase_CopyTo_uint_BSFixedString {
// An interned engine string; only its destruction is needed here.
// src: RTTI (??1BSFixedString@@QEAA@XZ)
class BSFixedString {
public:
    ~BSFixedString();

    void* data; // +0x00
};

// One entry of the string-keyed map: a hash word, the key and the value.
// src: reasoned name
struct MapEntry {
    uint64_t hash;     // +0x00
    BSFixedString key; // +0x08
    void* value;       // +0x10
};

// The map's counters and its entry array.  src: reasoned name
struct StringMap {
    uint32_t field00; // +0x00
    uint32_t count;   // +0x04
    uint32_t field08; // +0x08
    uint32_t field0c; // +0x0c
    uint8_t pad10[0x10];
    MapEntry* data;   // +0x20
};

// The object carrying the map.  src: reasoned name
struct MapHolder {
    uint8_t pad00[8];
    StringMap map; // +0x08
};

// Releases an entry's value and its key.  src: reasoned name
extern "C" void BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString(void* entry, void* key);

// Copies the source map's entries into the holder.  src: reasoned name
extern "C" void BSTScatterTableBase_ForEachImpl_uint_BSFixedString(StringMap* source, MapHolder** target);

// Empties the target map and then refills it from the source map.
// src: reasoned name
void AssignMap(MapHolder* source, MapHolder* target)
{
    if (source == target)
        return;

    if (target->map.data != NULL) {
        MapEntry* entry = target->map.data;
        uint32_t remaining = target->map.count;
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
        target->map.count = 0;
    }

    target->map.field08 = target->map.count;
    target->map.field0c = target->map.count;

    MapHolder* holder = target;
    BSTScatterTableBase_ForEachImpl_uint_BSFixedString(&source->map, &holder);
}
}   // namespace ns_BSTHashMapBase_CopyTo_uint_BSFixedString

// @f4 0x141b9f380
namespace ns_BSTScatterTableBase_ForEachImpl_uint_BSFixedString {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_BGSSaveLoadManager(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_uint_BSFixedString(void* tbl);
}

struct Val {
    uint8_t data[8];
};

struct Entry {
    uint32_t key;
    uint8_t pad_kv[4];
    Val val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    void InsertOrGrow(const uint32_t& k, const Val& v)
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

struct DstWrap {
    Outer* inner;
};

struct SrcTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x141b9f380
    void ForEachImpl(DstWrap* dst);
};

void SrcTable::ForEachImpl(DstWrap* dst)
{
    Entry* cur = NULL;
    Entry* end = NULL;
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
    Entry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_uint_BSFixedString

// @f4 0x141b9f4a0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_19397571 {
struct Entry
{
    uint32_t code;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* next;
};

struct Container
{
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

struct ValueMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t* values;
};

struct Record
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t limit;
    uint8_t flag;
    uint8_t unk11;
    uint16_t unk12;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    ValueMap* valueMap;
    Record* records;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t count;
    uint64_t unk30;
    uint32_t sentinel;
    uint32_t unk3c;
};

void BSGeometrySegmentData_EnableSegment(Context* context, uint32_t category, uint32_t slot, uint32_t flags);

// src: PC_PDB_2019 0x141b9f4a0
void BSTScatterTableBase_ForEachImpl_lambda_19397571(Container* container, Context** contextPtr)
{
    Entry* entry = 0;
    Entry* firstEnd = 0;
    if (container->entries != 0)
    {
        entry = container->entries;
        firstEnd = entry + container->count;
        bool keepGoing = true;
        while (keepGoing)
        {
            if (entry >= firstEnd) break;
            if (entry->next != 0) break;
            ++entry;
        }
    }

    Entry* end = 0;
    if (container->entries != 0)
        end = container->entries + container->count;
    else
        end = 0;

    if (entry == end)
        return;

    while (entry != end)
    {
        uint32_t code = entry->code;
        uint32_t category = (code >> 16) & 0xFF;
        uint32_t slot = (code >> 8) & 0xFF;
        Context* context = *contextPtr;
        uint32_t index = category == context->sentinel ? 0 : category;
        uint32_t mapped = index;
        if (index >= context->count)
            goto issue;
        if (context->valueMap != 0)
        {
            mapped = context->valueMap->values[index];
            if (slot != 0xFF)
            {
                if (context->records[mapped].limit <= slot)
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
        if (context->records[mapped].flag == 0)
            goto advance;
    issue:
        BSGeometrySegmentData_EnableSegment(context, category, slot, 0);
    advance:
        do
        {
            ++entry;
        } while (entry < firstEnd && entry->next == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_19397571

// @f4 0x141b9f5d0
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

struct BSTScatterTableDefaultKVStorage
{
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

// @f4 0x141b9f660
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e {
struct GeometrySegment {
  unsigned uiFirstIndex, uiTriangles, uiParent, uiChildren;
  unsigned char ucDisableCount;
};

struct SegmentMap {
  void *pMetadata[3];
  unsigned *pIndices;
};

struct BSGeometrySegmentData {
  void *vtable;
  unsigned uiRefCount;
  SegmentMap *pMap;
  GeometrySegment *pSegments;
  void *pMaterials;
  unsigned uiCapacity, uiSegmentCount, uiTotalCount, uiMaterialCount, uiDefaultSegment;
  bool bDirty;

  __forceinline unsigned GetFlatIndex(unsigned auiSegment, unsigned auiSubSegment) const {
    auiSegment = auiSegment == uiDefaultSegment ? 0u : auiSegment;
    unsigned uiIndex = ~0u;
    if (auiSegment < uiSegmentCount) {
      if (pMap) {
        unsigned uiFirst = pMap->pIndices[auiSegment];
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
    return uiIndex != ~0u && !pSegments[uiIndex].ucDisableCount;
  }
  void DisableSegment(unsigned auiSegment, unsigned auiSubSegment, bool abForce);
  // the compiler inlines one level of DisableSegment; its inner call stays out of line
  __forceinline void DisableSegmentInline(unsigned auiSegment, unsigned auiSubSegment) {
    unsigned uiIndex = GetFlatIndex(auiSegment, auiSubSegment);
    if (uiIndex != ~0u && ++pSegments[uiIndex].ucDisableCount) {
      bDirty = true;
      if (auiSubSegment != 0xff && IsSegmentEnabled(auiSegment, 0xff))
        DisableSegment(auiSegment, 0xff, false);
    }
  }
};

struct SegmentNameEntry {
  unsigned uiKey;
  BSFixedString value;
  SegmentNameEntry *pNext;
};

struct SegmentNameTable {
  unsigned uiPad;
  unsigned uiCapacity;
  char pad8[0x18];
  SegmentNameEntry *pTable;
};

struct SegmentNameIterator {
  SegmentNameEntry *pCurrent;
  SegmentNameEntry *pEnd;
  SegmentNameIterator() : pCurrent(0), pEnd(0) {}
  void Begin(SegmentNameEntry *apCurrent, SegmentNameEntry *apEnd) {
    pCurrent = apCurrent;
    pEnd = apEnd;
    while (!AtOccupiedOrEnd(pCurrent, pEnd))
      ++pCurrent;
  }
  static bool AtOccupiedOrEnd(const SegmentNameEntry *apEntry, const SegmentNameEntry *apEnd) {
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
  SegmentNameEntry *pLast = self->pTable ? self->pTable + self->uiCapacity : 0;
  for (; it.pCurrent != pLast; ++it)
    aFunctor(it.pCurrent->uiKey, it.pCurrent->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ca1f0a0e

// @f4 0x141b9f850
namespace ns_NiBinaryStreamLoad_unsigned_short {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t source, uint64_t count);
    uint64_t total;
};

void NiBinaryStreamLoad_unsigned_short(Object* object, uint64_t source, uint32_t count)
{
    object->total += object->unknown028(source, (uint64_t)count * 2);
}
}   // namespace ns_NiBinaryStreamLoad_unsigned_short

// @f4 0x141b9f870
namespace ns_NiBinaryStreamSave_unsigned_short {
// Stream helper: writes a run of 16-bit characters and advances the position.
struct CharStream
{
    virtual ~CharStream();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual void Vf5();
    virtual unsigned long long WriteBytes(const void* data, unsigned long long byteCount);
    unsigned long long position;
};
void NiBinaryStreamSave_unsigned_short(CharStream* stream, const unsigned short* chars, unsigned int count)
{
    unsigned long long written = stream->WriteBytes(chars, count * 2u);
    stream->position += written;
}
}   // namespace ns_NiBinaryStreamSave_unsigned_short

// @f4 0x141b9f890
namespace ns_NiStreamLoadBinary_char_NiStream_uint {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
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
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<char>(NiStream& stream, char* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace ns_NiStreamLoadBinary_char_NiStream_uint

// @f4 0x141b9f8c0
namespace ns_NiStreamLoadBinary_unsigned_short_BSGeometrySegmentData {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void NiStreamLoadBinary_unsigned_short(Object* object, uint64_t value)
{
    SubObject* subObject = object->unknown398;
    uint64_t result = subObject->unknown028(value, 2);
    subObject->total += result;
}
}   // namespace ns_NiStreamLoadBinary_unsigned_short_BSGeometrySegmentData

// @f4 0x141b9f8f0
namespace ns_NiStreamLoadBinary_unsigned_int_BSGeometrySegmentData {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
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
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<uint32_t>(NiStream& stream, uint32_t* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace ns_NiStreamLoadBinary_unsigned_int_BSGeometrySegmentData

// @f4 0x141b9f920
namespace ns_NiStreamLoadBinary_bool_NiStream {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadBinary_bool_NiStream(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_bool_NiStream(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}
}   // namespace ns_NiStreamLoadBinary_bool_NiStream

// @f4 0x141b9f950
namespace ns_NiStreamSaveBinary_char_NiStream_uint {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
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
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<char>(NiStream& stream, char* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace ns_NiStreamSaveBinary_char_NiStream_uint

// @f4 0x141b9f980
namespace ns_NiStreamSaveBinary_unsigned_short_BSGeometrySegmentData {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveBinary_unsigned_short(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_unsigned_short_BSGeometrySegmentData

// @f4 0x141b9f9b0
namespace ns_NiStreamSaveBinary_unsigned_int_BSGeometrySegmentData {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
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
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint32_t>(NiStream& stream, uint32_t* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace ns_NiStreamSaveBinary_unsigned_int_BSGeometrySegmentData

// @f4 0x141b9fc70
namespace ns_BSTSmartPointer_dtor_BSGeometrySegmentSharedData {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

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

// @f4 0x141b9fcd0
namespace ns_BSGeometrySegmentSharedData_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTScatterTableBase_dtor_uint_BSFixedString(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[0x10];
    void* unk18;
    void* unk20;
    uint8_t unk28[8];
    uint8_t unk30[0x28];
    uint8_t unk58[0x10];
};

extern "C" void BSGeometrySegmentSharedData_dtor(Cls* self)
{
    void* p18 = self->unk18;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p18, false);

    void* p20 = self->unk20;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p20, false);

    BSFixedString_dtor(&self->unk58);
    BSTScatterTableBase_dtor_uint_BSFixedString(&self->unk30);
    BSFixedString_dtor(&self->unk08);
}
}   // namespace ns_BSGeometrySegmentSharedData_dtor

// @f4 0x141b9fd90
namespace ns_BSTScatterTableEntry_operator_assign_uint_BSFixedString {
// Stand-in for BSFixedString; its copy constructor is BSFixedString_operator_assign.
class BSFixedString_operator_assign_
{
public:
    BSFixedString_operator_assign_(const BSFixedString_operator_assign_& other) throw();

    const char* data;
};

struct Entry
{
    Entry(const Entry& other) throw();

    uint32_t id;                            // 0x00
    BSFixedString_operator_assign_ name;       // 0x08
    uint64_t value;                         // 0x10
};

Entry::Entry(const Entry& other) throw() : id(other.id), name(other.name), value(other.value)
{
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_uint_BSFixedString

// @f4 0x141b9fdd0
namespace ns_BSTSmartPointer_operator_assign_BSGeometrySegmentData {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSGeometrySegmentSharedData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSGeometrySegmentData(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSGeometrySegmentSharedData_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSGeometrySegmentData

// @f4 0x141b9fe50
namespace ns_BSTSmartPointer_operator_assign_BSGeometrySegmentData_2 {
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
}   // namespace ns_BSTSmartPointer_operator_assign_BSGeometrySegmentData_2

// @f4 0x141b9ff90
namespace ns_BSTHashMapBase_CopyKV_operator_call_uint_BSFixedString {
void BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_uint_BSFixedString(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator(v1);
    return 1;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_uint_BSFixedString

// @f4 0x141b9ffb0
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint_BSFixedString {
void BSFixedString_operator_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint_BSFixedString(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_operator_assign(*(void**)apArg1, apArg3);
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

// @f4 0x141ba00a0
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData {
void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(void*, void*);

int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData

// @f4 0x141ba00d0
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData_2 {
void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(void*, void*);

int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData_2(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Add_BSGeometrySegmentData_2

// @f4 0x141ba0100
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

// @f4 0x141ba0330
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

// @f4 0x141ba0340
namespace ns_BSGeometrySegmentData_Segment_QEnabled {
struct Record
{
    unsigned __int64 field00, field08;
    unsigned char value;
};

// src: reasoned - reports whether the record byte is zero.
int IsRecordByteZero(const Record* record)
{
    return record->value == 0;
}
}   // namespace ns_BSGeometrySegmentData_Segment_QEnabled

// @f4 0x141ba0350
namespace ns_BSGeometrySegmentSharedData_QSegmentsEnabledData {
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
}   // namespace ns_BSGeometrySegmentSharedData_QSegmentsEnabledData

// @f4 0x141ba0360
namespace ns_BSTSmartPointerIntrusiveRefCount_BSGeometrySegmentSharedData_Release {
class MemoryManager;

struct ReferencedResourceStorage {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSGeometrySegmentSharedData_dtor(ReferencedResourceStorage* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorage* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSGeometrySegmentSharedData_dtor(resource);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSGeometrySegmentSharedData_Release

// @f4 0x141ba03b0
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
void Owner::BSTHashMapBase_RemoveAt_uint_BSFixedString(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_BSFixedString

// @f4 0x141ba0410
namespace ns_BSTScatterTableKernel_RemoveAt_BSFixedString_BSTScatterTableHeapAllocator {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSFixedString_BSTScatterTableHeapAllocator(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x141ba0440
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_Iterator {
extern "C" {
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, int seed);
    void BSFixedString_operator_assign(void* dst, const void* src);
    void BSFixedString_dtor(void* slot);
}

struct Entry {
    uint32_t key;
    uint32_t pad04;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;
    Iter RemoveAtImpl(Iter pos);
};

// Erases an occupied string-valued scatter-table entry and returns the next valid iterator.
// src: PC_PDB_2019 0x141ba0440
Iter Table::RemoveAtImpl(Iter pos) {
    Entry* cur = pos.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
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
        bool go = true;
        Entry* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_Iterator

// @f4 0x141ba0540
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_AlwaysMatchExtractValueFunctor(self, self->m_table, hash, key, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x141ba05a0
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve {
extern "C" void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t align);

struct BSTObjectArena_Reserve_BGSBodyPartDefs_Struct
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(BSTObjectArena_Reserve_BGSBodyPartDefs_Struct* self)
{
    void* node = self->unk18;
    if (node != nullptr)
    {
        if (self->unk28 != (uint8_t*)node + 0x80)
        {
            goto have_node;
        }
    }

    {
        void* next = self->unk20;
        if (next != nullptr)
        {
            self->unk20 = *(void**)((uint8_t*)next + 0x80);
            node = next;
        }
        else
        {
            node = ScrapHeap_Allocate(self->unk00, 0x88, 0x10);
        }

        if (node != nullptr)
        {
            void* link = (uint8_t*)node + 0x80;
            *(void**)link = nullptr;
            *(void**)(self->unk10) = node;
            self->unk10 = link;
        }

        self->unk18 = node;
        self->unk28 = node;
        if (self->unk30 == nullptr)
        {
            self->unk30 = node;
        }
    }

have_node:
    void* result = self->unk28;
    ++self->unk38;
    self->unk28 = (uint8_t*)result + 4;
    return result;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Reserve

// @f4 0x141ba0690
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_begin {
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
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_begin

// @f4 0x142aeea80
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

// @f4 0x142aeeab0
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

// @f4 0x142aeeae0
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
