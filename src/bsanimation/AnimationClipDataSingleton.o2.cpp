// Functions of bsanimation/AnimationClipDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stdlib.h>
#include <intrin.h>
#include <new>
#include <windows.h>
#include <string.h>

// @f4 0x141610030
namespace ns_AnimationClipDataSingleton_AddAnimationOffsetData {
// src: PC_PDB_2019 0x141610030
// BSAnimation/AnimationClipDataSingleton.cpp

class BoundAnimationData;
class LoadedGraphData;
class SubgraphClipData;
class AnimationDataSetupEvent;
class AnimationDataCleanupEvent;
struct SubgraphIdentifier;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the lock's member functions, which the shared header does not declare yet
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSWriteLocker
{
public:
    explicit BSWriteLocker(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    void Release()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// the hash is the CRC of the key's raw value (a pointer, an integer, or the pool entry of a fixed string)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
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

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    struct NoOpPreviousValueFunctor
    {
    };

    using BSTScatterTableBase<Traits>::Rehash;

    template <class PreviousValueFunctor>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
               const typename Traits::value_type& arValue, PreviousValueFunctor& arPrevious);
};

struct BSTDefaultScatterTable;

typedef BSTScatterTableTraits<BSFixedString, BoundAnimationData*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BoundAnimationData*, BSTScatterTableDefaultKVStorage> >,
                              8> OffsetDataTraits;
typedef BSTScatterTableKernel<OffsetDataTraits> OffsetDataKernel;

// the table object sits at +8, after the two empty bases
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                 BSTScatterTableDefaultHashPolicy<Key>,
                                                 BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                 8> > mTable;
};

template <class T, class Op>
class BSTSingletonSDM
{
public:
    T* pInstance;
};

struct BSTSingletonSDMOpStaticBuffer;

class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent>,
                                    public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
private:
    void AddAnimationOffsetData(const BSFixedString& arAnimationFilepathC, BoundAnimationData* arBoundData);

    BSTHashMap<BSFixedString, const LoadedGraphData*, BSTDefaultScatterTable> mClipGeneratorData;   // 0x18
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;        // 0x48
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;          // 0x78
    BSReadWriteLock ClipDataSingletonLock;                                                           // 0xa8
};

void AnimationClipDataSingleton::AddAnimationOffsetData(const BSFixedString& arAnimationFilepathC,
                                                        BoundAnimationData* arBoundData)
{
    BSWriteLocker locker(&ClipDataSingletonLock);
    OffsetDataKernel* pTable = &mAnimationOffsetData.mTable;
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, (unsigned __int64&)arAnimationFilepathC, 0);
    const unsigned int uiHash = uiCRC;
    OffsetDataKernel::NoOpPreviousValueFunctor previous;
    while (!pTable->SetAt(pTable->pEntries, uiHash, arAnimationFilepathC, arBoundData, previous))
        pTable->Rehash();
    locker.Release();
}
}   // namespace ns_AnimationClipDataSingleton_AddAnimationOffsetData

// @f4 0x1416103b0
namespace ns_ClipGeneratorData_GetClipGeneratorEvent {
// An interned string; the event names are compared by pool pointer.
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    const char* m_pString;   // +0x00

    bool operator==(const BSFixedString& aRhs) const { return m_pString == aRhs.m_pString; }
};

// One animation event.  src: reasoned layout (16-byte stride)
struct ClipEvent {
    BSFixedString m_name;    // +0x00
    float m_fTime;           // +0x08
    bool m_bFlag;            // +0x0c
    uint8_t m_pad00d[3];
};

// src: PC_PDB_2019 0x1416103b0 (ClipGeneratorData)
class ClipGeneratorData {
public:
    bool GetClipGeneratorEvent(const BSFixedString& arEventNameC, float aDurationC,
                               float& arOutTime) const;

    BSFixedString BoundAnimationName;   // +0x00
    float Speed;                        // +0x08
    float CropStartTime;                // +0x0c
    unsigned char EventCount;           // +0x10
    bool Mirrored;                      // +0x11
    bool Dynamic;                       // +0x12
    uint8_t m_pad013[5];
    ClipEvent m_events[1];              // +0x18
};

// Looks up the first event with the given name; writes its time (or the time
// remaining before it, when the flag is set) to arOutTime.
bool ClipGeneratorData::GetClipGeneratorEvent(const BSFixedString& arEventNameC,
                                              float aDurationC, float& arOutTime) const
{
    bool found = false;

    const ClipEvent* pEvent = m_events;
    const ClipEvent* pEnd = pEvent + EventCount;

    while (pEvent != pEnd)
    {
        if (found)
            break;

        if (pEvent->m_name == arEventNameC)
        {
            arOutTime = pEvent->m_bFlag ? aDurationC - pEvent->m_fTime : pEvent->m_fTime;
            found = true;
        }

        ++pEvent;
    }

    return found;
}
}   // namespace ns_ClipGeneratorData_GetClipGeneratorEvent

// @f4 0x141610550
namespace ns_BoundAnimationData_dtor {
// The object being destroyed.
struct Self
{
    unsigned char pad08[8];
    void* field08;            // 0x08
    unsigned char pad10[8];
    void* field18;            // 0x18
    unsigned char pad20[8];
    void* field28;            // 0x28
    unsigned char pad30[5];
    uint8_t field35;          // 0x35
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_18;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

extern "C" void AnimationClipDataSingleton_RemoveAnimationOffsetData(void* global, void* string, void* self);
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void BSFixedString_dtor(void* string);

// Releases the object's strings and tagged allocations.
extern "C" void BoundAnimationData_dtor(Self* self)
{
    if (BSTSingletonSDMBase_pinstanceS_18 != 0 && self->field35 != 0)
        AnimationClipDataSingleton_RemoveAnimationOffsetData(BSTSingletonSDMBase_pinstanceS_18, &self->field28, self);

    BSFixedString_dtor(&self->field28);

    void* first = (void*)((uintptr_t)self->field18 & ~(uintptr_t)1);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(first, false);

    void* second = (void*)((uintptr_t)self->field08 & ~(uintptr_t)1);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(second, false);
}
}   // namespace ns_BoundAnimationData_dtor

// @f4 0x141610600
namespace ns_BoundAnimationData_GetTranslationAtTime {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
__int64 BSLinearInterpolate_AnimationClipDataSingleton(__int64, __int64, __int64, __int64);

static __forceinline void Help_1(unsigned int& v1001, __int64& a0, __int64& v1002, unsigned int& v1003, unsigned int& v1004)
{
    v1001 = (unsigned int)(*(unsigned char*)((char*)((__int64)(a0)) + 8));
    v1002 = (__int64)((__int64)(a0) + (__int64)8);
    v1003 = (unsigned char)(~(unsigned char)(v1001));
    v1004 = (unsigned int)(v1003 & (unsigned int)1);
}

void BoundAnimationData_GetTranslationAtTime(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned int v1001;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;

    {
        Help_1(v1001, a0, v1002, v1003, v1004);
        if ((unsigned int)*(int*)((char*)(v1002) + 8) > v1004) {
            {
                __int64 v_lh0;
                v1005 = (__int64)((__int64)&v_lh0);
            }
            BSLinearInterpolate_AnimationClipDataSingleton((__int64)(v1002), (__int64)((__int64)(a1)), (__int64)((__int64)(a2)), (__int64)(v1005));
            return;
        }
    }
    *(float*)((char*)((__int64)(a2))) = NiPoint3_ZERO_2;
    *(float*)((char*)((__int64)(a2)) + 4) = NiPoint3_ZERO_y;
    *(float*)((char*)((__int64)(a2)) + 8) = NiPoint3_ZERO_z;
}
}   // namespace ns_BoundAnimationData_GetTranslationAtTime

// @f4 0x141610650
namespace ns_BoundAnimationData_GetRotationAtTime {
extern unsigned char NiQuaternion_IDENTITY[];
extern unsigned char NiQuaternion_IDENTITY_m_fX[];
extern unsigned char NiQuaternion_IDENTITY_m_fY[];
extern unsigned char NiQuaternion_IDENTITY_m_fZ[];
__int64 BSLinearInterpolate_NiQuaternion_SlerpCalculationPolicy(__int64, __int64, __int64, __int64);

static __forceinline void Help_1(unsigned int& v1001, __int64& a0, __int64& v1002, unsigned int& v1003, unsigned int& v1004)
{
    v1001 = (unsigned int)(*(unsigned char*)((char*)((__int64)(a0)) + 24));
    v1002 = (__int64)((__int64)(a0) + (__int64)24);
    v1003 = (unsigned char)(~(unsigned char)(v1001));
    v1004 = (unsigned int)(v1003 & (unsigned int)1);
}

int BoundAnimationData_GetRotationAtTime(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned int v1001;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;

    {
      __int64 t6;
      Help_1(v1001, a0, v1002, v1003, v1004);
      if ((unsigned int)*(int*)((char*)(v1002) + 8) > v1004) {
          {
            __int64 v_lh0;
            v1005 = (__int64)((__int64)&v_lh0);
          }
          t6 = (__int64)BSLinearInterpolate_NiQuaternion_SlerpCalculationPolicy((__int64)(v1002), (__int64)((__int64)(a1)), (__int64)((__int64)(a2)), (__int64)(v1005));
          return (int)(t6);
      }
    }
    v1006 = (unsigned int)((int)(*(int*)NiQuaternion_IDENTITY));
    *(int*)((char*)((__int64)(a2))) = (int)(v1006);
    v1007 = (unsigned int)((int)(*(int*)NiQuaternion_IDENTITY_m_fX));
    *(int*)((char*)((__int64)(a2)) + 4) = (int)(v1007);
    v1008 = (unsigned int)((int)(*(int*)NiQuaternion_IDENTITY_m_fY));
    *(int*)((char*)((__int64)(a2)) + 8) = (int)(v1008);
    v1009 = (unsigned int)((int)(*(int*)NiQuaternion_IDENTITY_m_fZ));
    *(int*)((char*)((__int64)(a2)) + 12) = (int)(v1009);
    return (int)((int)(v1009));
}
}   // namespace ns_BoundAnimationData_GetRotationAtTime

// @f4 0x1416106a0
namespace ns_BoundAnimationData_GetBoundAnimationEvent {
// Finds the first entry whose key matches and copies its value out.
// src: PDB 1.10.155

struct Entry
{
    unsigned long long key; // +0x00
    unsigned int value;     // +0x08
    unsigned int pad0c;     // +0x0c
};

struct Object
{
    unsigned char pad00[0x34]; // +0x00..+0x33
    unsigned char count;       // +0x34
    unsigned char pad35[3];    // +0x35..+0x37
    Entry entries[1]; // +0x38
};

bool BoundAnimationData_GetBoundAnimationEvent(Object* self, const unsigned long long* key, unsigned int* out)
{
    bool found = false;
    Entry* p = self->entries;
    Entry* end = p + self->count;

    while (p != end && !found)
    {
        if (p->key == *key)
        {
            *out = p->value;
            found = true;
        }
        ++p;
    }

    return found;
}
}   // namespace ns_BoundAnimationData_GetBoundAnimationEvent

// @f4 0x1416106f0
namespace ns_BoundAnimationData_AttachToSingleton {
uint64_t AnimationClipDataSingleton_AddAnimationOffsetData(uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_18;

void BoundAnimationData_AttachToSingleton(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x35);
    if (value1 != 0) {
        return;
    }
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_18;
    if (value2 == 0) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x35) = 1;
        return;
    }
    AnimationClipDataSingleton_AddAnimationOffsetData(value2, arg1 + 0x28, arg1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x35) = 1;
    return;
}
}   // namespace ns_BoundAnimationData_AttachToSingleton

// @f4 0x141610730
namespace ns_BSTInterpolatorData_NiPoint3_GetZeroItem {
extern char NiPoint3_ZERO_2;

class BGSProcedureRangeExecState
{
public:
    const void* BSTInterpolatorData_NiPoint3_GetZeroItem() const;
};

const void* BGSProcedureRangeExecState::BSTInterpolatorData_NiPoint3_GetZeroItem() const
{
    return &NiPoint3_ZERO_2;
}
}   // namespace ns_BSTInterpolatorData_NiPoint3_GetZeroItem

// @f4 0x141610740
namespace ns_BSTInterpolatorData_NiQuaternion_GetZeroItem {
extern char NiQuaternion_IDENTITY;

class BGSProcedureRangeExecState
{
public:
    const void* BSTInterpolatorData_NiQuaternion_GetZeroItem() const;
};

const void* BGSProcedureRangeExecState::BSTInterpolatorData_NiQuaternion_GetZeroItem() const
{
    return &NiQuaternion_IDENTITY;
}
}   // namespace ns_BSTInterpolatorData_NiQuaternion_GetZeroItem

// @f4 0x141610750
namespace ns_BoundAnimationData_ctor {
uint64_t BSTInterpolatorData_NiPoint3_ctor(uint64_t, uint64_t, uint8_t);
uint64_t BSTInterpolatorData_NiQuaternion_ctor(uint64_t, uint64_t, uint8_t);
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);
uint64_t AnimationClipDataSingleton_AddAnimationOffsetData(uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_18;

uint64_t BoundAnimationData_ctor(uint64_t arg1, uint64_t arg2, float arg3, uint64_t arg4, uint64_t arg5, uint8_t arg6, uint8_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    BSTInterpolatorData_NiPoint3_ctor((arg1 + 8), arg4, 1);
    BSTInterpolatorData_NiQuaternion_ctor(arg1 + 0x18, arg5, 1);
    BSFixedString_ctor_BSFixedString(arg1 + 0x28, arg2);
    *reinterpret_cast<float*>(arg1 + 0x30) = arg3;
    *reinterpret_cast<uint8_t*>(arg1 + 0x34) = static_cast<uint8_t>(static_cast<uint32_t>(arg6));
    *reinterpret_cast<uint8_t*>(arg1 + 0x35) = static_cast<uint8_t>(static_cast<uint32_t>(arg7));
    const uint64_t value8 = BSTSingletonSDMBase_pinstanceS_18;
    if (value8 == 0) {
        return arg1;
    }
    if (static_cast<uint8_t>(static_cast<uint32_t>(arg7)) == 0) {
        return arg1;
    }
    AnimationClipDataSingleton_AddAnimationOffsetData(value8, arg2, arg1);
    return arg1;
}
}   // namespace ns_BoundAnimationData_ctor

// @f4 0x1416107f0
namespace ns_ReadClipGeneratorDataIntoHash {
// src: PC_PDB_2019 0x1416107f0 (BSAnimation/AnimationClipDataSingleton.cpp)

class BSFixedString;
class ClipGeneratorDataHash;

class BSResourceNiBinaryStream
{
public:
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    unsigned int GetLine(char* apBuffer, unsigned int auiMaxBytes, int aiDelimiter);
};

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

struct ScatterTable;
bool ScatterTableContains(ScatterTable* apTable, const unsigned __int64& arKey);

struct LoadedGraphDataHash
{
    void* pUnused;
    ScatterTable* Table() const { return (ScatterTable*)&table; }
    char table[1];
};

void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream& arStream, BSFixedString& arString);   // SaveLoadBinaryHelpers::LoadString
void ReadClipGeneratorDataIntoHashBinary_AnimationClipDataSingleton(unsigned int auiVersion, BSResourceNiBinaryStream& arStream, ClipGeneratorDataHash& arData);   // ReadClipGeneratorDataIntoHashBinary
void ReadClipGeneratorDataIntoHashPlainText_AnimationClipDataSingleton(unsigned int auiVersion, BSResourceNiBinaryStream& arStream, ClipGeneratorDataHash& arData);   // ReadClipGeneratorDataIntoHashPlainText

namespace
{
bool ReadClipGeneratorDataIntoHash(BSResourceNiBinaryStream& arGeneratorDataFile, BSFixedString& arBehaviorName, ClipGeneratorDataHash& arClipGeneratorData, const LoadedGraphDataHash* apDataToCheck)
{
    bool bResult = false;
    if (arGeneratorDataFile)
    {
    char readData[1024];
    arGeneratorDataFile.GetLine(readData, 1024, '\n');
    BSStringUtilities::Rstrip(readData);
    unsigned int uiVersion = atoi(readData + 1);
    if (uiVersion >= 4)
        SaveLoadBinaryHelpers_LoadFixedString(arGeneratorDataFile, arBehaviorName);
        if (!apDataToCheck || !ScatterTableContains(apDataToCheck->Table(), (const unsigned __int64&)arBehaviorName))
        {
            if (uiVersion >= 3)
                ReadClipGeneratorDataIntoHashBinary_AnimationClipDataSingleton(uiVersion, arGeneratorDataFile, arClipGeneratorData);
            else
                ReadClipGeneratorDataIntoHashPlainText_AnimationClipDataSingleton(uiVersion, arGeneratorDataFile, arClipGeneratorData);
            bResult = true;
        }
    }
    return bResult;
}
}
}   // namespace ns_ReadClipGeneratorDataIntoHash

// @f4 0x1416108d0
namespace ns_ReadBoundAnimationDataIntoArray {
// src: PDB 1.10.155 - only the vtable slots this function calls are modelled.
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream() {}
    virtual operator bool();
};

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimDataPlainText
extern "C" void ReadBoundAnimDataPlainText_AnimationClipDataSingleton(unsigned int aVersion, BSResourceNiBinaryStream* arAnimDataFile, void* arBoundAnimationDataA);

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimDataBinary
extern "C" void ReadBoundAnimDataBinary_AnimationClipDataSingleton(unsigned int aVersion, BSResourceNiBinaryStream* arAnimDataFile, void* arBoundAnimationDataA);

// src: PDB 1.10.155 - BSTArray<AnimBoundDataTemp,BSScrapArrayAllocator>::ForEach<lambda>
extern "C" int BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_ForEach_lambda_e9eb76da(void* arBoundAnimationDataA, void* pPredicate);

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimationDataIntoArray
char ReadBoundAnimationDataIntoArray_AnimationClipDataSingleton(BSResourceNiBinaryStream* arAnimDataFile, unsigned int aVersion, void* arBoundAnimationDataA)
{
    if (arAnimDataFile->operator bool()) {
        if (aVersion >= 3)
            ReadBoundAnimDataBinary_AnimationClipDataSingleton(aVersion, arAnimDataFile, arBoundAnimationDataA);
        else
            ReadBoundAnimDataPlainText_AnimationClipDataSingleton(aVersion, arAnimDataFile, arBoundAnimationDataA);
        if (aVersion <= 3) {
            auto predicate = [](void*) {};
            BSTArray_AnimBoundDataTemp_BSScrapArrayAllocator_ForEach_lambda_e9eb76da(arBoundAnimationDataA, &predicate);
        }
        return 1;
    }
    return 0;
}
}   // namespace ns_ReadBoundAnimationDataIntoArray

// @f4 0x141610970
namespace ns_lambda_725dab73_operator_call {
// src: reasoned names for the stream's state and close operation
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual unsigned int DoOpen();
    virtual void DoClose();

    unsigned int fileSize;
    long flags;
};
}

// src: PC_PDB_2019 0x141b93840
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pointer;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> ResourceStreamPtr;

// src: reasoned names for binary stream members
class NiBinaryStream;
struct BinaryStreamOperations
{
    void (*destroy)(NiBinaryStream*);
    bool (*isValid)(const NiBinaryStream*);
};

class NiBinaryStream
{
public:
    const BinaryStreamOperations* operations;

    void* readFunction;
    void* writeFunction;
};

// src: PC_PDB_2019 0x141b93840
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    unsigned int GetLine(char* line, unsigned int capacity, int delimiter);

    ResourceStreamPtr resource;
    void* buffer;
    uint64_t position;
    uint64_t bufferPosition;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    const char* data;
};

// src: PC_PDB_2019 0x141616dd0
struct LoadedGraphData;

// src: reasoned names for the bucket chain and table storage
struct GraphEntry
{
    const char* key;
    const LoadedGraphData* value;
    GraphEntry* next;
};

extern GraphEntry BSTScatterTableKernel_deadbeef_321;

struct GraphTableKernel
{
    unsigned int tableState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    GraphEntry* endOfChain;
    void* allocator;
    GraphEntry* entries;

    GraphTableKernel() : capacity(0), freeCount(0), freeIndex(0), endOfChain(&BSTScatterTableKernel_deadbeef_321), entries(0)
    {
    }
};

struct GraphTable
{
    uint64_t allocatorState;
    GraphTableKernel kernel;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);

static inline MemoryManager& GetGameHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct LoadedGraphData
{
    GraphTable clips;

    ~LoadedGraphData();

    static void* operator new(size_t size)
    {
        return GetGameHeap().Allocate(size, 0, false);
    }

    static void operator delete(void* graph)
    {
        GetGameHeap().Deallocate(graph, false);
    }
};

// src: reasoned names for the captured graph data and timestamp
struct LoadedGraphDataHash
{
    const char* path;
    uint64_t timestamp;
    uint64_t loadState;
    GraphTable graphs;
};

class ReadClipGeneratorData
{
public:
    int operator()(const FILETIME& arFileID, const ResourceStreamPtr& arspStream) const;

    const FILETIME& cachedFileID;
    LoadedGraphDataHash& loadedGraphs;
};

void BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(BSResourceNiBinaryStream&, const ResourceStreamPtr&, bool, bool);
void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream&);
void BSFixedString_ctor_void(BSFixedString&);
void BSFixedString_dtor(BSFixedString&);
void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream&, BSFixedString&);
void ReadClipGeneratorDataIntoHashBinary_AnimationClipDataSingleton(unsigned int, BSResourceNiBinaryStream&, LoadedGraphData&);
void ReadClipGeneratorDataIntoHashPlainText_AnimationClipDataSingleton(unsigned int, BSResourceNiBinaryStream&, LoadedGraphData&);

// src: PC_PDB_2019 0x141614740
struct NoOpPreviousValueFunctor {};
bool BSTScatterTableKernel_SetAt_AnimationClipDataSingleton_3(GraphTableKernel*, GraphEntry*, unsigned int, const BSFixedString&,
                   const LoadedGraphData* const&, NoOpPreviousValueFunctor&);
void BSTScatterTableBase_Rehash_AnimationClipDataSingleton_3(GraphTableKernel*);

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
void GenerateCRC(unsigned int& result, uint64_t value, unsigned int seed);
}

// src: PC_PDB_2019 0x141b13c20
namespace BSStringUtilities
{
char* Rstrip(char* text);
}

// src: PC_PDB_2019 0x141610970 (<lambda_725dab737ecdd42544bc25696dabb612>::operator(); closure type modeled as ReadClipGeneratorData)
int ReadClipGeneratorData::operator()(const FILETIME& arFileID, const ResourceStreamPtr& arspStream) const
{
    // Q14: Read the two halves of the incoming identifier before combining them.
    const unsigned long incomingLow = arFileID.dwLowDateTime;
    const unsigned long incomingHigh = arFileID.dwHighDateTime;
    const FILETIME& cached = cachedFileID;
    const unsigned long cachedHigh = cached.dwHighDateTime;
    const uint64_t fileID = (static_cast<uint64_t>(incomingHigh) << 32) | incomingLow;
    const uint64_t cachedID = (static_cast<uint64_t>(cachedHigh) << 32) | cached.dwLowDateTime;
    if (fileID != cachedID)
    {
        BSResourceNiBinaryStream stream;
        BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(stream, arspStream, true, true);
        BSFixedString generatorDataFile;
        BSFixedString_ctor_void(generatorDataFile);
        LoadedGraphData* graph = new LoadedGraphData;
        if (graph)
        {
            const LoadedGraphData* ploadGraphTemp = graph;
            GraphTable* table = &loadedGraphs.graphs;
            NiBinaryStream& input = stream;
            bool inserted = false;

            if (input.operations->isValid(&input))
            {
                char line[1024];
                stream.GetLine(line, sizeof(line), '\n');
                BSStringUtilities::Rstrip(line);
                const unsigned int version = static_cast<unsigned int>(atoi(line + 1));
                if (version >= 4)
                    SaveLoadBinaryHelpers_LoadFixedString(stream, generatorDataFile);

                unsigned int insertCRC;
                GraphEntry* found = 0;
                if (table)
                {
                    unsigned int hash;
                    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(generatorDataFile.data), 0);
                    GraphEntry* entries = table->kernel.entries;
                    if (entries)
                    {
                        GraphEntry* entry = &entries[(table->kernel.capacity - 1) & hash];
                        if (entry && entry->next)
                        {
                            do
                            {
                                if (entry->key == generatorDataFile.data)
                                {
                                    found = entry;
                                    break;
                                }
                                entry = entry->next;
                            } while (entry && entry != table->kernel.endOfChain);
                        }
                    }
                }

                if (!found)
                {
                    if (version >= 3)
                        ReadClipGeneratorDataIntoHashBinary_AnimationClipDataSingleton(version, stream, *graph);
                    else
                        ReadClipGeneratorDataIntoHashPlainText_AnimationClipDataSingleton(version, stream, *graph);

                    GraphTableKernel& kernel = loadedGraphs.graphs.kernel;
                    BSCRC32::GenerateCRC(insertCRC, reinterpret_cast<uint64_t>(generatorDataFile.data), 0);
                    const unsigned int hash = insertCRC;
                    NoOpPreviousValueFunctor previousValue;
                    while (!BSTScatterTableKernel_SetAt_AnimationClipDataSingleton_3(&kernel, kernel.entries, hash, generatorDataFile, ploadGraphTemp, previousValue))
                        BSTScatterTableBase_Rehash_AnimationClipDataSingleton_3(&kernel);
                    inserted = true;
                }
            }

            if (!inserted)
            {
                graph->~LoadedGraphData();
                GetGameHeap().Deallocate(graph, false);
            }
        }
        BSFixedString_dtor(generatorDataFile);
        BSResourceNiBinaryStream_dtor(stream);
    }

    BSResource::Stream* resource = arspStream.pointer;
    long flags;
    do
    {
        flags = resource->flags;
    } while (_InterlockedCompareExchange(&resource->flags, flags & ~0xE, flags) != flags);
    resource->DoClose();
    return 1;
}
}   // namespace ns_lambda_725dab73_operator_call

// @f4 0x141610c70
namespace ns_SetupInfoInHash {
// (anonymous namespace)::SetupInfoInHash (0x141610c70): builds a clip generator's data and files it under the
// generator's name, freeing any data filed there before.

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

template <class T1, class T2>
struct BSTTuple;

// A name owned by clip generator data; released through the engine's BSFixedString destructor.
class OwnedName : public BSFixedString
{
public:
    ~OwnedName() { BSFixedString_dtor(); }

    void BSFixedString_dtor();   // BSFixedString::~BSFixedString()
};

class ClipGeneratorData
{
public:
    static ClipGeneratorData* Create(const BSFixedString& arBoundAnimationName, const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEventsMap,
                                     float afSpeedMult, float afStartCropTime, bool abMirrored, bool abDynamic);

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    OwnedName kBoundAnimationName;  // 00
};

// src: PC_PDB_2019 0x141610c70
void SetupInfoInHash(const BSFixedString& arGeneratorNameC, const BSFixedString& arBoundAnimationNameC,
                     const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEventsMapC, float aSpeedMultC, float aStartCropTimeC,
                     bool aMirrored, bool aDynamic, BSTHashMap<BSFixedString, const ClipGeneratorData*>& arClipGeneratorData)
{
    const BSFixedString* const& rpName = &arGeneratorNameC;
    const ClipGeneratorData* pclipGeneratorData = ClipGeneratorData::Create(arBoundAnimationNameC, arEventsMapC, aSpeedMultC, aStartCropTimeC, aMirrored, aDynamic);
    const ClipGeneratorData* pOld;
    if (arClipGeneratorData.GetValue(*rpName, pOld) && pOld)
        delete pOld;
    arClipGeneratorData.SetAt(*rpName, pclipGeneratorData);
}
}   // namespace ns_SetupInfoInHash

// @f4 0x142adff10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationClipDataSingleton

// @f4 0x142adff20
namespace ns_init_DEG_15_AnimationClipDataSingleton {
extern float DEG_1_AnimationClipDataSingleton;
extern float DEG_15_AnimationClipDataSingleton;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationClipDataSingleton()
{
    DEG_15_AnimationClipDataSingleton = DEG_1_AnimationClipDataSingleton * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationClipDataSingleton

// @f4 0x142adff40
namespace ns_init_DEG_1_AnimationClipDataSingleton {
extern float DEG_TO_RAD_AnimationClipDataSingleton;
extern float DEG_1_AnimationClipDataSingleton;

void init_DEG_1_AnimationClipDataSingleton()
{
    DEG_1_AnimationClipDataSingleton = DEG_TO_RAD_AnimationClipDataSingleton;
}
}   // namespace ns_init_DEG_1_AnimationClipDataSingleton

// @f4 0x142adff60
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationClipDataSingleton {
extern unsigned char EmptyIdentifierSC_AnimationClipDataSingleton[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationClipDataSingleton()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AnimationClipDataSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationClipDataSingleton

// @f4 0x142adff70
namespace ns_init_SingleAnimationFilenameSC {
extern unsigned char SingleAnimationFilenameSC_AnimationClipDataSingleton[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_SingleAnimationFilenameSC();

void init_SingleAnimationFilenameSC()
{
    BSFixedString_ctor_char(SingleAnimationFilenameSC_AnimationClipDataSingleton, "Meshes/AnimTextData/BehaviorClipInformationAndSubgraphAnimationOffsetsSingleFile.txt");
    atexit_atonexit(atexit_SingleAnimationFilenameSC);
}
}   // namespace ns_init_SingleAnimationFilenameSC

// @f4 0x142adffa0
namespace ns_init_SubgraphClipDataDBDataNameSC {
class BSFixedString;
extern BSFixedString SubgraphClipDataDBDataNameSC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_SubgraphClipDataDBDataNameSC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "SubgraphClipDataDBDataName" string literal.
void InitializeSubgraphClipDataDBDataNameFixedString()
{
    BSFixedString_ctor_char(&SubgraphClipDataDBDataNameSC, "SubgraphClipDataDBDataName");
    atexit_atonexit(atexit_SubgraphClipDataDBDataNameSC);
}
}   // namespace ns_init_SubgraphClipDataDBDataNameSC

// @f4 0x142adffd0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationClipDataSingleton {
extern float DEG_15_AnimationClipDataSingleton;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationClipDataSingleton;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationClipDataSingleton()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationClipDataSingleton = DEG_15_AnimationClipDataSingleton;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationClipDataSingleton

// @f4 0x142adfff0
namespace ns_init_registerASubgraphAndOffsetDBData {
extern unsigned char atexit_registerASubgraphAndOffsetDBData[];
extern unsigned char AutoRegisterCreator_vftable_241[];
extern unsigned char registerASubgraphAndOffsetDBData[];
extern unsigned char SubgraphClipDataDBDataNameSC[];
unsigned char BSTScatterTableKernel_SetAt_BShkbHkxDB(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance_BShkbHkxDB();
void BSTScatterTableBase_Rehash_BShkbHkxDB(__int64);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(__int64, __int64, int);

void init_registerASubgraphAndOffsetDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)registerASubgraphAndOffsetDBData);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance_BShkbHkxDB();
        v1017 = (__int64)((__int64)(*(__int64*)SubgraphClipDataDBDataNameSC));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC_u_int_u_int64_u_int((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)SubgraphClipDataDBDataNameSC);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)BSTScatterTableKernel_SetAt_BShkbHkxDB((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_BShkbHkxDB((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)SubgraphClipDataDBDataNameSC);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt_BShkbHkxDB((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)AutoRegisterCreator_vftable_241);
    __int64 v1088 = (__int64)((__int64)atexit_registerASubgraphAndOffsetDBData);
    *(__int64*)registerASubgraphAndOffsetDBData = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace ns_init_registerASubgraphAndOffsetDBData
