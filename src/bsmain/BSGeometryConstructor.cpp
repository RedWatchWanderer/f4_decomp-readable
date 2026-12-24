// Functions of bsmain/BSGeometryConstructor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141ce1f20
namespace ns_BSGeometryConstructor_ctor {
uint64_t BSNiTriShapeConstructor_ctor();
uint64_t BSNiLinesConstructor_ctor(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t BSGeometryConstructor_ctor(uint64_t arg1, uint64_t arg2)
{
    BSNiTriShapeConstructor_ctor();
    BSNiLinesConstructor_ctor(arg1 + 0x28, arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
    return arg1;
}
}   // namespace ns_BSGeometryConstructor_ctor

// @f4 0x141ce1f70
namespace ns_BSGeometryConstructor_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Member28
{
	char data[0x28];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	NiRefObject* p50;
};
void BSNiLinesConstructor_dtor(void* apThis);
void BSNiTriShapeConstructor_dtor(Object* apThis);

void BSGeometryConstructor_dtor(Object* apThis)
{
	if (NiRefObject* p50 = apThis->p50)
	{
		if (_InterlockedDecrement(&p50->m_uiRefCount) == 0)
			p50->DeleteThis();
	}
	BSNiLinesConstructor_dtor(&apThis->k28);
	BSNiTriShapeConstructor_dtor(apThis);
}
}   // namespace ns_BSGeometryConstructor_dtor

// @f4 0x141ce1fb0
namespace ns_BSGeometryConstructor_AddSphere {
uint64_t BSGeometryConstructor_AddShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSSphereConstructor_vftable[];

uint64_t BSGeometryConstructor_AddSphere(uint64_t arg1, float arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSSphereConstructor_vftable);
    localState1.value3 = static_cast<uint32_t>(arg6);
    BSGeometryConstructor_AddShape(arg1, reinterpret_cast<uintptr_t>(&localState1), arg3, arg4, arg5);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddSphere

// @f4 0x141ce2000
namespace ns_BSGeometryConstructor_AddWireSphere {
uint64_t BSGeometryConstructor_AddWireShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSSphereConstructor_vftable[];

uint64_t BSGeometryConstructor_AddWireSphere(uint64_t arg1, float arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSSphereConstructor_vftable);
    localState1.value3 = static_cast<uint32_t>(arg6);
    BSGeometryConstructor_AddWireShape(arg1, reinterpret_cast<uintptr_t>(&localState1), arg3, arg4, arg5);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddWireSphere

// @f4 0x141ce2050
namespace ns_BSGeometryConstructor_AddCylinder {
extern "C" void* BSCylinderConstructor_vftable;
extern "C" void BSGeometryConstructor_AddShape(void* self, void* desc, void* a, void* b, void* c);
extern "C" void BSShapeConstructor_dtor(void* self);

struct BSCylinderConstructor {
    void* vtable;
    float f08;
    float f0c;
    float f10;
    uint32_t u14;
    uint8_t b18;
};

extern "C" void BSGeometryConstructor_AddCylinder(void* self, float radius, float height, void* a, void* b, void* c)
{
    BSCylinderConstructor desc;
    desc.vtable = &BSCylinderConstructor_vftable;
    desc.f08 = radius;
    desc.f0c = radius;
    desc.f10 = height;
    desc.u14 = 0x24;
    desc.b18 = 0;
    BSGeometryConstructor_AddShape(self, &desc, a, b, c);
    BSShapeConstructor_dtor(&desc);
}
}   // namespace ns_BSGeometryConstructor_AddCylinder

// @f4 0x141ce20c0
namespace ns_BSGeometryConstructor_AddTube {
uint64_t BSGeometryConstructor_AddShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSCylinderConstructor_vftable[];

uint64_t BSGeometryConstructor_AddTube(uint64_t arg1, float arg2, float arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
        float value4;
        uint32_t value5;
        uint8_t value6;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value3 = arg2;
    localState1.value4 = arg3;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSCylinderConstructor_vftable);
    localState1.value5 = 0x24;
    localState1.value6 = 1;
    BSGeometryConstructor_AddShape(arg1, reinterpret_cast<uintptr_t>(&localState1), arg4, arg5, arg6);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddTube

// @f4 0x141ce2130
namespace ns_BSGeometryConstructor_AddCone_float_float_float_NiPoint3_NiColorA_NiMatrix3 {
uint64_t BSGeometryConstructor_AddShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSCylinderConstructor_vftable[];

uint64_t BSGeometryConstructor_AddCone(uint64_t arg1, float arg2, float arg3, float arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
        float value4;
        uint32_t value5;
        uint8_t value6;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value3 = arg3;
    localState1.value4 = arg4;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSCylinderConstructor_vftable);
    localState1.value5 = 0x24;
    localState1.value6 = 0;
    BSGeometryConstructor_AddShape(arg1, reinterpret_cast<uintptr_t>(&localState1), arg5, arg6, arg7);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddCone_float_float_float_NiPoint3_NiColorA_NiMatrix3

// @f4 0x141ce24c0
namespace ns_BSGeometryConstructor_AddRoundedCone {
class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class NiMatrix3 {
public:
    float entries[12];
};

class BSShapeConstructor {
public:
    const void* const* vtable;
};

extern "C" const void* const BSSupportedShapeConstructor_BSRoundedConeSupportFunctor_vftable[];

extern "C" void BSGeometryConstructor_AddShape(void* self, void* shape, const NiPoint3& center,
                              const NiColorA& color, const NiMatrix3& orientation);
extern "C" void BSShapeConstructor_dtor(void* self);

class BSGeometryConstructor {
public:
    void AddRoundedCone(float afAngle, float afHeight, const NiPoint3& arCenter,
                        const NiColorA& arColor, const NiMatrix3& arOrientation);
};

// src: PC_PDB_2019 0x141ce24c0
void BSGeometryConstructor::AddRoundedCone(float afAngle, float afHeight,
                                           const NiPoint3& arCenter, const NiColorA& arColor,
                                           const NiMatrix3& arOrientation)
{
    char functorStorage[8];
    struct ConeConstructor {
        const void* const* vtable;
        void* functor;
    } coneConstructor;

    coneConstructor.vtable = BSSupportedShapeConstructor_BSRoundedConeSupportFunctor_vftable;
    coneConstructor.functor = functorStorage;

    BSGeometryConstructor_AddShape(this, &coneConstructor, arCenter, arColor, arOrientation);
    BSShapeConstructor_dtor(&coneConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddRoundedCone

// @f4 0x141ce2520
namespace ns_BSGeometryConstructor_AddCapsule_float_float_NiPoint3_NiColorA_NiMatrix3 {
struct ShapeMesh;
struct ShapeTransform;
struct ShapeColor;
struct ShapeMaterial;

struct CapsuleMeshBuilder
{
    const void* vtable;
    float radius;
    float length;
    uint32_t segments;
};

extern const void* BSCapsuleConstructor_vftable[];
void BSGeometryConstructor_AddShape(ShapeMesh* mesh, CapsuleMeshBuilder* builder,
    const ShapeTransform* transform, const ShapeColor* color, const ShapeMaterial* material);
void BSShapeConstructor_dtor(CapsuleMeshBuilder* builder);

void BSGeometryConstructor_AddCapsule(ShapeMesh* mesh, float radius, float length,
    const ShapeTransform* transform, const ShapeColor* color, const ShapeMaterial* material)
{
    CapsuleMeshBuilder builder;
    builder.radius = radius;
    builder.length = length;
    builder.vtable = BSCapsuleConstructor_vftable;
    builder.segments = 36;
    BSGeometryConstructor_AddShape(mesh, &builder, transform, color, material);
    BSShapeConstructor_dtor(&builder);
}
}   // namespace ns_BSGeometryConstructor_AddCapsule_float_float_NiPoint3_NiColorA_NiMatrix3

// @f4 0x141ce2700
namespace ns_BSGeometryConstructor_AddWireCapsule_float_float_NiPoint3_NiColorA_NiMatrix3 {
extern "C" void* BSCapsuleConstructor_vftable;
extern "C" void BSGeometryConstructor_AddWireShape(void* self, void* desc, void* a, void* b, void* c);
extern "C" void BSShapeConstructor_dtor(void* self);

struct BSCapsuleConstructor {
    void* vtable;
    float f08;
    float f0c;
    uint32_t unk10;
};

extern "C" void BSGeometryConstructor_AddWireCapsule(BSCapsuleConstructor* self, float a, float b, void* p1, void* p2, void* p3, void* p4)
{
    struct {
        void* vtable;
        float f08;
        float f0c;
        uint32_t unk10;
    } desc;
    desc.vtable = &BSCapsuleConstructor_vftable;
    desc.f08 = a;
    desc.f0c = b;
    desc.unk10 = 0x14;
    BSGeometryConstructor_AddWireShape(self, &desc, p1, p2, p3);
    BSShapeConstructor_dtor(&desc);
}
}   // namespace ns_BSGeometryConstructor_AddWireCapsule_float_float_NiPoint3_NiColorA_NiMatrix3

// @f4 0x141ce28e0
namespace ns_BSGeometryConstructor_AddBox {
struct Arg1;
struct Localm28;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Localm28
{
	void** pVtable;
	float f8;
	float fc;
	float f10;
};

extern void* BSBoxConstructor_vftable[];
void BSGeometryConstructor_AddShape(float, void*, unsigned __int64, unsigned __int64, unsigned __int64);
void BSShapeConstructor_dtor(void*);

void BSGeometryConstructor_AddBox(void*, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm28 kLocalm28;
	float v0 = apArg1->f0;
	float v1 = apArg1->f4;
	kLocalm28.pVtable = BSBoxConstructor_vftable;
	kLocalm28.f8 = v0;
	float v2 = apArg1->f8;
	kLocalm28.fc = v1;
	kLocalm28.f10 = v2;
	BSGeometryConstructor_AddShape(v2, &kLocalm28, auiArg2, auiArg3, auiArg4);
	BSShapeConstructor_dtor(&kLocalm28);
}
}   // namespace ns_BSGeometryConstructor_AddBox

// @f4 0x141ce2940
namespace ns_BSGeometryConstructor_AddWireBox {
class BSBoxConstructor
{
public:
    BSBoxConstructor(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    virtual void Construct();

    float x;
    float y;
    float z;
};

extern void BSGeometryConstructor_AddWireShape(void* self, BSBoxConstructor* box, void* a3, void* a4, void* a5);
extern void BSShapeConstructor_dtor(BSBoxConstructor* box);

void BSGeometryConstructor_AddWireBox(void* self, const float* size, void* a3, void* a4, void* a5)
{
    BSBoxConstructor box(size[0], size[1], size[2]);
    BSGeometryConstructor_AddWireShape(self, &box, a3, a4, a5);
    BSShapeConstructor_dtor(&box);
}
}   // namespace ns_BSGeometryConstructor_AddWireBox

// @f4 0x141ce29a0
namespace ns_BSGeometryConstructor_AddOrientedBox {
struct Object;
struct Object2;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct Object2
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    float m24; // +0x24
};

extern unsigned char BSOrientedBoxConstructor_vftable[];
extern unsigned char NiPoint3_ZERO_2[];
void BSGeometryConstructor_AddShape(float, void*, void*, void*, void*);
void BSShapeConstructor_dtor(void*);

void BSGeometryConstructor_AddOrientedBox(void* __restrict apArg1, Object* apArg2, Object2* __restrict apArg3, float apArg4, float apArg5, void* apArg6, void* apArg7)
{
    StackObj30 tmp;
    float value = apArg2->m0;
    float value2 = apArg2->m4;
    tmp.m0 = BSOrientedBoxConstructor_vftable;
    tmp.m8 = value;
    float value3 = apArg2->m8;
    tmp.mc = value2;
    float value4 = apArg3->m0;
    tmp.m10 = value3;
    tmp.m14 = value4;
    tmp.m18 = apArg3->m4;
    float value5 = apArg3->m8;
    tmp.m24 = apArg5;
    tmp.m20 = apArg4;
    tmp.m1c = value5;
    BSGeometryConstructor_AddShape(apArg5, &tmp, NiPoint3_ZERO_2, apArg6, apArg7);
    BSShapeConstructor_dtor(&tmp);
}
}   // namespace ns_BSGeometryConstructor_AddOrientedBox

// @f4 0x141ce2b00
namespace ns_BSGeometryConstructor_AddArrow_NiPoint3_NiPoint3_float_NiColorA_NiMatrix3 {
struct Point3 {
    float x;
    float y;
    float z;
    Point3(const Point3& a, const Point3& b) : x(b.x - a.x), y(b.y - a.y), z(b.z - a.z) {}
};

class BSShapeConstructor {
public:
    virtual ~BSShapeConstructor() throw();
    virtual void Unk01();
};

class BSArrowConstructor : public BSShapeConstructor {
public:
    BSArrowConstructor(float w, const Point3& d) : delta(d) { width = w; }
    virtual void Unk01() {}
    float width;
    Point3 delta;
};

struct Builder {
    uint8_t unk00;
};

void BSGeometryConstructor_AddShape(Builder* self, BSShapeConstructor* shape, const Point3* from, void* arg5, void* arg6) throw();

void BSGeometryConstructor_AddArrow_NiPoint3_NiPoint3_float_NiColorA_NiMatrix3(Builder* self, const Point3* from, const Point3* to, float width, void* arg5, void* arg6)
{
    BSArrowConstructor arrow(width, Point3(*from, *to));
    BSGeometryConstructor_AddShape(self, &arrow, from, arg5, arg6);
}
}   // namespace ns_BSGeometryConstructor_AddArrow_NiPoint3_NiPoint3_float_NiColorA_NiMatrix3

// @f4 0x141ce2b80
namespace ns_BSGeometryConstructor_AddArrow_float_NiPoint3_NiPoint3_NiColorA_NiMatrix3 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct BSArrowConstructor
{
    virtual void unknown000();
    float unknown008;
    Vector3 unknown00c;
};

void BSGeometryConstructor_AddShape(uint64_t object, BSArrowConstructor* arrow, uint64_t target, uint64_t firstInfo, uint64_t secondInfo);
void BSShapeConstructor_dtor(BSArrowConstructor* arrow);

void BSGeometryConstructor_AddArrow_float_NiPoint3_NiPoint3_NiColorA_NiMatrix3(uint64_t object, float value, const Vector3* source, uint64_t target, uint64_t firstInfo, uint64_t secondInfo)
{
    BSArrowConstructor arrow;
    arrow.unknown008 = value;
    arrow.unknown00c = *source;
    BSGeometryConstructor_AddShape(object, &arrow, target, firstInfo, secondInfo);
    BSShapeConstructor_dtor(&arrow);
}
}   // namespace ns_BSGeometryConstructor_AddArrow_float_NiPoint3_NiPoint3_NiColorA_NiMatrix3

// @f4 0x141ce2c80
namespace ns_BSGeometryConstructor_AddWireArrow_float_NiPoint3_NiPoint3_NiColorA_NiMatrix3 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct BSArrowConstructor
{
    virtual void unknown000();
    float unknown008;
    Vector3 unknown00c;
};

void BSGeometryConstructor_AddWireShape(uint64_t object, BSArrowConstructor* arrow, uint64_t target, uint64_t firstInfo, uint64_t secondInfo);
void BSShapeConstructor_dtor(BSArrowConstructor* arrow);

void BSGeometryConstructor_AddWireArrow(uint64_t object, float value, const Vector3* source, uint64_t target, uint64_t firstInfo, uint64_t secondInfo)
{
    BSArrowConstructor arrow;
    arrow.unknown008 = value;
    arrow.unknown00c = *source;
    BSGeometryConstructor_AddWireShape(object, &arrow, target, firstInfo, secondInfo);
    BSShapeConstructor_dtor(&arrow);
}
}   // namespace ns_BSGeometryConstructor_AddWireArrow_float_NiPoint3_NiPoint3_NiColorA_NiMatrix3

// @f4 0x141ce2d00
namespace ns_BSGeometryConstructor_AddCircle {
uint64_t BSGeometryConstructor_AddWireShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSCircleConstructor_vftable[];

uint64_t BSGeometryConstructor_AddCircle(uint64_t arg1, float arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSCircleConstructor_vftable);
    localState1.value3 = 0x24;
    BSGeometryConstructor_AddWireShape(arg1, reinterpret_cast<uintptr_t>(&localState1), arg3, arg4, arg5);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddCircle

// @f4 0x141ce2d50
namespace ns_BSGeometryConstructor_AddRing {
uint64_t BSGeometryConstructor_AddShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSRingConstructor_vftable[];

uint64_t BSGeometryConstructor_AddRing(uint64_t arg1, float arg2, float arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
        uint32_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg3;
    localState1.value3 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSRingConstructor_vftable);
    localState1.value4 = 0x24;
    BSGeometryConstructor_AddShape(arg1, reinterpret_cast<uintptr_t>(&localState1), arg4, arg5, arg6);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddRing

// @f4 0x141ce2db0
namespace ns_BSGeometryConstructor_AddQuad_float_float_NiPoint3_NiColorA_NiMatrix3 {
uint64_t BSGeometryConstructor_AddShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSFlatQuadConstructor_vftable[];

uint64_t BSGeometryConstructor_AddQuad_float_float_NiPoint3_NiColorA_NiMatrix3(uint64_t arg1, float arg2, float arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value3 = arg3;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSFlatQuadConstructor_vftable);
    BSGeometryConstructor_AddShape(arg1, reinterpret_cast<uintptr_t>(&localState1), arg4, arg5, arg6);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddQuad_float_float_NiPoint3_NiColorA_NiMatrix3

// @f4 0x141ce2e70
namespace ns_BSGeometryConstructor_AddDisk_float_float_float_NiPoint3_NiColorA_NiMatrix3 {
// Disk-construction request built on the stack before dispatch.  src: RTTI (??_7BSDiskConstructor@@6B@)
class BSDiskConstructor {
public:
    virtual void describe();
    float x;
    float y;
    float z;
    int count;
};

extern "C" void BSGeometryConstructor_AddShape(void* ctx, BSDiskConstructor* obj, uint64_t arg5, uint64_t arg6, uint64_t arg7);
extern "C" void BSShapeConstructor_dtor(BSDiskConstructor* obj);

// src: reasoned name — builds a disk-construction request and hands it to the pipeline.
void BSGeometryConstructor_AddDisk(void* ctx, float x, float y, float z, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    BSDiskConstructor obj;
    obj.x = x;
    obj.y = y;
    obj.z = z;
    obj.count = 0x24;
    BSGeometryConstructor_AddShape(ctx, &obj, arg5, arg6, arg7);
    BSShapeConstructor_dtor(&obj);
}
}   // namespace ns_BSGeometryConstructor_AddDisk_float_float_float_NiPoint3_NiColorA_NiMatrix3

// @f4 0x141ce31e0
namespace ns_BSGeometryConstructor_AddTriangle {
// src: PC_PDB_2019 0x141ce31e0

class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class NiMatrix3 {
public:
    float m_values[3][3];
};

extern NiPoint3 NiPoint3_ZERO_2;
extern NiMatrix3 NiMatrix3_IDENTITY;

extern void BSGeometryConstructor_TransformVertices(void* self, NiPoint3* out, unsigned int count, NiPoint3 const& input,
    NiMatrix3 const& matrix);
extern void BSNiTriShapeConstructor_AddTriangles_u_int_NiPoint3_NiColorA(void* self, unsigned int count, NiPoint3 const* vertices,
    NiColorA const& color);

void BSGeometryConstructor_AddTriangle(void* self, NiPoint3 const* apVerts, NiColorA const& arColor) {
    NiPoint3 triangle[3];
    triangle[0].x = apVerts[0].x;
    triangle[0].y = apVerts[0].y;
    triangle[0].z = apVerts[0].z;
    triangle[1].x = apVerts[1].x;
    triangle[1].y = apVerts[1].y;
    triangle[1].z = apVerts[1].z;
    triangle[2].x = apVerts[2].x;
    triangle[2].y = apVerts[2].y;
    triangle[2].z = apVerts[2].z;
    BSGeometryConstructor_TransformVertices(self, triangle, 3, NiPoint3_ZERO_2, NiMatrix3_IDENTITY);
    BSNiTriShapeConstructor_AddTriangles_u_int_NiPoint3_NiColorA(self, 3, triangle, arColor);
}
}   // namespace ns_BSGeometryConstructor_AddTriangle

// @f4 0x141ce32a0
namespace ns_BSGeometryConstructor_AddWireTriangle {
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

struct NiMatrix3 {
    float m[3][3];
};

class BSNiLinesConstructor {
public:
    unsigned char data[40];
};

class BSGeometryConstructor {
public:
    void AddWireTriangle(const NiPoint3* apVerts, const NiColorA& arColor);

private:
    unsigned char TriShapeConstructor[40];
    BSNiLinesConstructor LinesConstructor;
    unsigned char spParentNode[8];
};

void BSGeometryConstructor_TransformVertices(BSGeometryConstructor* obj, NiPoint3* vertexArray, unsigned int count, const NiPoint3* source, const NiMatrix3& matrix);
void BSNiLinesConstructor_AddLines(BSNiLinesConstructor* obj, unsigned int count, const NiPoint3* vertices, const NiColorA* colors, const bool* flags);

extern NiPoint3 NiPoint3_ZERO_2;
extern NiMatrix3 NiMatrix3_IDENTITY;

// src: PC_PDB_2019 0x141ce32a0
void BSGeometryConstructor::AddWireTriangle(const NiPoint3* apVerts, const NiColorA& arColor)
{
    unsigned int boolArray;
    NiPoint3 vertexArray[4];
    NiColorA colorArray[4];

    boolArray = 0x10101;

    vertexArray[0].x = apVerts[0].x;
    vertexArray[0].y = apVerts[0].y;
    vertexArray[0].z = apVerts[0].z;
    vertexArray[1].x = apVerts[1].x;
    vertexArray[1].y = apVerts[1].y;
    vertexArray[1].z = apVerts[1].z;
    vertexArray[2].x = apVerts[2].x;
    vertexArray[2].y = apVerts[2].y;
    vertexArray[2].z = apVerts[2].z;
    vertexArray[3].x = apVerts[0].x;
    vertexArray[3].y = apVerts[0].y;
    vertexArray[3].z = apVerts[0].z;

    colorArray[0] = arColor;
    colorArray[1] = arColor;
    colorArray[2] = arColor;
    colorArray[3] = arColor;

    BSGeometryConstructor_TransformVertices(this, vertexArray, 4, &NiPoint3_ZERO_2, NiMatrix3_IDENTITY);
    BSNiLinesConstructor_AddLines(&this->LinesConstructor, 4, vertexArray, colorArray, reinterpret_cast<const bool*>(&boolArray));
}
}   // namespace ns_BSGeometryConstructor_AddWireTriangle

// @f4 0x141ce3390
namespace ns_BSGeometryConstructor_AddQuad_NiPoint3_NiColorA {
// src: PDB 1.10.155
class NiNode;

// src: PDB 1.10.155
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155
struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155
struct BSNiTriShapeConstructor
{
    NiNode *spParentNode;
    NiPoint3 *pVertexArray;
    NiColorA *pColorArray;
    unsigned __int16 *pIndicesArray;
    unsigned int uiVertexCount;
    unsigned int uiIndicesCount;
};

// src: PDB 1.10.155
struct BSNiLinesConstructor
{
    unsigned int uiVertexCount;
    NiPoint3 *pVertexArray;
    NiColorA *pColorArray;
    unsigned __int8 *pBoolArray;
    NiNode *spParentNode;
};

// src: PDB 1.10.155
struct BSGeometryConstructor
{
    BSNiTriShapeConstructor TriShapeConstructor;
    BSNiLinesConstructor LinesConstructor;
    NiNode *spParentNode;

    void AddQuad(const NiPoint3 *apVerts, const NiColorA *arColor);
};

extern "C" const NiPoint3 NiPoint3_ZERO_2;   // NiPoint3::ZERO  // src: PDB 1.10.155
extern "C" const NiMatrix3 NiMatrix3_IDENTITY;  // NiMatrix3::IDENTITY  // src: PDB 1.10.155

// BSGeometryConstructor::TransformVertices  // src: PDB 1.10.155
extern "C" void __fastcall BSGeometryConstructor_TransformVertices(BSGeometryConstructor *a_this, NiPoint3 *apVerts, unsigned int auiCount,
                                         const NiPoint3 *apTranslate, const NiMatrix3 *apRotate);
// BSNiTriShapeConstructor::AddTriangles  // src: PDB 1.10.155
extern "C" void __fastcall BSNiTriShapeConstructor_AddTriangles_u_int_NiPoint3_NiColorA(BSNiTriShapeConstructor *a_this, unsigned int auiCount, const NiPoint3 *apVerts,
                                         const NiColorA *arColor);

// BSGeometryConstructor::AddQuad  // src: PDB 1.10.155
void BSGeometryConstructor_AddQuad_NiPoint3_NiColorA(BSGeometryConstructor *a_this, const NiPoint3 *apVerts, const NiColorA *arColor)
{
    NiPoint3 triangle1[3];
    NiPoint3 triangle2[3];

    triangle1[0].x = apVerts[0].x;
    triangle1[0].y = apVerts[0].y;
    triangle1[0].z = apVerts[0].z;
    triangle1[1].x = apVerts[1].x;
    triangle1[1].y = apVerts[1].y;
    triangle1[1].z = apVerts[1].z;
    triangle1[2].x = apVerts[2].x;
    triangle1[2].y = apVerts[2].y;
    triangle1[2].z = apVerts[2].z;
    BSGeometryConstructor_TransformVertices(a_this, triangle1, 3, &NiPoint3_ZERO_2, &NiMatrix3_IDENTITY);
    BSNiTriShapeConstructor_AddTriangles_u_int_NiPoint3_NiColorA(&a_this->TriShapeConstructor, 3, triangle1, arColor);

    triangle2[0].x = apVerts[0].x;
    triangle2[0].y = apVerts[0].y;
    triangle2[0].z = apVerts[0].z;
    triangle2[1].x = apVerts[2].x;
    triangle2[1].y = apVerts[2].y;
    triangle2[1].z = apVerts[2].z;
    triangle2[2].x = apVerts[3].x;
    triangle2[2].y = apVerts[3].y;
    triangle2[2].z = apVerts[3].z;
    BSGeometryConstructor_TransformVertices(a_this, triangle2, 3, &NiPoint3_ZERO_2, &NiMatrix3_IDENTITY);
    BSNiTriShapeConstructor_AddTriangles_u_int_NiPoint3_NiColorA(&a_this->TriShapeConstructor, 3, triangle2, arColor);
}
}   // namespace ns_BSGeometryConstructor_AddQuad_NiPoint3_NiColorA

// @f4 0x141ce3500
namespace ns_BSGeometryConstructor_AddWireQuad {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    float x, y, z;
};

class NiColorA
{
public:
    float r, g, b, a;
};

class NiMatrix3
{
public:
    float m_afEntry[9];
};

class BSNiLinesConstructor
{
public:
    void AddLines(unsigned int auiCount, const NiPoint3* apVerts,
                  const NiColorA* apColors, const unsigned char* apucFlags);
};

class BSGeometryConstructor
{
public:
    unsigned char m_aucTriShape[0x28];       // BSNiTriShapeConstructor
    BSNiLinesConstructor LinesConstructor;   // +0x28
    unsigned char m_aucTail[0x28];           // ends at 0x58 = 88

    void AddWireQuad(const NiPoint3* apVerts, const NiColorA& arColor);

protected:
    void TransformVertices(NiPoint3* apVerts, unsigned int auiCount,
                           const NiPoint3& arArg, const NiMatrix3& arMatrix);
};

extern NiPoint3 NiPoint3_ZERO_2;
extern NiMatrix3 NiMatrix3_IDENTITY;

void BSGeometryConstructor::AddWireQuad(const NiPoint3* apVerts, const NiColorA& arColor)
{
    unsigned char aucLineFlags[5] = { 1, 1, 1, 1, 0 };
    NiPoint3 aVertices[5] = { apVerts[0], apVerts[1], apVerts[2], apVerts[3], apVerts[0] };
    NiColorA aColors[5] = { arColor, arColor, arColor, arColor, arColor };

    TransformVertices(aVertices, 5, NiPoint3_ZERO_2, NiMatrix3_IDENTITY);
    LinesConstructor.AddLines(5, aVertices, aColors, aucLineFlags);
}
}   // namespace ns_BSGeometryConstructor_AddWireQuad

// @f4 0x141ce3620
namespace ns_BSGeometryConstructor_AddLine_NiPoint3_NiPoint3_NiColorA {
class NiColorA {
public:
    float r;
    float g;
    float b;
    float a;
};

class NiMatrix3;

class BSNiLinesConstructor {
public:
    void AddLine(const NiPoint3& arStart, const NiPoint3& arEnd, const NiColorA& arColor, const NiColorA& arColor2);
};

class BSGeometryConstructor {
public:
    void AddLine(const NiPoint3& arStart, const NiPoint3& arEnd, const NiColorA& arColor);
protected:
    void TransformVertices(NiPoint3* vertices, uint32_t count, const NiPoint3& source, const NiMatrix3& matrix);
public:
    uint8_t TriShapeConstructor[40];
    BSNiLinesConstructor LinesConstructor;
    uint8_t spParentNode[8];
};

extern NiMatrix3 NiMatrix3_IDENTITY;
extern NiPoint3 NiPoint3_ZERO_2;

// src: PC_PDB_2019 0x141ce3620
void BSGeometryConstructor::AddLine(const NiPoint3& arStart, const NiPoint3& arEnd, const NiColorA& arColor)
{
    NiPoint3 lineVertices[2];
    lineVertices[0].x = arStart.x;
    lineVertices[0].y = arStart.y;
    lineVertices[0].z = arStart.z;
    lineVertices[1].x = arEnd.x;
    lineVertices[1].y = arEnd.y;
    lineVertices[1].z = arEnd.z;
    TransformVertices(lineVertices, 2, NiPoint3_ZERO_2, NiMatrix3_IDENTITY);
    LinesConstructor.AddLine(lineVertices[0], lineVertices[1], arColor, arColor);
}
}   // namespace ns_BSGeometryConstructor_AddLine_NiPoint3_NiPoint3_NiColorA

// @f4 0x141ce36c0
namespace ns_BSGeometryConstructor_AddLine_NiPoint3_NiPoint3_NiColorA_NiColorA {
struct Point3
{
    float x;
    float y;
    float z;

    Point3(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Color4
{
    float r;
    float g;
    float b;
    float a;
};

struct LineBatch
{
    uint32_t count;
    Point3* positions;
    Color4* colors;
    bool* startsLine;
};

struct DebugDrawState
{
    unsigned char stateBeforeLines[0x28];
    LineBatch lines;
};

struct Transform;
extern Transform NiMatrix3_IDENTITY;
extern Point3 NiPoint3_ZERO_2;

void BSGeometryConstructor_TransformVertices(DebugDrawState* state, Point3* points, int count, const Point3& origin,
                   const Transform& transform);
void BSNiLinesConstructor_AddLine_NiPoint3_NiPoint3_NiColorA_NiColorA(LineBatch* batch, const Point3& start, const Point3& end,
                   const Color4& startColor, const Color4& endColor);

void BSGeometryConstructor_AddLine(DebugDrawState* state, const Point3& start, const Point3& end,
                   const Color4& startColor, const Color4& endColor)
{
    Point3 points[] = {
        Point3(start.x, start.y, start.z),
        Point3(end.x, end.y, end.z)
    };
    BSGeometryConstructor_TransformVertices(state, points, 2, NiPoint3_ZERO_2, NiMatrix3_IDENTITY);
    BSNiLinesConstructor_AddLine_NiPoint3_NiPoint3_NiColorA_NiColorA(&state->lines, points[0], points[1], startColor, endColor);
}
}   // namespace ns_BSGeometryConstructor_AddLine_NiPoint3_NiPoint3_NiColorA_NiColorA

// @f4 0x141ce3de0
namespace ns_BSGeometryConstructor_Flush {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
};

void BSNiTriShapeConstructor_Flush();
void BSNiLinesConstructor_Flush(void*);

void BSGeometryConstructor_Flush(Object* apThis)
{
	BSNiTriShapeConstructor_Flush();
	BSNiLinesConstructor_Flush(&apThis->k28);
}
}   // namespace ns_BSGeometryConstructor_Flush

// @f4 0x141ce3e30
namespace ns_BSGeometryConstructor_SetParentNode {
struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls {
    RefCounted* unk00;
    uint8_t unk08[0x40];
    RefCounted* unk48;
    RefCounted* unk50;
};

static inline void DecRef(RefCounted* ptr)
{
    if (ptr != nullptr) {
        long old = _InterlockedDecrement(&ptr->refCount);
        if (old == 0) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(ptr);
        }
    }
}

extern "C" void BSGeometryConstructor_SetParentNode(Cls* self, RefCounted* value)
{
    RefCounted* old = self->unk00;
    if (old != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->unk00 = value;
        DecRef(old);
    }

    RefCounted* old48 = self->unk48;
    if (old48 != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->unk48 = value;
        DecRef(old48);
    }

    RefCounted* old50 = self->unk50;
    if (old50 != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->unk50 = value;
        DecRef(old50);
    }
}
}   // namespace ns_BSGeometryConstructor_SetParentNode

// @f4 0x141ce4570
namespace ns_BSGeometryConstructor_FillColorArray {
void BSTArray_NiColorA_BSScrapArrayAllocator_SetSize(uint64_t, uint32_t);

void BSGeometryConstructor_FillColorArray(uint64_t argument1,int64_t argument2,uint32_t argument3,uint32_t *argument4)

{
  uint32_t *destination1;
  uint64_t value2;
  int64_t value3;

  BSTArray_NiColorA_BSScrapArrayAllocator_SetSize((uint64_t)(argument2),(uint32_t)(argument3));
  if (argument3 != 0) {
    value3 = 0;
    value2 = (uint64_t)argument3;
    do {
      destination1 = (uint32_t *)(*(int64_t *)(argument2 + 8) + value3);
      value3 = value3 + 0x10;
      *destination1 = *argument4;
      destination1[1] = argument4[1];
      destination1[2] = argument4[2];
      destination1[3] = argument4[3];
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace ns_BSGeometryConstructor_FillColorArray

// @f4 0x141ce45e0
namespace ns_BSScrapArray_NiColorA_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_NiColorA_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_NiColorA_ctor

// @f4 0x141ce4630
namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_NiColorA_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_ctor

// @f4 0x141ce4850
namespace ns_BSScrapArray_NiColorA_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_NiColorA_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_NiColorA_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_NiColorA_dtor

// @f4 0x141ce4890
namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_NiColorA_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_NiColorA_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_dtor

// @f4 0x141ce4970
namespace ns_BSSupportedShapeConstructor_scalar_deleting_dtor {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void BSShapeConstructor_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

// Scalar deleting destructor: destroys the object and frees its memory when bit 0 of flags is set.
ManagedObject* BSSupportedShapeConstructor_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSShapeConstructor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSSupportedShapeConstructor_scalar_deleting_dtor

// @f4 0x141ce49d0
namespace ns_BSArrowConstructor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager init fence

void MemoryManager_UpdateInitState(void *cbuffer, unsigned *initFence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155

void BSShapeConstructor_dtor(void *self);  // BSShapeConstructor::~BSShapeConstructor  // src: PDB 1.10.155

// BSArrowConstructor::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
void *BSArrowConstructor_scalar_deleting_dtor(void *thisPtr, int shouldDeallocate)
{
    BSShapeConstructor_dtor(thisPtr);
    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_BSArrowConstructor_scalar_deleting_dtor

// @f4 0x141ce4a30
namespace ns_BSBoxConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSBoxConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSBoxConstructor_scalar_deleting_dtor

// @f4 0x141ce4a90
namespace ns_BSCapsuleConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSCapsuleConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSCapsuleConstructor_scalar_deleting_dtor

// @f4 0x141ce4af0
namespace ns_BSCircleConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSCircleConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSCircleConstructor_scalar_deleting_dtor

// @f4 0x141ce4b50
namespace ns_BSCylinderConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSCylinderConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSCylinderConstructor_scalar_deleting_dtor

// @f4 0x141ce4bb0
namespace ns_BSDiskConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSDiskConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSDiskConstructor_scalar_deleting_dtor

// @f4 0x141ce4c10
namespace ns_BSFlatQuadConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSFlatQuadConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSFlatQuadConstructor_scalar_deleting_dtor

// @f4 0x141ce4c70
namespace ns_BSOrientedBoxConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSOrientedBoxConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSOrientedBoxConstructor_scalar_deleting_dtor

// @f4 0x141ce4cd0
namespace ns_BSRingConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSRingConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSRingConstructor_scalar_deleting_dtor

// @f4 0x141ce4d30
namespace ns_BSShapeConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSShapeConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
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
}   // namespace ns_BSShapeConstructor_scalar_deleting_dtor

// @f4 0x141ce4d90
namespace ns_BSSphereConstructor_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Builds bounding spheres; its destructor runs out of line.
struct SphereConstructor
{
    void BSShapeConstructor_dtor();
    SphereConstructor* BSSphereConstructor_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the constructor and frees it when asked to.
SphereConstructor* SphereConstructor::BSSphereConstructor_scalar_deleting_dtor(uint32_t flags)
{
    BSShapeConstructor_dtor();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSSphereConstructor_scalar_deleting_dtor

// @f4 0x141ce4df0
namespace ns_BSNiLinesConstructor_AddLine_NiPoint3_NiPoint3_NiColorA {
void BSNiLinesConstructor_AddLine_NiPoint3_NiPoint3_NiColorA_NiColorA(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSNiLinesConstructor_AddLine_NiPoint3_NiPoint3_NiColorA(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSNiLinesConstructor_AddLine_NiPoint3_NiPoint3_NiColorA_NiColorA(auiArg0, auiArg1, auiArg2, auiArg3, auiArg3);
}
}   // namespace ns_BSNiLinesConstructor_AddLine_NiPoint3_NiPoint3_NiColorA

// @f4 0x141ce4e10
namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_NiColorA_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_NiColorA_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_Clear

// @f4 0x141ce4e70
namespace ns_BSSupportedShapeConstructor_CreateTriangleData {
extern "C" void* BSSphereConstructor_vftable;
extern "C" float real_3f800000;
extern "C" void BSSphereConstructor_CreateTriangleData(void* self);
extern "C" void BSRoundedConeSupportFunctor_operator_call(void* self, void* item);
extern "C" void BSShapeConstructor_dtor(void* self);

struct SphereConstructor {
    void* vtable;
    float radius;
    uint32_t unk0c;
};

struct List {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t count;
};

extern "C" bool BSSupportedShapeConstructor_CreateTriangleData(void* self, List* list)
{
    SphereConstructor ctor;
    ctor.vtable = &BSSphereConstructor_vftable;
    ctor.radius = real_3f800000;
    ctor.unk0c = 3;
    BSSphereConstructor_CreateTriangleData(&ctor);

    uint32_t i = 0;
    if (list->count > 0) {
        do {
            uint8_t* base = reinterpret_cast<uint8_t*>(list->data);
            void* item = base + static_cast<uint64_t>(i) * 12;
            void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
            BSRoundedConeSupportFunctor_operator_call(target, item);
            ++i;
        } while (i < list->count);
    }

    BSShapeConstructor_dtor(&ctor);
    return true;
}
}   // namespace ns_BSSupportedShapeConstructor_CreateTriangleData

// @f4 0x141ce4f00
namespace ns_BSSupportedShapeConstructor_BSRoundedConeSupportFunctor_CreateWireData {
extern "C" void* BSSphereConstructor_vftable;
extern "C" float real_3f800000;
extern "C" void BSShapeConstructor_CreateWireData(void* self);
extern "C" void BSRoundedConeSupportFunctor_operator_call(void* self, void* item);
extern "C" void BSShapeConstructor_dtor(void* self);

struct SphereConstructor {
    void* vtable;
    float radius;
    uint32_t unk0c;
};

struct List {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t count;
};

extern "C" bool BSSupportedShapeConstructor_BSRoundedConeSupportFunctor_CreateWireData(void* self, List* list)
{
    SphereConstructor ctor;
    ctor.vtable = &BSSphereConstructor_vftable;
    ctor.radius = real_3f800000;
    ctor.unk0c = 3;
    BSShapeConstructor_CreateWireData(&ctor);

    uint32_t i = 0;
    if (list->count > 0) {
        do {
            uint8_t* base = reinterpret_cast<uint8_t*>(list->data);
            void* item = base + static_cast<uint64_t>(i) * 12;
            void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
            BSRoundedConeSupportFunctor_operator_call(target, item);
            ++i;
        } while (i < list->count);
    }

    BSShapeConstructor_dtor(&ctor);
    return true;
}
}   // namespace ns_BSSupportedShapeConstructor_BSRoundedConeSupportFunctor_CreateWireData

// @f4 0x141ce5000
namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_SetSize {
extern "C" {
bool __fastcall BSScrapArrayAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_141ce5000 {
    uint64_t a;
    uint64_t b;
    Elem_141ce5000() : a(0), b(0) {}
};

struct Arr_141ce5000 {
    void* pHeap;
    Elem_141ce5000* pData;
    uint32_t uiCapacity;
    uint32_t pad14;
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_141ce5000* p = pData + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_141ce5000();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x141ce5000
bool Arr_141ce5000::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (pData) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > uiCapacity) {
            if (uiCapacity == 0) {
                bResult = BSScrapArrayAllocator_Allocate(this, auiNewSize, sizeof(Elem_141ce5000));
            } else {
                bResult = BSScrapArrayAllocator_Reallocate(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_141ce5000));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_SetSize

// @f4 0x142af5410
namespace ns_init_DEG_1_BSGeometryConstructor {
extern float DEG_TO_RAD_BSGeometryConstructor;
extern float DEG_1_BSGeometryConstructor;

void init_DEG_1_BSGeometryConstructor()
{
    DEG_1_BSGeometryConstructor = DEG_TO_RAD_BSGeometryConstructor;
}
}   // namespace ns_init_DEG_1_BSGeometryConstructor

// @f4 0x142af5430
namespace ns_init_DEG_360_BSGeometryConstructor {
extern float DEG_360_BSGeometryConstructor;
extern float DEG_1_BSGeometryConstructor;

void init_DEG_360_BSGeometryConstructor()
{
    DEG_360_BSGeometryConstructor = DEG_1_BSGeometryConstructor * 3.6e+02f;
}
}   // namespace ns_init_DEG_360_BSGeometryConstructor
