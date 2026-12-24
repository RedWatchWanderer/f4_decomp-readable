// Functions of Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1414dc4b0
namespace ns_hknpPhysicsSystemData_findBodyByName {
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t key;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Item* items;
    int32_t count;
    int32_t unk4c;
};

int hkString_strCmp(uint64_t key, void* context);

int32_t* hknpPhysicsSystemData_findBodyByName(Container* container, int32_t* result, void* context)
{
    int index = 0;
    if (container->count > 0)
    {
        do
        {
            uint64_t key = container->items[index].key & ~1ull;
            int compare;
            if (key != 0)
            {
                if (context != 0)
                    compare = hkString_strCmp(key, context);
                else
                    compare = 1;
            }
            else
                compare = context ? -1 : 0;
            if (compare == 0)
            {
                *result = index;
                return result;
            }
            ++index;
        } while (index < container->count);
    }
    *result = 0x7fffffff;
    return result;
}
}   // namespace ns_hknpPhysicsSystemData_findBodyByName

// @f4 0x1414dc8f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSystemData_removeMotionProperty {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeMotionProperty@hknpPhysicsSystemData@@QEAAXUhknpMotionPropertiesId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/PhysicsSystem/hknpPhysicsSystem.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkAabb16;
class hkLocalFrame;
class hkRefCountedProperties;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCollisionDispatchType;
struct hknpCollisionFlags;
class hknpConstraint;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpPhysicsSystemData;
class hknpShape;
class hknpSurfaceVelocity;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	void removeMotionProperty(hknpMotionPropertiesId propertyId);
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
class hknpMotionProperties
{
public:
	enum FlagsEnum {};
	unsigned int m_isExclusive;
	hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedThreshold;
	float m_solverStabilizationSpeedReduction;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	unsigned char m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
void hknpPhysicsSystemData::removeMotionProperty(hknpMotionPropertiesId propertyId)
{
    if (propertyId.value() == 0xffff)
    {
        return;
    }
    int id = (int)propertyId.value();
    hknpMotionPropertiesId lastId((int)(unsigned short)(m_motionProperties.getSize() - 1));
    for (int i = m_motionCinfos.getSize() - 1; i >= 0; i--)
    {
        if (m_motionCinfos[i].m_motionPropertiesId == lastId)
        {
            m_motionCinfos[i].m_motionPropertiesId = propertyId;
        }
    }
    m_motionProperties.popBack();
    if (m_motionProperties.getSize() != id)
    {
        hkMemUtil::memCpyOneAligned<64, 8>(&m_motionProperties[id], &m_motionProperties[m_motionProperties.getSize()]);
    }
}
}   // namespace ns_hknpPhysicsSystemData_removeMotionProperty
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dc990
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSystemData_removeMaterial {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeMaterial@hknpPhysicsSystemData@@QEAAXUhknpMaterialId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/PhysicsSystem/hknpPhysicsSystem.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkAabb16;
class hkLocalFrame;
class hkRefCountedProperties;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCollisionDispatchType;
struct hknpCollisionFlags;
class hknpConstraint;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpPhysicsSystemData;
class hknpShape;
class hknpSurfaceVelocity;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	void removeMaterial(hknpMaterialId materialId);
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
class hknpMaterial
{
public:
	enum CombinePolicy {};
	enum MassChangerCategory {};
	enum TriggerType {};
	hkStringPtr m_name;
	unsigned int m_isExclusive;
	hknpCollisionFlags m_flags;
	hkEnum<hknpMaterial::TriggerType,unsigned char> m_triggerType;
	hkUFloat8 m_triggerManifoldTolerance;
	hkHalf m_dynamicFriction;
	hkHalf m_staticFriction;
	hkHalf m_restitution;
	hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_frictionCombinePolicy;
	hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_restitutionCombinePolicy;
	hkHalf m_weldingTolerance;
	float m_maxContactImpulse;
	float m_fractionOfClippedImpulseToApply;
	hkEnum<hknpMaterial::MassChangerCategory,unsigned char> m_massChangerCategory;
	hkHalf m_massChangerHeavyObjectFactor;
	hkHalf m_softContactForceFactor;
	hkHalf m_softContactDampFactor;
	hkUFloat8 m_softContactSeperationVelocity;
	hknpSurfaceVelocity* m_surfaceVelocity;
	hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
	unsigned __int64 m_userData;
	hkBool m_isShared;
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
void hknpPhysicsSystemData::removeMaterial(hknpMaterialId materialId)
{
    if (materialId.value() == 0xffff)
    {
        return;
    }
    int id = (int)materialId.value();
    hknpMaterialId lastId((int)(unsigned short)(m_materials.getSize() - 1));
    for (int i = m_bodyCinfos.getSize() - 1; i >= 0; i--)
    {
        if (m_bodyCinfos[i].m_materialId == lastId)
        {
            m_bodyCinfos[i].m_materialId = materialId;
        }
    }
    m_materials.removeAt(id);
}
}   // namespace ns_hknpPhysicsSystemData_removeMaterial
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dca70
namespace ns_hknpPhysicsSystemData_removeConstraint {
struct HkReferencedObject
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void vf2();
    unsigned int m8;
    virtual void vf3();
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

static __forceinline void Help_1(uint64_t*& dst, uint64_t*& src, int64_t& count)
{
    *dst = *src;
    dst = dst + 1;
    src = src + 1;
    count = count - 1;
}

static inline void Help_2(uint64_t*& dst, uint64_t* arr2, uint64_t r14, uint64_t* src)
{
    dst = (uint64_t*)((uint8_t*)arr2 + r14);
    int64_t count = 3;
    do
    {
        Help_1(dst, src, count);
    } while (count != 0);
}

void hknpPhysicsSystemData_removeConstraint(void* a1, int a2)
{
    uint64_t* rsi = *(uint64_t**)(0x50 + (uint8_t*)a1);

    uint64_t idx3;
    int rdi = a2;
    idx3 = (uint64_t)rdi + (uint64_t)rdi * 2;
    uint64_t r14 = 8 * idx3;
    {
      uint64_t ref = rsi[idx3];
      if (ref != 0)
      {
          HkRemoveReference((void*)ref);
      }
    }
    *(uint64_t*)((uint8_t*)rsi + r14) = 0;
    *(int*)((uint8_t*)a1 + 0x58) = *(int*)(0x58 + (uint8_t*)a1) - 1;
    int newSize = *(int*)((uint8_t*)a1 + 0x58);
    if (newSize != rdi)
    {

        uint64_t* arr2 = *(uint64_t**)((uint8_t*)a1 + 0x50);
        uint64_t* r8 = arr2 + ((int64_t)newSize + (int64_t)newSize * 2);
        uint64_t* src = r8;
        uint64_t* dst;
        Help_2(dst, arr2, r14, src);
    }
}
}   // namespace ns_hknpPhysicsSystemData_removeConstraint

// @f4 0x1414e0040
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkBitField_ctor_int_hkBitFieldValue_Initialized {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufAlloc is slot 3)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    // Takes a buffer without checks.  src: reasoned
    HK_FORCE_INLINE void _setDataUnchecked(T* ptr, int size, int capacityAndFlags)
    {
        m_data = ptr;
        m_size = size;
        m_capacityAndFlags = capacityAndFlags;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    // Makes an array of n elements.  src: reasoned
    HK_FORCE_INLINE explicit hkArray(int capacity)
    {
        const int n = capacity;
        T* p = 0;
        if (n) {
            int numBytes = n * (int)sizeof(T);
            p = static_cast<T*>(Allocator::get().bufAlloc(numBytes));
            capacity = numBytes / (int)sizeof(T);
        }
        this->_setDataUnchecked(p, n, capacity ? capacity : hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    }
    // Copies n elements.  src: reasoned
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            *dst++ = *src++;
    }
    // Resizes the array.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        if (this->getCapacity() < n) {
            int capacity = 2 * this->getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &this->m_data, n < capacity ? capacity : n, sizeof(T));
        }
        this->m_size = n;
    }
};

// The words of a bit field and its bit count.  src: PC_PDB_2019 (class name)
template <class ArrayType>
class hkBitFieldStorage {
public:
    static HK_FORCE_INLINE int getNumWords(int numBits) { return (numBits + 31) >> 5; }

    HK_FORCE_INLINE explicit hkBitFieldStorage(int numBits)
        : m_words(getNumWords(numBits)), m_numBits(numBits)
    {
        m_words.setSize(getNumWords(numBits));
    }

    ArrayType m_words;
    int m_numBits;
};

// The operations of a bit field over its storage.  src: PC_PDB_2019 (class name)
template <class Storage>
class hkBitFieldBase {
public:
    HK_FORCE_INLINE explicit hkBitFieldBase(int numBits) : m_storage(numBits) {}

    // Sets every bit to the value.  src: reasoned
    HK_FORCE_INLINE void assignAll(int value)
    {
        const int last = m_storage.m_words.getSize() - 1;
        if (last >= 0) {
            unsigned int* words = m_storage.m_words.m_data;
            const unsigned int fill = (unsigned int)(-value);
            for (unsigned int i = 0; i <= (unsigned int)last; i++) {
                words[i] = fill;
            }
        }
    }

    Storage m_storage;
};

// The value every bit of a new bit field starts with.  src: PC_PDB_2019 (struct name)
struct hkBitFieldValue {
    // src: reasoned
    enum Initialized { ZERO = 0, ONE = 1 };
};

// A resizable set of bits stored in 32-bit words.  src: PC_PDB_2019 (class name and base of 0x141db1d50)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    hkBitField(int numBits, hkBitFieldValue::Initialized initialValue);
};

// Makes a field of numBits bits, all set to the value.
// src: PC_PDB_2019 0x1414e0040
hkBitField::hkBitField(int numBits, hkBitFieldValue::Initialized initialValue)
    : hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >(numBits)
{
    assignAll(initialValue);
}
}   // namespace ns_hkBitField_ctor_int_hkBitFieldValue_Initialized
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414e0130
namespace ns_hknpMotionProperties_ctor_hknpMotionPropertiesId_Preset {
struct Object;

struct Object
{
    int m0; // +0x0
};

void hknpMotionProperties_setPreset(Object*, void*, float, float);

void* hknpMotionProperties_ctor_hknpMotionPropertiesId_Preset(Object* apArg1, void* apArg2)
{
    apArg1->m0 = 0;
    hknpMotionProperties_setPreset(apArg1, apArg2, 9.81f, 1.0f);
    return apArg1;
}
}   // namespace ns_hknpMotionProperties_ctor_hknpMotionPropertiesId_Preset

// @f4 0x1414e0170
namespace ns_hkArray_dtor_hknpPhysicsSystem {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hknpPhysicsSystem(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_hknpPhysicsSystem

// @f4 0x1414e01d0
namespace ns_hkArray_hknpMaterialId_hkContainerTempAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpMaterialId { uint16_t m_value; };

// src: PC_PDB_2019 0x1414e01d0
template hkArray<hknpMaterialId, hkContainerTempAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpMaterialId_hkContainerTempAllocator_dtor

// @f4 0x1414e0230
namespace ns_hkArray_hknpMotionId_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1414e0230)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpMotionId_hkContainerTempAllocator_dtor

// @f4 0x1414e0290
namespace ns_hkArray_hknpMotionPropertiesId_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x1414e0290
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hknpMotionPropertiesId;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414e0290
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414e0290
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpMotionPropertiesId_hkContainerTempAllocator_dtor

// @f4 0x1414e04b0
namespace ns_hkRefPtr_hknpPhysicsSystemData_dtor_hknpPhysicsSystem {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystemData_dtor_hknpPhysicsSystem

// @f4 0x1414e0510
namespace ns_hkRefPtr_hknpWorld_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpWorld_dtor

// @f4 0x1414e0570
namespace ns_hknpPhysicsSystem_operator_delete {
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

void hknpPhysicsSystem_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpPhysicsSystem_operator_delete

// @f4 0x1414e0a90
#pragma push_macro("s_alloc")
namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_operator_assign {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

class hknpMotionProperties { __m128 m_data[4]; };
typedef hkArray<hknpMotionProperties,hkContainerHeapAllocator> Arr;

// src: PC_PDB_2019 0x1414e0a90
Arr& hkArray_hknpMotionProperties_hkContainerHeapAllocator_operator_assign(Arr* self, Arr const& a) { *self = a; return *self; }
}   // namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_operator_assign
#pragma pop_macro("s_alloc")

// @f4 0x1414e0ba0
namespace ns_hkRefPtr_hkpConstraintData_operator_assign_hkRefPtr_hkpConstraintData {
// hkRefPtr<hkpConstraintData>::operator=  // src: PDB 1.10.155 0x1414e0ba0

static short AtomicIncrement16(short* value)
{
    long* pair = reinterpret_cast<long*>(value);
    long oldValue;
    long newValue;
    do
    {
        oldValue = *pair;
        newValue = (oldValue & 0xFFFF0000L) | ((oldValue + 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(pair, newValue, oldValue) != oldValue);
    return static_cast<short>(newValue);
}

static short AtomicDecrement16(short* value)
{
    long* pair = reinterpret_cast<long*>(value);
    long oldValue;
    long newValue;
    do
    {
        oldValue = *pair;
        newValue = (oldValue & 0xFFFF0000L) | ((oldValue - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(pair, newValue, oldValue) != oldValue);
    return static_cast<short>(newValue);
}

struct hkReferencedObject
{
    virtual void Unused0() {}
    virtual void Unused1() {}
    virtual void Unused2() {}
    virtual void DeleteThis() {}

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            AtomicIncrement16(&m_referenceCount);
        }
    }

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            if (AtomicDecrement16(&m_referenceCount) == 0)
            {
                const_cast<hkReferencedObject*>(this)->DeleteThis();
            }
        }
    }

    mutable short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

struct hkpConstraintData : hkReferencedObject
{
};

void hkRefPtr_hkpConstraintData_operator_assign(hkpConstraintData** self, hkpConstraintData* const* other)
{
    if (*other)
    {
        (*other)->addReference();
    }
    if (*self)
    {
        (*self)->removeReference();
    }
    *self = *other;
}
}   // namespace ns_hkRefPtr_hkpConstraintData_operator_assign_hkRefPtr_hkpConstraintData

// @f4 0x1414e0c40
namespace ns_hkRefPtr_hkpConstraintData_operator_assign_hkpConstraintData {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkReferencedObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    void addReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }
    void removeReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
            {
                vf3();
            }
        }
    }
    unsigned int m_memSizeAndRefCount;
};

class hkpConstraintData : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    void operator=(T* e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1414e0c40
template <>
void hkRefPtr<hkpConstraintData>::operator=(hkpConstraintData* e)
{
    if (e != 0)
    {
        e->addReference();
    }
    if (m_pntr != 0)
    {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkpConstraintData_operator_assign_hkpConstraintData

// @f4 0x1414e0e40
namespace ns_hknpPhysicsSystem_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpPhysicsSystem_dtor(void* self);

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
    hknpPhysicsSystem_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpPhysicsSystem_scalar_deleting_dtor

// @f4 0x1414e0ea0
namespace ns_hkArrayBase_clearAndDeallocate_hknpPhysicsSystem {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpConstraintIdDiscriminant {};
template <class T, T INVALID, class D> struct hkHandle { T m_value; };
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: PC_PDB_2019 0x1414e0ea0
template <>
void hkArrayBase<hknpConstraintId>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(hknpConstraintId));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpPhysicsSystem

// @f4 0x1414e0f00
namespace ns_hkArrayBase_hknpMaterialId_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

struct hknpMaterialId
{
    uint16_t m_value;
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1414e0f00
template <>
void hkArrayBase<hknpMaterialId>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hknpMaterialId));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpMaterialId_clearAndDeallocate

// @f4 0x1414e0f60
namespace ns_hkArrayBase_hknpMotionId_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1414e0f60)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpMotionId_clearAndDeallocate

// @f4 0x1414e0fc0
namespace ns_hkArrayBase_hknpMotionPropertiesId_clearAndDeallocate {
// src: PC_PDB_2019 0x1414e0fc0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct StandIn
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1414e0fc0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<StandIn>;
}   // namespace ns_hkArrayBase_hknpMotionPropertiesId_clearAndDeallocate
