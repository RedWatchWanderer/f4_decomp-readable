// Functions of shared/pathfinding/searches/PathingRequestCover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <atomic>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>

// @f4 0x140790d60
namespace ns_PathingRequestCover_ctor {
struct Point3
{
    float x;
    float y;
    float z;
};

extern Point3 NiPoint3_ZERO;

struct RequestFlags
{
    void Set(uint32_t mask) { bits |= mask; }
    void Reset(uint32_t mask) { bits &= ~mask; }

    uint32_t bits;
};

class PathingRequest_ctor_
{
public:
    PathingRequest_ctor_();
    virtual ~PathingRequest_ctor_();

    uint64_t unk08;     // 08
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    uint64_t unk20;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    uint64_t unk40;     // 40
    uint64_t unk48;     // 48
    uint64_t unk50;     // 50
    uint64_t unk58;     // 58
    uint64_t unk60;     // 60
    uint64_t unk68;     // 68
    uint64_t unk70;     // 70
    uint64_t unk78;     // 78
    uint64_t unk80;     // 80
    uint64_t unk88;     // 88
    uint64_t unk90;     // 90
    uint64_t unk98;     // 98
    uint64_t unkA0;     // A0
    uint64_t unkA8;     // A8
    uint64_t unkB0;     // B0
    uint64_t unkB8;     // B8
    float goalRadius;   // C0
    float searchRadius; // C4
    uint64_t unkC8;     // C8
    uint64_t unkD0;     // D0
    RequestFlags flags; // D8
};

// src: RTTI (PathingRequestCover)
class PathingRequestCover : public PathingRequest_ctor_
{
public:
    PathingRequestCover();
    virtual ~PathingRequestCover();

    uint64_t unkE0;         // E0
    uint64_t unkE8;         // E8
    uint64_t unkF0;         // F0
    uint64_t unkF8;         // F8
    uint64_t unk100;        // 100
    uint64_t unk108;        // 108
    uint64_t unk110;        // 110
    uint64_t unk118;        // 118
    uint64_t unk120;        // 120
    uint64_t unk128;        // 128
    uint64_t unk130;        // 130
    uint64_t unk138;        // 138
    uint64_t unk140;        // 140
    uint32_t unk148;        // 148
    float maxDistance;      // 14C
    float minDistance;      // 150
    float maxAngle;         // 154
    uint32_t maxCandidates; // 158
    uint32_t unk15C;        // 15C
    bool unk160;            // 160
    bool unk161;            // 161
    Point3 point164; // 164
    Point3 point170; // 170
};

PathingRequestCover::PathingRequestCover()
{
    flags.Reset(2);
    flags.Set(1);
    goalRadius = 24.0f;
    searchRadius = 128.0f;
    minDistance = 64.0f;
    maxDistance = 1024.0f;
    maxAngle = 180.0f;
    maxCandidates = 50;
    unk15C = 1;
    unk160 = false;
    unk161 = false;
    point164.x = NiPoint3_ZERO.x;
    point164.y = NiPoint3_ZERO.y;
    point164.z = NiPoint3_ZERO.z;
    point170.x = NiPoint3_ZERO.x;
    point170.y = NiPoint3_ZERO.y;
    point170.z = NiPoint3_ZERO.z;
}
}   // namespace ns_PathingRequestCover_ctor

// @f4 0x140790e80
namespace ns_PathingRequestCover_GetType {
extern int icrc_PathingRequestCover;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestCover_GetType()
{
    if (icrc_PathingRequestCover == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestCover, "PathingRequestCover", 0, 0);
    }
    return icrc_PathingRequestCover;
}
}   // namespace ns_PathingRequestCover_GetType

// @f4 0x140790ec0
namespace ns_PathingRequestCover_GetClassType {
extern int icrc_PathingRequestCover;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestCover_GetClassType()
{
    if (icrc_PathingRequestCover == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestCover, "PathingRequestCover", 0, 0);
    }
    return icrc_PathingRequestCover;
}
}   // namespace ns_PathingRequestCover_GetClassType

// @f4 0x140790f00
namespace ns_PathingRequestCover_CopyTo {
// CopyTo: PathingRequestCover, virtual function slot 2. Copies the base pathing request
// into a_other, then the cover-specific settings.

class PathingRequest
{
public:
    virtual void Unk_00();

    void BSPathingRequest_CopyTo(PathingRequest* a_other);

    unsigned char pad008[0x138];
};

class PathingRequestCover : public PathingRequest
{
public:
    void CopyTo(PathingRequestCover* a_other);

    uint32_t value140;
    uint32_t value144;
    uint32_t value148;
    uint32_t value14C;
    uint32_t value150;
    uint32_t value154;
    uint32_t value158;
    uint8_t pad15C;
    uint8_t flag15D;
    uint8_t flag15E;
    uint8_t flag15F;
    uint8_t flag160;
    uint8_t flag161;
    uint8_t pad162[2];
    uint32_t value164;
    uint32_t value168;
    uint32_t value16C;
};

void PathingRequestCover::CopyTo(PathingRequestCover* a_other)
{
    PathingRequest::BSPathingRequest_CopyTo(a_other);
    a_other->value140 = value140;
    a_other->value144 = value144;
    a_other->value148 = value148;
    a_other->value150 = value150;
    a_other->value14C = value14C;
    a_other->value154 = value154;
    a_other->value158 = value158;
    a_other->flag15D = flag15D;
    a_other->flag15E = flag15E;
    a_other->flag15F = flag15F;
    a_other->flag160 = flag160;
    a_other->flag161 = flag161;
    a_other->value164 = value164;
    a_other->value168 = value168;
    a_other->value16C = value16C;
}
}   // namespace ns_PathingRequestCover_CopyTo

// @f4 0x140790fe0
namespace ns_PathingCoverLocation_ctor_TESObjectREFR {
uint64_t BSPathingLocation_ctor(uint64_t);
uint64_t Pathing_GetPathingCell_TESObjectREFR(uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_SetLocationAndCell(uint64_t, uint64_t, uint64_t);
class DispatchInterface_72 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char PathingCoverLocation_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_Pathing;

uint64_t PathingCoverLocation_ctor_TESObjectREFR(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    BSPathingLocation_ctor((arg1 + 8));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(PathingCoverLocation_vftable);
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_Pathing;
    outputValue1 = 0;
    Pathing_GetPathingCell_TESObjectREFR(value3, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_SetLocationAndCell(arg1 + 0x8, arg2 + 0xd0, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = outputValue1;
    if (value7 == 0) {
        return arg1;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface_72*>(value7)->Invoke(1);
    return arg1;
}
}   // namespace ns_PathingCoverLocation_ctor_TESObjectREFR

// @f4 0x140791070
namespace ns_PathingCoverLocation_ctor_TESObjectCELL {
uint64_t BSPathingLocation_ctor(uint64_t);
uint64_t Pathing_GetPathingCell_TESObjectCELL(uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_SetLocationAndCell(uint64_t, uint64_t, uint64_t);
class DispatchInterface_77 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char PathingCoverLocation_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_Pathing;

uint64_t PathingCoverLocation_ctor_TESObjectCELL(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    BSPathingLocation_ctor((arg1 + 8));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(PathingCoverLocation_vftable);
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_Pathing;
    outputValue1 = 0;
    Pathing_GetPathingCell_TESObjectCELL(value3, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_SetLocationAndCell(arg1 + 0x8, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = outputValue1;
    if (value7 == 0) {
        return arg1;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface_77*>(value7)->Invoke(1);
    return arg1;
}
}   // namespace ns_PathingCoverLocation_ctor_TESObjectCELL

// @f4 0x140791110
namespace ns_PathingCoverLocation_ctor_TESWorldSpace {
uint64_t BSPathingLocation_ctor(uint64_t);
uint64_t Pathing_GetPathingCell_NiPoint3_TESWorldSpace(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_SetLocationAndCell(uint64_t, uint64_t, uint64_t);
class DispatchInterface_7a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char PathingCoverLocation_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_Pathing;

uint64_t PathingCoverLocation_ctor_TESWorldSpace(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    BSPathingLocation_ctor((arg1 + 8));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(PathingCoverLocation_vftable);
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_Pathing;
    outputValue1 = 0;
    Pathing_GetPathingCell_NiPoint3_TESWorldSpace(value3, arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_SetLocationAndCell(arg1 + 0x8, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = outputValue1;
    if (value7 == 0) {
        return arg1;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface_7a*>(value7)->Invoke(1);
    return arg1;
}
}   // namespace ns_PathingCoverLocation_ctor_TESWorldSpace

// @f4 0x1407911b0
namespace ns_PathingCoverLocation_ctor_BSNavmeshInfo {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
void BSPathingLocation_ctor_ushort(void* apThis);
extern void* PathingCoverLocation_vftable[];

Object* PathingCoverLocation_ctor_BSNavmeshInfo(Object* apThis)
{
	BSPathingLocation_ctor_ushort(&apThis->k8);
	apThis->pVtable = PathingCoverLocation_vftable;
	return apThis;
}
}   // namespace ns_PathingCoverLocation_ctor_BSNavmeshInfo

// @f4 0x1407911e0
namespace ns_PathingCoverLocation_Read {
// Slot names reasoned from the game copies of Trait<float>, Trait<unsigned char> and Trait<bool>::Read (0x140024da0, 0x140791dd0, 0x140285a80).
class BSPathingStreamRead {
public:
	virtual bool UnknownVirtual00(); // UnknownVirtualXX: slots this function does not use
	virtual bool ReadFloat(float& aValue);
	virtual bool UnknownVirtual10();
	virtual bool UnknownVirtual18();
	virtual bool UnknownVirtual20();
	virtual bool UnknownVirtual28();
	virtual bool UnknownVirtual30();
	virtual bool UnknownVirtual38();
	virtual bool ReadUChar(unsigned char& aValue);
	virtual bool UnknownVirtual48();
	virtual bool ReadBool(bool& aValue);
};

namespace BSPathingStream {
	template <class T> struct Trait;
	template <> struct Trait<float> { static bool Read(BSPathingStreamRead& aStream, float& aValue) { return aStream.ReadFloat(aValue); } };
	template <> struct Trait<unsigned char> { static bool Read(BSPathingStreamRead& aStream, unsigned char& aValue) { return aStream.ReadUChar(aValue); } };
	template <> struct Trait<bool> { static bool Read(BSPathingStreamRead& aStream, bool& aValue) { return aStream.ReadBool(aValue); } };
}

namespace BSPathingStream {
	template <> struct Trait<NiPoint3> { static bool Read(BSPathingStreamRead& aStream, NiPoint3& aValue) { Trait<float>::Read(aStream, aValue.x); Trait<float>::Read(aStream, aValue.y); Trait<float>::Read(aStream, aValue.z); return true; } };
}
class BSPathingLocation {
public:
	// 0x30 bytes; PathingCoverLocation keeps it at +0x08, after its vtable pointer
	unsigned long long uiUnknown00; // meaning unknown
	unsigned long long uiUnknown08; // meaning unknown
	unsigned long long uiUnknown10; // meaning unknown
	unsigned long long uiUnknown18; // meaning unknown
	unsigned long long uiUnknown20; // meaning unknown
	unsigned long long uiUnknown28; // meaning unknown
	void Read(BSPathingStreamRead& aStream);
};

class PathingCoverLocation : public BSPathingLocation {
public:
	NiPoint3 LeftVertex;
	NiPoint3 RightVertex;
	NiPoint3 EdgeDirection;
	unsigned char cCoverHeight;
	bool bStandCover;
	bool bHigherThanCrouch;
	bool bLeftEdgeOpen;
	bool bRightEdgeOpen;
	unsigned char cEdge;
	unsigned char cState;

	virtual void Read(BSPathingStreamRead& aStream);
};

// src: PC_PDB_2019 0x1407911e0
void PathingCoverLocation::Read(BSPathingStreamRead& aStream)
{
	BSPathingLocation::Read(aStream);
	BSPathingStream::Trait<NiPoint3>::Read(aStream, LeftVertex);
	BSPathingStream::Trait<NiPoint3>::Read(aStream, RightVertex);
	BSPathingStream::Trait<NiPoint3>::Read(aStream, EdgeDirection);
	BSPathingStream::Trait<unsigned char>::Read(aStream, cCoverHeight);
	BSPathingStream::Trait<bool>::Read(aStream, bStandCover);
	BSPathingStream::Trait<bool>::Read(aStream, bHigherThanCrouch);
	BSPathingStream::Trait<bool>::Read(aStream, bLeftEdgeOpen);
	BSPathingStream::Trait<bool>::Read(aStream, bRightEdgeOpen);
	BSPathingStream::Trait<unsigned char>::Read(aStream, cEdge);
	BSPathingStream::Trait<unsigned char>::Read(aStream, cState);
}
}   // namespace ns_PathingCoverLocation_Read

// @f4 0x1407912f0
namespace ns_PathingCoverLocation_Write {
struct Object;
class Arg1;

struct Member8_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	float f38;
	float f3c;
	float f40;
	float f44;
	float f48;
	float f4c;
	float f50;
	float f54;
	float f58;
	unsigned char u5c;
	unsigned char u5d;
	unsigned char u5e;
	unsigned char u5f;
	unsigned char u60;
	unsigned char u61;
	unsigned char u62;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned int);
	virtual void V9();
	virtual void V10(unsigned int);
};

void BSPathingLocation_Write(void*);

void PathingCoverLocation_Write(Object* apThis, Arg1* apArg1)
{
	BSPathingLocation_Write(&apThis->k8);
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f3c);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f4c);
	apArg1->V1(apThis->f50);
	apArg1->V1(apThis->f54);
	apArg1->V1(apThis->f58);
	apArg1->V8(apThis->u5c);
	apArg1->V10(apThis->u5d);
	apArg1->V10(apThis->u5e);
	apArg1->V10(apThis->u5f);
	apArg1->V10(apThis->u60);
	apArg1->V8(apThis->u61);
	apArg1->V8(apThis->u62);
}
}   // namespace ns_PathingCoverLocation_Write

// @f4 0x140791400
namespace ns_PathingCoverLocation_SetCoverData {
struct FilterParams
{
    uint8_t unk00[0x5c];
    uint8_t value;
    uint8_t atLeastMin;
    uint8_t aboveMax;
    uint8_t flag5f;
    uint8_t flag60;
    uint8_t flag61;
    uint8_t flag62;
};

void PathingCoverLocation_SetCoverData(FilterParams* params, uint16_t value, uint16_t minValue, uint16_t maxValue,
                   uint8_t flag5f, uint8_t flag60, uint8_t flag61)
{
    params->value = (uint8_t)value;
    params->flag62 = 0;
    params->atLeastMin = value >= minValue;
    params->aboveMax = value > maxValue;
    params->flag5f = flag5f;
    params->flag60 = flag60;
    params->flag61 = flag61;
}
}   // namespace ns_PathingCoverLocation_SetCoverData

// @f4 0x140791440
namespace ns_PathingCoverLocation_operator_assign {
// src: FNV PathingLocation assignment reference; target base adjustment+8 and expanded vector/flag offsets.
struct Header {void* field0;};struct PathingBase{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void BSPathingLocation_operator_assign(const PathingBase*);};
struct Point{float x,y,z;};
struct PathingValue:Header,PathingBase{Point a,b,c;unsigned char f5c,f5d,f5e,f5f,f60,f61,f62;PathingValue& PathingCoverLocation_operator_assign(const PathingValue*);};
PathingValue& PathingValue::PathingCoverLocation_operator_assign(const PathingValue* source){PathingBase::BSPathingLocation_operator_assign(static_cast<const PathingBase*>(source));a=source->a;b=source->b;c=source->c;f5c=source->f5c;f5d=source->f5d;f5e=source->f5e;f5f=source->f5f;f60=source->f60;f61=source->f61;f62=source->f62;return *this;}
}   // namespace ns_PathingCoverLocation_operator_assign

// @f4 0x1407914e0
namespace ns_PathingCoverLocation_IsLeftSideClosest {
struct Point3 {
  float x, y, z;
};

static float DistanceSquared(const Point3 &a, const Point3 &p) {
  float dx = a.x - p.x;
  float dy = a.y - p.y;
  float dz = a.z - p.z;
  return dy * dy + dx * dx + dz * dz;
}

struct Pair {
  char pad[0x38];
  Point3 first;
  Point3 second;
  bool PathingCoverLocation_IsLeftSideClosest(const Point3 *point) const;
};

bool Pair::PathingCoverLocation_IsLeftSideClosest(const Point3 *point) const {
  return DistanceSquared(first, *point) < DistanceSquared(second, *point);
}
}   // namespace ns_PathingCoverLocation_IsLeftSideClosest

// @f4 0x140791570
namespace ns_PathingCoverLocation_GetKey {
extern "C" bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(void* self, void** out, void* out2);

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[0x59];
    uint8_t unk61;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" uint32_t PathingCoverLocation_GetKey(Cls* self)
{
    uint32_t result = 0;
    void* ptr = nullptr;
    uint16_t word = 0;
    if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(self->unk08, &ptr, &word)) {
        uint8_t edi = self->unk61;
        uint32_t ebx = word;
        void** vtbl = *reinterpret_cast<void***>(ptr);
        int32_t eax = reinterpret_cast<uint32_t(*)(void*)>(vtbl[1])(ptr);
        result = ((eax << 16) + ebx * 4) + edi;
    }
    void* rcx = ptr;
    if (rcx != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(rcx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    return result;
}
}   // namespace ns_PathingCoverLocation_GetKey

// @f4 0x1407917b0
namespace ns_PathingRequestCover_lambda_044198ba_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingRequestCover_lambda_044198ba_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_PathingRequestCover_lambda_044198ba_operator_call

// @f4 0x140791830
namespace ns_PathingRequestCover_lambda_e8e31d15_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingRequestCover_lambda_e8e31d15_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_PathingRequestCover_lambda_e8e31d15_operator_call

// @f4 0x1407918c0
namespace ns_PathingRequestCover_lambda_3a803e76_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathingRequestCover_lambda_3a803e76_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PathingRequestCover_lambda_3a803e76_operator_call

// @f4 0x140791910
namespace ns_PathingRequestCover_lambda_3a803e76_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathingRequestCover_lambda_3a803e76_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PathingRequestCover_lambda_3a803e76_helper_func_cdecl

// @f4 0x140791990
namespace ns_PathingRequestCover_lambda_18cf8fa4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PathingRequestCover_lambda_18cf8fa4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PathingRequestCover_lambda_18cf8fa4_operator_call

// @f4 0x1407919b0
namespace ns_PathingRequestCover_lambda_18cf8fa4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PathingRequestCover_lambda_18cf8fa4_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_PathingRequestCover_lambda_18cf8fa4_helper_func_cdecl

// @f4 0x140791a00
namespace ns_AutoRegisterCreator_ctor_PathingRequestCover {
extern const unsigned char AutoRegisterFactory_vftable_PathingRequestCover[]; // AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`vftable'  // src: PDB 1.10.155
extern const unsigned char AutoRegisterCreator_vftable_PathingRequestCover[]; // AutoRegisterCreator<PathingRequestCover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`vftable'  // src: PDB 1.10.155

void* BSTSingletonImplicit_QInstance_BSPathingRequest();                                  // BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit> >::QInstance  // src: PDB 1.10.155
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* table, void* key, void** value); // BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155

// AutoRegisterCreator<PathingRequestCover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator  // src: PDB 1.10.155
void* AutoRegisterCreator_ctor_PathingRequestCover(void* thisPtr, unsigned int* arIdentifier)
{
    *reinterpret_cast<const void**>(thisPtr) = AutoRegisterFactory_vftable_PathingRequestCover;

    void* self = thisPtr;
    void* manager = BSTSingletonImplicit_QInstance_BSPathingRequest();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(reinterpret_cast<char*>(manager) + 8, arIdentifier, &self);

    *reinterpret_cast<const void**>(thisPtr) = AutoRegisterCreator_vftable_PathingRequestCover;
    return thisPtr;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestCover

// @f4 0x140791a50
namespace ns_AutoRegisterFactory_ctor_PathingRequestCover {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestCover;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestCover

// @f4 0x140791aa0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestCover {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestCover;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestCover;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestCover(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestCover;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestCover;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestCover

// @f4 0x140791bc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestCover {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestCover(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestCover

// @f4 0x140791c10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestCover {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestCover(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestCover

// @f4 0x140791c60
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestCover {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestCover(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestCover

// @f4 0x140791cb0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestCover {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingRequestCover, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestCover_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestCover

// @f4 0x140791d00
namespace ns_PathingRequestCover_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestCover_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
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
}   // namespace ns_PathingRequestCover_scalar_deleting_dtor

// @f4 0x140791d60
namespace ns_BSTDerivedCreator_PathingRequestCover_BSPathingRequest_Create {
class MemoryManager;
class PathingRequestCover;
class BSPathingRequest;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestCover* PathingRequestCover_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestCover, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestCover* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestCover* BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x180;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return PathingRequestCover_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestCover_BSPathingRequest_Create

// @f4 0x140791db0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_PathingRequestCover_BSPathingRequest_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_PathingRequestCover_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestCover_BSPathingRequest_Destroy
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140791dd0
namespace ns_BSPathingStream_Trait_unsigned_char_Read {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BSPathingStream_Trait_unsigned_char_Read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace ns_BSPathingStream_Trait_unsigned_char_Read

// @f4 0x140791de0
namespace ns_BSPathingActorAttributes_SetBipedShape {
struct Object;

struct Object
{
	float f0;
	float f4;
	char pad08[0x10];
	unsigned int u18;
};

void BSPathingActorAttributes_SetBipedShape(Object* apThis, float afArg1, float afArg2)
{
	apThis->u18 = apThis->u18 & 0xfffffffd;
	apThis->u18 = apThis->u18 | 1;
	apThis->f0 = afArg1;
	apThis->f4 = afArg2;
}
}   // namespace ns_BSPathingActorAttributes_SetBipedShape

// @f4 0x140791e00
namespace ns_PathingRequestCover_SetCrouchHeight {
void PathingRequestCover_SetCrouchHeight(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x150) = value;
}
}   // namespace ns_PathingRequestCover_SetCrouchHeight

// @f4 0x140791e10
namespace ns_PathingRequestCover_SetDistanceProjectionVector {
// src: REASONED copies the observed fields in order.
void CopyDword0To164And4To168And8To16C(uint32_t* dest, const uint32_t* src) {
    dest[89] = src[0];
    dest[90] = src[1];
    dest[91] = src[2];
}
}   // namespace ns_PathingRequestCover_SetDistanceProjectionVector

// @f4 0x140791e30
namespace ns_PathingRequestCover_SetFindBehindTarget {
struct Obj {
    char m_pad[0x15e];
    unsigned char m_value;
};

void PathingRequestCover_SetFindBehindTarget(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_PathingRequestCover_SetFindBehindTarget

// @f4 0x140791e40
namespace ns_PathingRequestCover_SetFindBothSides {
struct Obj {
    char m_pad[0x15d];
    unsigned char m_value;
};

void PathingRequestCover_SetFindBothSides(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_PathingRequestCover_SetFindBothSides

// @f4 0x140791e50
namespace ns_PathingRequestCover_SetHideCover {
struct Obj {
    char m_pad[0x161];
    unsigned char m_value;
};

void PathingRequestCover_SetHideCover(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_PathingRequestCover_SetHideCover

// @f4 0x140791e60
namespace ns_PathingRequestCover_SetMaxCoverDistance {
void PathingRequestCover_SetMaxCoverDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x14c) = value;
}
}   // namespace ns_PathingRequestCover_SetMaxCoverDistance

// @f4 0x140791e70
namespace ns_PathingRequestCover_SetMaxHeightChange {
void PathingRequestCover_SetMaxHeightChange(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x154) = value;
}
}   // namespace ns_PathingRequestCover_SetMaxHeightChange

// @f4 0x140791e80
namespace ns_PathingRequestCover_SetMaxResults {
struct Obj {
    char m_pad[0x158];
    int m_value;
};

void PathingRequestCover_SetMaxResults(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_PathingRequestCover_SetMaxResults

// @f4 0x140791e90
namespace ns_PathingRequestCover_SetSortDistanceFromTarget {
struct Obj {
    char m_pad[0x160];
    unsigned char m_value;
};

void PathingRequestCover_SetSortDistanceFromTarget(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_PathingRequestCover_SetSortDistanceFromTarget

// @f4 0x140791ea0
namespace ns_PathingRequestCover_SetSortFarthestFirst {
struct Obj {
    char m_pad[0x15f];
    unsigned char m_value;
};

void PathingRequestCover_SetSortFarthestFirst(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_PathingRequestCover_SetSortFarthestFirst

// @f4 0x140791eb0
namespace ns_PathingRequestCover_SetThreat {
// src: REASONED copies the observed fields in order.
void CopyDword0To140And4To144And8To148(uint32_t* dest, const uint32_t* src) {
    dest[80] = src[0];
    dest[81] = src[1];
    dest[82] = src[2];
}
}   // namespace ns_PathingRequestCover_SetThreat

// @f4 0x140791ed0
namespace ns_BSPathingStream_Trait_unsigned_char_Write {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BSPathingStream_Trait_unsigned_char_Write(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace ns_BSPathingStream_Trait_unsigned_char_Write

// @f4 0x142a65fe0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingRequestCover {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingRequestCover();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingRequestCover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingRequestCover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingRequestCover

// @f4 0x142a65ff0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathingRequestCover {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathingRequestCover();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathingRequestCover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathingRequestCover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathingRequestCover

// @f4 0x142a66000
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PathingRequestCover {
extern unsigned char EmptyIdentifierSC_PathingRequestCover[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PathingRequestCover()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PathingRequestCover, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PathingRequestCover

// @f4 0x142a66010
namespace ns_init_autoRegisterPathingRequestCover {
extern int icrc_PathingRequestCover;
extern unsigned char autoRegisterPathingRequestCover[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestCover(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestCover();

void init_autoRegisterPathingRequestCover()
{
    if (icrc_PathingRequestCover == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestCover, "PathingRequestCover", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestCover(autoRegisterPathingRequestCover, icrc_PathingRequestCover);
    atexit_atonexit(atexit_autoRegisterPathingRequestCover);
}
}   // namespace ns_init_autoRegisterPathingRequestCover

// @f4 0x142a66060
namespace ns_init_bhkConvert_fBS2HkScaleSC_PathingRequestCover {
extern float fHk2BSScaleSC_PathingRequestCover;
extern float fBS2HkScaleSC_PathingRequestCover;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PathingRequestCover()
{
    fBS2HkScaleSC_PathingRequestCover = 1.0f / fHk2BSScaleSC_PathingRequestCover;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PathingRequestCover

// @f4 0x142a66080
namespace ns_init_bhkConvert_vBS2HkScaleSC_PathingRequestCover {
extern float fBS2HkScaleSC_PathingRequestCover;
extern float vBS2HkScaleSC_PathingRequestCover;
extern float vBS2HkScaleSC_m128_f32_1_PathingRequestCover;
extern float vBS2HkScaleSC_m128_f32_2_PathingRequestCover;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PathingRequestCover()
{
    vBS2HkScaleSC_PathingRequestCover = fBS2HkScaleSC_PathingRequestCover;
    vBS2HkScaleSC_m128_f32_1_PathingRequestCover = fBS2HkScaleSC_PathingRequestCover;
    vBS2HkScaleSC_m128_f32_2_PathingRequestCover = fBS2HkScaleSC_PathingRequestCover;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PathingRequestCover

// @f4 0x142a660b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_PathingRequestCover {
extern float fHk2BSScaleSC_PathingRequestCover;
extern float vHk2BSScaleSC_PathingRequestCover;
extern float vHk2BSScaleSC_m128_f32_1_PathingRequestCover;
extern float vHk2BSScaleSC_m128_f32_2_PathingRequestCover;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PathingRequestCover()
{
    vHk2BSScaleSC_PathingRequestCover = fHk2BSScaleSC_PathingRequestCover;
    vHk2BSScaleSC_m128_f32_1_PathingRequestCover = fHk2BSScaleSC_PathingRequestCover;
    vHk2BSScaleSC_m128_f32_2_PathingRequestCover = fHk2BSScaleSC_PathingRequestCover;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PathingRequestCover

// @f4 0x142bbe370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingRequestCover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingRequestCover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingRequestCover

// @f4 0x142bbe380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathingRequestCover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathingRequestCover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PathingRequestCover

// @f4 0x142bbe390
namespace ns_atexit_autoRegisterPathingRequestCover {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestCover;

void atexit_autoRegisterPathingRequestCover()
{
    autoRegisterPathingRequestCover = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestCover
