// Functions of bsmain/BSMultiBoundOBB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "NiPoint3A.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x141cac9c0
namespace ns_BSMultiBoundOBB_CreateClone {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSMultiBoundOBB_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundAABB_ctor_void(Result1*);
void BSMultiBoundOBB_CopyMembers(unsigned __int64, Result1*, unsigned __int64);

Result1* BSMultiBoundOBB_CreateClone(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x70, 0x10, true));
	Result1* v0;
	if (r1)
	{
	BSMultiBoundAABB_ctor_void(r1);
	r1->pVtable = BSMultiBoundOBB_vftable;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	BSMultiBoundOBB_CopyMembers(auiArg0, v0, auiArg1);
	return v0;
}
}   // namespace ns_BSMultiBoundOBB_CreateClone

// @f4 0x141caca50
namespace ns_BSMultiBoundOBB_CopyMembers {
struct WeightedVector {
    uint32_t mode;
    float x;
    float y;
    float z;
};

struct ShapeBase {
    uint8_t unk00[0x40];
};

struct WeightedShape : ShapeBase {
    WeightedVector first;
    WeightedVector second;
    WeightedVector third;
};

inline void CopyVector(WeightedVector* destination, const WeightedVector* source) {
    uint32_t mode = source->mode;
    float x = source->x;
    float y = source->y;
    float z = source->z;
    destination->mode = mode;
    destination->x = x;
    destination->y = y;
    destination->z = z;
}

void BSMultiBoundAABB_CopyMembers(const WeightedShape* source, WeightedShape* destination);

// Copies the shape into destination: the base part first, then the three weighted vectors.
void BSMultiBoundOBB_CopyMembers(const WeightedShape* source, WeightedShape* destination) {
    BSMultiBoundAABB_CopyMembers(source, destination);
    uint32_t mode = source->first.mode;
    float z = source->first.z;
    float y = source->first.y;
    float x = source->first.x;
    destination->first.mode = mode;
    destination->first.x = x;
    destination->first.y = y;
    destination->first.z = z;
    CopyVector(&destination->second, &source->second);
    CopyVector(&destination->third, &source->third);
}
}   // namespace ns_BSMultiBoundOBB_CopyMembers

// @f4 0x141cacaf0
namespace ns_BSMultiBoundOBB_LoadBinary {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void BSMultiBoundOBB_LoadBinary(Arg* arg);
};

void BSMultiBoundAABB_LoadBinary(Owner* owner, Arg* arg);
void NiMatrix3_LoadBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::BSMultiBoundOBB_LoadBinary(Arg* arg)
{
    BSMultiBoundAABB_LoadBinary(this, arg);
    NiMatrix3_LoadBinary(&member, arg);
}
}   // namespace ns_BSMultiBoundOBB_LoadBinary

// @f4 0x141cacb30
namespace ns_BSMultiBoundOBB_LinkObject {
void BSMultiBoundAABB_LinkObject();

void BSMultiBoundOBB_LinkObject(void)
{
    BSMultiBoundAABB_LinkObject();
    return;
}
}   // namespace ns_BSMultiBoundOBB_LinkObject

// @f4 0x141cacb40
namespace ns_BSMultiBoundOBB_RegisterStreamables {
unsigned char BSMultiBoundAABB_RegisterStreamables();

bool BSMultiBoundOBB_RegisterStreamables()
{
    unsigned char result = BSMultiBoundAABB_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_BSMultiBoundOBB_RegisterStreamables

// @f4 0x141cacb60
namespace ns_BSMultiBoundOBB_SaveBinary {
// Writes an oriented multi-bound: its axis-aligned data, then its rotation.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiMatrix3.h (three rows of four floats).
class NiMatrix3
{
public:
    void NiMatrix3_SaveBinary(NiStream& stream);   // writes the matrix

    float entry[3][4];
};

// src: RTTI (BSMultiBoundAABB)
class BSMultiBoundAABB
{
public:
    void BSMultiBoundAABB_SaveBinary(NiStream& stream);   // BSMultiBoundAABB::SaveBinary, the base class's own

    unsigned char unknown000[0x40];
};

// src: RTTI (BSMultiBoundOBB); the field as the NIF format names it (NifTools nif.xml).
class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    void BSMultiBoundOBB_SaveBinary(NiStream& stream);

    NiMatrix3 rotation;
};

void BSMultiBoundOBB::BSMultiBoundOBB_SaveBinary(NiStream& stream)
{
    BSMultiBoundAABB::BSMultiBoundAABB_SaveBinary(stream);
    rotation.NiMatrix3_SaveBinary(stream);
}
}   // namespace ns_BSMultiBoundOBB_SaveBinary

// @f4 0x141cacba0
namespace ns_BSMultiBoundOBB_IsEqual {
// Compares this oriented multi-bound box with another object: equal as boxes (the base class's test) and with equal
// rotations (NiMatrix3_operator_eq).
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiMatrix3.h (three rows of four floats)
class NiMatrix3
{
public:
    bool NiMatrix3_operator_eq(const NiMatrix3& other) const;   // whether the two matrices are equal

    float entry[3][4];
};

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();
};

// src: RTTI (BSMultiBoundAABB; NiObject's line first)
class BSMultiBoundAABB : public NiObject
{
public:
    bool BSMultiBoundAABB_IsEqual(NiObject* object);   // BSMultiBoundAABB::IsEqual (src: CommonLibF4 NiObject.h, slot 1F)

    unsigned char unknown008[0x38];
};

// src: RTTI (BSMultiBoundOBB; BSMultiBoundAABB first); the field as the NIF format names it (NifTools nif.xml)
class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    bool IsEqual(NiObject* object);   // src: CommonLibF4 NiObject.h (NiObject slot 1F; vtable from the f4decomp symbol map)

    NiMatrix3 rotation;   // 40
};

bool BSMultiBoundOBB::IsEqual(NiObject* object)
{
    bool equal = BSMultiBoundAABB_IsEqual(object);
    if (equal)
        equal = rotation.NiMatrix3_operator_eq(static_cast<BSMultiBoundOBB*>(object)->rotation);
    return equal;
}
}   // namespace ns_BSMultiBoundOBB_IsEqual

// @f4 0x141cacbe0
namespace ns_BSMultiBoundOBB_CreateObject {
struct MemoryManager;
struct OrientedMultiBound {
    const void* const* dispatch;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const BSMultiBoundOBB_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void BSMultiBoundAABB_ctor_void(OrientedMultiBound* bound);

OrientedMultiBound* BSMultiBoundOBB_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    auto* bound = static_cast<OrientedMultiBound*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 16, true));
    if (bound) {
        BSMultiBoundAABB_ctor_void(bound);
        bound->dispatch = BSMultiBoundOBB_vftable;
        return bound;
    }
    return nullptr;
}
}   // namespace ns_BSMultiBoundOBB_CreateObject

// @f4 0x141cacc50
namespace ns_BSMultiBoundOBB_ctor_void {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSMultiBoundAABB_ctor_void(ConstructedObject* object);

extern const char BSMultiBoundOBB_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSMultiBoundOBB_ctor_void(ConstructedObject* object)
{
    BSMultiBoundAABB_ctor_void(object);
    object->vtable = &BSMultiBoundOBB_vftable;
    return object;
}
}   // namespace ns_BSMultiBoundOBB_ctor_void

// @f4 0x141cacc80
namespace ns_BSMultiBoundOBB_QType {
class BSMultiBoundOBB;

unsigned int BSMultiBoundOBB_QType(const BSMultiBoundOBB*)
{
    return 0x2u;
}
}   // namespace ns_BSMultiBoundOBB_QType

// @f4 0x141cacc90
namespace ns_BSMultiBoundOBB_GetVertices {
struct BoxCorner {
  float x, y, z;
  BoxCorner &operator*=(float factor) {
    x *= factor;
    y *= factor;
    z *= factor;
    return *this;
  }
  BoxCorner(const BoxCorner &p) : x(p.x), y(p.y), z(p.z) {}
  void operator+=(const BoxCorner &p) {
    x += p.x;
    y += p.y;
    z += p.z;
  }
  void operator-=(const BoxCorner &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
  }
  BoxCorner(float xValue, float yValue, float zValue)
      : x(xValue), y(yValue), z(zValue) {}
  BoxCorner &operator=(const BoxCorner &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct BoxVector {
  BoxCorner value;
  float w;
};
struct BSMultiBoundOBB {
  unsigned char baseObject[0x20];
  BoxVector center;
  BoxVector halfExtents;
  BoxVector axes[3];
};

// src: reasoned from the eight corners and RTTI-identified BSMultiBoundOBB
// callers
void GetOrientedBoxCorners(const BSMultiBoundOBB &box, BoxCorner *corners) {
  BoxCorner xAxis =
      BoxCorner(box.axes[0].value.x, box.axes[0].value.y, box.axes[0].value.z);
  xAxis *= box.halfExtents.value.x;
  BoxCorner yAxis =
      BoxCorner(box.axes[1].value.x, box.axes[1].value.y, box.axes[1].value.z);
  yAxis *= box.halfExtents.value.y;
  BoxCorner zAxis =
      BoxCorner(box.axes[2].value.x, box.axes[2].value.y, box.axes[2].value.z);
  zAxis *= box.halfExtents.value.z;
  BoxCorner positive = box.center.value;
  positive += xAxis;
  BoxCorner negative = box.center.value;
  negative -= xAxis;
  BoxCorner sum = zAxis;
  sum += yAxis;
  BoxCorner difference = yAxis;
  difference -= zAxis;
  corners[0] = positive;
  corners[0] += sum;
  corners[1] = positive;
  corners[1] += difference;
  corners[2] = positive;
  corners[2] -= difference;
  corners[3] = positive;
  corners[3] -= sum;
  corners[4] = negative;
  corners[4] += sum;
  corners[5] = negative;
  corners[5] += difference;
  corners[6] = negative;
  corners[6] -= difference;
  corners[7] = negative;
  corners[7] -= sum;
}
}   // namespace ns_BSMultiBoundOBB_GetVertices
