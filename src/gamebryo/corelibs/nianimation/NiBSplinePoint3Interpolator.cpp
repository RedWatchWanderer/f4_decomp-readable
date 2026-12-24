// Functions of gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141c38cc0
namespace ns_NiBSplinePoint3Interpolator_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

void NiBSplineInterpolator_CopyMembers();

void NiBSplinePoint3Interpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBSplineInterpolator_CopyMembers();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	unsigned int v0 = apThis->u3c;
	apArg1->u3c = v0;
}
}   // namespace ns_NiBSplinePoint3Interpolator_CopyMembers

// @f4 0x141c38d00
namespace ns_NiBSplinePoint3Interpolator_LoadBinary {
// NiBSplinePoint3Interpolator, virtual function slot 27.  src: RTTI (owner field)
// Helpers are bound to their addresses in the shared symbol map.
void NiBSplineInterpolator_LoadBinary(void* a1, void* a2);
void NiPoint3_LoadBinary_NiStream(void* a1, void* a2);

// The spline basis object stored on a data source at +0x398.  src: RTTI + executable offsets
struct BSplineBasis {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual size_t AccumulateControlPoints(float* out, int count) = 0; // vtable +0x28
    size_t m_accumulated; // +8
};

// The data object handed to the interpolator.  src: executable offsets
struct SplineDataSource {
    char _pad[0x398];
    BSplineBasis* basis; // +0x398
};

// The point-3 spline interpolator.  src: RTTI (owner)
struct NiBSplinePoint3Interpolator {
    char _base[0x30];
    char _controlPoints[0x0c]; // +0x30
    float m_value;             // +0x3c
};

void NiBSplinePoint3Interpolator__Update(NiBSplinePoint3Interpolator* self, SplineDataSource* data)
{
    NiBSplineInterpolator_LoadBinary(self, data);
    NiPoint3_LoadBinary_NiStream(self->_controlPoints, data);

    BSplineBasis* basis = data->basis;
    basis->m_accumulated += basis->AccumulateControlPoints(&self->m_value, 4);
}
}   // namespace ns_NiBSplinePoint3Interpolator_LoadBinary

// @f4 0x141c38d50
namespace ns_NiBSplinePoint3Interpolator_LinkObject {
void NiBSplineInterpolator_LinkObject();

void NiBSplinePoint3Interpolator_LinkObject(void)
{
    NiBSplineInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBSplinePoint3Interpolator_LinkObject

// @f4 0x141c38d60
namespace ns_NiBSplinePoint3Interpolator_RegisterStreamables {
unsigned char NiBSplineInterpolator_RegisterStreamables();

bool NiBSplinePoint3Interpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineInterpolator_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_NiBSplinePoint3Interpolator_RegisterStreamables

// @f4 0x141c38d80
namespace ns_NiBSplinePoint3Interpolator_SaveBinary {
// Writes a point B-spline interpolator: its base class's data, its constant value, then its control-point
// handle.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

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
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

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

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    void NiBSplineInterpolator_SaveBinary(NiStream& stream);   // NiBSplineInterpolator::SaveBinary, the base class's own
};

// Layout after CommonLibF4 NiPoint3.h.
class NiPoint3
{
public:
    void NiPoint3_SaveBinary_NiStream(NiStream& stream);   // writes the point

    float x;
    float y;
    float z;
};

// src: RTTI (NiBSplinePoint3Interpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    void NiBSplinePoint3Interpolator_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x20];
    NiPoint3 value;
    uint32_t handle;
};

void NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_SaveBinary(NiStream& stream)
{
    NiBSplineInterpolator::NiBSplineInterpolator_SaveBinary(stream);
    value.NiPoint3_SaveBinary_NiStream(stream);
    stream.ostr->Write(&handle, sizeof(handle));
}
}   // namespace ns_NiBSplinePoint3Interpolator_SaveBinary

// @f4 0x141c38e40
namespace ns_NiBSplinePoint3Interpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        const unsigned int fence = MemoryManager_Instance_uiinitFence;
        if (fence != 2)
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
    kBSplinePoint3Interpolator = 0x74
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

struct NiPoint3
{
    NiPoint3() : x(0.0f), y(0.0f), z(0.0f) {}
    float x, y, z;
};

class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplinePoint3Interpolator();

private:
    NiBSplinePoint3Interpolator()
        : NiBSplineInterpolator(nullptr, nullptr), m_kPoint3CPHandle(0xffff), m_kPoint3Value() {}

    NiPoint3 m_kPoint3Value;
    unsigned int m_kPoint3CPHandle;
};

// src: PC_PDB_2019 0x141c38e40
NiObject* NiBSplinePoint3Interpolator::CreateObject()
{
    AutoMemContext context(kBSplinePoint3Interpolator);
    NiBSplinePoint3Interpolator* object = new NiBSplinePoint3Interpolator;
    return object;
}
}   // namespace ns_NiBSplinePoint3Interpolator_CreateObject

// @f4 0x141c38f00
namespace ns_NiBSplinePoint3Interpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData {
extern void* NiBSplinePoint3Interpolator_vftable[]; // ??_7NiBSplinePoint3Interpolator@@6B@

struct NiBSplinePoint3Interpolator;
void NiBSplineInterpolator_ctor(NiBSplinePoint3Interpolator* object, void* data, void* basis); // base constructor

// src: RTTI
struct NiBSplinePoint3Interpolator
{
    NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(void* data, uint32_t handle, void* basis); // constructor

    void**   vtable; // 0x00
    uint8_t  unk08[0x28];
#pragma pack(push, 4)
    struct Cache
    {
        void Clear()
        {
            unk00 = NULL;
            unk08 = 0;
        }
        void*    unk00; // 0x30
        uint32_t unk08; // 0x38
    } cache;
#pragma pack(pop)
    uint32_t handle; // 0x3c
};

NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData(void* data, uint32_t h, void* basis)
{
    NiBSplineInterpolator_ctor(this, data, basis);
    vtable = NiBSplinePoint3Interpolator_vftable;
    cache.Clear();
    handle = h;
    return this;
}
}   // namespace ns_NiBSplinePoint3Interpolator_ctor_NiBSplineData_u_int_NiBSplineBasisData

// @f4 0x141c38f50
namespace ns_NiBSplinePoint3Interpolator_ctor_NiPoint3 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* NiBSplinePoint3Interpolator_vftable[];
void NiBSplineInterpolator_ctor(Object*, unsigned int, unsigned int);

Object* NiBSplinePoint3Interpolator_ctor_NiPoint3(Object* apThis, Arg1* apArg1)
{
	NiBSplineInterpolator_ctor(apThis, 0, 0);
	apThis->pVtable = NiBSplinePoint3Interpolator_vftable;
	apThis->u30 = apArg1->u0;
	apThis->u34 = apArg1->u4;
	apThis->u38 = apArg1->u8;
	apThis->u3c = 0xffff;
	return apThis;
}
}   // namespace ns_NiBSplinePoint3Interpolator_ctor_NiPoint3

// @f4 0x141c39080
namespace ns_NiBSplinePoint3Interpolator_IsPoint3ValueSupported {
class NiBSplineCompPoint3Interpolator;

bool NiBSplinePoint3Interpolator_IsPoint3ValueSupported(const NiBSplineCompPoint3Interpolator*)
{
    return true;
}
}   // namespace ns_NiBSplinePoint3Interpolator_IsPoint3ValueSupported

// @f4 0x141c39090
namespace ns_NiBSplinePoint3Interpolator_SetPoseValue {
struct Vec3 { float x, y, z; };

class Refd
{
public:
    virtual void Dummy() {}
    virtual void Destroy() {}

    volatile long refCount;
};

struct Holder
{
    char pad[0x20];
    Refd* object;
    uint64_t pad2;
    Vec3 pos;
    uint32_t index;

    void NiBSplinePoint3Interpolator_SetPoseValue(const Vec3* p);
};

void Holder::NiBSplinePoint3Interpolator_SetPoseValue(const Vec3* p)
{
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    Refd* o = object;
    if (o) {
        index = 0xffff;
        object = 0;
        if (_InterlockedDecrement((long*)&o->refCount) == 0)
            o->Destroy();
    }
}
}   // namespace ns_NiBSplinePoint3Interpolator_SetPoseValue

// @f4 0x141c390e0
namespace ns_NiBSplinePoint3Interpolator_GetChannelCount {
class NiBSplineCompPoint3Interpolator;

unsigned int NiBSplinePoint3Interpolator_GetChannelCount(const NiBSplineCompPoint3Interpolator*)
{
    return 1u;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetChannelCount

// @f4 0x141c390f0
namespace ns_NiBSplinePoint3Interpolator_GetDimension {
// Channel numbers of NiBSplineCompPoint3Interpolator.
enum BSplineCompPoint3InterpolatorChannel { POINT3_CHANNEL };

// NiBSplinePoint3Interpolator_GetDimension: NiBSplineCompPoint3Interpolator, virtual function slot 62; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplinePoint3Interpolator_GetDimension(void* self, uint16_t channel)
{
    if (POINT3_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetDimension

// @f4 0x141c39110
namespace ns_NiBSplinePoint3Interpolator_GetDegree {
// Channel numbers of NiBSplineCompPoint3Interpolator.
enum BSplineCompPoint3InterpolatorChannel { POINT3_CHANNEL };

// NiBSplinePoint3Interpolator_GetDegree: NiBSplineCompPoint3Interpolator, virtual function slot 63; returns 3 for the first channel and 0 for any other.  src: RTTI (class and slot), placeholder name
uint32_t NiBSplinePoint3Interpolator_GetDegree(void* self, uint16_t channel)
{
    if (POINT3_CHANNEL == channel)
        return 3;
    return 0;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetDegree

// @f4 0x141c39130
namespace ns_NiBSplinePoint3Interpolator_GetChannelPosed {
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

bool NiBSplinePoint3Interpolator_GetChannelPosed(Object* object, uint16_t index)
{
    uint16_t expectedIndex = 0;
    if (expectedIndex == index)
        return object->unknown1e8(expectedIndex) == expectedIndex;
    return false;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetChannelPosed

// @f4 0x141c39170
namespace ns_NiBSplinePoint3Interpolator_GetControlHandle {
// The data handle of a channel: the handle for channel 0, the only one; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplinePoint3Interpolator); Handle as nif.xml (NifTools) names it
class NiBSplinePoint3Interpolator
{
public:
    virtual ~NiBSplinePoint3Interpolator();
    uint32_t GetControlHandle(uint16_t channel) const;

    unsigned char unknown008[0x34];
    uint32_t handle;    // 03C
};

uint32_t NiBSplinePoint3Interpolator::GetControlHandle(uint16_t channel) const
{
    if (channel != 0)
        return 0xFFFF;
    return handle;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetControlHandle

// @f4 0x141c39190
namespace ns_NiBSplinePoint3Interpolator_SetControlHandle {
// Sets the data handle of a channel; only channel 0 has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiBSplinePoint3Interpolator); Handle as nif.xml (NifTools) names it
class NiBSplinePoint3Interpolator
{
public:
    virtual ~NiBSplinePoint3Interpolator();
    void SetControlHandle(uint32_t newHandle, uint16_t channel);

    unsigned char unknown008[0x34];
    uint32_t handle;    // 03C
};

void NiBSplinePoint3Interpolator::SetControlHandle(uint32_t newHandle, uint16_t channel)
{
    if (channel == 0)
        handle = newHandle;
}
}   // namespace ns_NiBSplinePoint3Interpolator_SetControlHandle

// @f4 0x141c391b0
namespace ns_CreateNS_NiBSplinePoint3Interpolator_Create {
void NiBSplinePoint3Interpolator_CreateObject();

void CreateNS_NiBSplinePoint3Interpolator_Create(void)
{
    NiBSplinePoint3Interpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBSplinePoint3Interpolator_Create

// @f4 0x141c391c0
namespace ns_NiBSplinePoint3Interpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplinePoint3Interpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiBSplinePoint3Interpolator_scalar_deleting_dtor

// @f4 0x141c39220
namespace ns_NiBSplinePoint3Interpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplinePoint3Interpolator_ms_RTTI;

class NiBSplinePoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplinePoint3Interpolator::GetRTTI() const
{
    return &NiBSplinePoint3Interpolator_ms_RTTI;
}
}   // namespace ns_NiBSplinePoint3Interpolator_GetRTTI

// @f4 0x141c39230
namespace ns_NiBSplinePoint3Interpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBSplinePoint3Interpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBSplinePoint3Interpolator_Update_float_NiObjectNET_float

// @f4 0x141c39240
namespace ns_NiBSplinePoint3Interpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBSplinePoint3Interpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBSplinePoint3Interpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c39250
namespace ns_NiBSplinePoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBSplinePoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBSplinePoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c39260
namespace ns_NiBSplinePoint3Interpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBSplinePoint3Interpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBSplinePoint3Interpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c39270
namespace ns_NiBSplinePoint3Interpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBSplinePoint3Interpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBSplinePoint3Interpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1720
namespace ns_init_NiBSplinePoint3Interpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplinePoint3Interpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplinePoint3Interpolator type by name.  src: STRING "NiBSplinePoint3Interpolator"
void init_NiBSplinePoint3Interpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplinePoint3Interpolator_ms_RTTI, "NiBSplinePoint3Interpolator", &NiBSplineInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBSplinePoint3Interpolator_ms_RTTI
