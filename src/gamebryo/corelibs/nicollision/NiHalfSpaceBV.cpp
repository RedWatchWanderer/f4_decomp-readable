// Functions of gamebryo/corelibs/nicollision/NiHalfSpaceBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "shared/NiBoundingVolume.h"
#include "shared/Point3.h"
#include "NiPoint3.h"
#include "types/NiPlane.h"

// @f4 0x141bee4c0  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:890
namespace ns_NiHalfSpaceBV_CreateFromStream {
class NiBoundingVolume;

class NiBoundingVolume
{

public:
	virtual void LoadBinary(unsigned __int64);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiPoint3_ZERO[];
extern char NiPoint3_UNIT_Y[];
void MemoryManager_UpdateInitState(void*, void*);
NiBoundingVolume* NiHalfSpaceBV_ctor_NiPoint3(unsigned __int64, void*, void*);

NiBoundingVolume* NiHalfSpaceBV_CreateFromStream(unsigned __int64 kStream)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
	NiBoundingVolume* result;
	if (r1)
	{
	NiBoundingVolume* niPoint = NiHalfSpaceBV_ctor_NiPoint3(r1, NiPoint3_ZERO, NiPoint3_UNIT_Y);
	result = niPoint;
	}
	else
	{
	result = 0;
	}
	result->LoadBinary(kStream);
	return result;
}
}   // namespace ns_NiHalfSpaceBV_CreateFromStream

// @f4 0x141bee540  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:898
namespace ns_NiHalfSpaceBV_LoadBinary {
struct Stream;
struct BoundingVolume {
    const void* methods;
};
struct NiHalfSpaceBV {
    BoundingVolume base;
    NiPlane m_kPlane;
    Point3 m_kCenter;

    void NiHalfSpaceBV_LoadBinary(Stream& stream);
};

void NiBoundingVolume_LoadBinary(BoundingVolume*, Stream&);
void NiPlane_LoadBinary(NiPlane*, Stream&);
void NiPoint3_LoadBinary(Point3*, Stream&);

void NiHalfSpaceBV::NiHalfSpaceBV_LoadBinary(Stream& kStream)
{
    NiBoundingVolume_LoadBinary(&base, kStream);
    NiPlane_LoadBinary(&m_kPlane, kStream);
    return NiPoint3_LoadBinary(&m_kCenter, kStream);
}
}   // namespace ns_NiHalfSpaceBV_LoadBinary

// @f4 0x141bee580  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:905
namespace ns_NiHalfSpaceBV_SaveBinary {
// Reference: saved FNV NiHalfSpaceBV stream method; target base and two member bindings independently verified. Reference name is not assumed as target identity.
struct Stream;struct Member16 {float x,y,z,m_fConstant;void NiPlane_SaveBinary(Stream&);};struct Member12 {float x,y,z;void NiPoint3_SaveBinary(Stream&);};
struct NiHalfSpaceBV {void* field0;Member16 m_kPlane;Member12 m_kCenter;void NiBoundingVolume_SaveBinary(Stream&);void NiHalfSpaceBV_SaveBinary(Stream&);};
void NiHalfSpaceBV::NiHalfSpaceBV_SaveBinary(Stream& kStream){NiBoundingVolume_SaveBinary(kStream);m_kPlane.NiPlane_SaveBinary(kStream);m_kCenter.NiPoint3_SaveBinary(kStream);}
}   // namespace ns_NiHalfSpaceBV_SaveBinary

// @f4 0x141bee660  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:60
struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;} float Dot(const Point& p)const{return x*p.x+y*p.y+z*p.z;}};
struct NiMatrix3{float m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23;Point operator*(const Point& p)const{return Point(p.x*m00+p.y*m10+p.z*m20,p.x*m01+p.y*m11+p.z*m21,p.x*m02+p.y*m12+p.z*m22);}};
struct NiTransform{NiMatrix3 m_Rotate;Point m_Translate;float m_fScale;};
struct Plane{void* vtable;Point m_kPlane_m_kNormal;float m_kPlane_m_fConstant;void NiHalfSpaceBV_UpdateWorldData(const Plane&,const NiTransform&);};
void Plane::NiHalfSpaceBV_UpdateWorldData(const Plane& kModelABV,const NiTransform& kWorld){Point n=kWorld.m_Rotate*kModelABV.m_kPlane_m_kNormal;float fConstant=kWorld.m_Translate.Dot(n)+kWorld.m_fScale*kModelABV.m_kPlane_m_fConstant;m_kPlane_m_kNormal=n;m_kPlane_m_fConstant=fConstant;}

// @f4 0x141bee730  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:41
namespace ns_NiHalfSpaceBV_Copy {
// Whether another half-space bounding volume has the same plane as this one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (NiHalfSpaceBV; base NiBoundingVolume); the field as the NIF format names it (src: nif.xml (NifTools),
// HalfSpaceBV: Plane).
class NiHalfSpaceBV
{
public:
    virtual ~NiHalfSpaceBV();
    void Copy(const NiHalfSpaceBV& other) const;
    bool SetPlane(const NiPlane& plane) const;   // whether a plane is this one's

    NiPlane plane;   // 008
};

void NiHalfSpaceBV::Copy(const NiHalfSpaceBV& kABV) const
{
    SetPlane(kABV.plane);
}
}   // namespace ns_NiHalfSpaceBV_Copy

// @f4 0x141bee850  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:54
class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool Slot09();
};

// src: reasoned; the negation of vtable slot 9 (a second class). Name unknown.
bool NiHalfSpaceBV_operator_ne(Object* object)
{
    return !object->Slot09();
}

// @f4 0x141beec50  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:205
namespace ns_NiHalfSpaceBV_HalfSpaceHalfSpaceTestIntersect {

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    const NiPoint3& GetNormal() const { return m_kNormal; }
    float GetConstant() const { return m_fConstant; }
};

// Bounding volume bounded by a single plane (RTTI NiHalfSpaceBV).
struct NiHalfSpaceBV
{
    const void* const* vtable;
    NiPlane m_kPlane;

    const NiPlane& GetPlane() const { return m_kPlane; }
};

// Tests two moving half spaces for contact within the time step: they always meet unless their
// normals are opposite, and opposite half spaces meet when the gap closes in time.
bool NiHalfSpaceBV_HalfSpaceHalfSpaceTestIntersect(float fTime, const NiHalfSpaceBV& kABV0, const NiPoint3& kV0, const NiHalfSpaceBV& kABV1,
    const NiPoint3& kV1)
{
    const NiPlane& kP0 = kABV0.GetPlane();
    const NiPlane& kP1 = kABV1.GetPlane();
    if (kP0.GetNormal() * kP1.GetNormal() > -0.999999f)
        return true;

    float fC1 = kP1.GetConstant();
    float fC0 = kP0.GetConstant();
    if (!(fC0 > -fC1))
        return true;

    NiPoint3 kV;
    kV.z = kV1.z - kV0.z;
    kV.y = kV1.y - kV0.y;
    kV.x = kV1.x - kV0.x;
    float fNdV = kP0.GetNormal() * kV;
    if (!(fNdV > 0.0f))
        return false;
    return fNdV * fTime - fC1 >= fC0;
}
}   // namespace ns_NiHalfSpaceBV_HalfSpaceHalfSpaceTestIntersect

// @f4 0x141beed60  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:244
namespace ns_NiHalfSpaceBV_HalfSpaceTriTestIntersect {
struct NiPoint3 {
    float x, y, z;
    float operator*(const NiPoint3& p) const { return x * p.x + y * p.y + z * p.z; }
    NiPoint3 operator-(const NiPoint3& p) const
    {
        NiPoint3 r = *this;
        r.x -= p.x;
        r.y -= p.y;
        r.z -= p.z;
        return r;
    }
};

struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
    float Distance(const NiPoint3& p) const { return m_kNormal * p - m_fConstant; }
};

class NiHalfSpaceBV : public NiBoundingVolume {
public:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;

    static bool HalfSpaceTriTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                          const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2,
                                          const NiPoint3& kV1);
};

// src: PC_PDB_2019 0x141beed60
bool NiHalfSpaceBV::HalfSpaceTriTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                              const NiPoint3& kVert0, const NiPoint3& kVert1,
                                              const NiPoint3& kVert2, const NiPoint3& kV1)
{
    const NiHalfSpaceBV& hs = static_cast<const NiHalfSpaceBV&>(kABV0);
    const NiPlane& pl = hs.m_kPlane;
    float fSignedDistance0 = pl.Distance(kVert0);
    if (fSignedDistance0 >= 0.0f)
        return true;
    float fSignedDistance1 = pl.Distance(kVert1);
    if (fSignedDistance1 >= 0.0f)
        return true;
    float fSignedDistance2 = pl.Distance(kVert2);
    if (fSignedDistance2 >= 0.0f)
        return true;
    float fNdV = pl.m_kNormal * (kV1 - kV0);
    if (!(fNdV > 0.0f))
        return false;
    float t = -(fNdV * fTime);
    return fSignedDistance0 >= t || fSignedDistance1 >= t || fSignedDistance2 >= t;
}
}   // namespace ns_NiHalfSpaceBV_HalfSpaceTriTestIntersect

// @f4 0x141beeed0  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:291
// src: PDB 1.10.155 name NiHalfSpaceBV::HalfSpaceSphereFindIntersect.
struct CollisionVector
{
    float x, y, z;
    CollisionVector() {}
    CollisionVector(float a, float b, float c) : x(a), y(b), z(c) {}

    CollisionVector& operator=(const CollisionVector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    CollisionVector& operator+=(const CollisionVector& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    CollisionVector& operator-=(const CollisionVector& v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    CollisionVector& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float Dot(const CollisionVector& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
};

struct CollisionPlane
{
    CollisionVector normal;
    float constant;
    float Distance(const CollisionVector& point) const { return normal.Dot(point) - constant; }
};

struct CollisionVolume
{
    virtual ~CollisionVolume();
};

struct CollisionHalfSpace : CollisionVolume
{
    CollisionPlane plane;
};

struct CollisionSphere : CollisionVolume
{
    CollisionVector center;
    float radius;
};

// src: reasoned from the half-space and moving sphere contact equations
bool NiHalfSpaceBV_HalfSpaceSphereFindIntersect(float fTime, const CollisionHalfSpace& kABV0,
                   const CollisionVector& kV0, const CollisionSphere& kABV1,
                   const CollisionVector& kV1, float& fIntrTime,
                   CollisionVector& kIntrPt, bool bCalcNormals,
                   CollisionVector& kNormal0, CollisionVector& kNormal1)
{
    const CollisionPlane& plane = kABV0.plane;
    float fSignedDistance = plane.Distance(kABV1.center);
    if (fSignedDistance >= -kABV1.radius) {
        fIntrTime = 0.0f;
        kIntrPt = plane.normal;
        kIntrPt *= -fSignedDistance;
        kIntrPt += kABV1.center;
        if (bCalcNormals) {
            kNormal1 = plane.normal;
            kNormal0 = kNormal1;
            kNormal0 *= -1.0f;
        }
        return true;
    }

    CollisionVector kDeltaV;
    kDeltaV = kV1;
    kDeltaV -= kV0;
    float fNdV = plane.normal.Dot(kDeltaV);
    if (!(fNdV > 0.0f && fSignedDistance + fNdV * fTime >= -kABV1.radius))
        return false;
    fIntrTime = -((kABV1.radius + fSignedDistance) / fNdV);
    if (bCalcNormals) {
        kNormal1 = plane.normal;
        kNormal0 = kNormal1;
        kNormal0 *= -1.0f;
    }
    CollisionVector scratch;
    scratch = kNormal1;
    scratch *= kABV1.radius;
    kIntrPt = kV1;
    kIntrPt *= fIntrTime;
    kIntrPt += scratch;
    kIntrPt += kABV1.center;
    return true;
}

// @f4 0x141bf0500  gamebryo/corelibs/nicollision/NiHalfSpaceBV.inl:18
namespace ns_NiHalfSpaceBV_ctor {
struct NiHalfSpaceBV;
struct Arg1;

struct NiPlane
{
	char data[0x10];
};

struct NiHalfSpaceBV
{
	void** pVtable;
	NiPlane m_kPlane;
	unsigned int m_kCenter_x;
	unsigned int m_kCenter_y;
	unsigned int m_kCenter_z;
};


struct Arg1
{
	char pad00[0x8];
	NiPlane m_kPlane;
	unsigned int m_kCenter_x;
	unsigned int m_kCenter_y;
	unsigned int m_kCenter_z;
};

extern void* NiHalfSpaceBV_vftable[];
void NiPlane_ctor(void*);
void NiHalfSpaceBV_SetPlane(NiHalfSpaceBV*, void*);

NiHalfSpaceBV* NiHalfSpaceBV_ctor(NiHalfSpaceBV* apThis, Arg1* kABV)
{
	apThis->pVtable = NiHalfSpaceBV_vftable;
	NiPlane_ctor(&apThis->m_kPlane);
	NiHalfSpaceBV_SetPlane(apThis, &kABV->m_kPlane);
	apThis->m_kCenter_x = kABV->m_kCenter_x;
	apThis->m_kCenter_y = kABV->m_kCenter_y;
	apThis->m_kCenter_z = kABV->m_kCenter_z;
	return apThis;
}
}   // namespace ns_NiHalfSpaceBV_ctor

// @f4 0x141bf0550  gamebryo/corelibs/nicollision/NiHalfSpaceBV.inl:25
namespace ns_NiHalfSpaceBV_ctor_NiPoint3 {

// src: PC_PDB_2019 0x141bf0550
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        z = other.z;
        x = other.x;
        y = other.y;
        return *this;
    }
};

// src: PC_PDB_2019 0x141baac60
class NiPlane
{
public:
    NiPlane() throw();

    NiPoint3 m_kNormal;
    float m_fConstant;
};


// src: PC_PDB_2019 0x141bf0550
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    NiHalfSpaceBV(const NiPoint3& kPoint, const NiPoint3& kNormal);
    virtual ~NiHalfSpaceBV();

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// src: PC_PDB_2019 0x141bf0550
NiHalfSpaceBV::NiHalfSpaceBV(const NiPoint3& kPoint, const NiPoint3& kNormal)
    : m_kCenter(kPoint)
{
    NiPlane kPlane;
    __m128 vectorX = _mm_load_ss(&kNormal.x);
    __m128 vectorY = _mm_load_ss(&kNormal.y);
    __m128 vectorZ = _mm_load_ss(&kNormal.z);
    const float dot = _mm_cvtss_f32(vectorX) * kPoint.x + _mm_cvtss_f32(vectorY) * kPoint.y +
                      _mm_cvtss_f32(vectorZ) * kPoint.z;
    const __m128 squareXY = _mm_add_ss(_mm_mul_ss(vectorY, vectorY), _mm_mul_ss(vectorX, vectorX));
    const __m128 square = _mm_add_ss(squareXY, _mm_mul_ss(vectorZ, vectorZ));
    __m128 length = _mm_sqrt_ps(square);
    if (_mm_cvtss_f32(length) > 0.000001f) {
        const __m128 inverseLength = _mm_div_ss(_mm_set_ss(1.0f), length);
        vectorX = _mm_mul_ss(vectorX, inverseLength);
        vectorY = _mm_mul_ss(vectorY, inverseLength);
        vectorZ = _mm_mul_ss(vectorZ, inverseLength);
    } else {
        length = _mm_setzero_ps();
        vectorX = length;
        vectorY = length;
        vectorZ = length;
    }
    kPlane.m_kNormal.x = _mm_cvtss_f32(vectorX);
    kPlane.m_kNormal.y = _mm_cvtss_f32(vectorY);
    kPlane.m_kNormal.z = _mm_cvtss_f32(vectorZ);
    kPlane.m_fConstant = dot / _mm_cvtss_f32(length);
    m_kPlane = kPlane;
}
}   // namespace ns_NiHalfSpaceBV_ctor_NiPoint3

// @f4 0x141bf0680
namespace ns_NiHalfSpaceBV_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (NiBoundingVolume, vtable slot 0 is its scalar deleting destructor)
class NiBoundingVolume
{
public:
	virtual ~NiBoundingVolume() {}

	void* NiHalfSpaceBV_scalar_deleting_dtor(unsigned int flags);
};

void* NiBoundingVolume::NiHalfSpaceBV_scalar_deleting_dtor(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiHalfSpaceBV_scalar_deleting_dtor

// @f4 0x141bf06d0  gamebryo/corelibs/nicollision/NiHalfSpaceBV.inl:65
extern unsigned char NiPoint3_UNIT_Y[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char NiPoint3_ZERO[];

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiHalfSpaceBV_ctor_NiPoint3(void*, void*, void*);

void NiHalfSpaceBV_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 40, 0, 0);
    if (result != 0) {
        NiHalfSpaceBV_ctor_NiPoint3(result, NiPoint3_ZERO, NiPoint3_UNIT_Y);
    }
}

// @f4 0x141bf0760  gamebryo/corelibs/nicollision/NiHalfSpaceBV.inl:60
class NiHalfSpaceBV;

unsigned int NiHalfSpaceBV_Type(const NiHalfSpaceBV*)
{
    return 5u;
}
