// Functions of bshavok/bhkCollisionQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141dbcb40
namespace ns_bhkCollisionQuery_InitSDM {
class DispatchInterface_9c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t hkSemaphore_ctor(uint64_t, uint32_t, uint32_t, uint32_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint64_t ullRayCastRequestedBegin;
extern uint64_t ullRayCastRequestedEnd;
extern uint64_t ullRayCastProcessedBegin;
extern uint64_t ullRayCastProcessedEnd;
extern uint64_t ullRayCastResultBegin;
extern uint64_t ullRayCastResultEnd;
extern uint64_t ullShapeCastRequestedBegin;
extern uint64_t ullShapeCastRequestedEnd;
extern uint64_t ullShapeCastProcessedBegin;
extern uint64_t ullShapeCastProcessedEnd;
extern uint64_t ullShapeCastResultBegin;
extern uint64_t ullShapeCastResultEnd;
extern uint64_t ullClosestRequestedBegin;
extern uint64_t ullClosestRequestedEnd;
extern uint64_t ullClosestProcessedBegin;
extern uint64_t ullClosestProcessedEnd;
extern uint64_t ullClosestResultBegin;
extern uint64_t ullClosestResultEnd;
extern uint64_t pBusyWaitSema;

void bhkCollisionQuery_InitSDM()
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    ullRayCastRequestedBegin = static_cast<uint64_t>(0);
    ullRayCastRequestedEnd = static_cast<uint64_t>(0);
    ullRayCastProcessedBegin = static_cast<uint64_t>(0);
    ullRayCastProcessedEnd = static_cast<uint64_t>(0);
    ullRayCastResultBegin = static_cast<uint64_t>(0);
    ullRayCastResultEnd = static_cast<uint64_t>(0);
    ullShapeCastRequestedBegin = static_cast<uint64_t>(0);
    ullShapeCastRequestedEnd = static_cast<uint64_t>(0);
    ullShapeCastProcessedBegin = static_cast<uint64_t>(0);
    ullShapeCastProcessedEnd = static_cast<uint64_t>(0);
    ullShapeCastResultBegin = static_cast<uint64_t>(0);
    ullShapeCastResultEnd = static_cast<uint64_t>(0);
    ullClosestRequestedBegin = static_cast<uint64_t>(0);
    ullClosestRequestedEnd = static_cast<uint64_t>(0);
    ullClosestProcessedBegin = static_cast<uint64_t>(0);
    ullClosestProcessedEnd = static_cast<uint64_t>(0);
    ullClosestResultBegin = static_cast<uint64_t>(0);
    ullClosestResultEnd = static_cast<uint64_t>(0);
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_9c*>(value21)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x8));
    if (!(callResult2 == 0)) {
        const uint64_t callResult3 = hkSemaphore_ctor(callResult2, 0, 0x3e8, 0);
        pBusyWaitSema = callResult3;
        return;
    }
    pBusyWaitSema = static_cast<uint64_t>(0);
    return;
}
}   // namespace ns_bhkCollisionQuery_InitSDM

// @f4 0x141dbcc20
namespace ns_bhkCollisionQuery_KillSDM {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router
extern void* pBusyWaitSema;  // the current instance

struct Allocator {
    virtual void Unused0();
    virtual void Unused1();
    virtual void BlockFree(void* block, int size);
};

void hkSemaphore_dtor(void* object);

// Destroys the current instance pBusyWaitSema (hkSemaphore_dtor), returns its 8-byte block to the thread's heap and
// clears the pointer.
void bhkCollisionQuery_KillSDM()
{
    void* instance = pBusyWaitSema;
    if (instance) {
        hkSemaphore_dtor(instance);
        char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        (*reinterpret_cast<Allocator**>(router + 0x58))->BlockFree(instance, 8);
    }
    pBusyWaitSema = 0;
}
}   // namespace ns_bhkCollisionQuery_KillSDM

// @f4 0x141dbcc70
namespace ns_bhkCollisionQuery_RequestQuery {
extern unsigned char RequestBufferALock[];
extern uint64_t ullRayCastRequestedBegin;
extern uint64_t ullRayCastRequestedEnd;
extern uint64_t ullShapeCastRequestedBegin;
extern uint64_t ullShapeCastRequestedEnd;
extern uint64_t ullClosestRequestedBegin;
extern uint64_t ullClosestRequestedEnd;
extern unsigned char RayCastRequestA_2[];
extern unsigned char ShapeCastRequestA[];
extern unsigned char ClosestRequestA_2[];
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
uint64_t* bhkCollisionQueryRequest_operator_assign(void*, void*);

uint64_t* bhkCollisionQuery_RequestQuery(uint64_t* a1, int64_t a2)
{
  uint64_t u1;
  int i3;

  BSReadWriteLock_LockForWrite(RequestBufferALock);
  i3 = 7;
  u1 = 0xffffffffffffffff;
  if (((uint32_t)(*(uint32_t*)(a2 + 0x44) & 7) == 0) && (ullRayCastRequestedEnd - ullRayCastRequestedBegin < 0x100)) {
    bhkCollisionQueryRequest_operator_assign((uint8_t*)RayCastRequestA_2 + (ullRayCastRequestedEnd & 0xff) * 0x50, (void*)a2);
    u1 = ullRayCastRequestedEnd++;
    i3 = 0;
  }
  else if (((uint32_t)(*(uint32_t*)(a2 + 0x44) & 7) == 1) && (ullShapeCastRequestedEnd - ullShapeCastRequestedBegin < 0x100)) {
    bhkCollisionQueryRequest_operator_assign((uint8_t*)ShapeCastRequestA + (ullShapeCastRequestedEnd & 0xff) * 0x50, (void*)a2);
    u1 = ullShapeCastRequestedEnd++;
    i3 = 1;
  }
  else if (((uint32_t)(*(uint32_t*)(a2 + 0x44) & 7) == 2) && (ullClosestRequestedEnd - ullClosestRequestedBegin < 0x100)) {
    bhkCollisionQueryRequest_operator_assign((uint8_t*)ClosestRequestA_2 + (ullClosestRequestedEnd & 0xff) * 0x50, (void*)a2);
    u1 = ullClosestRequestedEnd++;
    i3 = 2;
  }
  *a1 = (int64_t)i3 << 0x3d | u1 & 0x1fffffffffffffff;
  BSReadWriteLock_UnlockWrite(RequestBufferALock);
  return a1;
}
}   // namespace ns_bhkCollisionQuery_RequestQuery

// @f4 0x141dbcde0
namespace ns_bhkCollisionQuery_CancelQuery {
struct Handle
{
    uint64_t value;
};

extern uint64_t ullRayCastRequestedBegin;
extern uint64_t ullRayCastRequestedEnd;
extern uint8_t RayCastRequestA_2;
extern uint64_t ullShapeCastRequestedBegin;
extern uint64_t ullShapeCastRequestedEnd;
extern uint8_t ShapeCastRequestA;

void bhkCollisionQueryRequest_Cancel(void* entry);

bool bhkCollisionQuery_CancelQuery(Handle* handle)
{
    uint64_t value = handle->value;
    uint64_t index = value & 0x1fffffffffffffffULL;
    uint8_t type = (uint8_t)((value >> 0x3d) & 7);
    bool result = false;

    if (type == 0 && index >= ullRayCastRequestedBegin && index <= ullRayCastRequestedEnd)
    {
        uint8_t low = (uint8_t)index;
        void* entry = &RayCastRequestA_2 + (uint64_t)low * 0x50;
        bhkCollisionQueryRequest_Cancel(entry);
        result = true;
    }

    uint64_t value2 = handle->value;
    uint8_t type2 = (uint8_t)((value2 >> 0x3d) & 7);
    if (type2 == 1 && index >= ullShapeCastRequestedBegin && index <= ullShapeCastRequestedEnd)
    {
        uint8_t low = (uint8_t)index;
        void* entry = &ShapeCastRequestA + (uint64_t)low * 0x50;
        bhkCollisionQueryRequest_Cancel(entry);
        return true;
    }

    return result;
}
}   // namespace ns_bhkCollisionQuery_CancelQuery

// @f4 0x141dbcea0
namespace ns_bhkCollisionQuery_GetResults {
struct hknpShape;
struct hknpCollisionResult
{
    uint8_t unk00[0x60];
};

struct bhkCollisionQueryResultHandle
{
    unsigned __int64 ullData;
};

enum bhkCollisionQueryType : uint32_t
{
    BHK_QUERY_TYPE_RAYCAST = 0,
    BHK_QUERY_TYPE_SHAPECAST = 1,
    BHK_QUERY_TYPE_CLOSEST = 2
};

struct bhkCollisionQueryResult
{
    const hknpCollisionResult* pCollisionResultA;
    uint32_t uiResultSize;
    bhkCollisionQueryType eQueryType;
};

class bhkCollisionQueryRequest
{
public:
    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    unsigned __int64 CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    uint32_t uiFilter;
    uint8_t ucUnknown44;
    uint8_t ucResultSize;
    uint16_t usUnknown46;
    uint32_t uiResultIdx;
    uint32_t uiUnknown4c;

    bhkCollisionQueryRequest& operator=(const bhkCollisionQueryRequest& arOther);
};

struct BSReadWriteLock
{
    void LockForRead();
    void UnlockRead();
};

extern BSReadWriteLock RequestBufferALock;

extern unsigned __int64 ullRayCastRequestedBegin;
extern unsigned __int64 ullRayCastRequestedEnd;
extern unsigned __int64 ullRayCastProcessedBegin;
extern unsigned __int64 ullRayCastProcessedEnd;
extern unsigned __int64 ullShapeCastRequestedBegin;
extern unsigned __int64 ullShapeCastRequestedEnd;
extern unsigned __int64 ullShapeCastProcessedBegin;
extern unsigned __int64 ullShapeCastProcessedEnd;
extern unsigned __int64 ullClosestRequestedBegin;
extern unsigned __int64 ullClosestRequestedEnd;
extern unsigned __int64 ullClosestProcessedBegin;
extern unsigned __int64 ullClosestProcessedEnd;

extern bhkCollisionQueryRequest RayCastRequestA_2[];
extern hknpCollisionResult RayCastResultA[];
extern bhkCollisionQueryRequest ShapeCastRequestA[];
extern hknpCollisionResult ShapeCastResultA[];
extern bhkCollisionQueryRequest ClosestRequestA_2[];
extern hknpCollisionResult ClosestResultA[];

namespace bhkCollisionQuery
{
    enum ResultsState : uint32_t
    {
        RESULTS_NONE = 0,
        RESULTS_READY = 1,
        RESULTS_PENDING = 2,
        RESULTS_INVALID = 3
    };

    ResultsState GetResults(bhkCollisionQueryResultHandle const& arRequestHandle,
                            bhkCollisionQueryResult& arResults,
                            bhkCollisionQueryRequest* apOriginalRequest);
}

typedef unsigned __int64 u64;

// src: PC_PDB_2019 0x141dbcea0
bhkCollisionQuery::ResultsState bhkCollisionQuery::GetResults(bhkCollisionQueryResultHandle const& arRequestHandle,
                                                             bhkCollisionQueryResult& arResults,
                                                             bhkCollisionQueryRequest* apOriginalRequest)
{
    if (arRequestHandle.ullData != 0xFFFFFFFFFFFFFFFFui64)
    {
        ResultsState eState = RESULTS_INVALID;

        RequestBufferALock.LockForRead();

        const u64 ullHandle = arRequestHandle.ullData;
        const u64 ullIndex = ullHandle & 0x1FFFFFFFFFFFFFFFui64;
        const int iType = static_cast<int>((ullHandle >> 61) & 7);

        u64 ullLower;
        u64 ullUpper;
        u64 ullPendingLower;
        u64 ullPendingUpper;
        const hknpCollisionResult* pResults;
        const bhkCollisionQueryRequest* pSlots;

        switch (iType)
        {
        case 0:
            ullLower = ullRayCastProcessedBegin;
            ullUpper = ullRayCastProcessedEnd;
            ullPendingLower = ullRayCastRequestedBegin;
            ullPendingUpper = ullRayCastRequestedEnd;
            pResults = RayCastResultA;
            pSlots = RayCastRequestA_2;
            break;
        case 1:
            ullLower = ullShapeCastProcessedBegin;
            ullUpper = ullShapeCastProcessedEnd;
            ullPendingLower = ullShapeCastRequestedBegin;
            ullPendingUpper = ullShapeCastRequestedEnd;
            pResults = ShapeCastResultA;
            pSlots = ShapeCastRequestA;
            break;
        case 2:
            ullLower = ullClosestProcessedBegin;
            ullUpper = ullClosestProcessedEnd;
            ullPendingLower = ullClosestRequestedBegin;
            ullPendingUpper = ullClosestRequestedEnd;
            pResults = ClosestResultA;
            pSlots = ClosestRequestA_2;
            break;
        default:
            goto done;
        }

        if (ullIndex >= ullLower && ullIndex < ullUpper)
        {
            const bhkCollisionQueryRequest& kSlot = pSlots[static_cast<uint8_t>(ullIndex)];
            if (kSlot.uiResultIdx != 0xFFFFFFFFu)
            {
                arResults.pCollisionResultA = &pResults[kSlot.uiResultIdx];
                eState = RESULTS_READY;
                arResults.uiResultSize = kSlot.ucResultSize;
                arResults.eQueryType = static_cast<bhkCollisionQueryType>(iType);
                if (apOriginalRequest)
                    *apOriginalRequest = kSlot;
            }
        }
        else if (ullIndex >= ullPendingLower && ullIndex <= ullPendingUpper)
        {
            eState = RESULTS_PENDING;
        }

    done:
        RequestBufferALock.UnlockRead();
        return eState;
    }

    return RESULTS_NONE;
}
}   // namespace ns_bhkCollisionQuery_GetResults
