// Functions of bspathfinding/VelocityObstacle in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "shared/ArrayCount.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/Member18_Object.h"
#include "types/ScrapHeap.h"
#include "enums/VelocityObstacle_ObstaclePolygon_VO_TYPE.h"
#include "types/BSFastNavmeshVertHandle.h"
#include "types/BSNavmesh.h"
#include "layout/VelocityObstacle_ObstaclePolygon.h"

// @f4 0x142563220  bspathfinding/VelocityObstacle.cpp:48
namespace ns_VelocityObstacle_MovingSphere_Write {
struct MovingSphere { NiPoint3 Center; float fRadius; NiPoint3 Velocity; };   // the members used here

class DispatchInterface142563220_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface142563220_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface142563220_36 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface142563220_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface142563220_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface142563220_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface142563220_78 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DoWrite(float) = 0;
};

uint64_t VelocityObstacle_MovingSphere_Write(MovingSphere* self, uint64_t arStream)
{
    const float value1 = self->Center.x;
    reinterpret_cast<DispatchInterface142563220_1a*>(arStream)->DoWrite(value1);
    const float value5 = self->Center.y;
    reinterpret_cast<DispatchInterface142563220_28*>(arStream)->DoWrite(value5);
    const float value8 = self->Center.z;
    reinterpret_cast<DispatchInterface142563220_36*>(arStream)->DoWrite(value8);
    const float value11 = self->fRadius;
    reinterpret_cast<DispatchInterface142563220_44*>(arStream)->DoWrite(value11);
    const float value14 = self->Velocity.x;
    reinterpret_cast<DispatchInterface142563220_52*>(arStream)->DoWrite(value14);
    const float value17 = self->Velocity.y;
    reinterpret_cast<DispatchInterface142563220_60*>(arStream)->DoWrite(value17);
    const float value20 = self->Velocity.z;
    return reinterpret_cast<DispatchInterface142563220_78*>(arStream)->DoWrite(value20);
}
}   // namespace ns_VelocityObstacle_MovingSphere_Write

// @f4 0x1425632b0  bspathfinding/VelocityObstacle.cpp:58
class DispatchInterface1425632b0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface1425632b0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface1425632b0_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface1425632b0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface1425632b0_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface1425632b0_5a {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface1425632b0_71 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DoRead(uint64_t) = 0;
};

uint64_t VelocityObstacle_MovingSphere_Read(uint64_t self, uint64_t arStream)
{
    reinterpret_cast<DispatchInterface1425632b0_19*>(arStream)->DoRead(self);
    reinterpret_cast<DispatchInterface1425632b0_26*>(arStream)->DoRead(self + 0x4);
    reinterpret_cast<DispatchInterface1425632b0_33*>(arStream)->DoRead(self + 0x8);
    reinterpret_cast<DispatchInterface1425632b0_40*>(arStream)->DoRead(self + 0xc);
    reinterpret_cast<DispatchInterface1425632b0_4d*>(arStream)->DoRead(self + 0x10);
    reinterpret_cast<DispatchInterface1425632b0_5a*>(arStream)->DoRead(self + 0x14);
    return reinterpret_cast<DispatchInterface1425632b0_71*>(arStream)->DoRead(self + 0x18);
}

// @f4 0x142563330  bspathfinding/VelocityObstacle.cpp:70
namespace ns_VelocityObstacle_Polygon_ctor {
struct Member98
{
	char data[0x8];
};

struct Polygon
{
	volatile unsigned int BoundsMin_x;
	volatile unsigned int BoundsMin_y;
	volatile unsigned int BoundsMin_z;
	volatile unsigned int BoundsMax_x;
	volatile unsigned int BoundsMax_y;
	volatile unsigned int BoundsMax_z;
	volatile unsigned int u18;
	char pad1c[0x7c];
	Member98 k98;
};
void BSTArrayBase_ctor(void* apThis);

Polygon* VelocityObstacle_Polygon_ctor(Polygon* apThis)
{
	apThis->BoundsMin_x = 0x7f7fffff;
	apThis->BoundsMin_y = 0x7f7fffff;
	apThis->BoundsMin_z = 0x7f7fffff;
	apThis->BoundsMax_x = 0xff7fffff;
	apThis->BoundsMax_y = 0xff7fffff;
	apThis->BoundsMax_z = 0xff7fffff;
	apThis->u18 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k98);
	return apThis;
}
}   // namespace ns_VelocityObstacle_Polygon_ctor

// @f4 0x142563390  bspathfinding/VelocityObstacle.cpp:76
namespace ns_VelocityObstacle_Polygon_dtor {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_142563390 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the small array's block
void BSTArrayBase_dtor(void* array);  // the array base's destructor

// Destroys the small-buffer array at +0x18: frees its block and empties it when it has data, then runs the base's
// destructor.
void VelocityObstacle_Polygon_dtor(char* object)
{
    Array_142563390* array = reinterpret_cast<Array_142563390*>(object + 0x18);
    if (array->GetData()) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
}
}   // namespace ns_VelocityObstacle_Polygon_dtor

// @f4 0x1425633e0  bspathfinding/VelocityObstacle.cpp:84
namespace ns_VelocityObstacle_Polygon_ctor_2 {
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_VelocityObstacle(void* target, const void* source);

// Copies the record: its six 32-bit values, then the part at +0x18 with BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_VelocityObstacle; returns the target.
uint32_t* VelocityObstacle_Polygon_ctor_2(uint32_t* target, const uint32_t* arPoly)
{
    target[0] = arPoly[0];
    target[1] = arPoly[1];
    target[2] = arPoly[2];
    target[3] = arPoly[3];
    target[4] = arPoly[4];
    target[5] = arPoly[5];
    BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_VelocityObstacle(target + 6, arPoly + 6);
    return target;
}
}   // namespace ns_VelocityObstacle_Polygon_ctor_2

// @f4 0x142563430  bspathfinding/VelocityObstacle.cpp:92
namespace ns_VelocityObstacle_Polygon_operator_assign {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int BoundsMin_x;
	unsigned int BoundsMin_y;
	unsigned int BoundsMin_z;
	unsigned int BoundsMax_x;
	unsigned int BoundsMax_y;
	unsigned int BoundsMax_z;
	Member18_Arg1 k18;
};

struct Object
{
	unsigned int BoundsMin_x;
	unsigned int BoundsMin_y;
	unsigned int BoundsMin_z;
	unsigned int BoundsMax_x;
	unsigned int BoundsMax_y;
	unsigned int BoundsMax_z;
	Member18_Object k18;
};

void BSTArray_CopyTo_NiPoint3_120(void*, void*, Arg1*);

Object* VelocityObstacle_Polygon_operator_assign(Object* apThis, Arg1* arPoly)
{
	apThis->BoundsMin_x = arPoly->BoundsMin_x;
	apThis->BoundsMin_y = arPoly->BoundsMin_y;
	apThis->BoundsMin_z = arPoly->BoundsMin_z;
	apThis->BoundsMax_x = arPoly->BoundsMax_x;
	apThis->BoundsMax_y = arPoly->BoundsMax_y;
	apThis->BoundsMax_z = arPoly->BoundsMax_z;
	BSTArray_CopyTo_NiPoint3_120(&arPoly->k18, &apThis->k18, arPoly);
	return apThis;
}
}   // namespace ns_VelocityObstacle_Polygon_operator_assign

// @f4 0x142563640  bspathfinding/VelocityObstacle.cpp:165
namespace ns_VelocityObstacle_Polygon_CheckRay {
void VelocityObstacle_Polygon_CheckRay_bool(void* object, void* first, void* second, bool flag, void* scratch);

// Calls VelocityObstacle_Polygon_CheckRay_bool with the flag set and a scratch buffer on the stack.
void VelocityObstacle_Polygon_CheckRay(void* object, void* arRayStart, void* arRayEnd)
{
    char ignoreResult[0x20];
    VelocityObstacle_Polygon_CheckRay_bool(object, arRayStart, arRayEnd, true, ignoreResult);
}
}   // namespace ns_VelocityObstacle_Polygon_CheckRay

// @f4 0x1425638f0  bspathfinding/VelocityObstacle.cpp:262
namespace ns_VelocityObstacle_Polygon_Write {
struct Object_1425638f0 {
    float x;
    float y;
    float z;
};

struct Polygon {
    float BoundsMin_x;
    float BoundsMin_y;
    float BoundsMin_z;
    float BoundsMax_x;
    float BoundsMax_y;
    float BoundsMax_z;
    uint32_t flags;
    uint32_t unk1c;
    union {
        Object_1425638f0* points;
        Object_1425638f0 inlinePoints[1];
    };
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint32_t Vertices_iSize;
};

class BSPathingStreamWrite {
public:
    virtual void unk00();
    virtual void unk08(float value);
    virtual void unk02();
    virtual void unk03();
    virtual void unk20(uint32_t value);
};

void VelocityObstacle_Polygon_Write(Polygon* shape, BSPathingStreamWrite& arStream)
{
    arStream.unk08(shape->BoundsMin_x);
    arStream.unk08(shape->BoundsMin_y);
    arStream.unk08(shape->BoundsMin_z);
    arStream.unk08(shape->BoundsMax_x);
    arStream.unk08(shape->BoundsMax_y);
    arStream.unk08(shape->BoundsMax_z);
    arStream.unk20(shape->Vertices_iSize);

    for (uint32_t i = 0; i < shape->Vertices_iSize; ++i) {
        Object_1425638f0* points = shape->inlinePoints;
        if ((shape->flags & 0x80000000) == 0)
            points = shape->points;
        arStream.unk08(points[i].x);
        arStream.unk08(points[i].y);
        arStream.unk08(points[i].z);
    }
}
}   // namespace ns_VelocityObstacle_Polygon_Write

// @f4 0x142563ba0  bspathfinding/VelocityObstacle.cpp:299
// Returns its argument unchanged.
void* VelocityObstacle_ObstacleMovingSphere_ctor(void* object)
{
    return object;
}

// @f4 0x142563bb0  bspathfinding/VelocityObstacle.cpp:305
// Does nothing (an empty override or callback).
void VelocityObstacle_ObstacleMovingSphere_dtor()
{
}

// @f4 0x142563d30  bspathfinding/VelocityObstacle.cpp:375
namespace ns_VelocityObstacle_ObstacleMovingSphere_CreateDebugGeometry {
struct ObstacleMovingSphere;
struct Localm18;

struct ObstacleMovingSphere
{
	float SphereData_Center_x;
	float SphereData_Center_y;
	float SphereData_Center_z;
	float SphereData_fRadius;
	float SphereData_Velocity_x;
	float SphereData_Velocity_y;
	float SphereData_Velocity_z;
    void CreateDebugGeometry(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
};

extern char NiMatrix3_IDENTITY[];
void BSGeometryConstructor_AddCircle(unsigned __int64, float, void*, unsigned __int64, void*);

void ObstacleMovingSphere::CreateDebugGeometry(unsigned __int64 arConstructor, unsigned __int64 arColor)
{
	Localm18 kLocalm18;
	BSGeometryConstructor_AddCircle(arConstructor, SphereData_fRadius, this, arColor, NiMatrix3_IDENTITY);
	float v0 = SphereData_Velocity_y + SphereData_Center_y;
	kLocalm18.f0 = SphereData_Velocity_x + SphereData_Center_x;
	float f182 = SphereData_Velocity_z;
	kLocalm18.f4 = v0;
	float v2 = f182 + SphereData_Center_z;
	float v3 = SphereData_fRadius;
	kLocalm18.f8 = v2;
	BSGeometryConstructor_AddCircle(arConstructor, v3, &kLocalm18, arColor, NiMatrix3_IDENTITY);
}
}   // namespace ns_VelocityObstacle_ObstacleMovingSphere_CreateDebugGeometry

// @f4 0x142563e20  bspathfinding/VelocityObstacle.cpp:393
namespace ns_VelocityObstacle_ObstaclePolygon_ctor {
struct Member98
{
	char data[0x8];
};

struct ObstaclePolygon
{
	volatile unsigned int PolygonData_BoundsMin_x;
	volatile unsigned int PolygonData_BoundsMin_y;
	volatile unsigned int PolygonData_BoundsMin_z;
	volatile unsigned int PolygonData_BoundsMax_x;
	volatile unsigned int PolygonData_BoundsMax_y;
	volatile unsigned int PolygonData_BoundsMax_z;
	volatile unsigned int u18;
	char pad1c[0x7c];
	Member98 k98;
	volatile unsigned int eType;
};
void BSTArrayBase_ctor(void* apThis);

ObstaclePolygon* VelocityObstacle_ObstaclePolygon_ctor(ObstaclePolygon* apThis)
{
	apThis->PolygonData_BoundsMin_x = 0x7f7fffff;
	apThis->PolygonData_BoundsMin_y = 0x7f7fffff;
	apThis->PolygonData_BoundsMin_z = 0x7f7fffff;
	apThis->PolygonData_BoundsMax_x = 0xff7fffff;
	apThis->PolygonData_BoundsMax_y = 0xff7fffff;
	apThis->PolygonData_BoundsMax_z = 0xff7fffff;
	apThis->u18 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k98);
	apThis->eType = 1;
	return apThis;
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_ctor

// @f4 0x142563e80  bspathfinding/VelocityObstacle.cpp:399
namespace ns_VelocityObstacle_ObstaclePolygon_dtor {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_142563e80 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the small array's block
void BSTArrayBase_dtor(void* array);  // the array base's destructor

// Tears down the small-buffer array at +0x18: releases its block and clears its size when it holds data, then runs the
// base's destructor.
void VelocityObstacle_ObstaclePolygon_dtor(char* object)
{
    Array_142563e80* array = reinterpret_cast<Array_142563e80*>(object + 0x18);
    if (array->GetData()) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_dtor

// @f4 0x142563ed0  bspathfinding/VelocityObstacle.cpp:425
namespace ns_VelocityObstacle_ObstaclePolygon_CheckVelocity {

namespace VelocityObstacle {

class Polygon {
public:
  struct CheckRayResult {
    float fRetFirstIntersection;
    float fRetLastIntersection;
    unsigned int uiRetFirstIntersectionEdge;
    unsigned int uiRetLastIntersectionEdge;
    bool bRetFirstIntersectionSign;
    bool bRetLastIntersectionSign;
    CheckRayResult() : bRetFirstIntersectionSign(true), bRetLastIntersectionSign(false) {}
  };
  bool GetSide(const NiPoint3 &arPointToTest) const;
  unsigned int CheckRay(const NiPoint3 &arRayStart, const NiPoint3 &arRayEnd,
                        bool abPositiveOnly, CheckRayResult &arResult) const;
  unsigned char pad_0000[0xa0];
};

class ObstaclePolygon {
public:
  Polygon PolygonData;
  unsigned int eType;
  bool IsPointInside(const NiPoint3 &arPointToTest) const;
  bool CheckVelocity(const NiPoint3 &arActorPos, const NiPoint3 &arVector,
                     float &arfRetFirstIntersection,
                     float &arfRetLastIntersection) const;
};

// src: PC_PDB_2019 0x142563ed0
bool ObstaclePolygon::CheckVelocity(const NiPoint3 &arActorPos,
                                    const NiPoint3 &arVector,
                                    float &arfRetFirstIntersection,
                                    float &arfRetLastIntersection) const {
  arfRetFirstIntersection = FLT_MAX;
  arfRetLastIntersection = FLT_MAX;
  bool bResult = true;
  if (!(arVector.x * arVector.x + arVector.y * arVector.y >= 0.010000001f)) {
    switch (eType) {
    case ::VelocityObstacle::ObstaclePolygon_VO_TYPE::VO_TYPE_CLOSED:
      if (IsPointInside(arActorPos)) {
        arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
        bResult = false;
      }
      break;
    case ::VelocityObstacle::ObstaclePolygon_VO_TYPE::VO_TYPE_OPEN:
      if (!PolygonData.GetSide(arActorPos)) {
        arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
        bResult = false;
      }
      break;
    }
  } else {
    NiPoint3 rayEnd = arActorPos;
    rayEnd.x += arVector.x;
    rayEnd.y += arVector.y;
    rayEnd.z += arVector.z;
    Polygon::CheckRayResult result;
    unsigned int uiHit = PolygonData.CheckRay(arActorPos, rayEnd, true, result);
    arfRetFirstIntersection = result.fRetFirstIntersection;
    arfRetLastIntersection = result.fRetLastIntersection;
    switch (eType) {
    case ::VelocityObstacle::ObstaclePolygon_VO_TYPE::VO_TYPE_CLOSED:
      if (uiHit) {
        if (uiHit & 1) {
          arfRetLastIntersection = arfRetFirstIntersection;
          arfRetFirstIntersection = 0.0f;
        }
        bResult = false;
      }
      break;
    case ::VelocityObstacle::ObstaclePolygon_VO_TYPE::VO_TYPE_OPEN:
      if (uiHit) {
        if (result.bRetFirstIntersectionSign) {
          arfRetLastIntersection = FLT_MAX;
        } else {
          arfRetLastIntersection = arfRetFirstIntersection;
          arfRetFirstIntersection = 0.0f;
        }
        bResult = false;
      } else if (!PolygonData.GetSide(arActorPos)) {
        arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
        bResult = false;
      }
      break;
    }
  }
  return bResult;
}

} // namespace VelocityObstacle
}   // namespace ns_VelocityObstacle_ObstaclePolygon_CheckVelocity

// @f4 0x142564060  bspathfinding/VelocityObstacle.cpp:404
struct Item {
    char bytes[0xC];
};

void VelocityObstacle_Polygon_AddVertex(void* object, Item* item);

// Hands the last 12-byte item of the small-buffer array at +0x18 (count at +0x98) to VelocityObstacle_Polygon_AddVertex, then clears the
// value at +0xA0.
void VelocityObstacle_ObstaclePolygon_ClosePolygon(char* object)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(object + 0x98);
    Item* items;
    if (*reinterpret_cast<uint32_t*>(object + 0x18) & 0x80000000) {
        items = reinterpret_cast<Item*>(object + 0x20);
    } else {
        items = *reinterpret_cast<Item**>(object + 0x20);
    }
    VelocityObstacle_Polygon_AddVertex(object, &items[count - 1]);
    *reinterpret_cast<uint32_t*>(object + 0xA0) = 0;
}

// @f4 0x1425640c0  bspathfinding/VelocityObstacle.cpp:551
namespace ns_VelocityObstacle_ObstaclePolygon_IsPointInside {
// A point in space.  src: Gamebryo naming
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// What a test reports back; not looked at here.
struct TestResult {
uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct TestSubject;

struct VelocityObstacle_ObstaclePolygon;

// What a test answers: its lowest bit says whether it hit.
struct TestFlags {
    uint8_t hit : 1;
    uint8_t unk : 7;
};

TestFlags VelocityObstacle_Polygon_CheckRay_bool(VelocityObstacle_ObstaclePolygon* segment, TestSubject* subject, const NiPoint3* target, bool flag,
                        TestResult* result);

// A segment between two points that can be tested against a subject.
struct VelocityObstacle_ObstaclePolygon {
    bool VelocityObstacle_ObstaclePolygon_IsPointInside(TestSubject* subject);

    NiPoint3 PolygonData_BoundsMin;
    NiPoint3 PolygonData_BoundsMax;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    int32_t eType;
};

// Tests the subject against the point as far beyond the end as the start is before it.  Only done in state 0;
// answers whether the test set its lowest flag.
bool VelocityObstacle_ObstaclePolygon::VelocityObstacle_ObstaclePolygon_IsPointInside(TestSubject* arPointToTest)
{
    if (eType == 0) {
        NiPoint3 pointOutsidePoly = PolygonData_BoundsMax;
        pointOutsidePoly += PolygonData_BoundsMax;
        pointOutsidePoly -= PolygonData_BoundsMin;
        TestResult result;
        return VelocityObstacle_Polygon_CheckRay_bool(this, arPointToTest, &pointOutsidePoly, true, &result).hit;
    }
    return false;
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_IsPointInside

// @f4 0x142564140  bspathfinding/VelocityObstacle.cpp:577
namespace ns_VelocityObstacle_ObstaclePolygon_Write {
void VelocityObstacle_Polygon_Write(void* object, void* target);

struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual bool DoWrite(uint32_t value);
};

// Runs VelocityObstacle_Polygon_Write for the object and the target, then hands the object's 32-bit value at +0xA0 to the target's
// fifth virtual function.
void VelocityObstacle_ObstaclePolygon_Write(layout::VelocityObstacle_ObstaclePolygon* object, BSPathingStreamWrite& arStream)
{
    VelocityObstacle_Polygon_Write(object, &arStream);
    arStream.DoWrite(static_cast<uint32_t>(object->eType));
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_Write

// @f4 0x142564180  bspathfinding/VelocityObstacle.cpp:586
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual bool DoRead(uint32_t* value);
};

void VelocityObstacle_Polygon_Read(void* object, Stream* stream);

// Reads the object's common part (VelocityObstacle_Polygon_Read), then its 32-bit value at +0xA0 from the stream.
void VelocityObstacle_ObstaclePolygon_Read(layout::VelocityObstacle_ObstaclePolygon* object, Stream* arStream)
{
    VelocityObstacle_Polygon_Read(object, arStream);
    uint32_t value;
    arStream->DoRead(&value);
    object->eType = value;
}

// @f4 0x1425641c0  bspathfinding/VelocityObstacle.cpp:603
// Does nothing (an empty override or callback).
void VelocityObstacle_ObstaclePolygon_Invariant()
{
}

// @f4 0x1425641d0  bspathfinding/VelocityObstacle.cpp:951
namespace ns_VelocityObstacle_Utilities_RaySphereIntersection {
struct Arg1;
struct NiPoint3;
struct Localm18;

struct Arg1
{
	float x;
	float y;
	float z;
};

struct NiPoint3
{
	float x;
	float y;
	float z;
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
};

void BSNavmeshMath_RaySphereIntersection(float, void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void VelocityObstacle_Utilities_RaySphereIntersection(const NiPoint3& arRayStart, Arg1* arRayEnd, unsigned __int64 arSphereCenter, unsigned __int64 afSphereRadius, unsigned __int64 arfRetTOI, unsigned __int64 arfRetTOE)
{
	Localm18 kLocalm18;
	float v0 = arRayEnd->y - arRayStart.y;
	kLocalm18.f0 = arRayEnd->x - arRayStart.x;
	float v1 = arRayEnd->z;
	kLocalm18.f4 = v0;
	float v2 = v1 - arRayStart.z;
	kLocalm18.f8 = v2;
	BSNavmeshMath_RaySphereIntersection(v2, &kLocalm18, arSphereCenter, afSphereRadius, arfRetTOI, arfRetTOE);
}
}   // namespace ns_VelocityObstacle_Utilities_RaySphereIntersection

// @f4 0x142564230  bspathfinding/VelocityObstacle.cpp:963
namespace ns_VelocityObstacle_Utilities_RayMovingSphereIntersection {
struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
};

struct MovingSphere
{
    char pad00[0xc];
    float fRadius;               // 0x0c
    NiPoint3 Velocity;      // 0x10
};

void* BSNavmeshMath_RaySphereIntersection(NiPoint3* origin, NiPoint3* offset, MovingSphere* shape, float radius, void* e, void* f);

void* VelocityObstacle_Utilities_RayMovingSphereIntersection(NiPoint3* arRayStart, const NiPoint3& arRayEnd, MovingSphere* arOtherSphere, void* arfRetTOI, void* arfRetTOE)
{
    NiPoint3 offset = arRayEnd - arOtherSphere->Velocity - *arRayStart;
    return BSNavmeshMath_RaySphereIntersection(arRayStart, &offset, arOtherSphere, arOtherSphere->fRadius, arfRetTOI, arfRetTOE);
}
}   // namespace ns_VelocityObstacle_Utilities_RayMovingSphereIntersection

// @f4 0x1425642a0  bspathfinding/VelocityObstacle.cpp:974
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_VelocityObstacle_Utilities_BuildVOForMovingSphere_MovingSphere {
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace VelocityObstacle
{
    // src: PC_PDB_2019 (VelocityObstacle::MovingSphere, 28 bytes: a sphere and its Velocity)
    struct MovingSphere
    {
        MovingSphere(NiPoint3 aPosition, float afRadius, NiPoint3 aVelocity) : Position(aPosition), fRadius(afRadius), Velocity(aVelocity) {}

        NiPoint3 Position;   // 0x00
        float fRadius;       // 0x0c
        NiPoint3 Velocity;   // 0x10
    };

    // src: PC_PDB_2019 (VelocityObstacle::ObstacleMovingSphere, 28 bytes: its SphereData)
    class ObstacleMovingSphere
    {
    public:
        ObstacleMovingSphere(NiPoint3 aPosition, float afRadius, NiPoint3 aVelocity) : SphereData(aPosition, afRadius, aVelocity) {}

        MovingSphere SphereData;   // 0x00
    };

    namespace Utilities
    {
        bool BuildVOForMovingSphere(const MovingSphere& arMyData, const MovingSphere& arTargetData, ObstacleMovingSphere& arOutObstacle);

        // The velocity obstacle of a moving sphere for an agent: the obstacle grown by the agent's radius.
        // src: PC_PDB_2019 0x1425642a0
        bool BuildVOForMovingSphere(const MovingSphere& arMyData, const MovingSphere& arTargetData, ObstacleMovingSphere& arOutObstacle)
        {
            ObstacleMovingSphere kVO(arTargetData.Position, arTargetData.fRadius, arTargetData.Velocity);
            kVO.SphereData.fRadius += arMyData.fRadius;
            arOutObstacle = kVO;
            return true;
        }
    }
}
}   // namespace ns_VelocityObstacle_Utilities_BuildVOForMovingSphere_MovingSphere
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142564310  bspathfinding/VelocityObstacle.cpp:990
namespace ns_VelocityObstacle_Utilities_BuildVOForMovingSphere_float {

namespace VelocityObstacle {

struct ObstacleMovingSphere {
    ObstacleMovingSphere(const NiPoint3& arCenter, float afRadius, const NiPoint3& arVelocity)
        : Center(arCenter), fRadius(afRadius), Velocity(arVelocity) {}

    NiPoint3 Center;
    float fRadius;
    NiPoint3 Velocity;
};

namespace Utilities {

// src: PC_PDB_2019 0x142564310
bool BuildVOForMovingSphere(float afMyRadius, const NiPoint3& arTargetLocation, float afTargetRadius, const NiPoint3& arTargetVelocity,
                            ObstacleMovingSphere& arOutObstacle) {
    arOutObstacle = ObstacleMovingSphere(arTargetLocation, afMyRadius + afTargetRadius, arTargetVelocity);
    return true;
}

}
}
}   // namespace ns_VelocityObstacle_Utilities_BuildVOForMovingSphere_float

// @f4 0x1425643a0  bspathfinding/VelocityObstacle.cpp:1093
void VelocityObstacle_Utilities_DoBuildVOsFromNavmeshEdges();

void VelocityObstacle_Utilities_BuildVOsFromNavmeshEdges(void)
{
    VelocityObstacle_Utilities_DoBuildVOsFromNavmeshEdges();
    return;
}

// @f4 0x142564d10  bscore/BSTObjectArena.h:195
extern "C" void* BSTObjectArena_Reserve_BSNavmesh(void* self);

struct BSTObjectArena_Add_BSSubIndexTriShape_Struct {
    uint8_t unk00[0x38];
    uint32_t Size;
};

struct BSTObjectArena_Add_BSSubIndexTriShape_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_VelocityObstacle(BSTObjectArena_Add_BSSubIndexTriShape_Struct* self, void* value)
{
    void** slot = reinterpret_cast<void**>(BSTObjectArena_Reserve_BSNavmesh(self));
    if (slot != nullptr) {
        *slot = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<BSTObjectArena_Add_BSSubIndexTriShape_Ref*>(value)->refCount);
        }
    }
    return self->Size - 1;
}

// @f4 0x142564ec0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ConstructItems_NiPoint3 {

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x142564ec0
void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* ploc = static_cast<NiPoint3*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) NiPoint3(aP0);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ConstructItems_NiPoint3

// @f4 0x142565f50  bspathfinding/bspathingstream.h:142
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*areRetValue` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_VelocityObstacle_ObstaclePolygon_VO_TYPE(Source* source, uint32_t* areRetValue)
{
    uint32_t ivalue;
    void* status = source->GetValue(&ivalue);
    *areRetValue = ivalue;
    return status;
}

// @f4 0x142565f80  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_ctor {
class BSScrapArrayBSFastNavmeshVertHandle;  // BSScrapArray<BSFastNavmeshVertHandle>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSScrapArray<BSFastNavmeshVertHandle>*>: a BSTArray<BSScrapArray<BSFastNavmeshVertHandle>*, BSScrapArrayAllocator>.
class BSScrapArrayBSFastNavmeshVertHandlePtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScrapArrayBSFastNavmeshVertHandlePtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScrapArrayBSFastNavmeshVertHandlePtrScrapArray* BSScrapArrayBSFastNavmeshVertHandlePtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(BSScrapArrayBSFastNavmeshVertHandle*));
    return this;
}
}   // namespace ns_BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_ctor

// @f4 0x142565ff0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSFastNavmeshVertHandle_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFastNavmeshVertHandle>: a BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>.
class BSFastNavmeshVertHandleScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshVertHandleScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshVertHandleScrapArray* BSFastNavmeshVertHandleScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSFastNavmeshVertHandle) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshVertHandle_ctor

// @f4 0x142566060  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_ctor {
class BSScrapArrayBSFastNavmeshVertHandle;  // BSScrapArray<BSFastNavmeshVertHandle>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScrapArray<BSFastNavmeshVertHandle>*, BSScrapArrayAllocator>
class BSScrapArrayBSFastNavmeshVertHandlePtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScrapArrayBSFastNavmeshVertHandlePtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScrapArrayBSFastNavmeshVertHandlePtrScrapBSTArray* BSScrapArrayBSFastNavmeshVertHandlePtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(BSScrapArrayBSFastNavmeshVertHandle*));
    return this;
}
}   // namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_ctor

// @f4 0x1425660d0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>
class BSFastNavmeshVertHandleScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshVertHandleScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshVertHandleScrapBSTArray* BSFastNavmeshVertHandleScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BSFastNavmeshVertHandle) */);
    return this;
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_ctor

// @f4 0x142566140  bscore/BSTArray.inl:102
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_VelocityObstacle {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);


// A BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120> >.  src: PC_PDB_2019 BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<120> >
class Unknown_Array {
public:
    NiPoint3* Data() const
    {
        NiPoint3* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<NiPoint3*>(const_cast<uint8_t*>(local));
        } else {
            pData = static_cast<NiPoint3*>(heap);
        }
        return pData;
    }
    const NiPoint3* begin() const
    {
        const NiPoint3* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    const NiPoint3* end() const
    {
        const NiPoint3* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(NiPoint3));
    }

    void Add(const NiPoint3& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(NiPoint3));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) NiPoint3(item);
        }
    }

    // Builds the array as a copy of another.
    Unknown_Array* BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_VelocityObstacle(const Unknown_Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[120];
    };
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x142566140
Unknown_Array* Unknown_Array::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_VelocityObstacle(const Unknown_Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (const NiPoint3* it = aCopy.begin(), *last = aCopy.end(); it != last; ++it) {
        Add(*it);
    }
    return this;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_VelocityObstacle

// @f4 0x142566280  bscore/BSTArray.inl:43
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

void* BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_VelocityObstacle_2(void* self) {
    *(int32_t*)self = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x80);
    return self;
}

// @f4 0x1425662e0  bscore/BSTSmallArray.inl:165
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_VelocityObstacle(void* apThis);

void* BSTSmallArray_NiPoint3_10_ctor_VelocityObstacle(void* apThis)
{
	BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_VelocityObstacle(apThis);
	return apThis;
}

// @f4 0x142566300  bscore/BSTSmallArray.inl:129
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

void* BSTSmallArray_NiPoint3_10_ctor_VelocityObstacle_2(void* self) {
    *(int32_t*)self = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x80);
    return self;
}

// @f4 0x1425663e0
namespace ns_BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_dtor {
struct BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle__ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle__ptr* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle__ptr::BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_dtor

// @f4 0x142566410
namespace ns_BSScrapArray_BSFastNavmeshVertHandle_dtor {
struct BSScrapArray_BSFastNavmeshVertHandle {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSFastNavmeshVertHandle_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSFastNavmeshVertHandle* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSFastNavmeshVertHandle::BSScrapArray_BSFastNavmeshVertHandle_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSFastNavmeshVertHandle_dtor

// @f4 0x142566440  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor {
struct BSTArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray::BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor

// @f4 0x142566470  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor {
struct BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator::BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor

// @f4 0x1425664a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_dtor {
// BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120 {
    void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_dtor();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 80
};

void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_dtor()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_dtor

// @f4 0x142566500
namespace ns_BSTSmallArray_NiPoint3_10_dtor {
// BSTSmallArray_NiPoint3_10_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSTSmallArray_NiPoint3_10 {
    void BSTSmallArray_NiPoint3_10_dtor();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 80
};

void BSTSmallArray_NiPoint3_10::BSTSmallArray_NiPoint3_10_dtor()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_NiPoint3_10_dtor

// @f4 0x142566550  bscore/BSScrapArray.h:93
namespace ns_BSScrapArray_BSFastNavmeshVertHandle_operator_new {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSScrapArray_BSFastNavmeshVertHandle_operator_new(void* auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* pscrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* pmem = ScrapHeap_Allocate(pscrapHeap, (uint8_t*)auiBytes + 8, 8);
    if (pmem != nullptr) {
        *(void**)pmem = pscrapHeap;
        pmem = (uint8_t*)pmem + 8;
    }
    return pmem;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshVertHandle_operator_new

// @f4 0x142566b10
namespace ns_BSScrapArray_BSFastNavmeshVertHandle_scalar_deleting_dtor {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);

struct BSScrapArray_BSFastNavmeshVertHandle {
    uint8_t unk00[8];
    void* pBuffer;
    uint8_t unk10[8];
    uint32_t iSize;
};

extern "C" BSScrapArray_BSFastNavmeshVertHandle* BSScrapArray_BSFastNavmeshVertHandle_scalar_deleting_dtor(BSScrapArray_BSFastNavmeshVertHandle* self, uint32_t flags)
{
    if (self->pBuffer != nullptr) {
        BSScrapArrayAllocator_Deallocate(self);
        self->iSize = 0;
    }
    BSTArrayBase_dtor(&self->iSize);
    if (flags & 1) {
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 8),
                      reinterpret_cast<uint8_t*>(self) - 8);
    }
    return self;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshVertHandle_scalar_deleting_dtor

// @f4 0x142566b60
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_672 {
// The event sink's virtual table.
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_672(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_672

// @f4 0x142566bb0
namespace ns_VelocityObstacle_Utilities_BuildOpenEdgeListsVisitor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathing_EdgeFoundVisitor_dtor(void*, int);

void* VelocityObstacle_Utilities_BuildOpenEdgeListsVisitor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathing_EdgeFoundVisitor_dtor(apArg1, apArg2);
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
}   // namespace ns_VelocityObstacle_Utilities_BuildOpenEdgeListsVisitor_scalar_deleting_dtor

// @f4 0x142566c10  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add

// @f4 0x142566c70  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add {
struct Object;
struct BSFastNavmeshVertHandle;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct BSFastNavmeshVertHandle
{
	unsigned __int64 pNavMesh;
	unsigned short usVertex;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
};

unsigned int BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add(Object* apThis, BSFastNavmeshVertHandle* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k18.AddUninitialized(kLocalm18, capacity2, 0x10);
	if ((unsigned int)iindex != 0xffffffff)
	{
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)iindex)];
	if (v1)
	{
	v1->u0 = aValue->pNavMesh;
	v1->u8 = (unsigned short)aValue->usVertex;
	}
	}
	return iindex;
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add

// @f4 0x142566ce0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uSize, uint32_t uElemSize);

struct AllocatorFunctor {
    void* m_o0;
    void* m_o8;
};


uint32_t BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Add(void* pThis, const NiPoint3* aValue) {
    uint32_t uSize = *(uint32_t*)pThis & 0x7FFFFFFF;
    AllocatorFunctor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
    functor.m_o8 = pThis;

    uint32_t iindex = BSTArrayBase_AddUninitialized((char*)pThis + 0x80, &functor, uSize, 0xC);
    if (iindex != 0xFFFFFFFF) {
        void* pData = (*(uint32_t*)pThis & 0x80000000) ? (void*)((char*)pThis + 8) : *(void**)((char*)pThis + 8);
        NiPoint3* pElem = (NiPoint3*)((char*)pData + (uint64_t)iindex * 0xC);
        if (pElem) {
            pElem->x = aValue->x;
            pElem->y = aValue->y;
            pElem->z = aValue->z;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Add

// @f4 0x142566d70  bscore/BSTArray.inl:616
namespace ns_BSTArray_Add_VelocityObstacle_672 {
// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>  src: modding community (Buffout 4 PDB)
struct ObstaclePolygonArraySmall672 : BSTSmallArrayHeapAllocator<672>, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)

    // BSTArray::ConstructDefaultItems(uint,uint)  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_VelocityObstacle_672(uint32_t first, uint32_t count);
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t ObstaclePolygonArraySmall672::Add()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672> > allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, 0xA8  /* sizeof(VelocityObstacle::ObstaclePolygon) */);
    if (index != (uint32_t)-1) {
        BSTArray_ConstructDefaultItems_VelocityObstacle_672(index, 1);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_VelocityObstacle_672

// @f4 0x142566de0  bscore/BSTArray.inl:616
namespace ns_BSTArray_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator_Add {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArray_ConstructDefaultItems_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultScrapEntryOfSizeA8(uint8_t* fields) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x10);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xa8);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator(fields, index, 1);
    }
    return index;
}
}   // namespace ns_BSTArray_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator_Add

// @f4 0x142566e40  bscore/BSTArray.inl:616
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern void BSTArray_ConstructDefaultItems_VelocityObstacle(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultHeapEntryOfSizeA8(uint8_t* fields) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xa8);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems_VelocityObstacle(fields, index, 1);
    }
    return index;
}

// @f4 0x142566ea0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSScrapArray {
struct BSScrapArrayBSFastNavmeshVertHandle;  // BSScrapArray<BSFastNavmeshVertHandle>
class ScrapHeap;

// BSTArray<BSScrapArray<BSFastNavmeshVertHandle>*, BSScrapArrayAllocator>
struct BSScrapArrayBSFastNavmeshVertHandlePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScrapArrayBSFastNavmeshVertHandlePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScrapArrayBSFastNavmeshVertHandle*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSScrapArray

// @f4 0x142566ee0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_AddUninitialized {
struct BSFastNavmeshVertHandle;  // BSFastNavmeshVertHandle
class ScrapHeap;

// BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>
struct BSFastNavmeshVertHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshVertHandleArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSFastNavmeshVertHandle) */);
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_AddUninitialized

// @f4 0x142566f20  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_AddUninitialized(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x80)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_AddUninitialized

// @f4 0x142566f60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_VelocityObstacle_672 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x2a0>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_VelocityObstacle();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_VelocityObstacle()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x2a0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 168);
}
}   // namespace ns_BSTArray_AddUninitialized_VelocityObstacle_672

// @f4 0x142566fa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator {
struct VelocityObstacle_ObstaclePolygon;  // VelocityObstacle::ObstaclePolygon
class ScrapHeap;

// BSTArray<VelocityObstacle::ObstaclePolygon, BSScrapArrayAllocator>
struct VelocityObstacle_ObstaclePolygonArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VelocityObstacle_ObstaclePolygonArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 168  /* sizeof(VelocityObstacle::ObstaclePolygon) */);
}
}   // namespace ns_BSTArray_AddUninitialized_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator

// @f4 0x142566fe0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_VelocityObstacle {
struct VelocityObstacle_ObstaclePolygon;  // VelocityObstacle::ObstaclePolygon

// BSTArray<VelocityObstacle::ObstaclePolygon, BSTArrayHeapAllocator>
struct VelocityObstacle_ObstaclePolygonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VelocityObstacle_ObstaclePolygonArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 168  /* sizeof(VelocityObstacle::ObstaclePolygon) */);
}
}   // namespace ns_BSTArray_AddUninitialized_VelocityObstacle

// @f4 0x142567020  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Allocate {
struct BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672 {
    char m_pad_0x0[0x8];
    void* pAllocator;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Allocate(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->pAllocator, auiSize, auiElemSize, 672); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Allocate

// @f4 0x142567030  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSScrapArray {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSScrapArray(bool enable);
};

void NiCamera::BSTArray_Clear_BSScrapArray(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSScrapArray

// @f4 0x142567060  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Clear

// @f4 0x142567090  bscore/BSTArray.inl:1188
// BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_142567090 {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

struct SmallArray_142567090 {
    void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Clear(bool a_freeMemory);

    SmallArrayAllocator_142567090 ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_142567090::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Clear(bool a_freeMemory)
{
    if (ExtendedBuffer.Data()) {
        if (a_freeMemory) {
            ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}

// @f4 0x142567260  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* pAllocator;
};

void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(pAllocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Deallocate

// @f4 0x142567270  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSScrapArray()
{
}

// @f4 0x142567280  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x142567290  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_DestructItems()
{
}

// @f4 0x1425672a0  bscore/BSTArray.inl:519
struct ValueHolder {
    void* pScrapHeap;  // 00
    void* pBuffer;  // 08

    void* BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_GetFirst();
};

// Returns the held value.
void* ValueHolder::BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_GetFirst()
{
    return pBuffer;
}

// @f4 0x1425672b0  bscore/BSTArray.inl:546
struct Elem16_1425672b0 { char data[16]; };

struct Array_1425672b0
{
    char pad00[8];
    Elem16_1425672b0* pBuffer;
    char pad10[8];
    uint32_t iSize;
};

Elem16_1425672b0* BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_GetLast(Array_1425672b0* self)
{
    return &self->pBuffer[self->iSize - 1];
}

// @f4 0x1425672c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSScrapArray {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1425672c0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSScrapArray(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1425672c0::BSTArray_InitialReserve_BSScrapArray(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSScrapArray

// @f4 0x142567300  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_InitialReserve

// @f4 0x142567340  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_InitialReserve {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayForCByteEntries_142567340(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x80), callback, aiReserveSize, 0xc);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_InitialReserve

// @f4 0x142567380  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Insert {
struct BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator { char pad00[0x8]; void* pBuffer; unsigned int uiAllocSize; };   // the members used here

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
__int64 BSTArrayBase_InsertUninitialized(__int64, __int64, __int64, int, int, int);

__int64 BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Insert(BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator* obj, int aiIndex, BSFastNavmeshVertHandle* aValue)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr;
    unsigned int value2 = obj->uiAllocSize;
    __int64 value3 = reinterpret_cast<__int64>(obj->pBuffer);
    locals.second = reinterpret_cast<__int64>(obj);
    __int64 value4 = (__int64)&locals;
    __int64 value5 = reinterpret_cast<__int64>(obj) + 24;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    __int64 result = BSTArrayBase_InsertUninitialized(value5, value4, value3, value2, (unsigned int)aiIndex, 16);
    if ((unsigned char)result != 0) {
        ptr = ((__int64)(unsigned int)aiIndex << 4) + reinterpret_cast<__int64>(obj->pBuffer);
        if (ptr != 0) {
            *(__int64*)ptr = reinterpret_cast<__int64>(aValue->pNavMesh);
            *(unsigned short*)(ptr + 8) = (unsigned short)(unsigned int)aValue->usVertex;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Insert

// @f4 0x142567400  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BSFastNavmeshVertHandle {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_BSFastNavmeshVertHandle(char* self, uint32_t aiIndex)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x10));
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((self + 0x18), &out1, value2, value1, aiIndex, 0x10);
    return result3;
}
}   // namespace ns_BSTArray_InsertUninitialized_BSFastNavmeshVertHandle

// @f4 0x142567440  bscore/BSTArray.inl:1478
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_MoveItems_BSScrapArray(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rax = self;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = aiCount;
    uint32_t arg_r8 = aiSrcIndex;
    uint32_t arg_rdx = aiDestIndex;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)self + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}

// @f4 0x1425674e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSScrapArray {
// src: modding community (BSTArray of 8-byte elements)
class BSTArray_1425674e0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: reasoned
struct Owner_1425674e0
{
    void BSTArray_RemoveFast_BSScrapArray(uint32_t index, uint32_t count);

    uint64_t           pScrapHeap;
    BSTArray_1425674e0 items; // 0x08
};

// Removes count elements at the index by moving elements from the end into the gap (order not kept).
void Owner_1425674e0::BSTArray_RemoveFast_BSScrapArray(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t size = items.size;
    uint32_t tail = size - aiIndex - aiHowMany;
    uint32_t move = tail < aiHowMany ? tail : aiHowMany;
    items.MoveItems(items.data, aiIndex, size - move, move, 8);
    items.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSScrapArray

// @f4 0x142567540  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_SetAllocSize {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_SetAllocSize

// @f4 0x142567580  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_SetAllocSize {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_142567580 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes an array of 12-byte items with a 0x78-byte inline buffer to `count` items (BSTArrayBase_SetAllocSize).
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_SetAllocSize(Array_142567580* array, uint32_t aiAllocSize)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x78> > functor(array);
    BSTArrayBase_SetAllocSize(array, functor, capacity, aiAllocSize, 0xC);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_SetAllocSize

// @f4 0x1425675c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_VelocityObstacle_672 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_1425675c0 : public BSTSmallArrayHeapAllocator<0x2A0>, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes an array of 0xA8-byte items with a 0x2A0-byte inline buffer to `count` items (BSTArrayBase_SetAllocSize).
void BSTArray_SetAllocSize_BSTSmallArrayHeapAllocator_672(Array_1425675c0* array, uint32_t aiAllocSize)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x2A0> > functor(array);
    BSTArrayBase_SetAllocSize(array, functor, capacity, aiAllocSize, 0xA8);
}
}   // namespace ns_BSTArray_SetAllocSize_VelocityObstacle_672

// @f4 0x142567600  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 168);
}
}   // namespace ns_BSTArray_SetAllocSize_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator

// @f4 0x142567640  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_VelocityObstacle {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_VelocityObstacle(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_VelocityObstacle(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 168);
}
}   // namespace ns_BSTArray_SetAllocSize_VelocityObstacle

// @f4 0x142567680  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_SetSize {
struct NiPoint3;  // NiPoint3

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>
struct NiPoint3ArraySmall120 : BSTSmallArrayHeapAllocator<120>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint3ArraySmall120::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                result = Allocate(aiNewSize, 12  /* sizeof(NiPoint3) */);
            } else {
                result = Reallocate(aiNewSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
            }
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_SetSize

// @f4 0x142b40550  bscore/bscoremath.h:47
namespace ns_init_DEG_15_VelocityObstacle {
extern float DEG_1_VelocityObstacle;
extern float DEG_15_VelocityObstacle;

// Derives one global setting from another at startup.
void init_DEG_15_VelocityObstacle()
{
    DEG_15_VelocityObstacle = DEG_1_VelocityObstacle * 15.0f;
}
}   // namespace ns_init_DEG_15_VelocityObstacle

// @f4 0x142b40570  bscore/bscoremath.h:44
namespace ns_init_DEG_1_VelocityObstacle {
extern float DEG_TO_RAD_VelocityObstacle;
extern float DEG_1_VelocityObstacle;

void init_DEG_1_VelocityObstacle()
{
    DEG_1_VelocityObstacle = DEG_TO_RAD_VelocityObstacle;
}
}   // namespace ns_init_DEG_1_VelocityObstacle

// @f4 0x142b40590  bscore/bscoremath.h:49
extern float DEG_1_VelocityObstacle;
extern float DEG_45_VelocityObstacle;

// Derives one global setting from another at startup.
void init_DEG_45_VelocityObstacle()
{
    DEG_45_VelocityObstacle = DEG_1_VelocityObstacle * 45.0f;
}

// @f4 0x142b405b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VelocityObstacle {
extern float DEG_15_VelocityObstacle;
extern float fMaxAngleToConsiderForwardC_VelocityObstacle;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VelocityObstacle()
{
    fMaxAngleToConsiderForwardC_VelocityObstacle = DEG_15_VelocityObstacle;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VelocityObstacle

// @f4 0x142b405d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_VelocityObstacle {
extern float DEG_1_VelocityObstacle;
extern float fSmallAngleS_VelocityObstacle;

void init_Movement_Constants_fSmallAngleS_VelocityObstacle()
{
    fSmallAngleS_VelocityObstacle = DEG_1_VelocityObstacle;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VelocityObstacle

// @f4 0x142b405f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VelocityObstacle {
extern float DEG_1_VelocityObstacle;
extern float fSmallAngleSpeedS_VelocityObstacle;

void init_Movement_Constants_fSmallAngleSpeedS_VelocityObstacle()
{
    fSmallAngleSpeedS_VelocityObstacle = DEG_1_VelocityObstacle;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VelocityObstacle
