// Functions of bsdevices/BSGamepadDevice in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRINGCS_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRINGCS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "MemoryManager.h"
#include "shared/FixedString.h"
#include "types/ThumbstickDirectionHandler.h"
#include "types/BSFixedStringCS.h"
#include "BSTScatterTable.h"

// @f4 0x141b2e1e0  bsdevices/BSGamepadDevice.cpp:261
namespace ns_ThumbstickDirectionHandler_ResetRepeat {
struct ThumbstickDirectionHandler
{
    float fRepeatTimer;
    float fLongRepeatRate;
    unsigned __int64 field08;
    unsigned int uiNumRepeats;
    float fHeldTime;
};

// src: reasoned - restores the initial value and clears the final pair of fields.
void ResetRecordValues(ThumbstickDirectionHandler* record)
{
    record->fRepeatTimer = record->fLongRepeatRate;
    record->uiNumRepeats = 0;
    record->fHeldTime = 0;
}
}   // namespace ns_ThumbstickDirectionHandler_ResetRepeat

// @f4 0x141b2e330  bsdevices/BSGamepadDevice.cpp:149
namespace ns_BSGamepadDevice_SetDirectionRepeatRates {
struct BSGamepadDevice
{
    unsigned char prefix[0x74];
    float LTDirectionHandler_fLongRepeatRate;
    float LTDirectionHandler_fShortRepeatRate;
    unsigned char secondaryState[0x14];
    float RTDirectionHandler_fLongRepeatRate;
    float RTDirectionHandler_fShortRepeatRate;

    void BSGamepadDevice_SetDirectionRepeatRates(float lower, float upper, bool primary);
};

void BSGamepadDevice::BSGamepadDevice_SetDirectionRepeatRates(float afRepeatShort, float afRepeatLong, bool abLeft)
{
    if (abLeft)
    {
        LTDirectionHandler_fShortRepeatRate = afRepeatShort;
        LTDirectionHandler_fLongRepeatRate = afRepeatLong;
    }
    else
    {
        RTDirectionHandler_fShortRepeatRate = afRepeatShort;
        RTDirectionHandler_fLongRepeatRate = afRepeatLong;
    }
}
}   // namespace ns_BSGamepadDevice_SetDirectionRepeatRates

// @f4 0x141b2e360  bsdevices/BSGamepadDevice.cpp:158
// src: PC_PDB_2019 0x141b2e360
extern volatile float fThumbstickRepeatShort_uValue_str;
extern volatile float fThumbstickRepeatLong_uValue_str;
struct BSGamepadDevice {
    uint8_t pad0[0x70];
    float f70, LTDirectionHandler_fLongRepeatRate, LTDirectionHandler_fShortRepeatRate;
    uint8_t pad7c[0x10];
    float f8c, RTDirectionHandler_fLongRepeatRate, RTDirectionHandler_fShortRepeatRate;
    void RestoreDirectionRepeatRates(bool b);
};

void BSGamepadDevice::RestoreDirectionRepeatRates(bool b)
{
    float* p = &this->f70;
    if (!b) p = &this->f8c;
    float y = fThumbstickRepeatLong_uValue_str;
    float x = fThumbstickRepeatShort_uValue_str;
    p[2] = x;
    p[1] = y;
}

// @f4 0x141b2e390  bsdevices/BSGamepadDevice.cpp:86
namespace ns_BSGamepadDevice_NormalizeThumbstickValue {
struct BSGamepadDevice;

// src: reasoned name (converts the raw thumbstick axes to normalized floats)
void NormalizeThumbstick(BSGamepadDevice* device, int aiXHardware, int aiYHardware, float* arfXOut, float* arfYOut)
{
    float axis = aiXHardware * (1.0f / 32767.0f);
    if (axis > 1.0f)
        axis = 1.0f;
    else if (!(axis >= -1.0f))
        axis = -1.0f;
    *arfXOut = axis;
    axis = aiYHardware * (1.0f / 32767.0f);
    if (axis > 1.0f)
        axis = 1.0f;
    else if (!(axis >= -1.0f))
        axis = -1.0f;
    *arfYOut = axis;
}
}   // namespace ns_BSGamepadDevice_NormalizeThumbstickValue

// @f4 0x141b2e5a0  bsdevices/BSGamepadDevice.cpp:58
// src: PDB 1.10.155 name BSGamepadDevice::FLerp.
// Maps value from the range [inMin, inMax] onto [outMin, outMax] linearly.
float BSGamepadDevice_FLerp(float outMin, float outMax, float inMin, float inMax, float value)
{
    return (value - inMin) / (inMax - inMin) * (outMax - outMin) + outMin;
}

// @f4 0x141b2e5d0  bsdevices/BSGamepadDevice.cpp:65
namespace ns_BSGamepadDevice_FLerp01 {

float BSGamepadDevice_FLerp01(float y1, float y2, float value)
{
    float ratio = (value - y1) / (y2 - y1);
    if (ratio > 0.0f)
    {
        if (ratio >= 1.0f)
            return 1.0f;
    }
    else
    {
        ratio = 0.0f;
    }
    return ratio;
}
}   // namespace ns_BSGamepadDevice_FLerp01

// @f4 0x141b2e600  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSInputDevice_InputButton { struct InputButton; }   // BSInputDevice::InputButton
template void BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableBase_KillTable_BSInputDevice_InputButton::InputButton*>::TableBase::KillTable(void (&)(const unsigned int&, ns_BSTScatterTableBase_KillTable_BSInputDevice_InputButton::InputButton* const&), bool);

// @f4 0x141b2e6c0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableBase::KillTable(void (&)(const BSFixedStringCS&, const unsigned int&), bool);

// @f4 0x141b2e9f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSInputDevice { struct InputButton; }   // BSInputDevice::InputButton
template BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableBase_dtor_BSInputDevice::InputButton*>::TableBase::~BSTScatterTableBase();

// @f4 0x141b2eab0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableBase::~BSTScatterTableBase();

// @f4 0x141b2ebf0
class BSInputDevice
{
public:
    BSInputDevice() {}
    virtual void Initialize();
    uint8_t unknown008[0x10];
    uint8_t unknown018;
    uint8_t unknown019[0x2f];
    uint8_t unknown048;
};

void BSInputDevice_ClearButtonMap(void* object);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* object);
void BSTScatterTableBase_dtor_BSInputDevice(void* object);

void BSGamepadDevice_dtor(BSInputDevice* object)
{
    object->BSInputDevice::BSInputDevice();
    BSInputDevice_ClearButtonMap(object);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&object->unknown048);
    BSTScatterTableBase_dtor_BSInputDevice(&object->unknown018);
}

// @f4 0x141b2ec20  bsdevices/BSInputDevice.h:45
namespace ns_BSInputDevice_dtor {
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* apThis);
void BSTScatterTableBase_dtor_BSInputDevice(void* apThis);

void BSInputDevice_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSFixedStringCS_uint(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSInputDevice(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace ns_BSInputDevice_dtor

// @f4 0x141b2ec70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSInputDevice {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSInputDevice(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSInputDevice

// @f4 0x141b2ecc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSGamepadDevice {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSGamepadDevice(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSGamepadDevice

// @f4 0x141b2ed20
namespace ns_BSGamepadDevice_scalar_deleting_dtor {
extern const unsigned char BSInputDevice_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct BSGamepadDevice;  // src: PDB 1.10.155

void BSInputDevice_ClearButtonMap(BSGamepadDevice* self);  // BSInputDevice::ClearButtonMap  // src: PDB 1.10.155
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* table);            // ~BSTScatterTableBase<BSFixedStringCS,unsigned int>  // src: PDB 1.10.155
void BSTScatterTableBase_dtor_BSInputDevice(void* table);            // ~BSTScatterTableBase<unsigned int,InputButton*>  // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);  // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* fence);            // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// Opaque storage for one of the scatter tables embedded in the device. // src: PDB 1.10.155
struct BSTScatterTableStorage
{
    char data[0x30];
};

// BSGamepadDevice from the PDB class layout. // src: PDB 1.10.155
struct BSGamepadDevice
{
    const unsigned char* vftable;         // +0x00
    char pad08[0x10];                     // +0x08
    BSTScatterTableStorage deviceButtons;     // +0x18
    BSTScatterTableStorage buttonNameIDMap;   // +0x48
};

// BSGamepadDevice::`scalar deleting destructor' (virtual slot 4)  // src: PDB 1.10.155
BSGamepadDevice* BSGamepadDevice_scalar_deleting_dtor(BSGamepadDevice* self, int flags)
{
    self->vftable = BSInputDevice_vftable;

    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&self->buttonNameIDMap);
    BSTScatterTableBase_dtor_BSInputDevice(&self->deviceButtons);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_BSGamepadDevice_scalar_deleting_dtor

// @f4 0x141b2eda0
namespace ns_BSInputDevice_scalar_deleting_dtor {
extern "C" {
    extern const void* BSInputDevice_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* p);
    void BSTScatterTableBase_dtor_BSInputDevice(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct BSInputDevice {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

BSInputDevice* BSInputDevice_scalar_deleting_dtor(BSInputDevice* self, uint32_t flags) {
    self->vptr = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&self->m48);
    BSTScatterTableBase_dtor_BSInputDevice(&self->m18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSInputDevice_scalar_deleting_dtor

// @f4 0x141b2ee20  bscore/BSTScatterTable.h:1666
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);
namespace ns_BSTScatterTableHeapAllocator_141b2ee20 { struct InputButton; }   // BSInputDevice::InputButton
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ns_BSTScatterTableHeapAllocator_141b2ee20::InputButton*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, ns_BSTScatterTableHeapAllocator_141b2ee20::InputButton*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x141b2ee60  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedStringCS, unsigned int, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x141b2eec0  bsdevices/BSGamepadDevice.h:121
namespace ns_BSGamepadDevice_DoEnableListeningMode {
class BSGamepadDevice;

void BSGamepadDevice_DoEnableListeningMode(BSGamepadDevice*)
{
}
}   // namespace ns_BSGamepadDevice_DoEnableListeningMode

// @f4 0x141b2eed0  bsdevices/BSGamepadDevice.h:69
namespace ns_BSGamepadDevice_IsConnected {
// src: reasoned layout from this function
struct BSGamepadDevice {
    char unk00[0xc];
    int _DeviceID;            // 0c
    char unk10[0x9c];
    bool bConnected;      // ac
};

// src: reasoned; true when enabled with a valid id. Name unknown.
bool BSGamepadDevice_IsConnected(const BSGamepadDevice* object)
{
    return object->bConnected && object->_DeviceID != -1;
}
}   // namespace ns_BSGamepadDevice_IsConnected

// @f4 0x141b2eef0  bsdevices/BSInputDevice.h:42
namespace ns_BSInputDevice_IsConnected {
class BSInputDevice;

bool BSInputDevice_IsConnected(const BSInputDevice*)
{
    return true;
}
}   // namespace ns_BSInputDevice_IsConnected

// @f4 0x141b2ef00  bsdevices/BSGamepadDevice.h:83
namespace ns_BSGamepadDevice_IsRemoteController {
class BSGamepadDevice;

bool BSGamepadDevice_IsRemoteController(const BSGamepadDevice*)
{
    return false;
}
}   // namespace ns_BSGamepadDevice_IsRemoteController

// @f4 0x141b2ef10  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSInputDevice { struct InputButton; }   // BSInputDevice::InputButton
template void BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_NoOpFunctor_BSInputDevice::InputButton*>::TableKernel::NoOpFunctor(const unsigned int&, ns_BSTScatterTableKernel_NoOpFunctor_BSInputDevice::InputButton* const&);

// @f4 0x141b2ef20  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableKernel::NoOpFunctor(const BSFixedStringCS&, const unsigned int&);

// @f4 0x141b2ef30  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_141b2ef30 { struct InputButton; }   // BSInputDevice::InputButton
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, ns_BSTScatterTableDefaultKVStorage_141b2ef30::InputButton*>::QKey() const;

// @f4 0x141b2ef40  bscore/BSTScatterTable.h:1615
template const BSFixedStringCS& BSTScatterTableDefaultKVStorage<BSFixedStringCS, unsigned int>::QKey() const;

// @f4 0x141b2ef50  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BSInputDevice { struct InputButton; }   // BSInputDevice::InputButton
template const unsigned int& BSTScatterTableEntry<unsigned int, ns_BSTScatterTableEntry_QKey_BSInputDevice::InputButton*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x141b2ef60  bscore/BSTScatterTable.h:77
template const BSFixedStringCS& BSTScatterTableEntry<BSFixedStringCS, unsigned int, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x141b2ef70  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSInputDevice {
extern char BSTScatterTableKernel_deadbeef_BSInputDevice;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSInputDevice() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSInputDevice() const
{
    return &BSTScatterTableKernel_deadbeef_BSInputDevice;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSInputDevice

// @f4 0x141b2ef80  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry* BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableKernel::QTerminatorAddr();

// @f4 0x141b2ef90  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSInputDevice { struct InputButton; }   // BSInputDevice::InputButton
template ns_BSTScatterTableDefaultKVStorage_QValue_BSInputDevice::InputButton* const& BSTScatterTableDefaultKVStorage<unsigned int, ns_BSTScatterTableDefaultKVStorage_QValue_BSInputDevice::InputButton*>::QValue() const;

// @f4 0x141b2efa0  bscore/BSTScatterTable.h:1616
template const unsigned int& BSTScatterTableDefaultKVStorage<BSFixedStringCS, unsigned int>::QValue() const;

// @f4 0x141b2efb0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSInputDevice { struct InputButton; }   // BSInputDevice::InputButton
template ns_BSTScatterTableEntry_QValue_BSInputDevice::InputButton* const& BSTScatterTableEntry<unsigned int, ns_BSTScatterTableEntry_QValue_BSInputDevice::InputButton*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x141b2efc0  bscore/BSTScatterTable.h:78
template const unsigned int& BSTScatterTableEntry<BSFixedStringCS, unsigned int, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x141b2efd0  bsdevices/BSGamepadDevice.h:80
namespace ns_BSGamepadDevice_ResetDeviceLight {
class BSGamepadDevice;

void BSGamepadDevice_ResetDeviceLight(BSGamepadDevice*)
{
}
}   // namespace ns_BSGamepadDevice_ResetDeviceLight

// @f4 0x141b2efe0  bsdevices/BSGamepadDevice.h:79
namespace ns_BSGamepadDevice_SetDeviceLight {
class BSGamepadDevice;

void BSGamepadDevice_SetDeviceLight(BSGamepadDevice*)
{
}
}   // namespace ns_BSGamepadDevice_SetDeviceLight

// @f4 0x141b2eff0  bsdevices/BSGamepadDevice.h:35

// src: reasoned; stores the two values (the first at +8, the second at +4).
void ThumbstickDirectionHandler::SetRepeatRates(float afShortRepeatRate, float afLongRepeatRate)
{
    fShortRepeatRate = afShortRepeatRate;
    fLongRepeatRate = afLongRepeatRate;
}
