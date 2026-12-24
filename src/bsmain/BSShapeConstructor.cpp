// Functions of bsmain/BSShapeConstructor in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <math.h>
#include <stdint.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141d03be0
namespace ns_BSShapeConstructor_dtor {
// The destructor of BSShapeConstructor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSShapeConstructor {
public:
    virtual ~BSShapeConstructor();
};

BSShapeConstructor::~BSShapeConstructor()
{
}
}   // namespace ns_BSShapeConstructor_dtor

// @f4 0x141d03c00
namespace ns_BSShapeConstructor_CreateTriangleData {
class BSShapeConstructor;

bool BSShapeConstructor_CreateTriangleData(const BSShapeConstructor*)
{
    return false;
}
}   // namespace ns_BSShapeConstructor_CreateTriangleData

// @f4 0x141d04270
namespace ns_BSBoxConstructor_CreateTriangleData {
struct NiPoint3
{
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z)
    {
    }
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z)
    {
    }
    NiPoint3 &operator=(const NiPoint3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};

class ScrapHeap;
template <class T, class Allocator> struct BSTArray : Allocator, BSTArrayBase
{
    T &operator[](unsigned i)
    {
        return static_cast<T *>(this->data)[i];
    }
    void setSize(unsigned count)
    {
        if (size != count && count > this->capacity)
        {
            bool resized;
            if (this->capacity == 0)
                resized = this->Allocate(count, sizeof(T));
            else
                resized = this->Reallocate(count, size, 0, 0, sizeof(T));
            if (!resized)
                return;
        }
        size = count;
    }
};

typedef BSTArray<NiPoint3, BSScrapArrayAllocator> ShapePoints;
typedef BSTArray<unsigned short, BSScrapArrayAllocator> ShapeIndices;

// src: RTTI for BSBoxConstructor.
class BSBoxConstructor
{
  public:
    virtual ~BSBoxConstructor();
    virtual bool CreateTriangleData(ShapePoints &points, void *attributes, ShapeIndices &indices) const;
    NiPoint3 dimensions;
};

bool BSBoxConstructor::CreateTriangleData(ShapePoints &points, void *, ShapeIndices &indices) const
{
    const float x = dimensions.x * 0.5f;
    const float y = dimensions.y * 0.5f;
    const float z = dimensions.z * 0.5f;
    points.setSize(8);
    indices.setSize(36);
    points[0] = NiPoint3(-x, y, z);
    points[1] = NiPoint3(x, y, z);
    points[2] = NiPoint3(x, -y, z);
    points[3] = NiPoint3(-x, -y, z);
    points[4] = NiPoint3(-x, y, -z);
    points[5] = NiPoint3(x, y, -z);
    points[6] = NiPoint3(x, -y, -z);
    points[7] = NiPoint3(-x, -y, -z);

    indices[0] = 0;
    indices[1] = 2;
    indices[2] = 1;
    indices[3] = 0;
    indices[4] = 3;
    indices[5] = 2;

    indices[6] = 0;
    indices[7] = 7;
    indices[8] = 3;
    indices[9] = 0;
    indices[10] = 4;
    indices[11] = 7;

    indices[12] = 1;
    indices[13] = 4;
    indices[14] = 0;
    indices[15] = 1;
    indices[16] = 5;
    indices[17] = 4;

    indices[18] = 2;
    indices[19] = 5;
    indices[20] = 1;
    indices[21] = 2;
    indices[22] = 6;
    indices[23] = 5;

    indices[24] = 3;
    indices[25] = 6;
    indices[26] = 2;
    indices[27] = 3;
    indices[28] = 7;
    indices[29] = 6;

    indices[30] = 4;
    indices[31] = 6;
    indices[32] = 7;
    indices[33] = 4;
    indices[34] = 5;
    indices[35] = 6;
    return true;
}
}   // namespace ns_BSBoxConstructor_CreateTriangleData

// @f4 0x141d04580
namespace ns_BSBoxConstructor_CreateWireData {
struct NiPoint3
{
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z)
    {
    }
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z)
    {
    }
    NiPoint3 &operator=(const NiPoint3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};

class ScrapHeap;
template <class T, class Allocator> struct BSTArray : Allocator, BSTArrayBase
{
    T &operator[](unsigned i)
    {
        return static_cast<T *>(this->data)[i];
    }
    void setSize(unsigned count)
    {
        if (size != count && count > this->capacity)
        {
            bool resized;
            if (this->capacity == 0)
                resized = this->Allocate(count, sizeof(T));
            else
                resized = this->Reallocate(count, size, 0, 0, sizeof(T));
            if (!resized)
                return;
        }
        size = count;
    }
};

typedef BSTArray<NiPoint3, BSScrapArrayAllocator> ShapePoints;
typedef BSTArray<unsigned short, BSScrapArrayAllocator> ShapeIndices;
typedef BSTArray<bool, BSScrapArrayAllocator> ShapeEdges;

// src: RTTI for BSBoxConstructor and BSShapeConstructor.
class BSShapeConstructor
{
  public:
    virtual ~BSShapeConstructor();
};
class BSBoxConstructor : public BSShapeConstructor
{
  public:
    virtual bool CreateTriangleData(ShapePoints &points, void *attributes, ShapeIndices &indices) const;
    virtual bool CreateWireData(ShapePoints &points, void *attributes, ShapeEdges &edges) const;
    NiPoint3 dimensions;
};

bool BSBoxConstructor::CreateWireData(ShapePoints &points, void *, ShapeEdges &edges) const
{
    const float x = dimensions.x * 0.5f;
    const float y = dimensions.y * 0.5f;
    const float z = dimensions.z * 0.5f;
    points.setSize(16);
    edges.setSize(16);

    points[0] = NiPoint3(-x, y, z);
    points[1] = NiPoint3(x, y, z);
    points[2] = NiPoint3(x, -y, z);
    points[3] = NiPoint3(-x, -y, z);
    points[4] = points[0];
    points[5] = NiPoint3(-x, y, -z);
    points[6] = NiPoint3(-x, -y, -z);
    points[7] = NiPoint3(x, -y, -z);
    points[8] = NiPoint3(x, y, -z);
    points[9] = points[5];
    points[10] = points[3];
    points[11] = points[6];
    points[12] = points[1];
    points[13] = points[8];
    points[14] = points[2];
    points[15] = points[7];

    edges[0] = true;
    edges[1] = true;
    edges[2] = true;
    edges[3] = true;
    edges[4] = true;
    edges[5] = true;
    edges[6] = true;
    edges[7] = true;
    edges[8] = true;
    edges[9] = false;
    edges[10] = true;
    edges[11] = false;
    edges[12] = true;
    edges[13] = false;
    edges[14] = true;
    edges[15] = false;
    return true;
}
}   // namespace ns_BSBoxConstructor_CreateWireData

// @f4 0x141d05150
namespace ns_BSSphereConstructor_CreateTriangleData {
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
extern "C" unsigned char BSTArrayBase_SetAllocSize(__int64, __int64, int, int, int);
extern "C" void BSSphereConstructor_CreateVertexArray();

unsigned char BSSphereConstructor_CreateTriangleData(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1007;
    __int64 v1008;
    uint32_t v1022;
    uint32_t v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1031;
    uint32_t v1040;
    __int64 v1041;
    __int64 v1043;
    __int64 v1044;
    uint32_t v1050;
    __int64 v1059;
    __int64 v1060;
    unsigned char v1064;
    __int64 t11;
    v1007 = (__int64)((__int64)(a3));
    v1008 = (__int64)((__int64)(a1));
    BSSphereConstructor_CreateVertexArray();
    v1022 = (uint32_t)(*(int*)((char*)(v1008) + 24));
    v1023 = (uint32_t)(*(int*)((char*)(v1007) + 16));
    v1024 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    v1025 = (__int64)((__int64)&lframe);
    v1026 = (__int64)(v1007 + (__int64)24);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1024);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1007);
    v1031 = (unsigned char)BSTArrayBase_SetAllocSize((__int64)(v1026), (__int64)(v1025), (int)(v1023), (int)(v1022), (int)2);
    v1040 = (uint32_t)((uint32_t)0);
    if ((uint32_t)*(int*)((char*)(v1008) + 24) > v1040) {
        v1041 = (__int64)((__int64)BSTArrayBase_IAllocatorFunctor_vftable);
        do {
            v1043 = (__int64)((__int64)&lframe);
            v1044 = (__int64)(v1007 + (__int64)24);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1024);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1007);
            v1050 = BSTArrayBase_AddUninitialized((__int64)(v1044), (__int64)(v1043), (int)(*(int*)((char*)(v1026) - 8)), (int)2);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1041);
            v1059 = (uint32_t)(v1050);
            v1031 = (__int64)(*(__int64*)((char*)(v1007) + 8));
            t11 = (__int64)(v1059 << (int)1);
            v1060 = (__int64)(v1031 + t11);
            if (v1060 != (__int64)0) {
                *(uint16_t*)((char*)(v1060)) = (uint16_t)((uint16_t)(v1040));
            }
            v1040 = (uint32_t)(v1040 + (uint32_t)1);
        } while (v1040 < (uint32_t)*(int*)((char*)(v1008) + 24));
    }
    v1064 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1064);
}
}   // namespace ns_BSSphereConstructor_CreateTriangleData

// @f4 0x141d07bc0
namespace ns_BSFlatArrowConstructor_CreateTriangleData {
bool BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t, uint32_t);

template<class T>
struct ScratchArray {
    BSScrapArrayAllocator storage;
    BSTArrayBase base;

    void Reserve(uint32_t capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&storage);
        BSTArrayBase_SetAllocSize(&base, &allocator, storage.capacity, capacity, sizeof(T));
    }

    void Append(const T& value) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&storage);
        uint32_t index = base.AddUninitialized(allocator, storage.capacity, sizeof(T));
        new (static_cast<T*>(storage.data) + index) T(value);
    }
};

struct Vertex {
    float x, y, z;
    Vertex(const Vertex& other) : x(other.x), y(other.y), z(other.z) {}
    Vertex(float xPosition, float yPosition, float zPosition)
        : x(xPosition), y(yPosition), z(zPosition) {}
};

struct Arrow {
    void* vtable;
    float height;
    float width;
    float shoulderFraction;
};

bool BSFlatArrowConstructor_CreateTriangleData(Arrow* arrow, ScratchArray<Vertex>* vertices, void*, ScratchArray<uint16_t>* indices) {
    vertices->Reserve(7);
    indices->Reserve(15);
    vertices->Append(Vertex(arrow->width * 0.5f, 0, 0));
    vertices->Append(Vertex(arrow->width * 0.5f, arrow->height * arrow->shoulderFraction, 0));
    vertices->Append(Vertex(arrow->width * 0.75f, arrow->height * arrow->shoulderFraction, 0));
    vertices->Append(Vertex(0, arrow->height, 0));
    vertices->Append(Vertex(arrow->width * -0.75f, arrow->height * arrow->shoulderFraction, 0));
    vertices->Append(Vertex(arrow->width * -0.5f, arrow->height * arrow->shoulderFraction, 0));
    vertices->Append(Vertex(arrow->width * -0.5f, 0, 0));

    indices->Append(1);
    indices->Append(0);
    indices->Append(6);
    indices->Append(1);
    indices->Append(6);
    indices->Append(5);
    indices->Append(1);
    indices->Append(3);
    indices->Append(2);
    indices->Append(1);
    indices->Append(5);
    indices->Append(3);
    indices->Append(5);
    indices->Append(4);
    indices->Append(3);
    return true;
}
}   // namespace ns_BSFlatArrowConstructor_CreateTriangleData

// @f4 0x141d08850
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSRoundedConeSupportFunctor_operator_call {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// Support functor of a rounded cone: fHeight is the cone's height and fAngle its half opening angle.
class BSRoundedConeSupportFunctor
{
public:
    void operator()(NiPoint3& arVertex) const;

    float fHeight;  // 0x0
    float fAngle;   // 0x4
};

// src: PC_PDB_2019 0x141d08850
void BSRoundedConeSupportFunctor::operator()(NiPoint3& arVertex) const
{
    if (arVertex.z > 0.0f)
    {
        // the vertex is above the cone: it moves to the tip of the cap
        arVertex.z = fHeight * 0.5f;
        arVertex.x = 0.0f;
        arVertex.y = 0.0f;
    }
    else if (arVertex.Dot(-NiPoint3::UNIT_Z) > cosf(fAngle))
    {
        // inside the cone: stretch it along the sloping side
        const float fScaledX = fHeight * arVertex.x;
        const float fScaledY = fHeight * arVertex.y;
        arVertex.z = (arVertex.z + 0.5f) * fHeight;
        arVertex.x = fScaledX;
        arVertex.y = fScaledY;
    }
    else
    {
        // outside the cone: slide it onto the rounded rim
        const float fConeAngle = fAngle;
        arVertex.z = 0.0f;
        arVertex.Unitize();
        arVertex *= sinf(fConeAngle) * fHeight;
        arVertex.z = fHeight * 0.5f - cosf(fConeAngle) * fHeight;
    }
}
}   // namespace ns_BSRoundedConeSupportFunctor_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141d089b0
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Add_float_float_float {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	float f0;
	float f4;
	float f8;
};

unsigned int BSTArray_NiPoint3_BSScrapArrayAllocator_Add_float_float_float(Object* apThis, float afArg1, float afArg2, float afArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm48(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm48, v0, 0xc);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f0 = afArg1;
	v1->f4 = afArg2;
	v1->f8 = afArg3;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Add_float_float_float

// @f4 0x141d08a40
namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_Add_bool {
// The allocator a scrap array hands to BSTArrayBase.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    uint32_t m_uiUnused00;  // +0x00
    uint32_t m_uiUnused04;  // +0x04
};

// A byte array allocated from the scrap heap.  src: reasoned name
class ScrapByteArray : public BSScrapArrayAllocator
{
public:
    uint8_t* m_pItems;      // +0x08
    uint32_t m_uiCapacity;  // +0x10
    uint32_t m_uiUnused14;  // +0x14
    BSTArrayBase m_base;    // +0x18
};

// Appends one byte and returns its index, or -1 when the array cannot grow.
// src: reasoned name
uint32_t ScrapByteArray_Add(ScrapByteArray* self, uint8_t aValue)
{
    uint32_t capacity = self->m_uiCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(self);
    uint32_t slot = self->m_base.AddUninitialized(allocator, capacity, sizeof(uint8_t));
    if (slot != 0xFFFFFFFF)
    {
        uint8_t* element = &self->m_pItems[slot];
        if (element)
            *element = aValue;
    }
    return slot;
}
}   // namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_Add_bool

// @f4 0x141d08aa0
namespace ns_AllocateSufficient_unsigned_short_BSScrapArrayAllocator {
struct Ushort;  // ushort
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<ushort, BSScrapArrayAllocator>
struct UshortArrayScrap : BSScrapArrayAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(UshortArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, 2  /* sizeof(ushort) */);
    }
}
}   // namespace ns_AllocateSufficient_unsigned_short_BSScrapArrayAllocator

// @f4 0x141d08ae0
namespace ns_AllocateSufficient_NiPoint3_BSScrapArrayAllocator {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

void AllocateSufficient_NiPoint3_BSScrapArrayAllocator(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((value1 + static_cast<uint32_t>(arg2)) <= value2) {
        return;
    }
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    BSTArrayBase_SetAllocSize((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, (value1 + static_cast<uint32_t>(arg2)), 12);
    return;
}
}   // namespace ns_AllocateSufficient_NiPoint3_BSScrapArrayAllocator

// @f4 0x141d08be0
namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_Add {
// NiColorA
struct NiColorA {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
class ScrapHeap;

// BSTArray<NiColorA, BSScrapArrayAllocator>
struct NiColorAArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const NiColorA& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiColorAArrayScrap::Add(const NiColorA& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiColorA));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiColorA*>(data)[index]) NiColorA(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_Add

// @f4 0x141d08c60
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Add_BSShapeConstructor {
// One element of the array: three 32-bit values, copied one by one.
struct ScrapElement {
    int32_t first;
    int32_t second;
    int32_t third;
};

// The scrap allocator's block: its owner, the element block it grows, and that block's capacity.
// include/ does not model BSScrapArrayAllocator yet.
class BSScrapArrayAllocator {
public:
    void* owner;         // +0x00
    ScrapElement* data;  // +0x08
    uint32_t capacity;   // +0x10
};

// The array itself: allocator first, then the shared element count.
struct ScrapElementArray {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

uint32_t BSTArray_NiPoint3_BSScrapArrayAllocator_Add(ScrapElementArray* self, const ScrapElement* source)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, self->allocator.capacity, sizeof(ScrapElement));
    ScrapElement* entry = self->allocator.data + index;
    if (entry) {
        entry->first = source->first;
        entry->second = source->second;
        entry->third = source->third;
    }
    return index;
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Add_BSShapeConstructor

// @f4 0x141d08cd0
namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_AddUninitialized {
struct NiColorA;  // NiColorA
class ScrapHeap;

// BSTArray<NiColorA, BSScrapArrayAllocator>
struct NiColorAArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiColorAArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(NiColorA) */);
}
}   // namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141d08d40
namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_SetAllocSize {
struct Uchar;  // uchar
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<uchar, BSScrapArrayAllocator>
struct UcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void UcharArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 1  /* sizeof(uchar) */);
}
}   // namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_SetAllocSize

// @f4 0x141d08d80
namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_SetSize {
struct Uchar;  // uchar
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<uchar, BSScrapArrayAllocator>
struct UcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UcharArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 1  /* sizeof(uchar) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 1  /* sizeof(uchar) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_char_BSScrapArrayAllocator_SetSize

// @f4 0x141d08e10
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_SetSize {
struct NiPoint3;  // NiPoint3
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint3ArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 12  /* sizeof(NiPoint3) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_SetSize

// @f4 0x142af5aa0
namespace ns_init_DEG_1_BSShapeConstructor {
extern float DEG_TO_RAD_BSShapeConstructor;
extern float DEG_1_BSShapeConstructor;

void init_DEG_1_BSShapeConstructor()
{
    DEG_1_BSShapeConstructor = DEG_TO_RAD_BSShapeConstructor;
}
}   // namespace ns_init_DEG_1_BSShapeConstructor

// @f4 0x142af5ac0
namespace ns_init_DEG_360_BSShapeConstructor {
extern float DEG_360_BSShapeConstructor;
extern float DEG_1_BSShapeConstructor;

void init_DEG_360_BSShapeConstructor()
{
    DEG_360_BSShapeConstructor = DEG_1_BSShapeConstructor * 3.6e+02f;
}
}   // namespace ns_init_DEG_360_BSShapeConstructor

// @f4 0x142af5ae0
namespace ns_init_DEG_90_BSShapeConstructor {
extern float DEG_1_BSShapeConstructor;
extern float DEG_90_BSShapeConstructor;

void init_DEG_90_BSShapeConstructor()
{
    DEG_90_BSShapeConstructor = DEG_1_BSShapeConstructor * 9e+01f;
}
}   // namespace ns_init_DEG_90_BSShapeConstructor
