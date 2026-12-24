// Functions of gamebryo/corelibs/nianimation/NiBSplineColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c36410
namespace ns_NiBSplineColorInterpolator_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
};

void NiBSplineInterpolator_CopyMembers();

void NiBSplineColorInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineInterpolator_CopyMembers();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	unsigned int v0 = apThis->u40;
	apArg1->u40 = v0;
}
}   // namespace ns_NiBSplineColorInterpolator_CopyMembers

// @f4 0x141c36460
namespace ns_NiBSplineColorInterpolator_LoadBinary {
// Reads a B-spline color interpolator: its base data, its constant color, then its color channel's handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void LoadBinary(NiStream& stream);   // NiBSplineInterpolator::LoadBinary, the base class's own
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void LoadBinary(NiStream& stream);   // reads the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBSplineColorInterpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    void NiBSplineColorInterpolator_LoadBinary(NiStream& stream);

    unsigned char unknown010[0x20];
    NiColorA value;
    uint32_t handle;
};

void NiBSplineColorInterpolator::NiBSplineColorInterpolator_LoadBinary(NiStream& stream)
{
    NiBSplineInterpolator::LoadBinary(stream);
    value.LoadBinary(stream);
    stream.istr->Read(&handle, sizeof(handle));
}
}   // namespace ns_NiBSplineColorInterpolator_LoadBinary

// @f4 0x141c364b0
namespace ns_NiBSplineColorInterpolator_LinkObject {
void NiBSplineInterpolator_LinkObject();

void NiBSplineColorInterpolator_LinkObject(void)
{
    NiBSplineInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBSplineColorInterpolator_LinkObject

// @f4 0x141c364c0
namespace ns_NiBSplineColorInterpolator_RegisterStreamables {
unsigned char NiBSplineInterpolator_RegisterStreamables();

bool NiBSplineColorInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineInterpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_NiBSplineColorInterpolator_RegisterStreamables

// @f4 0x141c364e0
namespace ns_NiBSplineColorInterpolator_SaveBinary {
// Writes a B-spline color interpolator: its base data, its constant color, then its color channel's handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's base object (only its size matters here).
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void SaveBinary(NiStream& stream);   // NiBSplineInterpolator::SaveBinary, the base class's own
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void SaveBinary(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBSplineColorInterpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplineColorInterpolator : public NiBSplineInterpolator
{
public:
    void NiBSplineColorInterpolator_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x20];
    NiColorA value;
    uint32_t handle;
};

void NiBSplineColorInterpolator::NiBSplineColorInterpolator_SaveBinary(NiStream& stream)
{
    NiBSplineInterpolator::SaveBinary(stream);
    value.SaveBinary(stream);
    stream.ostr->Write(&handle, sizeof(handle));
}
}   // namespace ns_NiBSplineColorInterpolator_SaveBinary

// @f4 0x141c36660
namespace ns_NiBSplineColorInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData {
extern uint8_t NiBSplineColorInterpolator_vftable[];
void NiBSplineInterpolator_ctor(uint64_t, uint64_t, uint64_t);

uint64_t *
NiBSplineColorInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(uint64_t *argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4)

{
  NiBSplineInterpolator_ctor((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(argument4));
  *argument1 = (uint64_t)NiBSplineColorInterpolator_vftable;
  argument1[6] = 0;
  argument1[7] = 0;
  *(uint32_t *)(argument1 + 8) = argument3;
  return argument1;
}
}   // namespace ns_NiBSplineColorInterpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData

// @f4 0x141c366b0
namespace ns_NiBSplineColorInterpolator_ctor_NiColorA {
// Constructor of NiBSplineColorInterpolator from a default color: no spline data or basis yet, the default value
// copied, and the control-point handle invalid.  src: RTTI (class and vtable name)

struct NiColorA
{
	float r;  // 00
	float g;  // 04
	float b;  // 08
	float a;  // 0C
};

class __declspec(novtable) NiBSplineInterpolator
{
public:
	// The NiBSplineInterpolator constructor (data, basis data), by placeholder.
	NiBSplineInterpolator(void* a_data, void* a_basisData) { NiBSplineInterpolator_ctor(a_data, a_basisData); }

	virtual void Unk00();

	void NiBSplineInterpolator_ctor(void* a_data, void* a_basisData);

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
};

class NiBSplineColorInterpolator : public NiBSplineInterpolator  // src: RTTI
{
public:
	NiBSplineColorInterpolator(const NiColorA& a_defaultValue);

	virtual void Unk00();

	NiColorA defaultValue;     // 30
	uint32_t colorCPHandle;    // 40
};

NiBSplineColorInterpolator::NiBSplineColorInterpolator(const NiColorA& a_defaultValue) :
	NiBSplineInterpolator(0, 0),
	defaultValue(a_defaultValue),
	colorCPHandle(0xFFFF)
{
}
}   // namespace ns_NiBSplineColorInterpolator_ctor_NiColorA

// @f4 0x141c36800
namespace ns_NiBSplineColorInterpolator_IsColorAValueSupported {
class NiBSplineColorInterpolator;

bool NiBSplineColorInterpolator_IsColorAValueSupported(const NiBSplineColorInterpolator*)
{
    return true;
}
}   // namespace ns_NiBSplineColorInterpolator_IsColorAValueSupported

// @f4 0x141c36810
namespace ns_NiBSplineColorInterpolator_SetPoseValue {
// Reference-counted object: the count at +0x08, DeleteThis in vtable slot 1.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// Four 32-bit values copied as a block.
struct Rect {
    float left;
    float right;
    float top;
    float bottom;
};

// Stand-in: a cached object at +0x20, a rectangle at +0x30 and an index at +0x40.
struct Stand141c36810 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    NiRefObject* object;
    void* unk28;
    Rect rect;
    uint32_t index;

    void NiBSplineColorInterpolator_SetPoseValue(const Rect& value);
};

void Stand141c36810::NiBSplineColorInterpolator_SetPoseValue(const Rect& value)
{
    rect.left = value.left;
    rect.right = value.right;
    rect.top = value.top;
    rect.bottom = value.bottom;
    NiRefObject* current = object;
    if (current) {
        index = 0xFFFF;
        object = 0;
        if (_InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis();
    }
}
}   // namespace ns_NiBSplineColorInterpolator_SetPoseValue

// @f4 0x141c36860
namespace ns_NiBSplineColorInterpolator_GetChannelCount {
class NiBSplineColorInterpolator;

unsigned int NiBSplineColorInterpolator_GetChannelCount(const NiBSplineColorInterpolator*)
{
    return 1u;
}
}   // namespace ns_NiBSplineColorInterpolator_GetChannelCount

// @f4 0x141c36870
namespace ns_NiBSplineColorInterpolator_GetDimension {
// The number of values in a key on a channel: 4 for channel 0, the only one; 0 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t GetDimension(uint16_t channel) const;
};

uint32_t NiBSplineColorInterpolator::GetDimension(uint16_t channel) const
{
    if (0 == channel)
        return 4;
    return 0;
}
}   // namespace ns_NiBSplineColorInterpolator_GetDimension

// @f4 0x141c36890
namespace ns_NiBSplineColorInterpolator_GetDegree {
// The curve degree on a channel: cubic (3) for channel 0, the only one; 0 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t GetDegree(uint16_t channel) const;
};

uint32_t NiBSplineColorInterpolator::GetDegree(uint16_t channel) const
{
    if (0 == channel)
        return 3;
    return 0;
}
}   // namespace ns_NiBSplineColorInterpolator_GetDegree

// @f4 0x141c368b0
namespace ns_NiBSplineColorInterpolator_GetChannelPosed {
// The check slot at 0x1e8.  src: reasoned name
struct CheckVTable {
    void* unknown[0x3d];
    int32_t (*Test)(void* self, uint32_t value);  // 0x1e8
};

// The object carrying the check table.  src: reasoned name
struct CheckObject {
    CheckVTable* vtable;  // 0x00
};

// Tells whether the object reports no match for the zero id.
// src: reasoned name
bool CheckObject_IsEmpty(CheckObject* self, uint16_t id)
{
    for (uint16_t zero = 0; zero == id; ++zero)
        return self->vtable->Test(self, 0) == 0;

    return false;
}
}   // namespace ns_NiBSplineColorInterpolator_GetChannelPosed

// @f4 0x141c368f0
namespace ns_NiBSplineColorInterpolator_GetControlHandle {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator); the handle is named in our own words, as nif.xml names the same field of the float and point3 B-spline
// interpolators
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    uint32_t GetControlHandle(uint16_t channel) const;

    unsigned char unknown008[0x38];
    uint32_t handle;    // 040
};

uint32_t NiBSplineColorInterpolator::GetControlHandle(uint16_t channel) const
{
    if (channel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace ns_NiBSplineColorInterpolator_GetControlHandle

// @f4 0x141c36910
namespace ns_NiBSplineColorInterpolator_SetControlHandle {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplineColorInterpolator); the handle is named in our own words, as nif.xml names the same field of the float and point3 B-spline
// interpolators
class NiBSplineColorInterpolator
{
public:
    virtual ~NiBSplineColorInterpolator();
    void SetControlHandle(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x38];
    uint32_t handle;    // 040
};

void NiBSplineColorInterpolator::SetControlHandle(uint32_t newHandle, uint16_t channel)
{
    if (channel == 0)
        handle = newHandle;
}
}   // namespace ns_NiBSplineColorInterpolator_SetControlHandle

// @f4 0x141c36930
namespace ns_CreateNS_NiBSplineColorInterpolator_Create {
void NiBSplineColorInterpolator_CreateObject();

void CreateNS_NiBSplineColorInterpolator_Create(void)
{
    NiBSplineColorInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBSplineColorInterpolator_Create

// @f4 0x141c36940
namespace ns_NiBSplineColorInterpolator_dtor {
void NiBSplineInterpolator_dtor();

void NiBSplineColorInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}
}   // namespace ns_NiBSplineColorInterpolator_dtor

// @f4 0x141c36950
namespace ns_NiPointer_NiBSplineData_operator_assign_NiBSplineData {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiBSplineData_operator_assign_NiBSplineData(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiBSplineData_operator_assign_NiBSplineData

// @f4 0x141c369c0
namespace ns_NiBSplineColorInterpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineColorInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiBSplineColorInterpolator_scalar_deleting_dtor

// @f4 0x141c36a30
namespace ns_NiBSplineColorInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineColorInterpolator_ms_RTTI;

class NiBSplineColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineColorInterpolator::GetRTTI() const
{
    return &NiBSplineColorInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineColorInterpolator_GetRTTI

// @f4 0x141c36a40
namespace ns_NiPointer_NiBSplineData_Release {
// NiPointer_NiBSplineData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiBSplineData_Release(Inner* a_object);
};

void Object::NiPointer_NiBSplineData_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiBSplineData_Release

// @f4 0x141c36a60
namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBSplineColorInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c36a70
namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiBSplineColorInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c36a80
namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBSplineColorInterpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c36a90
namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBSplineColorInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c36aa0
namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBSplineColorInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1610
namespace ns_init_NiBSplineColorInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineColorInterpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineColorInterpolator type by name.  src: STRING "NiBSplineColorInterpolator"
void init_NiBSplineColorInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineColorInterpolator_ms_RTTI, "NiBSplineColorInterpolator", &NiBSplineInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBSplineColorInterpolator_ms_RTTI
