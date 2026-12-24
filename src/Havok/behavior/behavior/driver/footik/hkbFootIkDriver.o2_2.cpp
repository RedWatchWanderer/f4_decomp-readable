// Functions of Havok/behavior/behavior/driver/footik/hkbFootIkDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x14172a020
namespace ns_hkbCharacter_isCapableOf {
void hkbCharacter_clearUnsupportedBits(void* object, unsigned int* flags, void* extra);

struct Object {
    char unk00[0xd4];
    unsigned int flags;  // d4
};

// src: reasoned; true when all the mask bits are set in the flags hkbCharacter_clearUnsupportedBits computes. Name unknown.
bool hkbCharacter_isCapableOf(Object* object, unsigned int mask)
{
    unsigned int flags = object->flags;
    hkbCharacter_clearUnsupportedBits(object, &flags, 0);
    return (flags & mask) == mask;
}
}   // namespace ns_hkbCharacter_isCapableOf

// @f4 0x14172a060
namespace ns_hkaPose_makeAllChildrenLocalSpace {
// src: PC_PDB_2019 0x14172a060; Havok 2014.1.0 r1 Animation/Animation/Rig/hkaPose.h:97,101,203-240 & hkaPose.inl:86,99,134,189

class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;                 // +0x10
	hkArray<hkInt16> m_parentIndices;   // +0x18
	hkArray<hkaBone> m_bones;           // +0x28
};

class hkaPose
{
public:
	typedef hkQsTransformf hkQsTransform;

private:
	const hkQsTransform& calculateBoneModelSpace(int boneIdx) const;
	typedef hkUint32 hkaPoseFlag;

	const hkaSkeleton* m_skeleton;
	mutable hkArray<hkQsTransform> m_localPose;
	mutable hkArray<hkQsTransform> m_modelPose;
	mutable hkArray<hkaPoseFlag> m_boneFlags;
	mutable hkBool m_modelInSync;
	mutable hkBool m_localInSync;

	enum
	{
		F_BONE_LOCAL_DIRTY = 0x1,
		F_BONE_MODEL_DIRTY = 0x2,
		F_BONE_INTERNAL_FLAG1 = 0x4
	};

	// src: Havok 2014.1.0 r1 hkaPose.h:230-236 (HK_FORCE_INLINE)
	__forceinline int isFlagOn(int boneIdx, hkaPoseFlag f) const { return m_boneFlags[boneIdx] & f; }
	__forceinline void setFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] |= f; }
	__forceinline void clearFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] &= ~f; }
	__forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag f) const { return flag & f; }
	__forceinline void setFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag |= f; }
	__forceinline void clearFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag &= ~f; }

	// src: Havok 2014.1.0 r1 hkaPose.h:101 (HK_FORCE_INLINE), hkaPose.inl:86
	__forceinline const hkQsTransform& getBoneModelSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
			return m_modelPose[boneIdx];
		return calculateBoneModelSpace(boneIdx);
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:97 (HK_FORCE_INLINE), hkaPose.inl:99
	__forceinline const hkQsTransform& getBoneLocalSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
			return m_localPose[boneIdx];
		const hkQsTransform& modelFromBone = m_modelPose[boneIdx];
		const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
		if (parentIdx != -1)
		{
			const hkQsTransform& modelFromParent = getBoneModelSpace(parentIdx);
			m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
		}
		else
		{
			m_localPose[boneIdx] = modelFromBone;
		}
		clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
		return m_localPose[boneIdx];
	}

	void makeAllChildrenLocalSpace(int boneIdx) const;
};

// src: Havok 2014.1.0 r1 hkaPose.inl:134
void hkaPose::makeAllChildrenLocalSpace(int boneIdx) const
{
	const int numBones = m_skeleton->m_bones.getSize();
	setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		const hkInt16 parentId = m_skeleton->m_parentIndices[i];
		if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1))
		{
			getBoneLocalSpace(i);
			setFlag(i, F_BONE_INTERNAL_FLAG1);
			m_modelInSync = false;
		}
	}
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		hkaPoseFlag f = m_boneFlags[i];
		if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1))
		{
			setFlagExplicit(f, F_BONE_MODEL_DIRTY);
			clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
			m_boneFlags[i] = f;
		}
	}
}
}   // namespace ns_hkaPose_makeAllChildrenLocalSpace

// @f4 0x14172a380
namespace ns_hkaPose_setBoneLocalSpace {
// src: PC_PDB_2019 0x14172a380; Havok 2014.1.0 r1 Animation/Animation/Rig/hkaPose.h:97,101,203-240 & hkaPose.inl:86,99,134,189

class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;                 // +0x10
	hkArray<hkInt16> m_parentIndices;   // +0x18
	hkArray<hkaBone> m_bones;           // +0x28
};

class hkaPose
{
public:
	typedef hkQsTransformf hkQsTransform;
	void setBoneLocalSpace(int boneIdx, const hkQsTransform& boneLocal);

private:
	const hkQsTransform& calculateBoneModelSpace(int boneIdx) const;
	typedef hkUint32 hkaPoseFlag;

	const hkaSkeleton* m_skeleton;
	mutable hkArray<hkQsTransform> m_localPose;
	mutable hkArray<hkQsTransform> m_modelPose;
	mutable hkArray<hkaPoseFlag> m_boneFlags;
	mutable hkBool m_modelInSync;
	mutable hkBool m_localInSync;

	enum
	{
		F_BONE_LOCAL_DIRTY = 0x1,
		F_BONE_MODEL_DIRTY = 0x2,
		F_BONE_INTERNAL_FLAG1 = 0x4
	};

	// src: Havok 2014.1.0 r1 hkaPose.h:230-236 (HK_FORCE_INLINE)
	__forceinline int isFlagOn(int boneIdx, hkaPoseFlag f) const { return m_boneFlags[boneIdx] & f; }
	__forceinline void setFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] |= f; }
	__forceinline void clearFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] &= ~f; }
	__forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag f) const { return flag & f; }
	__forceinline void setFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag |= f; }
	__forceinline void clearFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag &= ~f; }

	// src: Havok 2014.1.0 r1 hkaPose.h:101 (HK_FORCE_INLINE), hkaPose.inl:86
	__forceinline const hkQsTransform& getBoneModelSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
			return m_modelPose[boneIdx];
		return calculateBoneModelSpace(boneIdx);
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:97 (HK_FORCE_INLINE), hkaPose.inl:99
	__forceinline const hkQsTransform& getBoneLocalSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
			return m_localPose[boneIdx];
		const hkQsTransform& modelFromBone = m_modelPose[boneIdx];
		const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
		if (parentIdx != -1)
		{
			const hkQsTransform& modelFromParent = getBoneModelSpace(parentIdx);
			m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
		}
		else
		{
			m_localPose[boneIdx] = modelFromBone;
		}
		clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
		return m_localPose[boneIdx];
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:240 (HK_FORCE_INLINE), hkaPose.inl:134
	__forceinline void makeAllChildrenLocalSpace(int boneIdx) const
	{
		const int numBones = m_skeleton->m_bones.getSize();
		setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
		for (int i = boneIdx + 1; i < numBones; ++i)
		{
			const hkInt16 parentId = m_skeleton->m_parentIndices[i];
			if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1))
			{
				getBoneLocalSpace(i);
				setFlag(i, F_BONE_INTERNAL_FLAG1);
				m_modelInSync = false;
			}
		}
		for (int i = boneIdx + 1; i < numBones; ++i)
		{
			hkaPoseFlag f = m_boneFlags[i];
			if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1))
			{
				setFlagExplicit(f, F_BONE_MODEL_DIRTY);
				clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
				m_boneFlags[i] = f;
			}
		}
	}
};

// src: Havok 2014.1.0 r1 hkaPose.inl:189
void hkaPose::setBoneLocalSpace(int boneIdx, const hkQsTransform& boneLocal)
{
	makeAllChildrenLocalSpace(boneIdx);
	m_localPose[boneIdx] = boneLocal;
	m_boneFlags[boneIdx] = F_BONE_MODEL_DIRTY;
	m_modelInSync = false;
}
}   // namespace ns_hkaPose_setBoneLocalSpace

// @f4 0x14172a6f0
namespace ns_hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_setSize {
// Reference: saved FNV hkarrayutil.cpp _setSize. Target element construction inferred from two constant vector stores and zero scalar fields.
extern const __m128 g_vectorfConstants_2_m128_f32_0;
struct Vector {__m128 value;Vector():value(g_vectorfConstants_2_m128_f32_0){}};
struct Entry {Vector first,second;unsigned __int64 field20;unsigned field28;unsigned short field2c,field2e;Entry():field20(0),field28(0),field2c(0){}};
struct Heap;extern Heap hkContainerHeapAllocator_s_alloc;struct Array;extern void hkArrayUtil_reserve(int*,Heap&,Array*,int,int);
struct Array {Entry* data;int count,capacity;void hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_setSize(int);};
void Array::hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_setSize(int total){int cap=capacity&0x3fffffff;if(cap<total){int twice=cap*2;int result;hkArrayUtil_reserve(&result,hkContainerHeapAllocator_s_alloc,this,total<twice?twice:total,sizeof(Entry));}int added=total-count;Entry* p=data+count;for(int i=0;i<added;++i)::new(p+i)Entry();count=total;}
}   // namespace ns_hkArray_hkbFootIkDriver_InternalLegData_hkContainerHeapAllocator_setSize

// @f4 0x14172a7a0
namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_setSize {
// The array this routine grows: data, element count and capacity (the top two
// capacity bits are flags).
struct ResizeTarget {
    void* data;      // 0x00
    int size;        // 0x08
    int capacity;    // 0x0c
};

// A global allocator functor object; its first word is its vtable pointer.
struct AllocatorFunctor {
    void* vtable;
};

extern "C" {
extern AllocatorFunctor hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(bool* succeeded, AllocatorFunctor* functor, ResizeTarget* array, int newCapacity, int itemSize);
}

// Resizes the array, growing its storage geometrically when the requested
// element count exceeds the current capacity.
void hkArray_hkQuaternionf_hkContainerHeapAllocator_setSize(ResizeTarget* self, int newSize)
{
    int capacity = self->capacity & 0x3fffffff;
    if (capacity < newSize) {
        int grown = capacity + capacity;
        int newCapacity = newSize < grown ? grown : newSize;
        bool succeeded;
        hkArrayUtil_reserve(&succeeded, &hkContainerHeapAllocator_s_alloc, self, newCapacity, 16);
        self->size = newSize;
    } else {
        self->size = newSize;
    }
}
}   // namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_setSize
