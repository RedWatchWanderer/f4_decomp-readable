// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x140cc10b0
namespace ns_RadioManager_Revert {
void RadioManager_Reset(int value);

void RadioManager_Revert()
{
	RadioManager_Reset(0);
}
}   // namespace ns_RadioManager_Revert

// @f4 0x140cc10c0
namespace ns_RadioManager_RegisterRadioTransmitter {
void RegisterRadioTransmitterImpl_TESObjectREFR_u_int_TESObjectREFR_bool(void*, void*, void*, unsigned char);

void RadioManager_RegisterRadioTransmitter(void* apArg1, void* apArg2, void* apArg3)
{
    RegisterRadioTransmitterImpl_TESObjectREFR_u_int_TESObjectREFR_bool(apArg1, apArg2, apArg3, 1);
}
}   // namespace ns_RadioManager_RegisterRadioTransmitter

// @f4 0x140cc1860
namespace ns_RadioManager_QInvalidStation {
// Returns zero.
float RadioManager_QInvalidStation()
{
    return 0.0f;
}
}   // namespace ns_RadioManager_QInvalidStation

// @f4 0x140cc1870
namespace ns_RadioManager_EnumeratePlayerDiscoveredStations {
extern unsigned char DiscoveredFreqs[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char RadioStateLock_2[];
void BSTScatterTableKernel_NoOpFunctor_float_float(__int64, __int64);
void BSTSetBase_CopyTo_RadioManager(__int64, __int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSReadWriteLock_LockForRead(__int64);
__int64 BSReadWriteLock_UnlockRead(__int64);

__int64 RadioManager_EnumeratePlayerDiscoveredStations(__int64 obj)
{
    unsigned int count;
    __int64 value;
    __int64 cursor = *(__int64*)((char*)obj + 0x28);
    if (cursor != 0) {
        count = *(int*)((char*)obj + 0xc);
        if (count != 0) {
            do {
                --count;
                if (*(__int64*)((char*)cursor + 8) != 0) {
                    BSTScatterTableKernel_NoOpFunctor_float_float(cursor, cursor);
                    *(__int64*)((char*)cursor + 8) = 0;
                }
                cursor += 16;
            } while (count != 0);
        }
        value = *(__int64*)((char*)obj + 0x28);
        if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value, 0);
        *(int*)((char*)obj + 0xc) = 0;
        *(__int64*)((char*)obj + 0x28) = 0;
    } else {
        *(int*)((char*)obj + 0xc) = 0;
    }
    *(int*)((char*)obj + 0x10) = 0;
    *(int*)((char*)obj + 0x14) = 0;
    BSReadWriteLock_LockForRead((__int64)RadioStateLock_2);
    BSTSetBase_CopyTo_RadioManager((__int64)DiscoveredFreqs, obj);
    return BSReadWriteLock_UnlockRead((__int64)RadioStateLock_2);
}
}   // namespace ns_RadioManager_EnumeratePlayerDiscoveredStations

// @f4 0x140cc1950
namespace ns_RadioManager_GetRadioStationName {
extern uint8_t RadioStateLock_2;
extern uint8_t TransmitterMap_at_8;

extern "C" void BSReadWriteLock_LockForRead(void* allocator);
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_a6ab018d(void* receiver, void** items);
extern "C" void BSReadWriteLock_UnlockRead(void* allocator);

struct FloatBox
{
    float value;
};

void* RadioManager_GetRadioStationName(float arg)
{
    void* result = 0;
    bool flag = false;

    BSReadWriteLock_LockForRead(&RadioStateLock_2);
    void* items[3];
    items[0] = &arg;
    items[1] = &flag;
    items[2] = &result;
    BSTScatterTableBase_ForEachImpl_lambda_a6ab018d(&TransmitterMap_at_8, items);
    void* captured = result;
    BSReadWriteLock_UnlockRead(&RadioStateLock_2);
    return captured;
}
}   // namespace ns_RadioManager_GetRadioStationName

// @f4 0x140cc19d0
namespace ns_RadioManager_TunePlayerRadio {
struct StackObj60
{
    float m0; // +0x0
    unsigned char m4; // +0x4
};

extern __declspec(thread) int etMemContextS_2;
extern unsigned char PipboyRadioTuningEventSource[];
extern void* pPlayer_2;
void* TESObjectREFR_GetHandle(void*, void*);
void* RadioManager_SetReceiverFrequency(void*, float);
void* BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify(void*, void*);

void RadioManager_TunePlayerRadio(float apArg1, unsigned char apArg2)
{
    int tmp;
    StackObj60 tmp2;
    int value = etMemContextS_2;
    etMemContextS_2 = 0x2f;
    void* result = TESObjectREFR_GetHandle(pPlayer_2, &tmp);
    RadioManager_SetReceiverFrequency(result, apArg1);
    tmp2.m0 = apArg1;
    tmp2.m4 = apArg2;
    BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify(PipboyRadioTuningEventSource, &tmp2);
    etMemContextS_2 = value;
}
}   // namespace ns_RadioManager_TunePlayerRadio

// @f4 0x140cc1a60
namespace ns_RadioManager_QCurrentPlayerFreq {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" void* pPipboyReceiver_2;
extern "C" uint8_t RadioStateLock_2;

extern "C" float RadioManager_QCurrentPlayerFreq()
{
    BSReadWriteLock_LockForRead(&RadioStateLock_2);
    void* p = pPipboyReceiver_2;
    float result;
    if (p != nullptr) {
        result = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x4C);
    } else {
        result = 0.0f;
    }
    BSReadWriteLock_UnlockRead(&RadioStateLock_2);
    return result;
}
}   // namespace ns_RadioManager_QCurrentPlayerFreq

// @f4 0x140cc1ab0
namespace ns_RadioManager_IsPlayerInOuterRange {
extern char RadioStateLock_2;
extern void* pPipboyReceiver_2;
extern char TransmitterMap_at_8;

struct Query {
    float* value;
    bool* result;
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSTScatterTableBase_ForEachImpl_lambda_a8793249(void* table, Query* q);

bool RadioManager_IsPlayerInOuterRange(float value)
{
    bool result = false;
    BSReadWriteLock_LockForRead(&RadioStateLock_2);
    if (pPipboyReceiver_2) {
        Query q;
        q.value = &value;
        q.result = &result;
        BSTScatterTableBase_ForEachImpl_lambda_a8793249(&TransmitterMap_at_8, &q);
    }
    bool r = result;
    BSReadWriteLock_UnlockRead(&RadioStateLock_2);
    return r;
}
}   // namespace ns_RadioManager_IsPlayerInOuterRange

// @f4 0x140cc1cf0
namespace ns_RadioManager_QPlayerRadioEnabled {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);
extern "C" void* RadioStateLock_2;
extern "C" void* pPipboyReceiver_2;

extern "C" bool RadioManager_QPlayerRadioEnabled()
{
    BSReadWriteLock_LockForRead(&RadioStateLock_2);
    void* p = pPipboyReceiver_2;
    bool result;
    if (p != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x5c) != 0) {
        result = true;
    } else {
        result = false;
    }
    BSReadWriteLock_UnlockRead(&RadioStateLock_2);
    return result;
}
}   // namespace ns_RadioManager_QPlayerRadioEnabled
