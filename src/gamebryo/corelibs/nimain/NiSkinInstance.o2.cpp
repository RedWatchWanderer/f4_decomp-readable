// Functions of gamebryo/corelibs/nimain/NiSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x141bcf130
namespace ns_NiSkinInstance_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiSkinInstance_dtor(void*, int);

void* NiSkinInstance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiSkinInstance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_NiSkinInstance_scalar_deleting_dtor

// @f4 0x141bcf1d0
namespace ns_NiSkinInstance_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiSkinInstance_ms_RTTI;

class NiSkinInstance {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSkinInstance::GetRTTI() const
{
    return &NiSkinInstance_ms_RTTI;
}
}   // namespace ns_NiSkinInstance_GetRTTI

// @f4 0x141bcf1e0
namespace ns_NiSkinInstance_GetRootParent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* NiSkinInstance_GetRootParent(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_NiSkinInstance_GetRootParent

// @f4 0x141bcf1f0
namespace ns_NiSkinData_GetRootParentToSkin {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* NiSkinData_GetRootParentToSkin(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_NiSkinData_GetRootParentToSkin

// @f4 0x141bcf200
namespace ns_NiSkinInstance_GetSkinPartition {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* NiSkinInstance_GetSkinPartition(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_NiSkinInstance_GetSkinPartition

// @f4 0x141bcf210
namespace ns_NiPointer_NiSkinData_Release {
// NiPointer_NiSkinData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiSkinData_Release(Inner* a_object);
};

void Object::NiPointer_NiSkinData_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiSkinData_Release

// @f4 0x141bcf230
namespace ns_NiPointer_NiSkinPartition_Release {
// NiPointer_NiSkinPartition_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiSkinPartition_Release(Inner* a_object);
};

void Object::NiPointer_NiSkinPartition_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiSkinPartition_Release

// @f4 0x141bcf250
namespace ns_NiBound_Update_NiTransform {
// Reference: FNV nibound.inl, NiBound::Update; adapted to target in-place operation.
struct Vector {float x,y,z;Vector(){}Vector(float a,float b,float c):x(a),y(b),z(c){}Vector& operator=(__m128 packed){x=packed.m128_f32[0];y=packed.m128_f32[1];z=packed.m128_f32[2];return *this;}Vector& operator+=(const Vector& b){x=b.x+x;y=b.y+y;z=b.z+z;return *this;}};
struct __declspec(align(16)) PackedVector:Vector {PackedVector(float a,float b,float c):Vector(a,b,c){}__m128 operator*(float f)const{return _mm_mul_ps(_mm_load_ps(&x),_mm_set1_ps(f));}};
struct Matrix {Vector a;float pa;Vector b;float pb;Vector c;float pc;PackedVector operator*(const Vector& v)const{return PackedVector(a.x*v.x+b.x*v.y+c.x*v.z,a.y*v.x+b.y*v.y+c.y*v.z,a.z*v.x+b.z*v.y+c.z*v.z);}};
struct Transform {Matrix rotation;Vector translation;float scale;};
struct Bound {Vector center;float radius;void NiBound_Update_NiTransform(const Transform& t);};
void Bound::NiBound_Update_NiTransform(const Transform& t){center=(t.rotation*center)*t.scale;center+=t.translation;_mm_store_ss(&radius,_mm_mul_ss(_mm_load_ss(&t.scale),_mm_load_ss(&radius)));}
}   // namespace ns_NiBound_Update_NiTransform

// @f4 0x142aefcb0
namespace ns_init_NiSkinInstance_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSkinInstance_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSkinInstance type by name.  src: STRING "NiSkinInstance"
void init_NiSkinInstance_ms_RTTI()
{
    NiRTTI_ctor(&NiSkinInstance_ms_RTTI, "NiSkinInstance", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiSkinInstance_ms_RTTI
