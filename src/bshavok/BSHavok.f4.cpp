// Functions of bshavok/BSHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141dbada0
namespace ns_BSHavok_SetHavokStackSize {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) int etMemContextS_2;
extern BSFixedString HavokStackThreadNameSC;
extern uint32_t HavokThreadMemorySink_HavokThreadMemoryMap_uiSize;
extern void* HavokThreadMemorySink_HavokThreadMemoryMap_pTerminator;
extern void* HavokThreadMemorySink_HavokThreadMemoryMap_pTable;
extern unsigned char HavokThreadMemorySink_HavokThreadMemoryMap_at_8[];

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);
void* BSTSmartPointer_operator_assign_BSHavok(void*, void*);
void bhkThreadMemoryRouter_dtor(void*);
void* bhkThreadMemoryRouter_ctor(void*, const BSFixedString&, uint32_t, bool, uint32_t);
void BSTScatterTableBase_Rehash_BSHavok(void*);

class BSThread;

struct ThreadContextScope
{
    ThreadContextScope(int context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ThreadContextScope() { etMemContextS_2 = saved; }
    int saved;
};

struct ThreadMapLock
{
    void Lock()
    {
        struct { uint32_t v; } count = { 0 };
        while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0) {
            if (count.v < 0x2710) {
                ++count.v;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&uiLock, 0);
    }
    volatile long uiLock;
};

extern ThreadMapLock HavokThreadMemorySink_MapLock;

class ThreadMemoryRouterPtr
{
public:
    ThreadMemoryRouterPtr() : pPtr(0) {}
    ~ThreadMemoryRouterPtr()
    {
        if (pPtr) {
            long count = _InterlockedDecrement((long*)pPtr);
            if (count == 0) {
                void* router = pPtr;
                bhkThreadMemoryRouter_dtor(router);
                MemoryManager::Instance().Deallocate(router, false);
            }
        }
    }
    void* pPtr;
};

struct ThreadMemoryRouterValue
{
    ThreadMemoryRouterPtr First;
    uint32_t Second;
};

struct ScatterEntry
{
    const BSThread* key;
    ThreadMemoryRouterValue value;
    ScatterEntry* next;
};

struct NoOpPreviousValueFunctor
{
};

bool BSTScatterTableKernel_SetAt_BSHavok(void*, void*, uint32_t, const BSThread* const*, ThreadMemoryRouterValue*, NoOpPreviousValueFunctor*);

static inline bool FindThreadValue(const BSThread* apThread, uint32_t crc, ThreadMemoryRouterPtr& outValue)
{
    ScatterEntry* foundEntry = 0;
    if (HavokThreadMemorySink_HavokThreadMemoryMap_pTable != 0) {
        ScatterEntry* bucket = (ScatterEntry*)((uint8_t*)HavokThreadMemorySink_HavokThreadMemoryMap_pTable + (((uint64_t)(HavokThreadMemorySink_HavokThreadMemoryMap_uiSize - 1) & crc) << 5));
        if (bucket != 0 && bucket->next != 0) {
            ScatterEntry* sentinel = (ScatterEntry*)HavokThreadMemorySink_HavokThreadMemoryMap_pTerminator;
            do {
                if (bucket->key == apThread) {
                    foundEntry = bucket;
                    break;
                }
                bucket = bucket->next;
                if (bucket == 0)
                    break;
            } while (bucket != sentinel);
        }
    }
    bool found = foundEntry != 0;
    if (found) {
        if ((void*)&foundEntry->value.First != (void*)&outValue)
            BSTSmartPointer_operator_assign_BSHavok(&outValue, &foundEntry->value.First);
    }
    return found;
}

void BSHavok_SetHavokStackSize(const BSThread* apThread, uint32_t auiSize, uint32_t auiHavokWorkerThreadNumber)
{
    ThreadContextScope context(0x32);
    {
        ThreadMemoryRouterValue entry;
        HavokThreadMemorySink_MapLock.Lock();
        uint32_t crcs[2];
        const BSThread* thread = apThread;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&crcs[0], (uint64_t)thread, 0);
        if (!FindThreadValue(thread, crcs[0], entry.First)) {
            void* router = MemoryManager::Instance().Allocate(0x260, 0, false);
            if (router != 0) {
                router = bhkThreadMemoryRouter_ctor(router, HavokStackThreadNameSC, auiSize, true, 3);
                if (router != 0) {
                    _InterlockedIncrement((long*)router);
                    thread = apThread;
                    entry.First.pPtr = router;
                }
            }
            entry.Second = auiHavokWorkerThreadNumber;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&crcs[1], (uint64_t)thread, 0);
            uint32_t hash = crcs[1];
            NoOpPreviousValueFunctor functor;
            while (!BSTScatterTableKernel_SetAt_BSHavok(HavokThreadMemorySink_HavokThreadMemoryMap_at_8, HavokThreadMemorySink_HavokThreadMemoryMap_pTable, hash, &apThread, &entry, &functor)) {
                BSTScatterTableBase_Rehash_BSHavok(HavokThreadMemorySink_HavokThreadMemoryMap_at_8);
            }
        }
        HavokThreadMemorySink_MapLock.Unlock();
    }
}
}   // namespace ns_BSHavok_SetHavokStackSize
