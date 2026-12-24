// Functions of Havok/physics/physics/extensions/worldsnapshot/hknpWorldSnapshot in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "havok_base.h"
#include <new>

// @f4 0x141dd8240
namespace ns_hknpWorldSnapshot_save_char {
extern void hkOstream_ctor_char(uint64_t, uint64_t);
extern void hkOstream_dtor(uint64_t);
extern void hknpWorldSnapshot_save_hkStreamWriter(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t hknpWorldSnapshot_save_char(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint8_t buffer28 [24];

  hkOstream_ctor_char((uint64_t)(buffer28), (uint64_t)(argument3));
  hknpWorldSnapshot_save_hkStreamWriter((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)&buffer28[16]), (uint64_t)(0));
  hkOstream_dtor((uint64_t)(buffer28));
  return argument2;
}
}   // namespace ns_hknpWorldSnapshot_save_char

// @f4 0x141dd8290
namespace ns_hknpWorldSnapshot_save_hkStreamWriter {
// src: PC_PDB_2019 0x141dd8290 (hknpWorldSnapshot::save)

class hkStreamWriter;
class hkClass;
class hkVtableClassRegistry;

// src: Havok (hkBuiltinTypeRegistry; getVtableClassRegistry is virtual slot 6)
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual void* getTypeInfoRegistry() = 0;
    virtual void* getClassNameRegistry() = 0;
    virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;   // hkSingleton<hkBuiltinTypeRegistry>::s_instance
extern const hkClass hknpWorldSnapshotClass;            // hknpWorldSnapshotClass

namespace hkSerializeUtil
{
    struct SaveOptions : public hkFlags<int, int>
    {
    };
}

// src: Havok (hkPackfileWriter::AddObjectListener)
class hkPackfileWriter
{
public:
    class AddObjectListener : public hkReferencedObject
    {
    };
};

namespace hkSerializeUtil
{
    hkResult __cdecl saveTagfile(const void* object, const hkClass& klass, hkStreamWriter* writer,
                                 hkPackfileWriter::AddObjectListener* listener, SaveOptions options);
}

// src: Havok (hkArray storage: data, size, capacity and flags)
struct ConverterArray
{
    ConverterArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    void* m_data;               // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

extern const void* const ObjectConverter_vftable[];   // `anonymous namespace'::ObjectConverter::`vftable'
void ObjectConverter_dtor(void* converter);          // `anonymous namespace'::ObjectConverter::~ObjectConverter

// src: PC_PDB_2019 (`anonymous namespace'::ObjectConverter in hknpWorldSnapshot.cpp; its vtable and
// destructor live in an anonymous namespace, so they are reached through their addresses)
struct ObjectConverter
{
    ObjectConverter(hkVtableClassRegistry* registry)
        : m_vftable(ObjectConverter_vftable), m_memSizeAndRefCount(0xFFFF0001), m_registry(registry)
    {
    }
    ~ObjectConverter() { ObjectConverter_dtor(this); }

    hkPackfileWriter::AddObjectListener* asListener() { return reinterpret_cast<hkPackfileWriter::AddObjectListener*>(this); }

    const void* const* m_vftable;            // 00
    hkUint32 m_memSizeAndRefCount;           // 08
    ConverterArray m_objects;                // 10
    ConverterArray m_classes;                // 20
    hkVtableClassRegistry* m_registry;       // 30
};

class hknpWorldSnapshot : public hkReferencedObject
{
public:
    hkResult save(hkStreamWriter* writer, hkSerializeUtil::SaveOptions options) const throw();
};

hkResult hknpWorldSnapshot::save(hkStreamWriter* writer, hkSerializeUtil::SaveOptions options) const throw()
{
    ObjectConverter converter(hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry());
    return hkSerializeUtil::saveTagfile(this, hknpWorldSnapshotClass, writer, converter.asListener(), options);
}
}   // namespace ns_hknpWorldSnapshot_save_hkStreamWriter

// @f4 0x141dd86e0
namespace ns_synchronizeBody {
// Set when Havok reference counting is active; the game's addReference/removeReference test it first.
extern bool hknpBody_s_isShapeReferenceCountingEnabled;

// src: PC_PDB_2019 (hknpShape)
class hknpShape : public hkReferencedObject
{
public:
    virtual void Unk04();
    virtual int calcSize() const;   // slot 5

    // The game's hkReferencedObject::addReference/removeReference, which also test the global switch above
    // (the shared header has the SDK form without it). The reference count is the low half of the word at +8.
    static __forceinline long changeCount(volatile long* countAndSize, long delta)
    {
        long oldValue;
        long newValue;
        do
        {
            oldValue = *countAndSize;
            newValue = ((oldValue + delta) ^ oldValue) & 0xffff ^ oldValue;
        } while (_InterlockedCompareExchange(countAndSize, newValue, oldValue) != oldValue);
        return newValue;
    }

    __forceinline long* countWord() const
    {
        return reinterpret_cast<long*>(reinterpret_cast<char*>(const_cast<hknpShape*>(this)) + 8);
    }

    __forceinline void addShapeReference() const
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled && getMemorySizeAndFlags() != 0)
            changeCount(countWord(), 1);
    }

    __forceinline void removeShapeReference() const
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled && getMemorySizeAndFlags() != 0)
        {
            if ((short)changeCount(countWord(), -1) == 0)
                deleteThisReferencedObject();
        }
    }

    unsigned short m_flags;         // 10
};

// src: PC_PDB_2019 (hknpBody, the fields used here)
class hknpBody
{
public:
    enum SpuFlagsEnum
    {
        FORCE_NARROW_PHASE_PPU = 1
    };

    hkTransformf m_transform;               // 00
    unsigned int m_flags;                   // 40
    unsigned int m_collisionFilterInfo;     // 44
    const hknpShape* m_shape;               // 48
    __m128i m_aabb;                         // 50 hkAabb16
    unsigned int m_id;                      // 60
    unsigned int m_nextAttachedBodyId;      // 64
    unsigned int m_motionId;                // 68
    unsigned int m_broadPhaseId;            // 6c
    unsigned short m_materialId;            // 70
    unsigned char m_qualityId;              // 72
    unsigned char m_timAngle;               // 73
    unsigned short m_maxTimDistance;        // 74
    unsigned short m_maxContactDistance;    // 76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 78
    hkHalf m_radiusOfComCenteredBoundingSphere;                // 7c
    unsigned char m_spuFlags;               // 7e
    unsigned char m_shapeSizeDiv16;         // 7f
    unsigned long long m_motionToBodyRotation;   // 80 hkPackedUnitVector<4>
    unsigned long long m_userData;          // 88
};

namespace
{
    // src: PC_PDB_2019 0x141dd86e0 (Havok/Physics/Physics/Extensions/WorldSnapshot/hknpWorldSnapshot.cpp)
    // Copies the state of a snapshot body onto a live body.
    void synchronizeBody(const hknpBody& sourceBody, hknpBody& destBody)
    {
        destBody.m_flags |= sourceBody.m_flags & 0xfffffff0;
        destBody.m_transform = sourceBody.m_transform;
        _mm_store_si128(&destBody.m_aabb, _mm_castps_si128(_mm_load_ps((const float*)&sourceBody.m_aabb)));
        destBody.m_collisionFilterInfo = sourceBody.m_collisionFilterInfo;
        destBody.m_qualityId = sourceBody.m_qualityId;
        destBody.m_radiusOfComCenteredBoundingSphere = sourceBody.m_radiusOfComCenteredBoundingSphere;
        destBody.m_maxTimDistance = sourceBody.m_maxTimDistance;
        destBody.m_timAngle = sourceBody.m_timAngle;
        destBody.m_maxContactDistance = sourceBody.m_maxContactDistance;
        destBody.m_motionToBodyRotation = sourceBody.m_motionToBodyRotation;
        destBody.m_userData = sourceBody.m_userData;
        const hknpShape* oldShape = destBody.m_shape;
        const hknpShape* shape = sourceBody.m_shape;
        destBody.m_shape = shape;
        if (shape)
        {
            shape->addShapeReference();
            int shapeSize = shape->calcSize();
            destBody.m_shapeSizeDiv16 = (unsigned char)(shapeSize >> 4);
            if (shapeSize > 0x800 || (shape->m_flags & 0x400))
                destBody.m_spuFlags |= hknpBody::FORCE_NARROW_PHASE_PPU;
        }
        else
        {
            destBody.m_shapeSizeDiv16 = 0;
        }
        if (oldShape)
            oldShape->removeShapeReference();
        destBody.m_materialId = sourceBody.m_materialId;
    }
}
}   // namespace ns_synchronizeBody

// @f4 0x141dd8850
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_synchronizeMotion {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Layout from the game's PDB (hknpMotion, size 0x80) via tools\pdb_types.py.
struct hknpBodyId
{
	hkUint32 m_value;
};

struct hknpSolverId
{
	hkUint32 m_value;
};

struct hknpMotionPropertiesId
{
	hkUint16 m_value;
};

struct hknpMotion
{
	hkVector4f m_centerOfMassAndMassFactor;			// 0x00
	hkQuaternionf m_orientation;					// 0x10
	hkHalf m_inverseInertia[4];						// 0x20
	hknpBodyId m_firstAttachedBodyId;				// 0x28
	hknpSolverId m_solverId;						// 0x2c
	hkHalf m_linearVelocityCage[3];					// 0x30
	hkHalf m_integrationFactor;						// 0x36
	hknpMotionPropertiesId m_motionPropertiesId;	// 0x38
	hkHalf m_maxLinearAccelerationDistancePerStep;	// 0x3a
	hkHalf m_maxRotationToPreventTunneling;			// 0x3c
	hkUint8 m_cellIndex;							// 0x3e
	hkUint8 m_spaceSplitterWeight;					// 0x3f
	hkVector4f m_linearVelocity;					// 0x40
	hkVector4f m_angularVelocity;					// 0x50
	hkVector4f m_previousStepLinearVelocity;		// 0x60
	hkVector4f m_previousStepAngularVelocity;		// 0x70
};

// PDB name: anonymous namespace::synchronizeMotion (hknpWorldSnapshot.cpp:45-53):
// copies the motion but keeps the destination's m_solverId and m_firstAttachedBodyId.
// The copy loop is hkString::memCpy16NonEmpty (Havok 2014.1 hkString.inl:44).
// src: PC_PDB_2019 0x141dd8850
void synchronizeMotion( const hknpMotion& sourceMotion, hknpMotion& destMotion )
{
	const hknpSolverId solverId = destMotion.m_solverId;
	const hknpBodyId firstAttachedBodyId = destMotion.m_firstAttachedBodyId;
	hknpSolverId* dstSolverId = &destMotion.m_solverId;
	hknpBodyId* dstFirstAttachedBodyId = &destMotion.m_firstAttachedBodyId;
	{
		const hkVector4f* s = &sourceMotion.m_centerOfMassAndMassFactor;
		hkVector4f* d = &destMotion.m_centerOfMassAndMassFactor;
		int n = 8;
		do
		{
			*d = *s;
			++d;
			++s;
		}
		while ( --n > 0 );
	}
	*dstFirstAttachedBodyId = firstAttachedBodyId;
	*dstSolverId = solverId;
}
}   // namespace ns_synchronizeMotion
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dd8890
namespace ns_hkArrayUtil_constructWithCopy_ObjectConverter_ReplacedGeometry {
void hkArrayUtil_constructWithCopy_ObjectConverter_ReplacedGeometry(uint64_t *argument1,int argument2,uint64_t *argument3)
{
  int64_t value1;

  value1 = (int64_t)argument2;
  if (0 < argument2) {
    do {
      *argument1 = *argument3;
      argument1[1] = argument3[1];
      value1 = value1 + -1;
      argument1 = argument1 + 2;
    } while (value1 != 0);
  }
  return;
}
}   // namespace ns_hkArrayUtil_constructWithCopy_ObjectConverter_ReplacedGeometry

// @f4 0x141dd88c0
namespace ns_hkArrayUtil_constructWithCopy_hknpBody {
struct VectorBlock
{
    __m128 vectors[9];
};

void hkArrayUtil_constructWithCopy_hknpBody(VectorBlock* destination, int count, const VectorBlock* source)
{
    for (int i = 0; i < count; ++i)
        hkString::memCpy16<sizeof(VectorBlock)>(&destination[i], source);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hknpBody

// @f4 0x141dd8900
namespace ns_hkArrayUtil_constructWithCopy_hknpMotion {
void hkArrayUtil_constructWithCopy_hknpMotion(__m128* dst, int n, const __m128* src)
{
    for (int i = 0; i < n; ++i) {
        int m = 8;
        const __m128* s = src;
        __m128* d = dst + i * 8;
        do { --m; *d++ = *s++; } while (m > 0);
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hknpMotion

// @f4 0x141dd8940
namespace ns_hkArrayUtil_destruct_ObjectConverter_ReplacedGeometry {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_ObjectConverter_ReplacedGeometry() {
}
}   // namespace ns_hkArrayUtil_destruct_ObjectConverter_ReplacedGeometry

// @f4 0x141dd8950
namespace ns_hkArray_ObjectConverter_ReplacedGeometry_hkContainerHeapAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_ObjectConverter_ReplacedGeometry_hkContainerHeapAllocator_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_ObjectConverter_ReplacedGeometry_hkContainerHeapAllocator_ctor

// @f4 0x141dd8970
namespace ns_hkArray_hknpBody_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141dd8970  hkArray<hknpBody,hkContainerHeapAllocator>::hkArray<hknpBody,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArray_hknpBody_hkContainerHeapAllocator_ctor
{
    hkArray_hknpBody_hkContainerHeapAllocator_ctor();
};

hkArray_hknpBody_hkContainerHeapAllocator_ctor::hkArray_hknpBody_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hknpBody_hkContainerHeapAllocator_ctor

// @f4 0x141dd8980
namespace ns_hkArray_hknpMotion_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141dd8980  hkArrayBase<hknpBody>::hkArrayBase<hknpBody>(hkFinishLoadedObjectFlag f)
struct hkArray_hknpMotion_hkContainerHeapAllocator_ctor
{
    hkArray_hknpMotion_hkContainerHeapAllocator_ctor();
};

hkArray_hknpMotion_hkContainerHeapAllocator_ctor::hkArray_hknpMotion_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hknpMotion_hkContainerHeapAllocator_ctor

// @f4 0x141dd8990
namespace ns_hkArrayBase_ObjectConverter_ReplacedGeometry_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_ObjectConverter_ReplacedGeometry_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_ObjectConverter_ReplacedGeometry_ctor

// @f4 0x141dd89b0
namespace ns_hkArrayBase_hknpBody_ctor {
// src: PC_PDB_2019 0x141dd89b0  hkArrayBase<hknpMotion>::hkArrayBase<hknpMotion>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hknpBody_ctor
{
    hkArrayBase_hknpBody_ctor();
};

hkArrayBase_hknpBody_ctor::hkArrayBase_hknpBody_ctor()
{
}
}   // namespace ns_hkArrayBase_hknpBody_ctor

// @f4 0x141dd89c0
namespace ns_hkArrayBase_hknpMotion_ctor {
// src: PC_PDB_2019 0x141dd89c0  hkArrayBase<hknpMotion>::hkArrayBase<hknpMotion>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hknpMotion_ctor
{
    hkArrayBase_hknpMotion_ctor();
};

hkArrayBase_hknpMotion_ctor::hkArrayBase_hknpMotion_ctor()
{
}
}   // namespace ns_hkArrayBase_hknpMotion_ctor

// @f4 0x141dd89d0
namespace ns_hkPackfileWriter_AddObjectListener_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkPackfileWriter_AddObjectListener_vftable[];

Object* hkPackfileWriter_AddObjectListener_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkPackfileWriter_AddObjectListener_vftable;
    return apArg1;
}
}   // namespace ns_hkPackfileWriter_AddObjectListener_ctor

// @f4 0x141dd89f0
namespace ns_ObjectConverter_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    void* m30; // +0x30
};

extern unsigned char ObjectConverter_vftable[];

Object* ObjectConverter_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = ObjectConverter_vftable;
    (&apArg1->m1c)[0] = 0x80000000;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m30 = apArg2;
    return apArg1;
}
}   // namespace ns_ObjectConverter_ctor

// @f4 0x141dd8a30
namespace ns_ObjectConverter_ReplacedGeometry_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* ObjectConverter_ReplacedGeometry_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace ns_ObjectConverter_ReplacedGeometry_ctor

// @f4 0x141dd8a40
namespace ns_hkArray_ObjectConverter_ReplacedGeometry_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141dd8a40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_ObjectConverter_ReplacedGeometry_hkContainerHeapAllocator_dtor

// @f4 0x141dd8ac0
namespace ns_ObjectConverter_dtor {
extern unsigned char ObjectConverter_vftable[];
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkReferencedObject_removeReferences(void*, int, int);

struct Object
{
    void* vfptr;
    uint8_t pad8[0x8];
    hkReferencedObject** m10;
    int m18;
    int m1c;
    void* m20;
    int m28;
    int m2c;
};

void ObjectConverter_dtor(Object* apArg1)
{
    int i = 0;
    int count = 0;
    hkReferencedObject* ref;

    apArg1->vfptr = ObjectConverter_vftable;
    hkReferencedObject_removeReferences(apArg1->m20, apArg1->m28, 8);

    count = 0;
    if (apArg1->m18 > count)
    {
        int index = 0;
        while (true)
        {
            ref = *(hkReferencedObject**)((uint8_t*)apArg1->m10 + (uint64_t)index * 0x10 + 8);
            ref->removeReference();
            index = index + 1;
            count = count + 1;
            if (count >= apArg1->m18)
                break;
        }
    }

    int count2 = apArg1->m2c;
    (&apArg1->m28)[0] = 0;
    if (count2 >= 0)
    {
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(apArg1->m20, (count2 & 0x3fffffff) * 8);
    }
    (&apArg1->m20)[0] = 0;
    (&apArg1->m2c)[0] = 0x80000000;

    count2 = apArg1->m1c;
    (&apArg1->m18)[0] = 0;
    if (count2 >= 0)
    {
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(apArg1->m10, (count2 & 0x3fffffff) * 16);
    }
    (&apArg1->m10)[0] = 0;
    (&apArg1->m1c)[0] = 0x80000000;

    apArg1->vfptr = hkBaseObject_vftable;
}
}   // namespace ns_ObjectConverter_dtor

// @f4 0x141dd8be0
namespace ns_hknpDefaultExternMeshShapeGeometry_operator_new {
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

void hknpDefaultExternMeshShapeGeometry_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hknpDefaultExternMeshShapeGeometry_operator_new

// @f4 0x141dd8c10
namespace ns_hknpExternMeshShape_operator_new {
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

void hknpExternMeshShape_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hknpExternMeshShape_operator_new

// @f4 0x141dd8c40
namespace ns_hkPackfileWriter_AddObjectListener_operator_delete {
// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

// The listener's refcount header carries the recorded allocation size.
struct ListenerStorage
{
    unsigned char padding[0x0a];
    unsigned short m_memSizeAndExternalCount;
};

struct hkPackfileWriter
{
    struct AddObjectListener
    {
        static void operator delete(void* p, unsigned __int64 nbytes); // src: PC_PDB_2019 0x141dd8c40
    };
};

extern unsigned hkMemoryRouter_s_memoryRouter; // hkMemoryRouter::s_memoryRouter.m_slotID
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

void hkPackfileWriter::AddObjectListener::operator delete(void* p, unsigned __int64 nbytes)
{
    unsigned __int64 size = nbytes;
    unsigned short storedSize = ((ListenerStorage*)p)->m_memSizeAndExternalCount;
    if (storedSize != (unsigned short)0xffff)
        size = storedSize;

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->m_heap->blockFree(p, (unsigned int)size);
}
}   // namespace ns_hkPackfileWriter_AddObjectListener_operator_delete

// @f4 0x141dd8c90
namespace ns_ObjectConverter_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void ObjectConverter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_ObjectConverter_operator_delete

// @f4 0x141dd8ce0
namespace ns_hknpWorldSnapshot_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpWorldSnapshot_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpWorldSnapshot_operator_delete

// @f4 0x141dd8da0
namespace ns_hkPackfileWriter_AddObjectListener_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkPackfileWriter_AddObjectListener_scalar_deleting_dtor

// @f4 0x141dd8e00
namespace ns_ObjectConverter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

// Per-thread block allocator interface.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void* Allocate(uint32_t size);
    virtual void Free(void* memory, uint32_t size);
};

// Per-thread state; the allocator is at 0x58.
struct ThreadState
{
    uint8_t unknown00[0x58];
    BlockAllocator* allocator;  // 0x58
};

// Converter object whose allocation size is recorded at 0x0a (0xffff means the default 0x38 bytes).
struct ObjectConverter
{
    void* vtable;
    uint16_t unknown08;
    uint16_t allocSize;  // 0x0a

    ObjectConverter* ObjectConverter_scalar_deleting_dtor(uint32_t flags);
};

void ObjectConverter_dtor(ObjectConverter* converter);

// Deleting destructor: destroys the converter and returns it to the thread's allocator.
ObjectConverter* ObjectConverter::ObjectConverter_scalar_deleting_dtor(uint32_t flags)
{
    ObjectConverter_dtor(this);
    if (flags & 1)
    {
        uint32_t size = allocSize == 0xFFFF ? 0x38 : allocSize;
        ThreadState* state = static_cast<ThreadState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        state->allocator->Free(this, size);
    }
    return this;
}
}   // namespace ns_ObjectConverter_scalar_deleting_dtor

// @f4 0x141dd8e60
namespace ns_hknpWorldSnapshot_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpWorldSnapshot_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpWorldSnapshot_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x150 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpWorldSnapshot_scalar_deleting_dtor

// @f4 0x141dd8ec0
namespace ns_hkArrayBase_ObjectConverter_ReplacedGeometry_clearAndDeallocate {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_ObjectConverter_ReplacedGeometry_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_ObjectConverter_ReplacedGeometry_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_ObjectConverter_ReplacedGeometry_clearAndDeallocate

// @f4 0x141dd8f20
namespace ns_hkArrayBase_ObjectConverter_ReplacedGeometry_pushBack {
// src: Havok (hkArrayBase<T>::_pushBack(alloc, t): grows the array when full (hkArrayUtil::_reserveMore, hkArrayUtil_reserveMore)
// and copies t to the end.

class hkMemoryAllocator;

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element
{
    Element& operator=(const Element& other)
    {
        first = other.first;
        second = other.second;
        return *this;
    }

    void* first;    // 00
    void* second;   // 08
};

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(alloc, this, sizeof(T));
        m_data[m_size] = t;
        m_size++;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class LocalHkArrayBase<Element>;
}   // namespace ns_hkArrayBase_ObjectConverter_ReplacedGeometry_pushBack

// @f4 0x141dd8f80
namespace ns_hkArrayBase_hknpBody_pushBack {
struct Elem {
    __m128 q[9];
};

inline void* operator new(size_t, void* p) throw() { return p; }

struct hkArray {
    Elem* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_hknpBody_pushBack(void* allocator, const Elem* value);
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

void hkArray::hkArrayBase_hknpBody_pushBack(void* allocator, const Elem* value) {
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, 0x90);
    char* dst = (char*)data + (int64_t)size * sizeof(Elem);
    const __m128* src = value->q;
    int n = 9;
    do {
        *(__m128*)(dst + ((char*)src - (char*)value)) = *src;
        ++src;
        --n;
    } while (n > 0);
    ++size;
}
}   // namespace ns_hkArrayBase_hknpBody_pushBack

// @f4 0x141dd9060
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_ObjectConverter_addObjectCallback {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

// src: PC_PDB_2019
class hkClass
{
public:
    const char* getName() const;
    hkBool isSuperClass(const hkClass& klass) const;
};

extern const hkClass hknpExternMeshShapeClass;
extern const hkClass hknpDefaultExternMeshShapeGeometryClass;

// src: PC_PDB_2019
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* getClassFromVtable(const void* vtable) const;
    virtual const hkClass* getClassFromVirtualInstance(const void* object) const;
};

// src: PC_PDB_2019
class hkPackfileWriter
{
public:
    class AddObjectListener : public hkReferencedObject
    {
    public:
        virtual void addObjectCallback(const void*& p, const hkClass*& k) = 0;
    };
};

class hknpShapeProperties;

// src: reasoned shape and composite members from the shape property and welding interfaces
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hknpShapeProperties> m_properties;
};

// src: PC_PDB_2019 type name and reasoned lookup members
template <typename T>
class hknpSparseCompactMap
{
    hkArray<hkUint32> m_primaryKeyOffsets;
    hkArray<T> m_values;
    int m_secondaryKeyBits;
};

class hknpCompositeShape : public hknpShape
{
protected:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

// src: PC_PDB_2019
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
};

class hknpDefaultExternMeshShapeGeometry : public hknpExternMeshShapeGeometry
{
public:
    explicit hknpDefaultExternMeshShapeGeometry(const hknpExternMeshShapeGeometry* geometry) throw(); // Q14: no constructor unwind path in the caller

private:
    struct Triangle;
    hkArray<Triangle> m_triangles; // src: reasoned from the triangle query interface
};

struct hknpExternMeshShapeData;

// src: reasoned names for the geometry and bounding volume constructor arguments
class hknpExternMeshShape : public hknpCompositeShape
{
public:
    hknpExternMeshShape(const hknpExternMeshShapeGeometry* geometry, const hknpExternMeshShapeData* boundingVolumeData) throw(); // Q14: no constructor unwind path in the caller

    const hknpExternMeshShapeGeometry* m_geometry;
    hknpExternMeshShapeData* m_boundingVolumeData;
};

namespace
{

// src: PC_PDB_2019
struct ObjectConverter : hkPackfileWriter::AddObjectListener
{
    struct ReplacedGeometry
    {
        const hknpExternMeshShapeGeometry* m_originalGeometry;
        const hknpDefaultExternMeshShapeGeometry* m_replacementGeometry;

        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
    };

    // src: reasoned names for the geometry cache, owned replacements, and class registry
    hkArray<ReplacedGeometry> m_replacedGeometries;
    hkArray<const void*> m_replacedShapes;
    const hkVtableClassRegistry* m_vtableClassRegistry;

    virtual void addObjectCallback(const void*& p, const hkClass*& k);
};

// src: PC_PDB_2019 0x141dd9060
void ObjectConverter::addObjectCallback(const void*& p, const hkClass*& k)
{
    if (!hknpExternMeshShapeClass.isSuperClass(*k))
    {
        return;
    }

    // Q14: Keep the original object and its bounding volume field available through conversion.
    const void* originalObject = p;
    const hknpExternMeshShape* shape = static_cast<const hknpExternMeshShape*>(originalObject);
    hknpExternMeshShapeData* const& boundingVolumeData = shape->m_boundingVolumeData;
    const hknpExternMeshShapeGeometry* geometry = shape->m_geometry;
    const hkClass* geometryClass = m_vtableClassRegistry->getClassFromVirtualInstance(geometry);
    if (!geometryClass || hkString::strCmp(geometryClass->getName(), hknpDefaultExternMeshShapeGeometryClass.getName()) != 0)
    {
        const void* replacementShape = nullptr;
        const hknpDefaultExternMeshShapeGeometry* replacementGeometry = nullptr;
        const ptrdiff_t replacedCount = m_replacedGeometries.getSize();
        // Q14: Track the array index alongside the pointer-sized iteration count.
        int index = 0;
        for (ptrdiff_t offset = 0; offset < replacedCount; ++index, ++offset)
        {
            if (m_replacedGeometries.begin()[offset].m_originalGeometry == geometry)
            {
                replacementGeometry = m_replacedGeometries[index].m_replacementGeometry;
                break;
            }
        }

        if (!replacementGeometry)
        {
            replacementGeometry = new hknpDefaultExternMeshShapeGeometry(geometry);
            const ReplacedGeometry replacement = {geometry, replacementGeometry};
            m_replacedGeometries.pushBack(replacement);
        }

        replacementShape = new hknpExternMeshShape(replacementGeometry, boundingVolumeData);
        m_replacedShapes.pushBack(replacementShape);
        p = replacementShape;
    }
}

}
}   // namespace ns_ObjectConverter_addObjectCallback
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dd9260
namespace ns_hkArray_clearAndDeallocate_ObjectConverter {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct LocalItem {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    LocalItem* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_ObjectConverter();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_ObjectConverter()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalItem)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_ObjectConverter

// @f4 0x141dd92e0
namespace ns_hkArray_pushBack_ObjectConverter {
extern "C" {
    extern void hkArrayUtil_reserveMore(void* allocator, void* array, unsigned int itemSize);
    extern unsigned char hkContainerHeapAllocator_s_alloc;
}

struct Entry {
    uint64_t first;
    uint64_t second;
};

// src: reasoned name — BSTArray-style append with the packed capacity mask.
class EntryArray {
public:
    void push_back(const Entry* entry);

private:
    Entry* entries;     // +0x00
    int size;           // +0x08
    uint32_t capacity;  // +0x0c
};

void EntryArray::push_back(const Entry* entry) {
    if (size == (capacity & 0x3fffffffu)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Entry));
    }
    Entry* dst = entries + size;
    dst->first = entry->first;
    dst->second = entry->second;
    ++size;
}
}   // namespace ns_hkArray_pushBack_ObjectConverter

// @f4 0x141dd9340
namespace ns_hkArray_hknpBody_hkContainerHeapAllocator_pushBack {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hknpBody
{
    unsigned char data[0x90];
};

struct hkContainerHeapAllocator;

void hkArrayUtil_reserveMore(void*, void*, int);

template <class T, class Allocator>
class hkArray
{
public:
    void pushBack(const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dd9340
template <>
void hkArray<hknpBody, hkContainerHeapAllocator>::pushBack(const hknpBody& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpBody));
    }
    hknpBody* dst = m_data + m_size;
    const unsigned char* src = (const unsigned char*)&e;
    unsigned char* out = (unsigned char*)dst;
    for (int i = 9; i > 0; --i)
    {
        __m128 value = _mm_load_ps((const float*)src);
        _mm_store_ps((float*)(out + (src - (const unsigned char*)&e)), value);
        src += 0x10;
    }
    ++m_size;
}
}   // namespace ns_hkArray_hknpBody_hkContainerHeapAllocator_pushBack

// @f4 0x141dd9420
namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_reserve

// @f4 0x141dd9480
namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_setSize {
struct IntegerArray
{
    int32_t* values;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_hknpMotionId_hkContainerHeapAllocator_setSize(int32_t newSize);
};

struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct ReserveResult
{
    int32_t status;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator, IntegerArray* array,
                   int32_t capacity, int32_t elementSize);

void IntegerArray::hkArray_hknpMotionId_hkContainerHeapAllocator_setSize(int32_t newSize)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        ReserveResult result;
        const int32_t doubled = capacity * 2;
        const int32_t newCapacity = newSize < doubled ? doubled : newSize;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(*values));
    }
    size = newSize;
}
}   // namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_setSize
