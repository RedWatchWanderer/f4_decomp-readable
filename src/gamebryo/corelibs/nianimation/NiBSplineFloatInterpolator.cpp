// Functions of gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c38640
namespace ns_NiBSplineFloatInterpolator_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
};

void NiBSplineInterpolator_CopyMembers();

void NiBSplineFloatInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineInterpolator_CopyMembers();
	apArg1->u30 = apThis->u30;
	unsigned int v0 = apThis->u34;
	apArg1->u34 = v0;
}
}   // namespace ns_NiBSplineFloatInterpolator_CopyMembers

// @f4 0x141c38680
namespace ns_NiBSplineFloatInterpolator_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineFloatInterpolator@@); the two fields this function streams
struct NiBSplineFloatInterpolatorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
};

void NiBSplineInterpolator_LoadBinary(NiBSplineFloatInterpolatorView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiBSplineFloatInterpolator) and RTTI. Streams the base part, then
// the fields at +0x30 and +0x34.
void LoadBinary(NiBSplineFloatInterpolatorView* object, PairStream& stream)
{
    NiBSplineInterpolator_LoadBinary(object, stream);
    PairLoadBinary(stream, object->value30);
    PairLoadBinary(stream, object->value34);
}
}   // namespace ns_NiBSplineFloatInterpolator_LoadBinary

// @f4 0x141c386f0
namespace ns_NiBSplineFloatInterpolator_LinkObject {
void NiBSplineInterpolator_LinkObject();

void NiBSplineFloatInterpolator_LinkObject(void)
{
    NiBSplineInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBSplineFloatInterpolator_LinkObject

// @f4 0x141c38700
namespace ns_NiBSplineFloatInterpolator_RegisterStreamables {
unsigned char NiBSplineInterpolator_RegisterStreamables();

bool NiBSplineFloatInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineInterpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_NiBSplineFloatInterpolator_RegisterStreamables

// @f4 0x141c38720
namespace ns_NiBSplineFloatInterpolator_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineFloatInterpolator@@); the two fields this function streams
struct NiBSplineFloatInterpolatorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
};

void NiBSplineInterpolator_SaveBinary(NiBSplineFloatInterpolatorView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiBSplineFloatInterpolator) and RTTI. Streams the base part, then
// the fields at +0x30 and +0x34.
void SaveBinary(NiBSplineFloatInterpolatorView* object, PairStream& stream)
{
    NiBSplineInterpolator_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value30);
    PairSaveBinary(stream, object->value34);
}
}   // namespace ns_NiBSplineFloatInterpolator_SaveBinary

// @f4 0x141c387e0
namespace ns_NiBSplineFloatInterpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBSplineFloatInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBSplineInterpolator(NiBSplineData* data, NiBSplineBasisData* basis);

private:
    char interpState[32];
};

class NiBSplineFloatInterpolator : public NiBSplineInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineFloatInterpolator();

private:
    NiBSplineFloatInterpolator()
        : NiBSplineInterpolator(nullptr, nullptr),
          m_fFloatValue(0.0f), m_kFloatCPHandle(0xffff) {}

    float m_fFloatValue;
    unsigned int m_kFloatCPHandle;
};

// src: PC_PDB_2019 0x141c387e0
NiObject* NiBSplineFloatInterpolator::CreateObject()
{
    AutoMemContext context(kBSplineFloatInterpolator);
    NiBSplineFloatInterpolator* object = new NiBSplineFloatInterpolator;
    return object;
}
}   // namespace ns_NiBSplineFloatInterpolator_CreateObject

// @f4 0x141c388a0
namespace ns_NiBSplineFloatInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
};

extern void* NiBSplineFloatInterpolator_vftable[];
void NiBSplineInterpolator_ctor(Object*, unsigned __int64, unsigned __int64);

Object* NiBSplineFloatInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned __int64 auiArg3)
{
	NiBSplineInterpolator_ctor(apThis, auiArg1, auiArg3);
	apThis->u30 = 0;
	apThis->pVtable = NiBSplineFloatInterpolator_vftable;
	apThis->u34 = (unsigned int)auiArg2;
	return apThis;
}
}   // namespace ns_NiBSplineFloatInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData

// @f4 0x141c388e0
namespace ns_NiBSplineFloatInterpolator_ctor_float {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	float f30;
	unsigned int u34;
};

extern void* NiBSplineFloatInterpolator_vftable[];
void NiBSplineInterpolator_ctor(Object*, unsigned int, unsigned int);

Object* NiBSplineFloatInterpolator_ctor_float(Object* apThis, float afArg1)
{
	NiBSplineInterpolator_ctor(apThis, 0, 0);
	apThis->u34 = 0xffff;
	apThis->f30 = afArg1;
	apThis->pVtable = NiBSplineFloatInterpolator_vftable;
	return apThis;
}
}   // namespace ns_NiBSplineFloatInterpolator_ctor_float

// @f4 0x141c389d0
namespace ns_NiBSplineFloatInterpolator_IsFloatValueSupported {
class NiBSplineCompFloatInterpolator;

bool NiBSplineFloatInterpolator_IsFloatValueSupported(const NiBSplineCompFloatInterpolator*)
{
    return true;
}
}   // namespace ns_NiBSplineFloatInterpolator_IsFloatValueSupported

// @f4 0x141c389e0
namespace ns_NiBSplineFloatInterpolator_SetPoseValue {
class Data_141c389e0 {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;  // 08
};

struct Interpolator_141c389e0 {
    char unk00[0x20];
    Data_141c389e0* data;   // 20
    char unk28[8];
    float value;            // 30
    unsigned int cache;     // 34
};

// src: modding community (NiFloatInterpolator::SetPoseValue shape): stores the pose value and drops the key data. Name unknown.
void NiBSplineFloatInterpolator_SetPoseValue(Interpolator_141c389e0* interpolator, float value)
{
    interpolator->value = value;
    Data_141c389e0* data = interpolator->data;
    if (data) {
        interpolator->cache = 0xffff;
        interpolator->data = 0;
        if (_InterlockedDecrement(&data->refCount) == 0) {
            data->DeleteThis();
        }
    }
}
}   // namespace ns_NiBSplineFloatInterpolator_SetPoseValue

// @f4 0x141c38a20
namespace ns_NiBSplineFloatInterpolator_GetChannelCount {
class NiBSplineCompFloatInterpolator;

unsigned int NiBSplineFloatInterpolator_GetChannelCount(const NiBSplineCompFloatInterpolator*)
{
    return 1u;
}
}   // namespace ns_NiBSplineFloatInterpolator_GetChannelCount

// @f4 0x141c38a30
namespace ns_NiBSplineFloatInterpolator_GetDimension {
class NiBSplineCompFloatInterpolator
{
public:
    int NiBSplineFloatInterpolator_GetDimension(unsigned short value);
};

// Whether the supplied 16-bit value is zero.
int NiBSplineCompFloatInterpolator::NiBSplineFloatInterpolator_GetDimension(unsigned short value)
{
    unsigned short a = 0;
    unsigned short b = 0;
    return (a == b) && (b == value);
}
}   // namespace ns_NiBSplineFloatInterpolator_GetDimension

// @f4 0x141c38a50
namespace ns_NiBSplineFloatInterpolator_GetDegree {
// Channel numbers of NiBSplineCompFloatInterpolator.
enum BSplineCompFloatInterpolatorChannel { FLOAT_CHANNEL };

// NiBSplineFloatInterpolator_GetDegree: NiBSplineCompFloatInterpolator, virtual function slot 63; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplineFloatInterpolator_GetDegree(void* self, uint16_t channel)
{
    if (FLOAT_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace ns_NiBSplineFloatInterpolator_GetDegree

// @f4 0x141c38a70
namespace ns_NiBSplineFloatInterpolator_GetChannelPosed {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual int unknown1e8(uint32_t value);
};

bool NiBSplineFloatInterpolator_GetChannelPosed(Object* object, uint16_t index)
{
    uint16_t expectedIndex = 0;
    if (expectedIndex == index)
        return object->unknown1e8(expectedIndex) == expectedIndex;
    return false;
}
}   // namespace ns_NiBSplineFloatInterpolator_GetChannelPosed

// @f4 0x141c38ab0
namespace ns_NiBSplineFloatInterpolator_GetControlHandle {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineFloatInterpolator); Handle as nif.xml (NifTools) names it
class NiBSplineFloatInterpolator
{
public:
    virtual ~NiBSplineFloatInterpolator();
    uint32_t NiBSplineFloatInterpolator_GetControlHandle(uint16_t channel) const;

    unsigned char unknown008[0x2C];
    uint32_t handle;    // 034
};

uint32_t NiBSplineFloatInterpolator::NiBSplineFloatInterpolator_GetControlHandle(uint16_t channel) const
{
    if (channel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace ns_NiBSplineFloatInterpolator_GetControlHandle

// @f4 0x141c38ad0
namespace ns_NiBSplineFloatInterpolator_SetControlHandle {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineFloatInterpolator); Handle as nif.xml (NifTools) names it
class NiBSplineFloatInterpolator
{
public:
    virtual ~NiBSplineFloatInterpolator();
    void NiBSplineFloatInterpolator_SetControlHandle(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x2C];
    uint32_t handle;    // 034
};

void NiBSplineFloatInterpolator::NiBSplineFloatInterpolator_SetControlHandle(uint32_t newHandle, uint16_t channel)
{
    if (channel == 0)
        handle = newHandle;
}
}   // namespace ns_NiBSplineFloatInterpolator_SetControlHandle

// @f4 0x141c38af0
namespace ns_CreateNS_NiBSplineFloatInterpolator_Create {
void NiBSplineFloatInterpolator_CreateObject();

void CreateNS_NiBSplineFloatInterpolator_Create(void)
{
    NiBSplineFloatInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBSplineFloatInterpolator_Create

// @f4 0x141c38b00
namespace ns_NiBSplineFloatInterpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineFloatInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBSplineInterpolator_dtor(apArg1, apArg2);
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
}   // namespace ns_NiBSplineFloatInterpolator_scalar_deleting_dtor

// @f4 0x141c38b60
namespace ns_NiBSplineFloatInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineFloatInterpolator_ms_RTTI;

class NiBSplineFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineFloatInterpolator::GetRTTI() const
{
    return &NiBSplineFloatInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineFloatInterpolator_GetRTTI

// @f4 0x141c38b70
namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c38b80
namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c38b90
namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c38ba0
namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c38bb0
namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBSplineFloatInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1700
namespace ns_init_NiBSplineFloatInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineFloatInterpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineFloatInterpolator type by name.  src: STRING "NiBSplineFloatInterpolator"
void init_NiBSplineFloatInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineFloatInterpolator_ms_RTTI, "NiBSplineFloatInterpolator", &NiBSplineInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBSplineFloatInterpolator_ms_RTTI
