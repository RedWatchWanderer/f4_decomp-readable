// Functions of Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x141f94670
namespace ns_hknpTyremarkPoint_ctor_hknpTyremarksInfo {
// src: PC_PDB_2019 0x141f94670
//
// hknpTyremarkPoint::hknpTyremarkPoint: a tyremark point starts at the origin on
// both sides.

class hkVector4f
{
public:
	__m128 m_quad;   // +0
};

class hknpTyremarkPoint
{
public:
	hknpTyremarkPoint();

	hkVector4f m_pointLeft;    // +0
	hkVector4f m_pointRight;   // +16
};

hknpTyremarkPoint::hknpTyremarkPoint()
{
	m_pointLeft.m_quad = _mm_setzero_ps();
	m_pointRight.m_quad = _mm_setzero_ps();
}
}   // namespace ns_hknpTyremarkPoint_ctor_hknpTyremarksInfo

// @f4 0x141f94690
namespace ns_hknpTyremarkPoint_getTyremarkStrength {
// Pathing movement parameter block (RTTI: MovementParameters).
class MovementParameters {
public:
    virtual float hknpTyremarkPoint_getTyremarkStrength();

    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    float unk1C;
};

// Read-only accessor for the float stored at +0x1c.
float MovementParameters::hknpTyremarkPoint_getTyremarkStrength() {
    return unk1C;
}
}   // namespace ns_hknpTyremarkPoint_getTyremarkStrength

// @f4 0x141f946a0
namespace ns_hknpTyremarksWheel_ctor_hknpTyremarksInfo {
// hknpTyremarksWheel: refcounted tyre-mark container.  src: PC_PDB_2019 0x141f946a0
struct Wheel {
    void* volatile vptr;             // +0x00
    volatile uint32_t refCount;      // +0x08
    volatile uint64_t positions;     // +0x10
    volatile uint64_t points;        // +0x18
    volatile uint32_t size;          // +0x20
    volatile uint32_t capacity;      // +0x24
};

extern unsigned char hknpTyremarksWheel_vftable[];

// src: PC_PDB_2019 0x141f946a0
Wheel* hknpTyremarksWheel_ctor_hknpTyremarksInfo(Wheel* self)
{
    self->refCount = 0xffff0001;
    self->vptr = hknpTyremarksWheel_vftable;
    self->capacity = 0x80000000;
    self->points = 0;
    self->positions = 0;
    self->size = 0;
    return self;
}
}   // namespace ns_hknpTyremarksWheel_ctor_hknpTyremarksInfo

// @f4 0x141f946d0
namespace ns_hknpTyremarksWheel_setNumPoints {
class hkMemoryAllocator;

struct hknpTyremarkPoint
{
    __m128 data0;
    __m128 data1;
};

struct hkTyremarkPointArray
{
    hknpTyremarkPoint* data;
    int size;
    int capacityAndFlags;
};

class hknpTyremarksWheel : public hkReferencedObject
{
public:
    void setNumPoints(int num_points);  // src: PC_PDB_2019 0x141f946d0

    int m_currentPosition;
    int m_numPoints;
    hkTyremarkPointArray m_tyremarkPoints;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hknpTyremarkPoint_ctor_hknpTyremarksInfo(hknpTyremarkPoint* point);
extern "C" void hkArrayUtil_reserveMore(void* alloc, void* array, int elementSize);

void hknpTyremarksWheel::setNumPoints(int num_points)
{
    m_numPoints = num_points;
    m_currentPosition = 0;
    if (num_points <= 0)
        return;

    hkTyremarkPointArray* arr = &m_tyremarkPoints;
    int index = 0;
    do
    {
        hknpTyremarkPoint tyrePoint;
        hknpTyremarkPoint_ctor_hknpTyremarksInfo(&tyrePoint);

        if (arr->size == (arr->capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, arr, sizeof(hknpTyremarkPoint));

        hknpTyremarkPoint* dest = arr->data + arr->size;
        if (dest != nullptr)
        {
            __m128 v0 = tyrePoint.data0;
            __m128 v1 = tyrePoint.data1;
            _mm_store_ps(reinterpret_cast<float*>(dest), v0);
            _mm_store_ps(reinterpret_cast<float*>(dest) + 4, v1);
        }

        ++arr->size;
        ++index;
    } while (index < m_numPoints);
}
}   // namespace ns_hknpTyremarksWheel_setNumPoints

// @f4 0x141f94760
namespace ns_hknpTyremarksWheel_addTyremarkPoint {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpTyremarkPoint
{
    __m128 unknown000;
    __m128 unknown010;
};

struct hknpTyremarksWheel
{
    uint8_t unknown000[0x10];
    int32_t currentEntry;
    int32_t numEntries;
    hknpTyremarkPoint* entries;
};

void hknpTyremarksWheel_addTyremarkPoint(hknpTyremarksWheel* object, hknpTyremarkPoint& point)
{
    int32_t count = object->numEntries;
    int32_t index = object->currentEntry;
    hknpTyremarkPoint* entries = object->entries;
    __m128 zero = _mm_setzero_ps();
    int32_t slot = ((count - 1) + index) % count;
    hknpTyremarkPoint& previous = entries[slot];

    __m128 pointValue = _mm_shuffle_ps(point.unknown010, point.unknown010, 0xff);
    if (_mm_ucomieq_ss(pointValue, zero))
    {
        __m128 previousValue = _mm_shuffle_ps(previous.unknown010, previous.unknown010, 0xff);
        if (_mm_ucomieq_ss(previousValue, zero))
            return;
    }

    hknpTyremarkPoint& destination = entries[index];
    destination.unknown000 = point.unknown000;
    destination.unknown010 = point.unknown010;
    object->currentEntry = (object->currentEntry + 1) % object->numEntries;
}
}   // namespace ns_hknpTyremarksWheel_addTyremarkPoint

// @f4 0x141f947d0
namespace ns_hknpTyremarksWheel_getTyremarkPoint {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpTyremarkPoint
{
    uint8_t unknown000[0x20];
};

struct hknpTyremarksWheel
{
    uint8_t unknown000[0x10];
    int32_t m_currentPosition;
    int32_t m_numPoints;
    hknpTyremarkPoint* m_tyremarkPoints;
};

const hknpTyremarkPoint& hknpTyremarksWheel_getTyremarkPoint(const hknpTyremarksWheel* wheel, int point)
{
    int32_t index = (wheel->m_currentPosition + point) % wheel->m_numPoints;
    return wheel->m_tyremarkPoints[index];
}
}   // namespace ns_hknpTyremarksWheel_getTyremarkPoint

// @f4 0x141f94cb0
namespace ns_hknpTyremarksInfo_getWheelTyremarksStrips {
struct hkVector4f { __m128 m_quad; void operator=(const hkVector4f& v) { m_quad = v.m_quad; } };
class hknpVehicleInstance;

struct hknpTyremarkPoint
{
    hkVector4f m_pointLeft;
    hkVector4f m_pointRight;
};

class hknpTyremarksWheel
{
public:
    const hknpTyremarkPoint& getTyremarkPoint(int i) const;
    char pad00[0x14];
    int m_numPoints;
};

class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    char pad08[8];
};

class hknpTyremarksInfo : public hkReferencedObject
{
public:
    virtual void getWheelTyremarksStrips(const hknpVehicleInstance* vehicle, int wheel, hkVector4f* strips_out) const;
    float m_minTyremarkEnergy;
    float m_maxTyremarkEnergy;
    hknpTyremarksWheel** m_tyremarksWheel;
};

// src: PC_PDB_2019 0x141f94cb0
void hknpTyremarksInfo::getWheelTyremarksStrips(const hknpVehicleInstance* vehicle, int wheel, hkVector4f* strips_out) const
{
    const hknpTyremarksWheel* tyremarksWheel = m_tyremarksWheel[wheel];
    int numPoints = tyremarksWheel->m_numPoints;
    for (int i = 0; i < numPoints; i++)
    {
        const hknpTyremarkPoint& point = tyremarksWheel->getTyremarkPoint(i);
        strips_out[2 * i] = point.m_pointLeft;
        strips_out[2 * i + 1] = point.m_pointRight;
    }
}
}   // namespace ns_hknpTyremarksInfo_getWheelTyremarksStrips

// @f4 0x141f94e10
namespace ns_hknpTyremarksWheel_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpTyremarksWheel_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hknpTyremarksWheel_operator_new

// @f4 0x141f94ec0
namespace ns_hkArrayBase_hknpTyremarkPoint_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase {};
struct hkArrayUtil : hkArrayUtilBase {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_hknpTyremarkPoint_pushBack(EntryArray* array, hkMemoryAllocator& allocator, const Entry* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_hknpTyremarkPoint_pushBack

// @f4 0x141f94f20
namespace ns_hkArrayBase_hknpTyremarksWheel_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpTyremarksWheel_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpTyremarksWheel_reserve

// @f4 0x141f94f70
namespace ns_hkArrayBase_hknpTyremarksWheel_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f94f70
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpTyremarksWheel_setSize

// @f4 0x141f94fd0
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpVehicleInstance_getChassisMotion {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};

struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};

class hknpMotion { public:
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hknpMotionId {unsigned value;};
class hknpThreadSafetyCheck {public:void acquireReadAccess();void releaseReadAccess();};
struct ReadAccess { hknpThreadSafetyCheck& check; ReadAccess(hknpThreadSafetyCheck& c):check(c){check.acquireReadAccess();} ~ReadAccess(){check.releaseReadAccess();} };
struct hknpBody { unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; hknpMotionId motionId; unsigned field6c; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; };
class hknpWorld { public:  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; hknpBody* bodies;  unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; hknpMotion* motions; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; unsigned __int64 field1a0; unsigned __int64 field1a8; unsigned __int64 field1b0; unsigned __int64 field1b8; unsigned __int64 field1c0; unsigned __int64 field1c8; unsigned __int64 field1d0; unsigned __int64 field1d8; unsigned __int64 field1e0; unsigned __int64 field1e8; unsigned __int64 field1f0; unsigned __int64 field1f8; unsigned __int64 field200; unsigned __int64 field208; unsigned __int64 field210; unsigned __int64 field218; unsigned __int64 field220; unsigned __int64 field228; unsigned __int64 field230; unsigned __int64 field238; unsigned __int64 field240; unsigned __int64 field248; unsigned __int64 field250; unsigned __int64 field258; unsigned __int64 field260; unsigned __int64 field268; unsigned __int64 field270; unsigned __int64 field278; unsigned __int64 field280; unsigned __int64 field288; unsigned __int64 field290; unsigned __int64 field298; unsigned __int64 field2a0; unsigned __int64 field2a8; unsigned __int64 field2b0; unsigned __int64 field2b8; unsigned __int64 field2c0; unsigned __int64 field2c8; unsigned __int64 field2d0; unsigned __int64 field2d8; unsigned __int64 field2e0; unsigned __int64 field2e8; unsigned __int64 field2f0; unsigned __int64 field2f8; unsigned __int64 field300; unsigned __int64 field308; unsigned __int64 field310; unsigned __int64 field318; unsigned __int64 field320; unsigned __int64 field328; unsigned __int64 field330; unsigned __int64 field338; unsigned __int64 field340; unsigned __int64 field348; unsigned __int64 field350; unsigned __int64 field358; unsigned __int64 field360; unsigned __int64 field368; unsigned __int64 field370; unsigned __int64 field378; unsigned __int64 field380; unsigned __int64 field388; unsigned __int64 field390; unsigned __int64 field398; unsigned __int64 field3a0; unsigned __int64 field3a8; unsigned __int64 field3b0; unsigned __int64 field3b8; unsigned __int64 field3c0; unsigned __int64 field3c8; unsigned __int64 field3d0; unsigned __int64 field3d8; unsigned __int64 field3e0; unsigned __int64 field3e8; unsigned __int64 field3f0; unsigned __int64 field3f8; unsigned __int64 field400; unsigned __int64 field408; unsigned __int64 field410; unsigned __int64 field418; unsigned __int64 field420; unsigned __int64 field428; unsigned __int64 field430; unsigned __int64 field438; unsigned __int64 field440; unsigned __int64 field448; unsigned __int64 field450; unsigned __int64 field458; unsigned __int64 field460; unsigned __int64 field468; unsigned __int64 field470; unsigned __int64 field478; unsigned __int64 field480; unsigned __int64 field488; unsigned __int64 field490; unsigned __int64 field498; unsigned __int64 field4a0; unsigned __int64 field4a8; unsigned __int64 field4b0; unsigned __int64 field4b8; unsigned __int64 field4c0; unsigned __int64 field4c8; unsigned __int64 field4d0; unsigned __int64 field4d8; unsigned __int64 field4e0; unsigned __int64 field4e8; unsigned __int64 field4f0; unsigned __int64 field4f8; unsigned __int64 field500; unsigned __int64 field508; unsigned __int64 field510; unsigned __int64 field518; unsigned __int64 field520; unsigned __int64 field528; unsigned __int64 field530; unsigned __int64 field538; unsigned __int64 field540; unsigned __int64 field548; unsigned __int64 field550; unsigned __int64 field558; unsigned __int64 field560; unsigned __int64 field568; unsigned __int64 field570; unsigned __int64 field578; unsigned __int64 field580; unsigned __int64 field588; unsigned __int64 field590; unsigned __int64 field598; unsigned __int64 field5a0; unsigned __int64 field5a8; unsigned __int64 field5b0; unsigned __int64 field5b8; unsigned __int64 field5c0; unsigned __int64 field5c8; unsigned __int64 field5d0; unsigned __int64 field5d8; unsigned __int64 field5e0; unsigned __int64 field5e8; unsigned __int64 field5f0; unsigned __int64 field5f8; unsigned __int64 field600; unsigned __int64 field608; unsigned __int64 field610; unsigned __int64 field618; unsigned __int64 field620; unsigned __int64 field628; unsigned __int64 field630; unsigned __int64 field638; unsigned __int64 field640; unsigned __int64 field648; unsigned __int64 field650; unsigned __int64 field658; unsigned __int64 field660; unsigned __int64 field668; unsigned __int64 field670; unsigned __int64 field678; unsigned __int64 field680; unsigned __int64 field688; mutable hknpThreadSafetyCheck threadSafety; const hknpMotion& getMotion(hknpMotionId id) const { ReadAccess access(threadSafety); return motions[static_cast<int>(id.value)]; } const hknpBody& getBody(hknpBodyId id) const { ReadAccess access(threadSafety); return bodies[static_cast<int>(id.m_value)]; } };

struct hknpVehicleInstance:hkReferencedObject {unsigned __int64 field10;hknpBodyId chassisId;unsigned field1c;hknpWorld* world; const hknpMotion& getChassisMotion() const;};
// src: PC_PDB_2019 0x141f94fd0
const hknpMotion& hknpVehicleInstance::getChassisMotion() const {return world->getMotion(world->getBody(chassisId).motionId);}
}   // namespace ns_hknpVehicleInstance_getChassisMotion
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f95060
namespace ns_hknpVehicleInstance_getChassisTransform {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x668];
    unsigned char m690; // +0x690
};

void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* hknpVehicleInstance_getChassisTransform(Object* apArg1)
{
    Object2* value = apArg1->m20;
    __int64 value2 = (__int64)apArg1->m18;
    hknpThreadSafetyCheck_acquireReadAccess(&apArg1->m20->m690);
    void* value3 = (uint8_t*)value->m20 + (value2 * 144);
    hknpThreadSafetyCheck_releaseReadAccess(&value->m690);
    return value3;
}
}   // namespace ns_hknpVehicleInstance_getChassisTransform

// @f4 0x141f950c0
namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_pushBack {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_pushBack(EntryArray* array, const Entry* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_pushBack

// @f4 0x141f95120
namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f95120
template <>
void hkArray<Elem, LocalAlloc>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_setSize
