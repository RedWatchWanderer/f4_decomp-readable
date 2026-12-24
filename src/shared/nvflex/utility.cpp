// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x140279ac0
namespace ns_NVFlex_convertSphereShape {
extern const float fHk2BSScaleSC_utility;

// src: RTTI
class hknpSphereShape
{
public:
	char pad00[0x14];
	float m_convexRadius;
};

// src: PC_PDB_2019 FlexCollisionGeometry
union FlexCollisionGeometry
{
	struct
	{
		float mRadius;
	} mSphere;
	struct
	{
		void* mMesh;
		float mScale;
	} mTriMesh;
};

// src: PC_PDB_2019 BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	uint32_t Grow()
	{
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		return AddUninitialized(functor, this->uiAllocSize, sizeof(T));
	}

	T& operator[](uint32_t auiIndex)
	{
		return static_cast<T*>(this->pBuffer)[auiIndex];
	}
};

namespace NVFlex
{
	// src: PC_PDB_2019 NVFlex::PinnedArrayAllocator
	class PinnedArrayAllocator
	{
	public:
		void* pBuffer;
		unsigned int uiAllocSize;
	};

	// src: PC_PDB_2019 NVFlex::CollisionObjectInfo
	struct CollisionObjectInfo
	{
		uint32_t ng;
		uint32_t ns;
		uint32_t g0;
		uint32_t s0;
		uint32_t idx;
		uint32_t bodyId;
		bool keepInCache;
		bool isStatic;
	};

	void convertSphereShape(const hknpSphereShape& shape, float scale, bool bodyIsInCache, CollisionObjectInfo& objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries, BSTArray<int, PinnedArrayAllocator>& flags);
}

// src: PC_PDB_2019 0x140279ac0
void NVFlex::convertSphereShape(const hknpSphereShape& shape, float scale, bool bodyIsInCache, CollisionObjectInfo& objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries, BSTArray<int, PinnedArrayAllocator>& flags)
{
	const uint32_t shapeIndex = objectInfo.s0 + objectInfo.ns++;
	const uint32_t geometryIndex = objectInfo.g0 + objectInfo.ng;

	if (!bodyIsInCache)
	{
		geometries.Grow();
		flags.Grow();
		++objectInfo.ng;

		FlexCollisionGeometry g;
		g.mSphere.mRadius =scale * shape.m_convexRadius * fHk2BSScaleSC_utility;
		geometries[geometryIndex] = g;
		flags[shapeIndex] = 0;
	}
}
}   // namespace ns_NVFlex_convertSphereShape

// @f4 0x14027b8e0
namespace ns_NVFlex_shapeString {
extern const char string_135[];

const char* NVFlex_shapeString(int32_t index)
{
    switch (index)
    {
    case 0: return "CONVEX";
    case 1: return "CONVEX_POLYTOPE";
    case 2: return "SPHERE";
    case 3: return "CAPSULE";
    case 4: return "TRIANGLE";
    case 5: return "COMPRESSED_MESH";
    case 6: return "EXTERN_MESH";
    case 7: return "STATIC_COMPOUND";
    case 8: return "DYNAMIC_COMPOUND";
    case 9: return "HEIGHT_FIELD";
    case 10: return "COMPRESSED_HEIGHT_FIELD";
    case 11: return "SCALED_CONVEX";
    case 12: return "MASKED";
    case 13: return "MASKED_COMPOUND";
    case 14: return string_135;
    case 15: return "DUMMY";
    case 16: return "USER_0";
    case 17: return "USER_1";
    case 18: return "USER_2";
    case 19: return "USER_3";
    default: return "INVALID";
    }
}
}   // namespace ns_NVFlex_shapeString

// @f4 0x14027ba00
namespace ns_NVFlex_NiPoint3Max {
namespace NVFlex
{
// src: PC_PDB_2019 0x14027ba00
NiPoint3 NiPoint3Max(NiPoint3 const& a, NiPoint3 const& b)
{
    NiPoint3 result;
    result.x = a.x > b.x ? a.x : b.x;
    result.y = a.y > b.y ? a.y : b.y;
    result.z = a.z > b.z ? a.z : b.z;
    return result;
}
}
}   // namespace ns_NVFlex_NiPoint3Max

// @f4 0x14027bac0
namespace ns_NVFlex_NiPoint3Neg1To1 {
struct Point3 {
    float x;
    float y;
    float z;
};

float BSRandom_FloatNeg1To1();

// Returns the point moved along each axis by a fresh number from the routine times `amount`.
Point3 NVFlex_NiPoint3Neg1To1(const Point3& point, float amount)
{
    Point3 result = point;
    result.x += BSRandom_FloatNeg1To1() * amount;
    result.y += BSRandom_FloatNeg1To1() * amount;
    result.z += BSRandom_FloatNeg1To1() * amount;
    return result;
}
}   // namespace ns_NVFlex_NiPoint3Neg1To1

// @f4 0x14027bb30
namespace ns_NVFlex_NiPoint3Neg10To10 {
extern float real_41200000;

float BSRandom_FloatNeg1To1();

struct Point3 {
    float x;
    float y;
    float z;
};

struct Mover {
    Point3 position;           // 0x00

    Mover* NVFlex_NiPoint3Neg10To10(const Point3* source);
};

Mover* Mover::NVFlex_NiPoint3Neg10To10(const Point3* source)
{
    this->position.x = source->x;
    this->position.y = source->y;
    this->position.z = source->z;
    this->position.x += BSRandom_FloatNeg1To1() * real_41200000;
    this->position.y += BSRandom_FloatNeg1To1() * real_41200000;
    this->position.z += BSRandom_FloatNeg1To1() * real_41200000;
    return this;
}
}   // namespace ns_NVFlex_NiPoint3Neg10To10

// @f4 0x14027cd90
namespace ns_NVFlex_printBipedPart {
// src: strings (returns the BIPED_PART enum value names P_OTHER..P_ADDONARM, NUMFILTERPARTS)
enum BIPED_PART {
    P_OTHER = 0,
    P_HEAD = 1,
    P_BODY = 2,
    P_SPINE1 = 3,
    P_SPINE2 = 4,
    P_LUPPERARM = 5,
    P_LFOREARM = 6,
    P_LHAND = 7,
    P_LTHIGH = 8,
    P_LCALF = 9,
    P_LFOOT = 10,
    P_RUPPERARM = 11,
    P_RFOREARM = 12,
    P_RHAND = 13,
    P_RTHIGH = 14,
    P_RCALF = 15,
    P_RFOOT = 16,
    P_TAIL = 17,
    P_SHIELD = 18,
    P_QUIVER = 19,
    P_WEAPON = 20,
    P_PONYTAIL = 21,
    P_WING = 22,
    P_PACK = 23,
    P_CHAIN = 24,
    P_ADDONHEAD = 25,
    P_ADDONCHEST = 26,
    P_ADDONLEG = 27,
    P_ADDONARM = 28,
    NUMFILTERPARTS = 32
};
const char* GetBipedPartName(BIPED_PART part)
{
    switch (part) {
    case P_OTHER:
        return "P_OTHER";
    case P_HEAD:
        return "P_HEAD";
    case P_BODY:
        return "P_BODY";
    case P_SPINE1:
        return "P_SPINE1";
    case P_SPINE2:
        return "P_SPINE2";
    case P_LUPPERARM:
        return "P_LUPPERARM";
    case P_LFOREARM:
        return "P_LFOREARM";
    case P_LHAND:
        return "P_LHAND";
    case P_LTHIGH:
        return "P_LTHIGH";
    case P_LCALF:
        return "P_LCALF";
    case P_LFOOT:
        return "P_LFOOT";
    case P_RUPPERARM:
        return "P_RUPPERARM";
    case P_RFOREARM:
        return "P_RFOREARM";
    case P_RHAND:
        return "P_RHAND";
    case P_RTHIGH:
        return "P_RTHIGH";
    case P_RCALF:
        return "P_RCALF";
    case P_RFOOT:
        return "P_RFOOT";
    case P_TAIL:
        return "P_TAIL";
    case P_SHIELD:
        return "P_SHIELD";
    case P_QUIVER:
        return "P_QUIVER";
    case P_WEAPON:
        return "P_WEAPON";
    case P_PONYTAIL:
        return "P_PONYTAIL";
    case P_WING:
        return "P_WING";
    case P_PACK:
        return "P_PACK";
    case P_CHAIN:
        return "P_CHAIN";
    case P_ADDONHEAD:
        return "P_ADDONHEAD";
    case P_ADDONCHEST:
        return "P_ADDONCHEST";
    case P_ADDONLEG:
        return "P_ADDONLEG";
    case P_ADDONARM:
        return "P_ADDONARM";
    case NUMFILTERPARTS:
        return "NUMFILTERPARTS";
    default:
        return "BIPED_PART";
    }
}
}   // namespace ns_NVFlex_printBipedPart

// @f4 0x14027cf40
namespace ns_lambda_1677e483_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_1677e483_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_1677e483_ctor

// @f4 0x14027cf50
namespace ns_lambda_1677e483_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1677e483_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_1677e483_operator_call

// @f4 0x14027cfd0
namespace ns_lambda_c6306509_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c6306509_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_c6306509_operator_call

// @f4 0x14027e230
namespace ns_hkQuaternionf_ctor_hkRotationf {
void hkQuaternionf_set(void* apThis);

void* hkQuaternionf_ctor_hkRotationf(void* apThis)
{
	hkQuaternionf_set(apThis);
	return apThis;
}
}   // namespace ns_hkQuaternionf_ctor_hkRotationf

// @f4 0x14027e290
namespace ns_hknpShapeCollectorWithInplaceTriangle_ctor {

class hknpTriangleShape;

class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius);
    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_storage); }
    char m_storage[0xf0];
};

class hknpShapeKeyPath
{
public:
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    uint32_t m_key;
    int32_t m_size;
};

template <class T, int N> class FixedArray
{
public:
    FixedArray() : m_size(0) {}
    T m_storage[N];
    int32_t m_size;
};
class hknpShapeCollector
{
public:
    hknpShapeCollector(hknpTriangleShape* triangleShapePrototype)
    {
        m_triangleShapePrototype = triangleShapePrototype;
    }
    char pad00[0x68];
    hknpTriangleShape* m_triangleShapePrototype;   // 0x68
    char pad70[8];
    hknpShapeKeyPath m_shapeKeyPath;               // 0x78
    FixedArray<uint32_t, 64> m_x80;  // 0x80, size at 0x180
    char pad184[0xc50 - 0x184];
};

class hknpShapeCollectorWithInplaceTriangle : public hknpShapeCollector
{
public:
    hknpShapeCollectorWithInplaceTriangle();
    hknpInplaceTriangleShape m_inplaceTriangleShape;   // 0xc50
};

// src: PC_PDB_2019 0x14027e290
hknpShapeCollectorWithInplaceTriangle::hknpShapeCollectorWithInplaceTriangle()
    : hknpShapeCollector(m_inplaceTriangleShape.getTriangleShape()), m_inplaceTriangleShape(0.01f)
{
}
}   // namespace ns_hknpShapeCollectorWithInplaceTriangle_ctor

// @f4 0x14027e2d0
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_dtor {
struct NVFlex_Triangle;  // NVFlex::Triangle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_TriangleArray::BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_dtor

// @f4 0x14027e350
namespace ns_BSTScatterTableBase_dtor_utility {
// BSTScatterTableKernel_NoOpFunctor_NiPoint3_u_int destroys one element's embedded subobject.
void BSTScatterTableKernel_NoOpFunctor_NiPoint3_u_int(void* element, void* subobject);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* ptr10;
};

struct Owner
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    Element* elements;
};

void BSTScatterTableBase_dtor_utility(Owner* owner)
{
    Element* element = owner->elements;
    if (element)
    {
        uint32_t count = owner->count;
        if (count)
        {
            do
            {
                --count;
                if (element->ptr10)
                {
                    BSTScatterTableKernel_NoOpFunctor_NiPoint3_u_int(element, &element->unk0c);
                    element->ptr10 = nullptr;
                }
                element = reinterpret_cast<Element*>(reinterpret_cast<char*>(element) + 0x18);
            } while (count);
        }

        Element* base = owner->elements;
        if (MemoryManager_Instance_uiinitFence.owningThread != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, base, false);

        owner->count = 0;
        owner->unk08 = 0;
        owner->elements = nullptr;
        owner->unk0c = 0;
        return;
    }

    owner->count = 0;
    owner->unk08 = 0;
    owner->unk0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_utility

// @f4 0x14027e450
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_dtor_utility {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// Frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
hkArray<uint8_t, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(uint8_t)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_dtor_utility

// @f4 0x14027e4b0
namespace ns_hkArray_int_hkContainerHeapAllocator_dtor {
struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void FreeBuffer(void* buffer, int32_t bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct HavokIndexArray
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArray_int_hkContainerHeapAllocator_dtor(HavokIndexArray* array)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
    {
        const int32_t capacity = capacityAndFlags & 0x3fffffff;
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->FreeBuffer(array->entries, capacity * sizeof(*array->entries));
    }
    array->entries = 0;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_dtor

// @f4 0x14027e510
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_dtor {
// Empties an hkArray of 16-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element16
{
    uint64_t first;
    uint64_t second;
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_dtor();

    Element16* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_dtor()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element16));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_dtor

// @f4 0x14027e570
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkVector4f_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_dtor

// @f4 0x14027e610
namespace ns_hkGeometry_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* hkBaseObject_vftable[];struct Object{void* vtable;void* field08;ArrayStorage first;ArrayStorage second;void hkGeometry_dtor();};void Object::hkGeometry_dtor(){second.release(16);first.release(16);vtable=hkBaseObject_vftable;}
}   // namespace ns_hkGeometry_dtor

// @f4 0x14027e6c0
namespace ns_hkGeometry_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkGeometry_operator_delete(uint64_t a2);
};

void Cls::hkGeometry_operator_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget* tgt = *(DispatchTarget**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace ns_hkGeometry_operator_delete

// @f4 0x14027e8c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_utility {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_utility(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_utility

// @f4 0x14027e910
namespace ns_hkGeometry_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    uint16_t m_referenceCount;   // 08
    uint16_t m_memSize;          // 0a
    uint32_t m_pad0c;
};
class hkGeometry : public hkReferencedObject {
public:
    virtual ~hkGeometry();
    void* hkGeometry_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
    hkArray<float> m_vertices;    // 10 (hkVector4f)
    hkArray<int> m_triangles;     // 20 (Triangle)
};

// unnamed: hkGeometry scalar deleting destructor
void* hkGeometry::hkGeometry_scalar_deleting_dtor(unsigned flags) {
    this->hkGeometry::~hkGeometry();
    if (flags & 1)
        hkGeometry::operator delete(this, sizeof(hkGeometry));
    return this;
}
}   // namespace ns_hkGeometry_scalar_deleting_dtor

// @f4 0x14027e970
namespace ns_BSTArray_int_BSTArrayHeapAllocator_Add_utility {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(int&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t IntArray::Add(int&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(int));
    new (&static_cast<int*>(data)[index]) int(static_cast<int&&>(item));
    return index;
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_Add_utility

// @f4 0x14027e9d0
namespace ns_BSTArray_int_BSTArrayHeapAllocator_Add_utility_2 {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t BSTArray_int_BSTArrayHeapAllocator_Add(UInt32Array* array, const uint32_t* value)
{
    return array->PushBack(*value);
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_Add_utility_2

// @f4 0x14027ea30
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_Add {
namespace NVFlex
{
// src: RTTI (the pinned-memory block of a BSTArray)
class PinnedArrayAllocator
{
public:
    void*    data;
    uint32_t capacity;
};
}

// src: modding community (BSTArray of 4-byte elements on pinned memory)
class BSTArray_14027ea30 : public NVFlex::PinnedArrayAllocator, public BSTArrayBase
{
public:
    uint32_t BSTArray_int_NVFlex_PinnedArrayAllocator_Add();
};

// Adds one uninitialised element; returns its index (0xFFFFFFFF on failure).
uint32_t BSTArray_14027ea30::BSTArray_int_NVFlex_PinnedArrayAllocator_Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> functor(this);
    return AddUninitialized(functor, currentCapacity, 4);
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_Add

// @f4 0x14027ea70
namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_Add {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_FlexCollisionGeometry_NVFlex_PinnedArrayAllocator_Add

// @f4 0x14027eab0
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_Add {
// src: modding community (Buffout 4 PDB)
namespace NVFlex {
// A BSTArray block in pinned memory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (like the
// heap allocator: the data at +0, the capacity at +8)
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}

// NVFlex::Quaternion  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct NVFlexQuaternion {
    NVFlexQuaternion() : first(0), second(0) {}

    uint64_t first;  // src: reasoned (16 bytes, cleared)
    uint64_t second;
};

// BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>
struct NVFlexQuaternionArray : NVFlex::PinnedArrayAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t NVFlexQuaternionArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlexQuaternion));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlexQuaternion*>(data)[index]) NVFlexQuaternion;
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_Add

// @f4 0x14027eb10
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_Add {
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct Element {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Array {
    Element* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" uint32_t BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_Add(Array* self, Element* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->base, functor, self->capacity, 0xc);
    Element* dest = reinterpret_cast<Element*>(
        reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 0xc);
    if (dest != nullptr) {
        dest->unk00 = item->unk00;
        dest->unk04 = item->unk04;
        dest->unk08 = item->unk08;
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_Add

// @f4 0x14027eb80
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_utility {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPoint3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiPoint3Array::Add(const NiPoint3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Add_utility

// @f4 0x14027ec00
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_Add {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_Add

// @f4 0x14027ec40
namespace ns_BSTArray_int_BSTArrayHeapAllocator_AddUninitialized {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IntArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(int) */);
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14027ec80
namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace ns_BSTArray_int_NVFlex_PinnedArrayAllocator_AddUninitialized

// @f4 0x14027ecc0
namespace ns_BSTArray_AddUninitialized_utility {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_utility

// @f4 0x14027ed00
namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_NVFlex_Quaternion_NVFlex_PinnedArrayAllocator_AddUninitialized

// @f4 0x14027ed40
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_Triangle;  // NVFlex::Triangle

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_TriangleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NVFlex::Triangle) */);
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14027ed80
namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTArrayAllocatorFunctor_NVFlex_PinnedArrayAllocator_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace ns_BSTArray_NiPoint4_NVFlex_PinnedArrayAllocator_AddUninitialized

// @f4 0x14027edc0
namespace ns_BSTScatterTableHeapAllocator_Allocate_utility {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_utility

// @f4 0x14027ee10
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_Clear {
struct NVFlex_Triangle;  // NVFlex::Triangle

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_TriangleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_Clear

// @f4 0x14027ee70
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems {
namespace NVFlex
{
    struct Triangle
    {
        int vertices[3];     // -1: not set

        Triangle()
        {
            vertices[0] = -1;
            vertices[1] = -1;
            vertices[2] = -1;
        }
    };
}

struct TriangleArrayData
{
    NVFlex::Triangle* items;     // 0x00
};

// Builds new triangles in place; called by the SetSize function of the triangle array when it grows.
void BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems(TriangleArrayData* triangles, unsigned int first, unsigned int count)
{
    NVFlex::Triangle* triangle = triangles->items + first;
    for (unsigned int i = 0; i < count; ++i, ++triangle)
        new (triangle) NVFlex::Triangle();
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x14027eee0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_utility {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_utility(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_utility

// @f4 0x14027ef40
namespace ns_BSTHashMapBase_GetAt_NiPoint3_u_int {
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t& hash, const void* data, uint32_t size, uint32_t seed) throw();   // BSCRC32::GenerateCRC

struct Entry;

struct ScatterTable
{
    bool BSTScatterTableKernel_GetAt_utility(Entry* entries, uint32_t hash, const NiPoint3& key, uint32_t& value) const throw();   // GetAt

    char pad00[0x20];
    Entry* entries;           // 0x20
};

class HashMap
{
public:
    bool BSTHashMapBase_GetAt_NiPoint3_u_int(const NiPoint3& key, uint32_t& value) const;

    char pad00[8];
    ScatterTable table;       // 0x08
};

bool HashMap::BSTHashMapBase_GetAt_NiPoint3_u_int(const NiPoint3& key, uint32_t& value) const
{
    const ScatterTable* scatter = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(hash, &key, sizeof(NiPoint3), 0);
    return scatter->BSTScatterTableKernel_GetAt_utility(scatter->entries, hash, key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_NiPoint3_u_int

// @f4 0x1429be630
namespace ns_init_DEG_15_utility {
extern float DEG_1_utility;
extern float real_41700000;
extern float DEG_15_utility;

void init_DEG_15_utility()
{
	DEG_15_utility = real_41700000 * DEG_1_utility;
}
}   // namespace ns_init_DEG_15_utility

// @f4 0x1429be650
namespace ns_init_DEG_1_utility {
extern float DEG_TO_RAD_utility;
extern float DEG_1_utility;

void init_DEG_1_utility()
{
    DEG_1_utility = DEG_TO_RAD_utility;
}
}   // namespace ns_init_DEG_1_utility

// @f4 0x1429be670
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_utility {
extern unsigned char EmptyIdentifierSC_utility[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_utility()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_utility, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_utility

// @f4 0x1429be680
namespace ns_init_bhkConvert_fBS2HkScaleSC_utility {
extern float fHk2BSScaleSC_utility;
extern float fBS2HkScaleSC_utility;

float init_bhkConvert_fBS2HkScaleSC_utility()
{
    fBS2HkScaleSC_utility = 1.0f / fHk2BSScaleSC_utility;
    return 1.0f / fHk2BSScaleSC_utility;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_utility

// @f4 0x1429be6a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_utility {
extern float DEG_15_utility;
extern float fMaxAngleToConsiderForwardC_utility;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_utility()
{
    fMaxAngleToConsiderForwardC_utility = DEG_15_utility;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_utility

// @f4 0x1429be6c0
namespace ns_init_Movement_Constants_fSmallAngleS_utility {
extern float DEG_1_utility;
extern float fSmallAngleS_utility;

void init_Movement_Constants_fSmallAngleS_utility()
{
    fSmallAngleS_utility = DEG_1_utility;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_utility

// @f4 0x1429be6e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_utility {
extern float DEG_1_utility;
extern float fSmallAngleSpeedS_utility;

void init_Movement_Constants_fSmallAngleSpeedS_utility()
{
    fSmallAngleSpeedS_utility = DEG_1_utility;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_utility

// @f4 0x1429be700
namespace ns_init_bhkConvert_vBS2HkScaleSC_utility {
extern "C" float fBS2HkScaleSC_utility;
extern "C" float vBS2HkScaleSC_utility;
extern "C" float vBS2HkScaleSC_m128_f32_1_utility;
extern "C" float vBS2HkScaleSC_m128_f32_2_utility;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_utility()
{
    float v = fBS2HkScaleSC_utility;
    vBS2HkScaleSC_utility = v;
    vBS2HkScaleSC_m128_f32_1_utility = v;
    vBS2HkScaleSC_m128_f32_2_utility = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_utility

// @f4 0x1429be730
namespace ns_init_bhkConvert_vHk2BSScaleSC_utility {
extern "C" float fHk2BSScaleSC_utility;
extern "C" float vHk2BSScaleSC_utility;
extern "C" float vHk2BSScaleSC_m128_f32_1_utility;
extern "C" float vHk2BSScaleSC_m128_f32_2_utility;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_utility()
{
    float v = fHk2BSScaleSC_utility;
    vHk2BSScaleSC_utility = v;
    vHk2BSScaleSC_m128_f32_1_utility = v;
    vHk2BSScaleSC_m128_f32_2_utility = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_utility

// @f4 0x142b61690
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_utility {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_utility

// @f4 0x142b61750
namespace ns_atexit_NVFlex_convertCompressedMeshShape_vertexToIndexMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char vertexToIndexMap_at_8;
void BSTScatterTableBase_dtor_utility(void *object);

void atexit_NVFlex_convertCompressedMeshShape_vertexToIndexMap() { BSTScatterTableBase_dtor_utility(&vertexToIndexMap_at_8); }
}   // namespace ns_atexit_NVFlex_convertCompressedMeshShape_vertexToIndexMap
