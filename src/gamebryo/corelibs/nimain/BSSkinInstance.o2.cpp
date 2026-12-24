// Functions of gamebryo/corelibs/nimain/BSSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x141bb3080
namespace ns_BSSkin_Instance_PostLinkObject {
// Does nothing (an empty override or callback).
void BSSkin_Instance_PostLinkObject()
{
}
}   // namespace ns_BSSkin_Instance_PostLinkObject

// @f4 0x141bb3090
namespace ns_BSSkin_Instance_UpdateModelBound {
extern const __m128 DirectX_g_XMIdentityR3;
extern __declspec(align(16)) const float DirectX_g_XMOne[4];
extern const __m128 BSSkin_anonymous_namespace_TransformBound_select;
extern __declspec(align(16)) const float vhalf_BSSkinInstance[4];
extern __declspec(align(16)) const float vradMerge[4];
extern const __m128 vemptyBound;

struct __declspec(align(16)) PackedVector
{
    float values[4];
    PackedVector(__m128 v) { _mm_store_ps(values, v); }
    __m128 andNot(__m128 v) const { return _mm_andnot_ps(*this, v); }
    operator __m128() const { return _mm_load_ps(values); }
};

template <int lane> inline __m128 splat(__m128 v)
{
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(lane, lane, lane, lane));
}

inline __m128 selectComponents(__m128 mask, __m128 a, __m128 b)
{
    return _mm_or_ps(_mm_and_ps(mask, b), PackedVector(mask).andNot(a));
}

class __declspec(align(16)) NiBound
{
  public:
    NiPoint3 m_kCenter;
    float m_fRadius;
    NiBound(__m128 bound) { _mm_store_ps(&m_kCenter.x, bound); }
    __m128 packed() const { return _mm_load_ps(&m_kCenter.x); }
};

template <class Vector> static inline __m128 rotate(const NiTransform& transform, const __m128& point)
{
    __m128 x = _mm_mul_ps(splat<0>(point), _mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt));
    Vector yAxis = _mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt);
    __m128 y = _mm_mul_ps(splat<1>(point), yAxis);
    __m128 z = _mm_mul_ps(splat<2>(point), _mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

template <class Vector> static inline __m128 transformSphere(const NiTransform& transform, const __m128& sphere)
{
    __m128 factor = splat<3>(_mm_load_ps(&transform.m_Translate.x));
    __m128 center =
        _mm_add_ps(_mm_mul_ps(rotate<Vector>(transform, sphere), factor), _mm_load_ps(&transform.m_Translate.x));
    return selectComponents(BSSkin_anonymous_namespace_TransformBound_select, center, _mm_mul_ps(factor, sphere));
}

static inline void inverse(const NiTransform& transform, NiTransform& result)
{
    __m128 z = _mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt);
    __m128 x = _mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt);
    __m128 w = DirectX_g_XMIdentityR3;
    PackedVector xyLow = _mm_shuffle_ps(x, y, 0x44);
    PackedVector xyHigh = _mm_shuffle_ps(x, y, 0xee);
    __m128 translation = _mm_load_ps(&transform.m_Translate.x);
    PackedVector zwLow = _mm_shuffle_ps(z, w, 0x44);
    PackedVector zwHigh = _mm_shuffle_ps(z, w, 0xee);
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, _mm_shuffle_ps(xyLow, zwLow, 0x88));
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, _mm_shuffle_ps(xyLow, zwLow, 0xdd));
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, _mm_shuffle_ps(xyHigh, zwHigh, 0x88));
    __m128 inverseScale = _mm_div_ps(_mm_load_ps(DirectX_g_XMOne), splat<3>(translation));
    __m128 shift = _mm_mul_ps(rotate<__m128>(result, _mm_sub_ps(_mm_setzero_ps(), translation)), inverseScale);
    shift = _mm_shuffle_ps(shift, shift, 0x27);
    shift = _mm_move_ss(shift, inverseScale);
    _mm_store_ps(&result.m_Translate.x, _mm_shuffle_ps(shift, shift, 0x27));
}

inline __m128 sumSquaresXYZ(__m128 difference)
{
    __m128 sum = _mm_mul_ps(difference, difference);
    __m128 zy = _mm_shuffle_ps(sum, sum, 0x66);
    sum = _mm_add_ss(sum, zy);
    zy = splat<1>(zy);
    sum = _mm_add_ss(sum, zy);
    return splat<0>(sum);
}

// The fourth lane holds radius. If either sphere contains the other, keep the larger one.
inline __m128 mergeSpheres(__m128 a, __m128 b)
{
    __m128 comparison = splat<3>(_mm_cmple_ps(a, b));
    __m128 half = _mm_load_ps(vhalf_BSSkinInstance);
    __m128 mask = _mm_load_ps(vradMerge);
    __m128 one = _mm_load_ps(DirectX_g_XMOne);
    PackedVector difference = _mm_sub_ps(a, b);
    PackedVector distance = _mm_sqrt_ps(sumSquaresXYZ(difference));
    __m128 scaledDelta = _mm_mul_ps(_mm_add_ps(distance, difference), half);
    __m128 reciprocal = _mm_div_ps(one, distance);
    __m128 radius = _mm_mul_ps(_mm_add_ps(_mm_add_ps(distance, b), a), half);
    __m128 weight = _mm_mul_ps(scaledDelta, reciprocal);
    __m128 center = _mm_add_ps(_mm_mul_ps(splat<3>(weight), difference), b);
    __m128 merged = selectComponents(mask, center, radius);
    __m128 absolute = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), difference), difference);
    __m128 contained = splat<3>(_mm_cmple_ps(distance, absolute));
    __m128 larger = selectComponents(comparison, a, b);
    return selectComponents(contained, merged, larger);
}

template <class T> struct SkinIterator
{
    T* cursor;

    SkinIterator(T* p) : cursor(p) {}
    SkinIterator& operator++()
    {
        ++cursor;
        return *this;
    }
    T& operator*() const { return *cursor; }
    T* operator->() const { return cursor; }
    bool operator!=(const SkinIterator& other) const { return cursor != other.cursor; }
};

class NiAVObject : public NiObject
{
  public:
    unsigned char objectNet[24];
    NiAVObject* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

template <class T> struct SkinArray : BSTArray<T, BSTArrayHeapAllocator>
{
    T* storage() const { return static_cast<T*>(data); }
    T* begin() const { return !size ? 0 : storage(); }
    T* end() const { return !size ? 0 : storage() + size; }
};

namespace BSSkin
{
struct BoundTransform
{
    NiBound Bound;
    NiTransform Transform;
};
class BoneData : public NiObject
{
  public:
    BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> DataA;
    BoundTransform* begin() const { return !DataA.size ? 0 : static_cast<BoundTransform*>(DataA.pBuffer); }
};
class Instance : public NiObject
{
  public:
    BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    SkinArray<const NiTransform*> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
    void UpdateModelBound(NiBound& arBound);
};
}

// src: PC_PDB_2019 0x141bb3090
void BSSkin::Instance::UpdateModelBound(NiBound& arBound)
{
    SkinIterator<const NiTransform*> bone = BoneTransA.begin();
    SkinIterator<BSSkin::BoundTransform> entry = spBoneData->begin();
    __m128 bound =
        (*bone ? NiBound(transformSphere<PackedVector>(**bone, entry->Bound.packed())) : NiBound(vemptyBound)).packed();
    while (++bone != SkinIterator<const NiTransform*>(BoneTransA.end()))
    {
        ++entry;
        if (*bone)
            bound = mergeSpheres(bound, transformSphere<__m128>(**bone, entry->Bound.packed()));
    }
    NiTransform worldToRootParent;
    worldToRootParent.m_fScale = 1.0f;
    inverse(pRootParent->m_kWorld, worldToRootParent);
    _mm_store_ps(&arBound.m_kCenter.x, transformSphere<__m128>(worldToRootParent, bound));
}
}   // namespace ns_BSSkin_Instance_UpdateModelBound

// @f4 0x141bb33a0
namespace ns_BSSkin_Instance_MakeClone {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct Created;
struct Owner;

Created* BSSkin_Instance_ctor(void* a_memory);
void BSSkin_Instance_CopyMembers(Owner* a_owner, Created* a_created, void* a_context);
void BSSkin_Instance_PostCopy(Owner* a_owner, Created* a_created, void* a_context);

Created* BSSkin_Instance_MakeClone(Owner* a_owner, void* a_context)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Instance_cbuffer.Allocate(0xC0, 0x10, true);
	Created* created = memory ? BSSkin_Instance_ctor(memory) : 0;
	BSSkin_Instance_CopyMembers(a_owner, created, a_context);
	BSSkin_Instance_PostCopy(a_owner, created, a_context);
	return created;
}
}   // namespace ns_BSSkin_Instance_MakeClone

// @f4 0x141bb3570
namespace ns_BSSkin_Instance_MakeBonesReal {
struct NiMatrix3
{
    float entry[3][4];
};

struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiNode;

class NiObjectNET : public NiObject
{
public:
    void* name;
    void* controllers;
    void* extraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    float worldBound[4];
    void* collisionObject;
    uint64_t flags;
    uint64_t unk110;
    uint64_t unk118;
};

class NiNode : public NiAVObject
{
public:
    BSTArrayHeapAllocator childrenAllocator;
    BSTArrayBase children;
    uint64_t unk138;
};

class BSFlattenedBoneTree : public NiNode
{
public:
    // One flattened bone; its world transform sits at 0x40.
    struct Bone
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        NiTransform world;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
    };

    // src: PC_PDB_2019 0x141bb3570 (callees)
    static const BSFlattenedBoneTree* Find(const NiAVObject* a_root, int a_depth);
    NiNode* GetOrCreateBoneNode(int a_index, bool& a_created);

    // Index of the bone whose world transform is a_world, or -1.  src: reasoned name
    int64_t GetBoneIndex(const NiTransform* a_world) const
    {
        const char* address = reinterpret_cast<const char*>(a_world);
        const char* first = reinterpret_cast<const char*>(bones);
        int64_t index = -1;
        if (address >= first && address < reinterpret_cast<const char*>(bones + boneCount)) {
            index = static_cast<size_t>(address - first) / sizeof(Bone);
            if (a_world != &bones[index].world) {
                index = -1;
            }
        }
        return index;
    }

    int32_t boneCount;
    Bone* bones;
};

namespace BSSkin
{
    class Instance : public NiObject
    {
    public:
        void MakeBonesReal();

        BSTArrayHeapAllocator bonesAllocator;
        BSTArrayBase bones;
        BSTArrayHeapAllocator worldTransformsAllocator;
        BSTArrayBase worldTransforms;
        void* boneData;
        NiAVObject* rootNode;
    };
}

// Replaces the skin's flattened bone references with real bone nodes.
// src: PC_PDB_2019 0x141bb3570
void BSSkin::Instance::MakeBonesReal()
{
    BSFlattenedBoneTree* tree = const_cast<BSFlattenedBoneTree*>(BSFlattenedBoneTree::Find(rootNode, 2));
    if (tree) {
        bool created = false;
        for (uint32_t i = 0; i < worldTransforms.size; ++i) {
            NiNode** boneNodes = static_cast<NiNode**>(bonesAllocator.data);
            if (!boneNodes[i]) {
                const NiTransform** transforms = static_cast<const NiTransform**>(worldTransformsAllocator.data);
                int index = static_cast<int>(tree->GetBoneIndex(transforms[i]));
                if (index != 0) {
                    NiNode* node = tree->GetOrCreateBoneNode(index, created);
                    if (node && i < worldTransforms.size) {
                        static_cast<NiNode**>(bonesAllocator.data)[i] = node;
                        static_cast<const NiTransform**>(worldTransformsAllocator.data)[i] = &node->world;
                    }
                }
            }
        }
    }
}
}   // namespace ns_BSSkin_Instance_MakeBonesReal

// @f4 0x141bb36d0
namespace ns_BSSkin_Instance_GetWorldToSkinTransform {
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiTimeController;
class NiExtraDataContainer;
class NiNode;

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

namespace BSSkin {

class BoneData;

class Instance : public NiObject {
public:
    void GetWorldToSkinTransform(NiTransform& arWorldToSkin) const;

    BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
    NiPoint3A* pScaleA;
    BSSpinLock ProcessingBonesLock;
    NiTransform kPivotOriginOffset;
    void* pvBoneMatrices;
    void* pvPrevBoneMatrices;
    unsigned int uiNumMatrices;
    unsigned int uiNumRegisters;
    unsigned int uiAllocatedSize;
    unsigned int uiFrameID;
};

// src: PC_PDB_2019 0x141bb36d0
void Instance::GetWorldToSkinTransform(NiTransform& arWorldToSkin) const
{
    using namespace DirectX;

    const NiTransform& kWorld = pRootParent->m_kWorld;

    XMMATRIX mRotation(
        _mm_load_ps(kWorld.m_Rotate.m_pEntry[0].m_pt),
        _mm_load_ps(kWorld.m_Rotate.m_pEntry[1].m_pt),
        _mm_load_ps(kWorld.m_Rotate.m_pEntry[2].m_pt),
        g_XMIdentityR3.v);
    XMMATRIX mInverseRotation;

    // Q14: DirectX::XMMatrixTranspose expanded so the translation/scale load sits before the last
    // row-pair shuffle and the 4th transposed row is written, matching register coloring (xmm1-xmm3).
    XMVECTOR vTemp1 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTemp3 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(3, 2, 3, 2));
    XMVECTOR vTemp2 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTranslateScale = _mm_load_ps(&kWorld.m_Translate.x);
    XMVECTOR vTemp4 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(3, 2, 3, 2));

    mInverseRotation.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
    mInverseRotation.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
    mInverseRotation.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
    mInverseRotation.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));

    XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
    XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);

    _mm_store_ps(arWorldToSkin.m_Rotate.m_pEntry[0].m_pt, mInverseRotation.r[0]);
    _mm_store_ps(arWorldToSkin.m_Rotate.m_pEntry[1].m_pt, mInverseRotation.r[1]);
    _mm_store_ps(arWorldToSkin.m_Rotate.m_pEntry[2].m_pt, mInverseRotation.r[2]);

    XMVECTOR vRotatedTranslate =
        XMVectorSplatX(vNegTranslate) * mInverseRotation.r[0] +
        XMVectorSplatY(vNegTranslate) * mInverseRotation.r[1] +
        XMVectorSplatZ(vNegTranslate) * mInverseRotation.r[2];
    XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);

    XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
    vSwapped = _mm_move_ss(vSwapped, vInvScale);
    _mm_store_ps(&arWorldToSkin.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}

}
}   // namespace ns_BSSkin_Instance_GetWorldToSkinTransform

// @f4 0x141bb3860
namespace ns_BSSkin_Instance_SetNumBones {
struct Object;

struct Member10_Object
{
	char data[0x18];
};

struct Member28_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member28_Object k28;
	unsigned __int64 u40;
};

void BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_BSSkinInstance(void*);
unsigned __int64 BSTArray_NiTransform_BSTArrayHeapAllocator_SetSize(void*, unsigned int);
void BSTArray_SetSize_BSSkinInstance(unsigned __int64, unsigned int);

void BSSkin_Instance_SetNumBones(Object* apThis, unsigned int auiArg1)
{
	BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_BSSkinInstance(&apThis->k10);
	unsigned __int64 r1 = BSTArray_NiTransform_BSTArrayHeapAllocator_SetSize(&apThis->k28, (unsigned int)auiArg1);
	unsigned __int64 v0 = apThis->u40;
	if (v0)
	{
	unsigned __int64 v1 = r1;
	BSTArray_SetSize_BSSkinInstance(v0 + 0x10, (unsigned int)auiArg1);
	}
}
}   // namespace ns_BSSkin_Instance_SetNumBones

// @f4 0x141bb38b0
namespace ns_BSSkin_Instance_PostCopy {
struct NiTransform {
  float rotation[3][4];
  float translation[3];
  float scale;
};
struct NiAVObject : NiObject {
  const char *name;
  void *controllers;
  void *extraData;
  NiAVObject *parent;
  NiTransform local;
  NiTransform world;
  float worldBound[4];
  NiTransform previousWorld;
  void *collisionObject;
  unsigned __int64 flags;
  size_t userData;
  float fadeAmount;
  signed char multType, meshLODFadingLevel, previousMeshLODFadingLevel,
      meshLODLevel;
};
struct BoneRecord {
  NiTransform local, world;
  unsigned short hierarchy[4];
  NiAVObject *node;
  void *recordMetadata[2];
};
struct BSFlattenedBoneTree : NiAVObject {
  void *childArrayVtable;
  NiAVObject **children;
  unsigned short childCapacity, childCount, filledChildren, growth;
  unsigned dirtyState;
  float meshLODFadeAmount;
  int boneCount;
  BoneRecord *bones;
  int indexOf(NiTransform *transform) const {
    size_t address = reinterpret_cast<size_t>(transform);
    size_t begin = reinterpret_cast<size_t>(bones);
    if (address >= begin &&
        address < reinterpret_cast<size_t>(bones + boneCount)) {
      size_t index = (reinterpret_cast<unsigned char *>(transform) -
                      reinterpret_cast<unsigned char *>(bones)) /
                     sizeof(BoneRecord);
      if (transform == &bones[index].world)
        return static_cast<int>(index);
    }
    return -1;
  }
};
extern BSFlattenedBoneTree *BSFlattenedBoneTree_Find_BSFlattenedBoneTree(NiAVObject *, int);
extern NiAVObject *BSFlattenedBoneTree_GetBoneNode_int(BSFlattenedBoneTree *, int);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned *, NiObject *, unsigned);
struct CloneEntry {
  NiObject *original;
  NiObject *clone;
  CloneEntry *next;
};
struct CloneMap {
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  CloneEntry *sentinel;
  void *storage;
  CloneEntry *entries;
  bool lookup(NiObject *key, NiAVObject *&result) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    CloneEntry *entry = entries;
    CloneEntry *match = 0;
    if (entry)
      entry += (static_cast<size_t>(capacity - 1) & hash);
    if (entry && entry->next) {
      do {
        if (entry->original == key) {
          match = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != sentinel);
    }
    bool found = match != 0;
    if (found)
      result = static_cast<NiAVObject *>(match->clone);
    return found;
  }
};

struct NiCloningProcess {
  CloneMap cloneMap;
};
template <class T> struct SkinArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct SkinInstance : NiObject {
  SkinArray<NiAVObject *> nodes;
  SkinArray<NiTransform *> transforms;
  void *skinData;
  NiAVObject *root;
};

// src: reasoned from BSSkin::Instance RTTI and the clone construction path.
void RemapClonedSkinBones(SkinInstance *source, SkinInstance *copy,
                          NiCloningProcess &process) {
  const CloneMap &map = process.cloneMap;
  NiAVObject *root = 0;
  BSFlattenedBoneTree *oldTree = 0;
  BSFlattenedBoneTree *newTree = 0;
  bool found = map.lookup(source->root, root);
  bool treesLoaded = false;
  copy->root = found ? root : source->root;
  for (unsigned i = 0; i < source->transforms.size; ++i) {
    NiAVObject *cloned = 0;
    if (source->nodes[i]) {
      copy->nodes[i] =
          map.lookup(source->nodes[i], cloned) ? cloned : source->nodes[i];
      copy->transforms[i] = &copy->nodes[i]->world;
    } else {
      copy->nodes[i] = 0;
      copy->transforms[i] = 0;
      if (!treesLoaded) {
        oldTree = BSFlattenedBoneTree_Find_BSFlattenedBoneTree(source->root, 1);
        newTree = BSFlattenedBoneTree_Find_BSFlattenedBoneTree(copy->root, 1);
        treesLoaded = true;
      }
      if (!oldTree)
        continue;
      NiTransform *originalTransform = source->transforms[i];
      int index = oldTree->indexOf(originalTransform);
      if (index < 0)
        continue;
      NiAVObject *node = BSFlattenedBoneTree_GetBoneNode_int(oldTree, index);
      if (node) {
        copy->nodes[i] = map.lookup(node, cloned) ? cloned : node;
        copy->transforms[i] = &copy->nodes[i]->world;
      } else if (newTree) {
        BoneRecord &bone = newTree->bones[index];
        copy->transforms[i] = bone.node ? &bone.node->world : &bone.world;
      }
    }
  }
}
}   // namespace ns_BSSkin_Instance_PostCopy

// @f4 0x141bb3c10
namespace ns_BSSkin_Instance_NeedClone {
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    __forceinline bool Contains(K akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound != nullptr;
    }

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

class NiAVObject;

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTArrayOfPointers {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : data); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : data + size); }

    T* data;
    unsigned int capacity;
    uint32_t pad0C;
    unsigned int size;
    uint32_t pad14;
};

namespace BSSkin {
    // src: PC_PDB_2019 (class and member names)
    class Instance {
    public:
        virtual ~Instance();

        bool NeedClone(NiCloningProcess& arProcess) const;

        uint64_t uiRefCount;
        BSTArrayOfPointers<const NiAVObject*> BoneA;
        BSTArrayOfPointers<const void*> BoneTransA;
        void* spBoneData;
        const NiAVObject* pRootParent;
    };
}

// src: PC_PDB_2019 0x141bb3c10
bool BSSkin::Instance::NeedClone(NiCloningProcess& arProcess) const
{
    bool bNeed = arProcess.m_kCloneMap.Contains(reinterpret_cast<NiObject*>(const_cast<NiAVObject*>(pRootParent)));
    if (!bNeed) {
        for (auto iter = BoneA.begin(), last = BoneA.end(); iter != last; ++iter) {
            bNeed = arProcess.m_kCloneMap.Contains(reinterpret_cast<NiObject*>(const_cast<NiAVObject*>(*iter)));
            if (bNeed) {
                break;
            }
        }
    }
    return bNeed;
}
}   // namespace ns_BSSkin_Instance_NeedClone

// @f4 0x141bb3d60
namespace ns_BSSkin_Instance_AllocBoneData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

class BSShaderPropertyLightData : public NiRefObject {
public:
    BSShaderPropertyLightData* BSSkin_BoneData_ctor(uint32_t count);

    uint8_t unk10[0x18];
};

struct LightDataPointer {
    __forceinline LightDataPointer& operator=(NiRefObject* other) {
        NiRefObject* old = object;
        if (old != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && !_InterlockedDecrement(&old->refCount)) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiRefObject* object;
};

struct LightingProperty {
    void BSSkin_Instance_AllocBoneData();

    uint8_t unk00[0x38];
    uint32_t lightCount;
    uint32_t pad3c;
    LightDataPointer lightData;
};

// Creates the light data on first use.
void LightingProperty::BSSkin_Instance_AllocBoneData() {
    if (!lightData.object) {
        void* memory = GetMemoryManager()->Allocate(0x28, 0, false);
        BSShaderPropertyLightData* data = memory ? static_cast<BSShaderPropertyLightData*>(memory)->BSSkin_BoneData_ctor(lightCount) : 0;
        lightData = data;
    }
}
}   // namespace ns_BSSkin_Instance_AllocBoneData

// @f4 0x141bb3e50
namespace ns_BSSkin_RegisterLoaders {
void BSSkin_BoneData_CreateObject();
void BSSkin_Instance_CreateObject();
void NiStream_RegisterLoader(const char*, void (*)());

void BSSkin_RegisterLoaders()
{
    NiStream_RegisterLoader("BSSkin::BoneData", BSSkin_BoneData_CreateObject);
    NiStream_RegisterLoader("BSSkin::Instance", BSSkin_Instance_CreateObject);
}
}   // namespace ns_BSSkin_RegisterLoaders

// @f4 0x141bb3e90
namespace ns_BSSkin_UnregisterLoaders {
void NiStream_UnregisterLoader(const char* name);

void BSSkin_UnregisterLoaders()
{
    NiStream_UnregisterLoader("BSSkin::BoneData");
    NiStream_UnregisterLoader("BSSkin::Instance");
}
}   // namespace ns_BSSkin_UnregisterLoaders

// @f4 0x141bb3ee0
namespace ns_lambda_733ccdf0_operator_call {
struct BinaryStream;
struct ExtraData
{
    uint8_t streamFields[0x40];
};

struct ObjectRecord
{
    uint64_t headerData[2];
    ExtraData extraData;
};

struct SaveContext
{
    BinaryStream* stream;
    uint32_t lambda_733ccdf0_operator_call(ObjectRecord* record);
};

void NiBound_LoadBinary(ObjectRecord* record, BinaryStream* stream);
void NiTransform_LoadBinary(ExtraData* extraData, BinaryStream* stream);

uint32_t SaveContext::lambda_733ccdf0_operator_call(ObjectRecord* record)
{
    NiBound_LoadBinary(record, stream);
    NiTransform_LoadBinary(&record->extraData, stream);
    return 1;
}
}   // namespace ns_lambda_733ccdf0_operator_call

// @f4 0x141bb3f30
namespace ns_lambda_03bbe8c9_operator_call {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
};

void NiBound_SaveBinary(Arg1*, unsigned __int64);
void NiTransform_SaveBinary(void*, unsigned __int64);

unsigned int lambda_03bbe8c9_operator_call(Object* apThis, Arg1* apArg1)
{
	NiBound_SaveBinary(apArg1, apThis->u0);
	NiTransform_SaveBinary(&apArg1->k10, apThis->u0);
	return 1;
}
}   // namespace ns_lambda_03bbe8c9_operator_call

// @f4 0x141bb3f90
namespace ns_lambda_f297fe0b_operator_call {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint64_t key;       // 0x00
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint8_t unk00[0xc];
    uint32_t mask;         // 0x0c
    uint8_t unk10[0x8];
    TableBucket* end;      // 0x18
    uint8_t unk20[0x8];
    TableBucket* buckets;  // 0x28
};

// A lookup request: where to report the result flag, the table, and where
// the found value goes.
struct LookupRequest
{
    uint8_t* status;                 // 0x00
    HashTable* table;      // 0x08
    uint64_t* out;                   // 0x10
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

// Looks a key up in the request's table, stores the value and a found flag.
int lambda_f297fe0b_operator_call(LookupRequest* request, const uint64_t* key)
{
    uint64_t keyValue = *key;
    uint64_t* out = request->out;
    HashTable* table = request->table;

    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, keyValue, 0);

    TableBucket* buckets = table->buckets;
    TableBucket* found = nullptr;
    if (buckets != nullptr)
    {
        TableBucket* bucket = &buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == keyValue)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    *request->status = any;

    int unfound = *request->status == 0;
    return unfound;
}
}   // namespace ns_lambda_f297fe0b_operator_call
