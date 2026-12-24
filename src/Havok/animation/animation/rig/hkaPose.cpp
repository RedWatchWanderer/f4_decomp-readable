// Functions of Havok/animation/animation/rig/hkaPose in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1418bd750
namespace ns_hkaPose_accessSyncedPoseLocalSpace {
void hkaPose_syncLocalSpace(void*);
void hkaPose_accessUnsyncedPoseLocalSpace(void*);

void hkaPose_accessSyncedPoseLocalSpace(void* apArg1)
{
    hkaPose_syncLocalSpace(apArg1);
    hkaPose_accessUnsyncedPoseLocalSpace(apArg1);
}
}   // namespace ns_hkaPose_accessSyncedPoseLocalSpace

// @f4 0x1418bd780
namespace ns_hkaPose_accessSyncedPoseModelSpace {
void hkaPose_syncModelSpace(void*);
void hkaPose_accessUnsyncedPoseModelSpace(void*);

void hkaPose_accessSyncedPoseModelSpace(void* apArg1)
{
    hkaPose_syncModelSpace(apArg1);
    hkaPose_accessUnsyncedPoseModelSpace(apArg1);
}
}   // namespace ns_hkaPose_accessSyncedPoseModelSpace

// @f4 0x1418bd7b0
namespace ns_hkaPose_accessUnsyncedPoseLocalSpace {
struct Inner
{
    char unk00[0x30];
    int count;
};

struct Owner
{
    Inner* inner;
    char unk08[0x20];
    int* items;
    char unk30[0x08];
    uint8_t flag38;
    uint8_t flag39;
};

Owner* hkaPose_accessUnsyncedPoseLocalSpace(Owner* owner)
{
    int count = owner->inner->count;
    for (int i = 0; i < count; ++i)
        owner->items[i] = 2;
    owner->flag38 = 0;
    owner->flag39 = 1;
    return (Owner*)((char*)owner + 8);
}
}   // namespace ns_hkaPose_accessUnsyncedPoseLocalSpace

// @f4 0x1418bd7f0
namespace ns_hkaPose_accessUnsyncedPoseModelSpace {
class hkQsTransformf;
struct hkContainerHeapAllocator;

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton {
public:
    uint8_t pad00[0x30];
    int m_numBones;
};

class hkaPose {
public:
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_localPose;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_modelPose;
    hkArray<unsigned int, hkContainerHeapAllocator> m_boneFlags;
    bool m_modelInSync;
    bool m_localInSync;

    hkArray<hkQsTransformf, hkContainerHeapAllocator>& accessUnsyncedPoseModelSpace();
};

// src: PC_PDB_2019 0x1418bd7f0
hkArray<hkQsTransformf, hkContainerHeapAllocator>& hkaPose::accessUnsyncedPoseModelSpace() {
    int numBones = m_skeleton->m_numBones;
    for (int i = 0; i < numBones; ++i) {
        m_boneFlags.m_data[i] = 1;
    }
    m_modelInSync = true;
    m_localInSync = false;
    return m_modelPose;
}
}   // namespace ns_hkaPose_accessUnsyncedPoseModelSpace

// @f4 0x1418bd830
namespace ns_hkaPose_setToReferencePose {
class hkaBone;

// Havok 2014.1 hkaSkeleton.h
class hkaSkeleton : public hkReferencedObject
{
	public:
		hkStringPtr m_name;
		hkArray<hkInt16> m_parentIndices;
		hkArray<hkaBone> m_bones;
		hkArray<hkQsTransform> m_referencePose;
		hkArray<hkReal> m_referenceFloats;
		hkArray<hkStringPtr> m_floatSlots;
};

// Havok 2014.1 hkaPose.h
class hkaPose
{
	public:
		void setToReferencePose();

		typedef hkUint32 hkaPoseFlag;

		const hkaSkeleton* m_skeleton;
		mutable hkArray<hkQsTransform> m_localPose;
		mutable hkArray<hkQsTransform> m_modelPose;
		mutable hkArray<hkaPoseFlag> m_boneFlags;
		mutable hkBool m_modelInSync;
		mutable hkBool m_localInSync;
		hkArray<hkReal> m_floatSlotValues;

		enum
		{
			F_BONE_LOCAL_DIRTY = 0x1,
			F_BONE_MODEL_DIRTY = 0x2,
		};
};

// src: PC_PDB_2019 0x1418bd830
void hkaPose::setToReferencePose()
{
	hkString::memCpy16(m_localPose.begin(), m_skeleton->m_referencePose.begin(), m_skeleton->m_bones.getSize() * (sizeof(hkQsTransform) / 16));

	for (int i = 0; i < m_skeleton->m_bones.getSize(); i++)
	{
		m_boneFlags[i] = F_BONE_MODEL_DIRTY;
	}

	m_modelInSync = false;
	m_localInSync = true;

	for (int f = 0; f < m_skeleton->m_floatSlots.getSize(); f++)
	{
		m_floatSlotValues[f] = 0.0f;
	}
}
}   // namespace ns_hkaPose_setToReferencePose

// @f4 0x1418bd8d0
namespace ns_hkaPose_enforceSkeletonConstraintsLocalSpace {
// Havok 2014.1 hkaBone.h
class hkaBone
{
	public:
		hkStringPtr m_name;
		hkBool m_lockTranslation;
};

// Havok 2014.1 hkaSkeleton.h
class hkaSkeleton : public hkReferencedObject
{
	public:
		hkStringPtr m_name;
		hkArray<hkInt16> m_parentIndices;
		hkArray<hkaBone> m_bones;
		hkArray<hkQsTransform> m_referencePose;
		hkArray<hkReal> m_referenceFloats;
		hkArray<hkStringPtr> m_floatSlots;
};

// Havok 2014.1 hkaPose.h
class hkaPose
{
	public:
		void syncLocalSpace() const;
		void enforceSkeletonConstraintsLocalSpace();

	private:
		typedef hkUint32 hkaPoseFlag;

		const hkaSkeleton* m_skeleton;
		mutable hkArray<hkQsTransform> m_localPose;
		mutable hkArray<hkQsTransform> m_modelPose;
		mutable hkArray<hkaPoseFlag> m_boneFlags;
		mutable hkBool m_modelInSync;
		mutable hkBool m_localInSync;
		hkArray<hkReal> m_floatSlotValues;

		enum
		{
			F_BONE_LOCAL_DIRTY = 0x1,
			F_BONE_MODEL_DIRTY = 0x2,
			F_BONE_INTERNAL_FLAG1 = 0x4,
			F_BONE_INTERNAL_FLAG2 = 0x8,
			F_BONE_INTERNAL_FLAG3 = 0x10,
			M_BONE_INTERNAL_FLAGS = F_BONE_INTERNAL_FLAG1 | F_BONE_INTERNAL_FLAG2 | F_BONE_INTERNAL_FLAG3
		};

		// Havok 2014.1 hkaPose.inl
		__forceinline int isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const
		{
			return m_boneFlags[boneIdx] & enumToCheck;
		}

		__forceinline void setFlag(int boneIdx, hkaPoseFlag enumToCheck) const
		{
			m_boneFlags[boneIdx] |= enumToCheck;
		}

		__forceinline void clearInternalFlags() const
		{
			const int numBones = m_boneFlags.getSize();
			for (int i = 0; i < numBones; ++i)
			{
				m_boneFlags[i] &= (~M_BONE_INTERNAL_FLAGS);
			}
		}
};

// src: PC_PDB_2019 0x1418bd8d0
void hkaPose::enforceSkeletonConstraintsLocalSpace()
{
	const int numBones = m_skeleton->m_bones.getSize();

	syncLocalSpace();

	for (int boneIdx = 0; boneIdx < numBones; boneIdx++)
	{
		const hkaBone& bone = m_skeleton->m_bones[boneIdx];
		if (bone.m_lockTranslation)
		{
			m_localPose[boneIdx].m_translation = m_skeleton->m_referencePose[boneIdx].m_translation;
			setFlag(boneIdx, F_BONE_MODEL_DIRTY);
			setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
		}
		else
		{
			const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
			if ((parentIdx != -1) && isFlagOn(parentIdx, F_BONE_INTERNAL_FLAG1))
			{
				setFlag(boneIdx, F_BONE_MODEL_DIRTY);
				setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
			}
		}
	}

	clearInternalFlags();
}
}   // namespace ns_hkaPose_enforceSkeletonConstraintsLocalSpace

// @f4 0x1418bd9a0
namespace ns_hkaPose_enforceSkeletonConstraintsModelSpace {
struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

class hkaPose {
public:
    void syncModelSpace() const;
    void enforceSkeletonConstraintsModelSpace();

private:
    enum BoneFlags {
        F_BONE_LOCAL_DIRTY = 1,
        F_BONE_TRANSLATION_CHANGED = 4,
        F_BONE_TEMPORARY_MASK = 0x1c
    };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
};

extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0; // Broadcast 0.5 in the Havok SIMD constant table.

static inline void rotateDirection(hkVector4f& result, hkQuaternionfParameter rotation, hkVector4fParameter direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    hkSimdFloat32 half;
    half.m_real = g_vectorfConstants_18_m128_f32_0;
    const hkSimdFloat32 realScale = real * real - half;
    hkVector4f halfResult;
    halfResult.setMul(direction, realScale);
    halfResult.addMul(rotation.getImag(), rotation.getImag().dot<3>(direction));
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    halfResult.addMul(cross, real);
    result.setAdd(halfResult, halfResult);
}

// src: PC_PDB_2019 0x1418bd9a0
void hkaPose::enforceSkeletonConstraintsModelSpace()
{
    const int numBones = m_skeleton->m_bones.getSize();
    syncModelSpace();

    for (int bone = 0; bone < numBones; ++bone) {
        const hkInt16 parent = m_skeleton->m_parentIndices[bone];
        if (m_skeleton->m_bones[bone].m_lockTranslation) {
            const hkVector4f& referenceTranslation = m_skeleton->m_referencePose[bone].m_translation;
            if (parent != -1) {
                const hkQsTransformf& parentTransform = m_modelPose[parent];
                hkVector4f& translation = m_modelPose[bone].m_translation;
                rotateDirection(translation, parentTransform.m_rotation, referenceTranslation);
                hkVector4f modelTranslation = parentTransform.m_translation;
                modelTranslation.add(m_modelPose[bone].m_translation);
                m_modelPose[bone].m_translation = modelTranslation;
            } else {
                m_modelPose[bone].m_translation = referenceTranslation;
            }
            m_boneFlags[bone] |= F_BONE_LOCAL_DIRTY;
            m_boneFlags[bone] |= F_BONE_TRANSLATION_CHANGED;
        } else if (parent != -1 && (m_boneFlags[parent] & F_BONE_TRANSLATION_CHANGED)) {
            m_boneFlags[bone] |= F_BONE_LOCAL_DIRTY;
        }
    }

    const int numFlags = m_boneFlags.getSize();
    for (int bone = 0; bone < numFlags; ++bone) {
        m_boneFlags[bone] &= ~F_BONE_TEMPORARY_MASK;
    }
}
}   // namespace ns_hkaPose_enforceSkeletonConstraintsModelSpace

// @f4 0x1418bdb20
namespace ns_hkaPose_getModelSpaceAabb {
// src: PC_PDB_2019 0x1418bdb20
// The bounding box of a pose in the skeleton's model space: starts empty, makes sure the model pose is
// up to date, then grows over the translation of every bone's model-space transform.

extern __m128 g_vectorfConstants_33_m128_f32_0;    // FLT_MAX in every lane

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkAabb
{
public:
    hkVector4f m_min;   // 0x00
    hkVector4f m_max;   // 0x10

    void setEmpty()
    {
        // All corners at the largest finite value; the maximum corner is the minimum with every sign bit flipped.
        m_min.m_quad = g_vectorfConstants_33_m128_f32_0;

        __m128i signBits = _mm_setzero_si128();
        signBits = _mm_insert_epi16(signBits, 0x8000, 1);
        m_max.m_quad = _mm_xor_ps(m_min.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(signBits, 0)));
    }
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;    // 0x00
    hkVector4f m_rotation;       // 0x10
    hkVector4f m_scale;          // 0x20
};

template <typename T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                 // 0x00
    int m_size;                // 0x08
    int m_capacityAndFlags;    // 0x0c
};

struct hkBone;

class hkBool
{
public:
    char m_bool;
};

class hkaSkeleton
{
public:
    void* m_vtable;                             // 0x00
    int m_referenceCount;                       // 0x08
    int m_pad0c;                                // 0x0c
    const char* m_name;                         // 0x10
    hkArray<short> m_parentIndices;             // 0x18
    hkArray<hkBone> m_bones;                    // 0x28
    hkArray<hkQsTransformf> m_referencePose;    // 0x38
};

class hkaPose
{
public:
    void getModelSpaceAabb(hkAabb& aabbOut) const;
    void syncModelSpace() const;

    const hkaSkeleton* m_skeleton;              // 0x00
    hkArray<hkQsTransformf> m_localPose;        // 0x08
    hkArray<hkQsTransformf> m_modelPose;        // 0x18
    hkArray<unsigned int> m_boneFlags;          // 0x28
    hkBool m_modelInSync;                       // 0x38
    hkBool m_localInSync;                       // 0x39
    hkArray<float> m_floatSlotValues;           // 0x40
};

void hkaPose::getModelSpaceAabb(hkAabb& aabbOut) const
{
    aabbOut.setEmpty();

    const int numBones = m_skeleton->m_bones.m_size;

    syncModelSpace();

    for (int i = 0; i < numBones; ++i)
    {
        const hkVector4f& translation = m_modelPose[i].m_translation;
        aabbOut.m_min.m_quad = _mm_min_ps(aabbOut.m_min.m_quad, translation.m_quad);
        aabbOut.m_max.m_quad = _mm_max_ps(aabbOut.m_max.m_quad, translation.m_quad);
    }
}
}   // namespace ns_hkaPose_getModelSpaceAabb

// @f4 0x1418bdbc0
namespace ns_hkaPose_init {
// 0x1418bdbc0

extern char hkContainerHeapAllocator_s_alloc[];

struct hkaSkeleton {
    char pad00[0x30];
    int32_t numBones;
    char pad34[0x2c];
    int32_t numFloats;
};

class hkaPose {
public:
    const hkaSkeleton* skeleton;
    hkArrayBase<hkQsTransformf> modelPose;
    hkArrayBase<hkQsTransformf> localPose;
    hkArrayBase<uint32_t> boneFlags;
    char pad38[0x08];
    hkArrayBase<float> floatSlotValues;

    void setPoseLocalSpace(const hkArrayBase<hkQsTransformf>& pose);
    void setPoseModelSpace(const hkArrayBase<hkQsTransformf>& pose);
};

extern "C" void hkaPose_init(hkaPose* self, int32_t space, void*, const hkArrayBase<hkQsTransformf>& pose) {
    hkMemoryAllocator& alloc = *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    int32_t numBones = self->skeleton->numBones;
    self->localPose._setSize(alloc, numBones);
    self->modelPose._setSize(alloc, numBones);
    self->boneFlags._setSize(alloc, numBones);

    if (space == 1) {
        self->setPoseLocalSpace(pose);
    } else {
        self->setPoseModelSpace(pose);
    }

    int32_t numFloats = self->skeleton->numFloats;
    int32_t rounded = (numFloats + 3) & ~3;
    self->floatSlotValues._reserveExactly(alloc, rounded);
    self->floatSlotValues._setSize(alloc, self->skeleton->numFloats, 0.0f);
}
}   // namespace ns_hkaPose_init

// @f4 0x1418bdfa0
namespace ns_hkaPose_checkPoseValidity {
struct Flags {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t* flags;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint8_t unk33;
    uint8_t unk34;
    uint8_t unk35;
    uint8_t unk36;
    uint8_t unk37;
    uint8_t flag38;
    uint8_t flag39;
};

struct Header {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int32_t count30;
};

struct Result {
    uint8_t value;
};

Result* hkaPose_checkPoseValidity(Flags* obj, Result* result)
{
    Header* header = *(Header**)obj;
    int32_t count = header->count30;

    for (int32_t i = 0; i < count; ++i) {
        uint32_t f = obj->flags[i];
        if ((f & 1) && (f & 2)) {
            result->value = 0;
            return result;
        }
    }

    if (obj->flag39) {
        for (int32_t i = 0; i < count; ++i) {
            if (obj->flags[i] & 1) {
                result->value = 0;
                return result;
            }
        }
    }

    if (obj->flag38) {
        for (int32_t i = 0; i < count; ++i) {
            if (obj->flags[i] & 2) {
                result->value = 0;
                return result;
            }
        }
    }

    result->value = 1;
    return result;
}
}   // namespace ns_hkaPose_checkPoseValidity
