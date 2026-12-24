// Functions of bspathfinding/VelocityObstacle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x142563220
namespace ns_VelocityObstacle_MovingSphere_Write {
class DispatchInterface142563220_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_36 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_78 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t VelocityObstacle_MovingSphere_Write(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1);
    reinterpret_cast<DispatchInterface142563220_1a*>(arg2)->Invoke(value1);
    const float value5 = *reinterpret_cast<const float*>(arg1 + 0x4);
    reinterpret_cast<DispatchInterface142563220_28*>(arg2)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface142563220_36*>(arg2)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(arg1 + 0xc);
    reinterpret_cast<DispatchInterface142563220_44*>(arg2)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface142563220_52*>(arg2)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(arg1 + 0x14);
    reinterpret_cast<DispatchInterface142563220_60*>(arg2)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(arg1 + 0x18);
    return reinterpret_cast<DispatchInterface142563220_78*>(arg2)->Invoke(value20);
}
}   // namespace ns_VelocityObstacle_MovingSphere_Write

// @f4 0x1425632b0
namespace ns_VelocityObstacle_MovingSphere_Read {
class DispatchInterface1425632b0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_5a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_71 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t VelocityObstacle_MovingSphere_Read(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface1425632b0_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface1425632b0_26*>(arg2)->Invoke(arg1 + 0x4);
    reinterpret_cast<DispatchInterface1425632b0_33*>(arg2)->Invoke(arg1 + 0x8);
    reinterpret_cast<DispatchInterface1425632b0_40*>(arg2)->Invoke(arg1 + 0xc);
    reinterpret_cast<DispatchInterface1425632b0_4d*>(arg2)->Invoke(arg1 + 0x10);
    reinterpret_cast<DispatchInterface1425632b0_5a*>(arg2)->Invoke(arg1 + 0x14);
    return reinterpret_cast<DispatchInterface1425632b0_71*>(arg2)->Invoke(arg1 + 0x18);
}
}   // namespace ns_VelocityObstacle_MovingSphere_Read

// @f4 0x142563330
namespace ns_VelocityObstacle_Polygon_ctor_void {
struct Member98
{
	char data[0x8];
};

struct Object
{
	volatile unsigned int u0;
	volatile unsigned int u4;
	volatile unsigned int u8;
	volatile unsigned int uc;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned int u18;
	char pad1c[0x7c];
	Member98 k98;
};
void BSTArrayBase_ctor(void* apThis);

Object* VelocityObstacle_Polygon_ctor_void(Object* apThis)
{
	apThis->u0 = 0x7f7fffff;
	apThis->u4 = 0x7f7fffff;
	apThis->u8 = 0x7f7fffff;
	apThis->uc = 0xff7fffff;
	apThis->u10 = 0xff7fffff;
	apThis->u14 = 0xff7fffff;
	apThis->u18 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k98);
	return apThis;
}
}   // namespace ns_VelocityObstacle_Polygon_ctor_void

// @f4 0x142563390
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

// @f4 0x1425633e0
namespace ns_VelocityObstacle_Polygon_ctor_VelocityObstacle_Polygon {
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120(void* target, const void* source);

// Copies the record: its six 32-bit values, then the part at +0x18 with BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120; returns the target.
uint32_t* VelocityObstacle_Polygon_ctor_VelocityObstacle_Polygon(uint32_t* target, const uint32_t* source)
{
    target[0] = source[0];
    target[1] = source[1];
    target[2] = source[2];
    target[3] = source[3];
    target[4] = source[4];
    target[5] = source[5];
    BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120(target + 6, source + 6);
    return target;
}
}   // namespace ns_VelocityObstacle_Polygon_ctor_VelocityObstacle_Polygon

// @f4 0x142563430
namespace ns_VelocityObstacle_Polygon_operator_assign {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	Member18_Arg1 k18;
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	Member18_Object k18;
};

void BSTArray_CopyTo_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120(void*, void*, Arg1*);

Object* VelocityObstacle_Polygon_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	BSTArray_CopyTo_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120(&apArg1->k18, &apThis->k18, apArg1);
	return apThis;
}
}   // namespace ns_VelocityObstacle_Polygon_operator_assign

// @f4 0x142563640
namespace ns_VelocityObstacle_Polygon_CheckRay_NiPoint3_NiPoint3 {
void VelocityObstacle_Polygon_CheckRay_VelocityObstacle(void* object, void* first, void* second, bool flag, void* scratch);

// Calls VelocityObstacle_Polygon_CheckRay_VelocityObstacle with the flag set and a scratch buffer on the stack.
void VelocityObstacle_Polygon_CheckRay_NiPoint3_NiPoint3(void* object, void* first, void* second)
{
    char scratch[0x20];
    VelocityObstacle_Polygon_CheckRay_VelocityObstacle(object, first, second, true, scratch);
}
}   // namespace ns_VelocityObstacle_Polygon_CheckRay_NiPoint3_NiPoint3

// @f4 0x1425638f0
namespace ns_VelocityObstacle_Polygon_Write {
struct Object_1425638f0 {
    float x;
    float y;
    float z;
};

struct Shape_1425638f0 {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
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
    uint32_t count;
};

class Stream_1425638f0 {
public:
    virtual void unk00();
    virtual void unk08(float value);
    virtual void unk02();
    virtual void unk03();
    virtual void unk20(uint32_t value);
};

void VelocityObstacle_Polygon_Write(Shape_1425638f0* shape, Stream_1425638f0* stream)
{
    stream->unk08(shape->f00);
    stream->unk08(shape->f04);
    stream->unk08(shape->f08);
    stream->unk08(shape->f0c);
    stream->unk08(shape->f10);
    stream->unk08(shape->f14);
    stream->unk20(shape->count);

    for (uint32_t i = 0; i < shape->count; ++i) {
        Object_1425638f0* points = shape->inlinePoints;
        if ((shape->flags & 0x80000000) == 0)
            points = shape->points;
        stream->unk08(points[i].x);
        stream->unk08(points[i].y);
        stream->unk08(points[i].z);
    }
}
}   // namespace ns_VelocityObstacle_Polygon_Write

// @f4 0x1425639f0
namespace ns_VelocityObstacle_Polygon_Read {
class BSPathingStreamRead {
public:
	virtual void Reserved0();
	virtual void ReadValue(void* apValue);
	virtual void Reserved2();
	virtual void Reserved3();
	virtual void ReadCount(unsigned int& auiCount);
};

struct NiPoint3ArraySmall120 {
	unsigned int capacityAndFlag;
	union {
		NiPoint3* heapData;
		NiPoint3 inlineData[10];
	};
	bool SetSize(unsigned int auiSize);
	NiPoint3* Data() { return (capacityAndFlag & 0x80000000) ? inlineData : heapData; }
};

namespace VelocityObstacle {
struct Polygon {
	NiPoint3 BoundsMin;
	NiPoint3 BoundsMax;
	NiPoint3ArraySmall120 Vertices;
	void Read(BSPathingStreamRead& arStream);
};
}

static void ReadPoint(BSPathingStreamRead& s, NiPoint3* p)
{
	s.ReadValue(&p->x);
	s.ReadValue(&p->y);
	s.ReadValue(&p->z);
}

// src: PC_PDB_2019 0x1425639f0
void VelocityObstacle::Polygon::Read(BSPathingStreamRead& arStream)
{
	ReadPoint(arStream, &BoundsMin);
	ReadPoint(arStream, &BoundsMax);
	unsigned int uinumVerts = 0;
	arStream.ReadCount(uinumVerts);
	Vertices.SetSize(uinumVerts);
	for (unsigned int i = 0; i < uinumVerts; ++i) {
		ReadPoint(arStream, &Vertices.Data()[i]);
	}
}
}   // namespace ns_VelocityObstacle_Polygon_Read

// @f4 0x142563af0
namespace ns_VelocityObstacle_Polygon_CreateDebugGeometry {
class NiColorA
{
public:
	float r;
	float g;
	float b;
	float a;
};

class BSGeometryConstructor
{
public:
	void AddLine(const NiPoint3& akStart, const NiPoint3& akEnd, const NiColorA& akColor);
};

// An array that keeps up to uiInlineCount elements inside the object before falling back to the heap.
template <class T, uint32_t uiInlineCount>
class BSTSmallArray
{
public:
	const T& operator[](uint32_t auiIndex) const
	{
		return (bUsingInternalBuffer ? kInternalBuffer : pHeapBuffer)[auiIndex];
	}

	uint32_t uiAllocSize : 31;
	uint32_t bUsingInternalBuffer : 1;
	uint32_t uiPadding;
	union
	{
		T* pHeapBuffer;
		T kInternalBuffer[uiInlineCount];
	};
	uint32_t uiSize;
};

namespace VelocityObstacle
{
class Polygon
{
public:
	void CreateDebugGeometry(BSGeometryConstructor& arConstructor, const NiColorA& arColor) const;

	NiPoint3 BoundsMin;
	NiPoint3 BoundsMax;
	BSTSmallArray<NiPoint3, 10> Vertices;
};
}

// src: PC_PDB_2019 0x142563af0
void VelocityObstacle::Polygon::CreateDebugGeometry(BSGeometryConstructor& arConstructor, const NiColorA& arColor) const
{
	for (uint32_t uiIndex = 0; uiIndex < Vertices.uiSize - 1; ++uiIndex)
	{
		arConstructor.AddLine(Vertices[uiIndex], Vertices[uiIndex + 1], arColor);
	}
}
}   // namespace ns_VelocityObstacle_Polygon_CreateDebugGeometry

// @f4 0x142563ba0
namespace ns_VelocityObstacle_ObstacleMovingSphere_ctor {
// Returns its argument unchanged.
void* VelocityObstacle_ObstacleMovingSphere_ctor(void* object)
{
    return object;
}
}   // namespace ns_VelocityObstacle_ObstacleMovingSphere_ctor

// @f4 0x142563bb0
namespace ns_VelocityObstacle_ObstacleMovingSphere_dtor {
// Does nothing (an empty override or callback).
void VelocityObstacle_ObstacleMovingSphere_dtor()
{
}
}   // namespace ns_VelocityObstacle_ObstacleMovingSphere_dtor

// @f4 0x142563d30
namespace ns_VelocityObstacle_ObstacleMovingSphere_CreateDebugGeometry {
struct Object;
struct Localm18;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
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

void VelocityObstacle_ObstacleMovingSphere_CreateDebugGeometry(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm18 kLocalm18;
	BSGeometryConstructor_AddCircle(auiArg1, apThis->fc, apThis, auiArg2, NiMatrix3_IDENTITY);
	float v0 = apThis->f14 + apThis->f4;
	kLocalm18.f0 = apThis->f10 + apThis->f0;
	float v1 = apThis->f18;
	kLocalm18.f4 = v0;
	float v2 = v1 + apThis->f8;
	float v3 = apThis->fc;
	kLocalm18.f8 = v2;
	BSGeometryConstructor_AddCircle(auiArg1, v3, &kLocalm18, auiArg2, NiMatrix3_IDENTITY);
}
}   // namespace ns_VelocityObstacle_ObstacleMovingSphere_CreateDebugGeometry

// @f4 0x142563e20
namespace ns_VelocityObstacle_ObstaclePolygon_ctor_void {
struct Member98
{
	char data[0x8];
};

struct Object
{
	volatile unsigned int u0;
	volatile unsigned int u4;
	volatile unsigned int u8;
	volatile unsigned int uc;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned int u18;
	char pad1c[0x7c];
	Member98 k98;
	volatile unsigned int ua0;
};
void BSTArrayBase_ctor(void* apThis);

Object* VelocityObstacle_ObstaclePolygon_ctor_void(Object* apThis)
{
	apThis->u0 = 0x7f7fffff;
	apThis->u4 = 0x7f7fffff;
	apThis->u8 = 0x7f7fffff;
	apThis->uc = 0xff7fffff;
	apThis->u10 = 0xff7fffff;
	apThis->u14 = 0xff7fffff;
	apThis->u18 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k98);
	apThis->ua0 = 1;
	return apThis;
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_ctor_void

// @f4 0x142563e80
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

// @f4 0x142563ed0
namespace ns_VelocityObstacle_ObstaclePolygon_CheckVelocity {
extern const float real_3c23d70b;

namespace VelocityObstacle {

class Polygon {
public:
  struct CheckRayResult {
    float fFirstIntersection;
    float fLastIntersection;
    unsigned int uiFirstEdge;
    unsigned int uiLastEdge;
    bool bStartInside;
    bool bEndInside;
    CheckRayResult() : bStartInside(true), bEndInside(false) {}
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
  if (!(arVector.x * arVector.x + arVector.y * arVector.y >= real_3c23d70b)) {
    switch (eType) {
    case 0:
      if (IsPointInside(arActorPos)) {
        arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
        bResult = false;
      }
      break;
    case 1:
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
    arfRetFirstIntersection = result.fFirstIntersection;
    arfRetLastIntersection = result.fLastIntersection;
    switch (eType) {
    case 0:
      if (uiHit) {
        if (uiHit & 1) {
          arfRetLastIntersection = arfRetFirstIntersection;
          arfRetFirstIntersection = 0.0f;
        }
        bResult = false;
      }
      break;
    case 1:
      if (uiHit) {
        if (result.bStartInside) {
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

// @f4 0x142564060
namespace ns_VelocityObstacle_ObstaclePolygon_ClosePolygon {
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
}   // namespace ns_VelocityObstacle_ObstaclePolygon_ClosePolygon

// @f4 0x1425640c0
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

struct Segment;

// What a test answers: its lowest bit says whether it hit.
struct TestFlags {
    uint8_t hit : 1;
    uint8_t unk : 7;
};

TestFlags VelocityObstacle_Polygon_CheckRay_VelocityObstacle(Segment* segment, TestSubject* subject, const NiPoint3* target, bool flag,
                        TestResult* result);

// A segment between two points that can be tested against a subject.
struct Segment {
    bool VelocityObstacle_ObstaclePolygon_IsPointInside(TestSubject* subject);

    NiPoint3 start;
    NiPoint3 end;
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
    int32_t state;
};

// Tests the subject against the point as far beyond the end as the start is before it.  Only done in state 0;
// answers whether the test set its lowest flag.
bool Segment::VelocityObstacle_ObstaclePolygon_IsPointInside(TestSubject* subject)
{
    if (state == 0) {
        NiPoint3 target = end;
        target += end;
        target -= start;
        TestResult result;
        return VelocityObstacle_Polygon_CheckRay_VelocityObstacle(this, subject, &target, true, &result).hit;
    }
    return false;
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_IsPointInside

// @f4 0x142564140
namespace ns_VelocityObstacle_ObstaclePolygon_Write {
void VelocityObstacle_Polygon_Write(void* object, void* target);

struct Target {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Apply(uint32_t value);
};

// Runs VelocityObstacle_Polygon_Write for the object and the target, then hands the object's 32-bit value at +0xA0 to the target's
// fifth virtual function.
void VelocityObstacle_ObstaclePolygon_Write(char* object, Target* target)
{
    VelocityObstacle_Polygon_Write(object, target);
    target->Apply(*reinterpret_cast<uint32_t*>(object + 0xA0));
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_Write

// @f4 0x142564180
namespace ns_VelocityObstacle_ObstaclePolygon_Read {
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Read(uint32_t* value);
};

void VelocityObstacle_Polygon_Read(void* object, Stream* stream);

// Reads the object's common part (VelocityObstacle_Polygon_Read), then its 32-bit value at +0xA0 from the stream.
void VelocityObstacle_ObstaclePolygon_Read(char* object, Stream* stream)
{
    VelocityObstacle_Polygon_Read(object, stream);
    uint32_t value;
    stream->Read(&value);
    *reinterpret_cast<uint32_t*>(object + 0xA0) = value;
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_Read

// @f4 0x1425641c0
namespace ns_VelocityObstacle_ObstaclePolygon_Invariant {
// Does nothing (an empty override or callback).
void VelocityObstacle_ObstaclePolygon_Invariant()
{
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_Invariant

// @f4 0x1425641d0
namespace ns_VelocityObstacle_Utilities_RaySphereIntersection {
struct Arg1;
struct Object;
struct Localm18;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Object
{
	float f0;
	float f4;
	float f8;
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
};

void BSNavmeshMath_RaySphereIntersection(float, void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void VelocityObstacle_Utilities_RaySphereIntersection(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	Localm18 kLocalm18;
	float v0 = apArg1->f4 - apThis->f4;
	kLocalm18.f0 = apArg1->f0 - apThis->f0;
	float v1 = apArg1->f8;
	kLocalm18.f4 = v0;
	float v2 = v1 - apThis->f8;
	kLocalm18.f8 = v2;
	BSNavmeshMath_RaySphereIntersection(v2, &kLocalm18, auiArg2, auiArg3, auiArg4, auiArg5);
}
}   // namespace ns_VelocityObstacle_Utilities_RaySphereIntersection

// @f4 0x142564230
namespace ns_VelocityObstacle_Utilities_RayMovingSphereIntersection {
struct Vec3
{
    float x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
};

struct Shape
{
    char pad00[0xc];
    float radius;               // 0x0c
    Vec3 center;      // 0x10
};

void* BSNavmeshMath_RaySphereIntersection(Vec3* origin, Vec3* offset, Shape* shape, float radius, void* e, void* f);

void* VelocityObstacle_Utilities_RayMovingSphereIntersection(Vec3* origin, Vec3* point, Shape* shape, void* e, void* f)
{
    Vec3 offset = *point - shape->center - *origin;
    return BSNavmeshMath_RaySphereIntersection(origin, &offset, shape, shape->radius, e, f);
}
}   // namespace ns_VelocityObstacle_Utilities_RayMovingSphereIntersection

// @f4 0x142564310
namespace ns_VelocityObstacle_Utilities_BuildVOForMovingSphere_VelocityObstacle_2 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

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
}   // namespace ns_VelocityObstacle_Utilities_BuildVOForMovingSphere_VelocityObstacle_2

// @f4 0x1425643a0
namespace ns_VelocityObstacle_Utilities_BuildVOsFromNavmeshEdges {
void VelocityObstacle_Utilities_DoBuildVOsFromNavmeshEdges();

void VelocityObstacle_Utilities_BuildVOsFromNavmeshEdges(void)
{
    VelocityObstacle_Utilities_DoBuildVOsFromNavmeshEdges();
    return;
}
}   // namespace ns_VelocityObstacle_Utilities_BuildVOsFromNavmeshEdges

// @f4 0x142564d10
namespace ns_BSTObjectArena_Add_BSNavmesh {
extern "C" void* BSTObjectArena_Reserve_Pathfind(void* self);

struct BSTObjectArena_Add_BSSubIndexTriShape_Struct {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct BSTObjectArena_Add_BSSubIndexTriShape_Ref {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_BSNavmesh(BSTObjectArena_Add_BSSubIndexTriShape_Struct* self, void* value)
{
    void** slot = reinterpret_cast<void**>(BSTObjectArena_Reserve_Pathfind(self));
    if (slot != nullptr) {
        *slot = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<BSTObjectArena_Add_BSSubIndexTriShape_Ref*>(value)->refCount);
        }
    }
    return self->unk38 - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSNavmesh

// @f4 0x142564ec0
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ConstructItems_NiPoint3 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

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
    NiPoint3* next = static_cast<NiPoint3*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ConstructItems_NiPoint3

// @f4 0x142565f50
namespace ns_BSPathingStreamRead_ReadEnum_VelocityObstacle_ObstaclePolygon_VO_TYPE {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_VelocityObstacle_ObstaclePolygon_VO_TYPE(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_VelocityObstacle_ObstaclePolygon_VO_TYPE

// @f4 0x142565f80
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
BSScrapArrayBSFastNavmeshVertHandlePtrScrapArray* BSScrapArrayBSFastNavmeshVertHandlePtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSScrapArrayBSFastNavmeshVertHandle*));
    return this;
}
}   // namespace ns_BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_ctor

// @f4 0x142565ff0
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
BSFastNavmeshVertHandleScrapArray* BSFastNavmeshVertHandleScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSFastNavmeshVertHandle) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshVertHandle_ctor

// @f4 0x142566060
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
BSScrapArrayBSFastNavmeshVertHandlePtrScrapBSTArray* BSScrapArrayBSFastNavmeshVertHandlePtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSScrapArrayBSFastNavmeshVertHandle*));
    return this;
}
}   // namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_ctor

// @f4 0x1425660d0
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
BSFastNavmeshVertHandleScrapBSTArray* BSFastNavmeshVertHandleScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSFastNavmeshVertHandle) */);
    return this;
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_ctor

// @f4 0x142566140
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A point in 3D.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& aCopy) : x(aCopy.x), y(aCopy.y), z(aCopy.z) {}

    float x;
    float y;
    float z;
};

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
    Unknown_Array* BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120(const Unknown_Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[120];
    };
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x142566140
Unknown_Array* Unknown_Array::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120(const Unknown_Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (const NiPoint3* it = aCopy.begin(), *last = aCopy.end(); it != last; ++it) {
        Add(*it);
    }
    return this;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120

// @f4 0x142566280
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_void {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

void* BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_void(void* self) {
    *(int32_t*)self = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x80);
    return self;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_void

// @f4 0x1425662e0
namespace ns_BSTSmallArray_NiPoint3_10_ctor_BSTSmallArray_NiPoint3_10 {
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120(void* apThis);

void* BSTSmallArray_NiPoint3_10_ctor_BSTSmallArray_NiPoint3_10(void* apThis)
{
	BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_ctor_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120(apThis);
	return apThis;
}
}   // namespace ns_BSTSmallArray_NiPoint3_10_ctor_BSTSmallArray_NiPoint3_10

// @f4 0x142566300
namespace ns_BSTSmallArray_NiPoint3_10_ctor_void {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

void* BSTSmallArray_NiPoint3_10_ctor_void(void* self) {
    *(int32_t*)self = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x80);
    return self;
}
}   // namespace ns_BSTSmallArray_NiPoint3_10_ctor_void

// @f4 0x1425663e0
namespace ns_BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_dtor {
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

    void BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSScrapArray_BSFastNavmeshVertHandle_dtor

// @f4 0x142566410
namespace ns_BSScrapArray_BSFastNavmeshVertHandle_dtor {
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

    void BSScrapArray_BSFastNavmeshVertHandle_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSFastNavmeshVertHandle_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSFastNavmeshVertHandle_dtor

// @f4 0x142566440
namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor

// @f4 0x142566470
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_dtor

// @f4 0x1425664a0
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_dtor {
// BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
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

struct SmallArray {
    void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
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
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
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

struct SmallArray {
    void BSTSmallArray_NiPoint3_10_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray::BSTSmallArray_NiPoint3_10_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_NiPoint3_10_dtor

// @f4 0x142566550
namespace ns_BSScrapArray_BSFastNavmeshVertHandle_operator_new {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSScrapArray_BSFastNavmeshVertHandle_operator_new(void* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate_u_int64_u_int64(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshVertHandle_operator_new

// @f4 0x142566b10
namespace ns_BSScrapArray_BSFastNavmeshVertHandle_scalar_deleting_dtor {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    uint8_t unk10[8];
    uint32_t count18;
};

extern "C" Cls* BSScrapArray_BSFastNavmeshVertHandle_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    if (self->ptr08 != nullptr) {
        BSScrapArrayAllocator_Deallocate(self);
        self->count18 = 0;
    }
    BSTArrayBase_dtor(&self->count18);
    if (flags & 1) {
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 8),
                      reinterpret_cast<uint8_t*>(self) - 8);
    }
    return self;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshVertHandle_scalar_deleting_dtor

// @f4 0x142566b60
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_VelocityObstacle {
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

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_VelocityObstacle(TriggerEnterEventSink* sink, uint32_t flags)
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
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_VelocityObstacle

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

// @f4 0x142566c10
namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BSScrapArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add

// @f4 0x142566c70
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned short u8;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
};

unsigned int BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u8 = (unsigned short)apArg1->u8;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Add

// @f4 0x142566ce0
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uSize, uint32_t uElemSize);

struct AllocatorFunctor {
    void* m_o0;
    void* m_o8;
};

struct Elem12 {
    uint32_t m_o0;
    uint32_t m_o4;
    uint32_t m_o8;
};

uint32_t BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Add(void* pThis, const Elem12* pSrc) {
    uint32_t uSize = *(uint32_t*)pThis & 0x7FFFFFFF;
    AllocatorFunctor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
    functor.m_o8 = pThis;

    uint32_t uIdx = BSTArrayBase_AddUninitialized((char*)pThis + 0x80, &functor, uSize, 0xC);
    if (uIdx != 0xFFFFFFFF) {
        void* pData = (*(uint32_t*)pThis & 0x80000000) ? (void*)((char*)pThis + 8) : *(void**)((char*)pThis + 8);
        Elem12* pElem = (Elem12*)((char*)pData + (uint64_t)uIdx * 0xC);
        if (pElem) {
            pElem->m_o0 = pSrc->m_o0;
            pElem->m_o4 = pSrc->m_o4;
            pElem->m_o8 = pSrc->m_o8;
        }
    }
    return uIdx;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Add

// @f4 0x142566d70
namespace ns_BSTArray_Add_VelocityObstacle {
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
    void BSTArray_ConstructDefaultItems_MovementPlannerAgentNavmeshBounds(uint32_t first, uint32_t count);
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t ObstaclePolygonArraySmall672::Add()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672> > allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, 0xA8  /* sizeof(VelocityObstacle::ObstaclePolygon) */);
    if (index != (uint32_t)-1) {
        BSTArray_ConstructDefaultItems_MovementPlannerAgentNavmeshBounds(index, 1);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_VelocityObstacle

// @f4 0x142566de0
namespace ns_BSTArray_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator_Add {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArray_ConstructDefaultItems_VelocityObstacle(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultScrapEntryOfSizeA8(uint8_t* fields) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x10);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xa8);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems_VelocityObstacle(fields, index, 1);
    }
    return index;
}
}   // namespace ns_BSTArray_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator_Add

// @f4 0x142566e40
namespace ns_BSTArray_VelocityObstacle_ObstaclePolygon_BSTArrayHeapAllocator_Add {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern void BSTArray_ConstructDefaultItems_VelocityObstacle_2(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultHeapEntryOfSizeA8(uint8_t* fields) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xa8);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems_VelocityObstacle_2(fields, index, 1);
    }
    return index;
}
}   // namespace ns_BSTArray_VelocityObstacle_ObstaclePolygon_BSTArrayHeapAllocator_Add

// @f4 0x142566ea0
namespace ns_BSTArray_AddUninitialized_VelocityObstacle {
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
}   // namespace ns_BSTArray_AddUninitialized_VelocityObstacle

// @f4 0x142566ee0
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

// @f4 0x142566f20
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

// @f4 0x142566f60
namespace ns_BSTArray_AddUninitialized_VelocityObstacle_2 {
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
}   // namespace ns_BSTArray_AddUninitialized_VelocityObstacle_2

// @f4 0x142566fa0
namespace ns_BSTArray_AddUninitialized_VelocityObstacle_3 {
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
}   // namespace ns_BSTArray_AddUninitialized_VelocityObstacle_3

// @f4 0x142566fe0
namespace ns_BSTArray_AddUninitialized_VelocityObstacle_4 {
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
}   // namespace ns_BSTArray_AddUninitialized_VelocityObstacle_4

// @f4 0x142567020
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 672); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Allocate

// @f4 0x142567030
namespace ns_BSTArray_Clear_VelocityObstacle {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_VelocityObstacle(bool enable);
};

void NiCamera::BSTArray_Clear_VelocityObstacle(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_VelocityObstacle

// @f4 0x142567060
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

void NiCamera::BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Clear

// @f4 0x142567090
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Clear {
// BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_142567090 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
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

    SmallArrayAllocator_142567090 allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_142567090::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_Clear

// @f4 0x142567260
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_672_Deallocate

// @f4 0x142567270
namespace ns_BSTArray_DestructItems_VelocityObstacle {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_VelocityObstacle()
{
}
}   // namespace ns_BSTArray_DestructItems_VelocityObstacle

// @f4 0x142567280
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_DestructItems

// @f4 0x142567290
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_DestructItems()
{
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_DestructItems

// @f4 0x1425672a0
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_GetFirst {
struct ValueHolder {
    void* unk00;  // 00
    void* value;  // 08

    void* BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_GetFirst();
};

// Returns the held value.
void* ValueHolder::BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_GetFirst()
{
    return value;
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_GetFirst

// @f4 0x1425672b0
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_GetLast {
struct Elem16_1425672b0 { char data[16]; };

struct Array_1425672b0
{
    char pad00[8];
    Elem16_1425672b0* items;
    char pad10[8];
    uint32_t count;
};

Elem16_1425672b0* BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_GetLast(Array_1425672b0* self)
{
    return &self->items[self->count - 1];
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_GetLast

// @f4 0x1425672c0
namespace ns_BSTArray_InitialReserve_VelocityObstacle {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1425672c0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_VelocityObstacle(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1425672c0::BSTArray_InitialReserve_VelocityObstacle(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_VelocityObstacle

// @f4 0x142567300
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_InitialReserve

// @f4 0x142567340
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_InitialReserve {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayForCByteEntries_142567340(uint8_t* fields, uint32_t count) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x80), callback, count, 0xc);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_InitialReserve

// @f4 0x142567380
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Insert {
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
__int64 BSTArrayBase_InsertUninitialized(__int64, __int64, __int64, int, int, int);

__int64 BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Insert(__int64 obj, int value, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr;
    unsigned int value2 = *(int*)((char*)obj + 0x10);
    __int64 value3 = *(__int64*)((char*)obj + 8);
    locals.second = obj;
    __int64 value4 = (__int64)&locals;
    __int64 value5 = obj + 24;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    __int64 result = BSTArrayBase_InsertUninitialized(value5, value4, value3, value2, (unsigned int)value, 16);
    if ((unsigned char)result != 0) {
        ptr = ((__int64)(unsigned int)value << 4) + *(__int64*)((char*)obj + 8);
        if (ptr != 0) {
            *(__int64*)ptr = *(__int64*)obj2;
            *(unsigned short*)((char*)ptr + 8) = (unsigned short)(unsigned int)*(unsigned short*)((char*)obj2 + 8);
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_Insert

// @f4 0x142567400
namespace ns_BSTArray_InsertUninitialized_VelocityObstacle {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_VelocityObstacle(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace ns_BSTArray_InsertUninitialized_VelocityObstacle

// @f4 0x142567440
namespace ns_BSTArray_MoveItems_VelocityObstacle {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_MoveItems_VelocityObstacle(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace ns_BSTArray_MoveItems_VelocityObstacle

// @f4 0x1425674e0
namespace ns_BSTArray_RemoveFast_VelocityObstacle {
// src: modding community (BSTArray of 8-byte elements)
class BSTArray_1425674e0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: reasoned
struct Owner_1425674e0
{
    void BSTArray_RemoveFast_VelocityObstacle(uint32_t index, uint32_t count);

    uint64_t           unk00;
    BSTArray_1425674e0 items; // 0x08
};

// Removes count elements at the index by moving elements from the end into the gap (order not kept).
void Owner_1425674e0::BSTArray_RemoveFast_VelocityObstacle(uint32_t index, uint32_t count)
{
    uint32_t size = items.size;
    uint32_t tail = size - index - count;
    uint32_t move = tail < count ? tail : count;
    items.MoveItems(items.data, index, size - move, move, 8);
    items.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_VelocityObstacle

// @f4 0x142567540
namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_SetAllocSize {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace ns_BSTArray_BSFastNavmeshVertHandle_BSScrapArrayAllocator_SetAllocSize

// @f4 0x142567580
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
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_SetAllocSize(Array_142567580* array, uint32_t count)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x78> > functor(array);
    BSTArrayBase_SetAllocSize(array, functor, capacity, count, 0xC);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_SetAllocSize

// @f4 0x1425675c0
namespace ns_BSTArray_SetAllocSize_VelocityObstacle {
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
void BSTArray_SetAllocSize_VelocityObstacle(Array_1425675c0* array, uint32_t count)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x2A0> > functor(array);
    BSTArrayBase_SetAllocSize(array, functor, capacity, count, 0xA8);
}
}   // namespace ns_BSTArray_SetAllocSize_VelocityObstacle

// @f4 0x142567600
namespace ns_BSTArray_SetAllocSize_VelocityObstacle_2 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_VelocityObstacle_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_VelocityObstacle_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 168);
}
}   // namespace ns_BSTArray_SetAllocSize_VelocityObstacle_2

// @f4 0x142567640
namespace ns_BSTArray_SetAllocSize_VelocityObstacle_3 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_VelocityObstacle_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_VelocityObstacle_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 168);
}
}   // namespace ns_BSTArray_SetAllocSize_VelocityObstacle_3

// @f4 0x142567680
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
bool NiPoint3ArraySmall120::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 12  /* sizeof(NiPoint3) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_120_SetSize

// @f4 0x142b40550
namespace ns_init_DEG_15_VelocityObstacle {
extern float DEG_1_VelocityObstacle;
extern float DEG_15_VelocityObstacle;

// Derives one global setting from another at startup.
void init_DEG_15_VelocityObstacle()
{
    DEG_15_VelocityObstacle = DEG_1_VelocityObstacle * 15.0f;
}
}   // namespace ns_init_DEG_15_VelocityObstacle

// @f4 0x142b40570
namespace ns_init_DEG_1_VelocityObstacle {
extern float DEG_TO_RAD_VelocityObstacle;
extern float DEG_1_VelocityObstacle;

void init_DEG_1_VelocityObstacle()
{
    DEG_1_VelocityObstacle = DEG_TO_RAD_VelocityObstacle;
}
}   // namespace ns_init_DEG_1_VelocityObstacle

// @f4 0x142b40590
namespace ns_init_DEG_45_VelocityObstacle {
extern float DEG_1_VelocityObstacle;
extern float DEG_45_VelocityObstacle;

// Derives one global setting from another at startup.
void init_DEG_45_VelocityObstacle()
{
    DEG_45_VelocityObstacle = DEG_1_VelocityObstacle * 45.0f;
}
}   // namespace ns_init_DEG_45_VelocityObstacle

// @f4 0x142b405b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VelocityObstacle {
extern float DEG_15_VelocityObstacle;
extern float fMaxAngleToConsiderForwardC_VelocityObstacle;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VelocityObstacle()
{
    fMaxAngleToConsiderForwardC_VelocityObstacle = DEG_15_VelocityObstacle;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VelocityObstacle

// @f4 0x142b405d0
namespace ns_init_Movement_Constants_fSmallAngleS_VelocityObstacle {
extern float DEG_1_VelocityObstacle;
extern float fSmallAngleS_VelocityObstacle;

void init_Movement_Constants_fSmallAngleS_VelocityObstacle()
{
    fSmallAngleS_VelocityObstacle = DEG_1_VelocityObstacle;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VelocityObstacle

// @f4 0x142b405f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VelocityObstacle {
extern float DEG_1_VelocityObstacle;
extern float fSmallAngleSpeedS_VelocityObstacle;

void init_Movement_Constants_fSmallAngleSpeedS_VelocityObstacle()
{
    fSmallAngleSpeedS_VelocityObstacle = DEG_1_VelocityObstacle;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VelocityObstacle
