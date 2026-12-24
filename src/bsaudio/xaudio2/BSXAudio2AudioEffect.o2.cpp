// Functions of bsaudio/xaudio2/BSXAudio2AudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xapobase.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141b05090
namespace ns_BSStateVariableFilter_XAPO_Process {
namespace
{
// src: RTTI
class BSStateVariableFilter_XAPO : public CXAPOBase
{
public:
    virtual void Process(unsigned int auiInputParamCount,
                         const XAPO_PROCESS_BUFFER_PARAMETERS* apInputParams,
                         unsigned int auiOutputParamCount,
                         XAPO_PROCESS_BUFFER_PARAMETERS* apOutputParams,
                         int abIsEnabled);

private:
    // src: reasoned from the per-channel state-variable filter and its coefficients.
    float lowPass[8];
    float bandPass[8];
    float sampleRate;
    float frequencyCoefficient;
    float damping;
    unsigned int channelCount;
    int outputMode;
};

// src: PC_PDB_2019 0x141b05090
void BSStateVariableFilter_XAPO::Process(unsigned int auiInputParamCount,
                                         const XAPO_PROCESS_BUFFER_PARAMETERS* apInputParams,
                                         unsigned int,
                                         XAPO_PROCESS_BUFFER_PARAMETERS*,
                                         int abIsEnabled)
{
    if (abIsEnabled == 0 || auiInputParamCount == 0 || apInputParams == nullptr
        || apInputParams->BufferFlags != XAPO_BUFFER_VALID)
        return;

    float* pBuffer = static_cast<float*>(apInputParams->pBuffer);
    float fpassOutputA[4];

    for (unsigned int frame = 0; frame < apInputParams->ValidFrameCount; frame++)
    {
        for (unsigned int i = 0; i < channelCount; i++)
        {
            const float fInput = *pBuffer++;
            const float residual = fInput - lowPass[i];
            const float dampedBand = bandPass[i] * damping;
            const float highPassOutput = residual - dampedBand;
            fpassOutputA[0] = highPassOutput;
            // Q14: Retain the order of state updates and response calculations.
            const float fBandpassOutput = frequencyCoefficient * highPassOutput + bandPass[i];
            const float lowPassOutput = frequencyCoefficient * fBandpassOutput + lowPass[i];
            fpassOutputA[2] = fBandpassOutput;
            fpassOutputA[3] = lowPassOutput + highPassOutput;
            bandPass[i] = fBandpassOutput;
            lowPass[i] = lowPassOutput;
            fpassOutputA[1] = lowPassOutput;
            *(pBuffer - 1) = fpassOutputA[outputMode];
        }
    }
}
}
}   // namespace ns_BSStateVariableFilter_XAPO_Process

// @f4 0x141b052a0
namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_QFreeObject {
// src: PC_PDB_2019 0x141b052a0
namespace
{
// Cache entry of BSCXAPOCache<BSOverdrive_XAPO,16>: an XAPO effect object with a
// COM-style reference count at 0x2c and the overdrive gain/threshold settings at
// 0x30..0x48 (total size 0x50).
struct BSOverdrive_XAPO
{
    virtual void vf00();
    virtual int AddRef();
    virtual void Release();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void ResetState();

    char gap08[0x24];
    int m_lReferenceCount;
    unsigned int uiChannelCount;
    float fInputGain;
    float fOutputGain;
    float fLowThreshold;
    float fHighThreshold;
    float fInverseThresholdDelta;
    float fThresholdRatio;
    char gap4c[4];
};

// Fixed-size pool of XAPO effects; QFreeObject hands out a slot whose reference
// count is one, raising it for the caller, or allocates a fresh effect.
template <class T, unsigned int N>
struct BSCXAPOCache
{
    T ObjectCacheA[N];

    T* QFreeObject();
};
}

extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSOverdrive_XAPO_RegPropC[];
extern unsigned char BSOverdrive_XAPO_vftable[];

void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);
void* MemoryManager_Allocate(void* cbuffer, unsigned int size, unsigned int alignment, bool zero);
void CXAPOBase_ctor(void* object, const void* registrationProperties);

BSOverdrive_XAPO* BSCXAPOCache<BSOverdrive_XAPO, 16>::QFreeObject()
{
    BSOverdrive_XAPO* found = 0;
    unsigned int index = 0;
    while (index < 16)
    {
        BSOverdrive_XAPO* object = &ObjectCacheA[index];
        if (object->m_lReferenceCount == 1)
        {
            if (object->AddRef() == 2)
            {
                found = object;
                object->ResetState();
            }
            else
            {
                object->Release();
            }
        }
        ++index;
        if (!found)
            continue;
        return found;
    }
    if (!found)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        found = (BSOverdrive_XAPO*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
        if (!found)
            return found;

        CXAPOBase_ctor(found, BSOverdrive_XAPO_RegPropC);
        found->uiChannelCount = 0;
        *(void**)found = BSOverdrive_XAPO_vftable;
        found->fInputGain = 1.0f;
        found->fOutputGain = 1.0f;
        found->fLowThreshold = 0.25f;
        found->fHighThreshold = 0.75f;
        found->fInverseThresholdDelta = 2.0f;
        found->fThresholdRatio = 3.0f;
        return found;
    }
    return found;
}
}   // namespace ns_BSCXAPOCache_BSOverdrive_XAPO_16_QFreeObject

// @f4 0x141b053b0
namespace ns_BSCXAPOCache_BSStateVariableFilter_XAPO_16_QFreeObject {
struct BSCXAPOWrapperVtbl
{
    virtual void s0();
    virtual int s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
};

struct BSCXAPOWrapper : BSCXAPOWrapperVtbl
{
    uint8_t pad0[0x24];
    int m_state;
    uint8_t pad30[0x58];
};

struct BSCXAPOCache
{
    BSCXAPOWrapper m_objects[16];
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* BSStateVariableFilter_XAPO_ctor(void* p);

BSCXAPOWrapper* BSCXAPOCache_BSStateVariableFilter_XAPO_16_QFreeObject(BSCXAPOCache* self)
{
    BSCXAPOWrapper* p = 0;
    unsigned int i = 0;
    do
    {
        if (i >= 16)
            break;
        BSCXAPOWrapper* e = &self->m_objects[i];
        if (e->m_state == 1)
        {
            int r = e->s1();
            if (r == 2)
            {
                p = e;
                e->s17();
            }
            else
            {
                e->s2();
            }
        }
        ++i;
    } while (p == 0);

    if (p == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x88, 0, 0);
        p = mem != 0 ? (BSCXAPOWrapper*)BSStateVariableFilter_XAPO_ctor(mem) : (BSCXAPOWrapper*)0;
    }
    return p;
}
}   // namespace ns_BSCXAPOCache_BSStateVariableFilter_XAPO_16_QFreeObject

// @f4 0x141b054e0
namespace ns_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect* next;
};

struct Table_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect* entries;
};

void BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect_2(Table_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect* table, Entry_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect* source);

void BSTScatterTableBase_Rehash_BSXAudio2AudioEffect(Table_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect* entries = (Entry_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSXAudio2AudioEffect

// @f4 0x141b055f0
namespace ns_BSDelayEffect_XAPO_ResetState {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct Pool {
    char unk0000[0x30];
    char storage[0x9600];  // 30
    char unk9630[8];
    char* next;            // 9638
    char unk9640[0xc];
    unsigned int used;     // 964c
};

// src: reasoned; clears the pool storage and resets the allocation cursor. Name unknown.
void BSDelayEffect_XAPO_ResetState(Pool* pool)
{
    memset(pool->storage, 0, 0x9600);
    pool->next = pool->storage;
    pool->used = 0;
}
}   // namespace ns_BSDelayEffect_XAPO_ResetState

// @f4 0x141b05630
namespace ns_BSOverdrive_XAPO_ResetState {
// Does nothing (an empty override or callback).
void BSOverdrive_XAPO_ResetState()
{
}
}   // namespace ns_BSOverdrive_XAPO_ResetState

// @f4 0x141b05640
namespace ns_BSStateVariableFilter_XAPO_ResetState {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields30And38And40And48And50And58And60And68(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint64_t*>(fields + 104) = 0;
}
}   // namespace ns_BSStateVariableFilter_XAPO_ResetState

// @f4 0x141b05670
namespace ns_BSTHashMapBase_SetAt_u_int_BSCXAPOWrapper_void_BSCXAPOWrapper_void {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_u_int_BSCXAPOWrapper_void_BSCXAPOWrapper_void(void*);

void BSTHashMapBase_SetAt_u_int_BSCXAPOWrapper_void_BSCXAPOWrapper_void(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_u_int_BSCXAPOWrapper_void_BSCXAPOWrapper_void(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_u_int_BSCXAPOWrapper_void_BSCXAPOWrapper_void

// @f4 0x141b05680
namespace ns_BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect_2 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSXAudio2AudioEffect(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSXAudio2AudioEffect(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect_2

// @f4 0x141b057d0
namespace ns_BSStateVariableFilter_XAPO_SetFrequencyControl {
// The sine function.  src: reasoned name
extern "C" float sinf(float aValue);

// The object being updated.  src: reasoned name
struct Self
{
    char pad000[0x74];
    float m_f74;  // 0x74
};

// Stores the scaled sine of the ratio.
// src: reasoned name
void BSStateVariableFilter_XAPO_SetFrequencyControl(Self* self, float a2, float a3)
{
    self->m_f74 = sinf(a2 * 3.14159274f / a3) * 2.0f;
}
}   // namespace ns_BSStateVariableFilter_XAPO_SetFrequencyControl
