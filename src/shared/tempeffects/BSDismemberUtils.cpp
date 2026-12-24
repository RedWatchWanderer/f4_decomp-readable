// Functions of shared/tempeffects/BSDismemberUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <type_traits>
#include <float.h>
#include <utility>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x14029c1f0
namespace ns_BSDismember_GetReferencePoseForBone_TESRace_BSFixedString_NiTransform_SEX {
class BSFixedString
{
public:
    unsigned int QLength() const throw();
    const char* QString() const throw();

    void* pData;
};

class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    void Set(float fX, float fY, float fZ, float fW) throw() { v.x = fX; v.y = fY; v.z = fZ; v.w = fW; }
    NiPoint4& operator=(const NiPoint4& pt) throw() { Set(pt.v.x, pt.v.y, pt.v.z, pt.v.w); return *this; }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& mat) throw()
    {
        for (int i = 0; i < 3; i++)
            m_pEntry[i] = mat.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject : public NiRefObject
{
public:
    unsigned char pad10[0x70 - 0x10];
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const throw() { return m_pObject; }

    T* m_pObject;
};

class TESModel
{
public:
    void* pVTable;
    BSFixedString cModel;
    unsigned char pad10[0x20];
};

class TESRace
{
public:
    unsigned char pad00[0xc0];
    TESModel pSkeletonModel[2];
};

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };
}

namespace BSModelDB
{
namespace DBTraits
{
    struct ArgsType
    {
        ArgsType() throw() : pData(0), bFlag0(false), bFlag1(false), bFlag2(false), bFlag3(false), bFlag4(false), bFlag5(true) {}

        void* pData;
        unsigned char bFlag0 : 1;
        unsigned char bFlag1 : 1;
        unsigned char bFlag2 : 1;
        unsigned char bFlag3 : 1;
        unsigned char bFlag4 : 1;
        unsigned char bFlag5 : 1;
    };
}
}

namespace BSModelDB
{
    BSResource::ErrorCode Demand(const char* apPath, NiPointer<NiNode>& arspNode, const DBTraits::ArgsType& arArgs) throw();
}

struct UpdateRequest
{
    UpdateRequest() throw() : fTime(0.0f), pData0(0), pData1(0), uiFlags(0) {}

    float fTime;
    void* pData0;
    void* pData1;
    unsigned int uiFlags;
};

void ProcessForwardableRequest(void* apObject, void* apRequest) throw();

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryCore, bool abDFS) throw();
};

namespace BSDismember
{
    // src: PC_PDB_2019 0x14029c1f0
    bool GetReferencePoseForBone(TESRace* apRace, BSFixedString const& arBoneName, NiTransform& arReferencePose, SEX aeGender) throw()
    {
        bool bFound = false;
        if (apRace)
        {
            TESModel* pModel = &apRace->pSkeletonModel[aeGender];
            if (!pModel->cModel.QLength())
                pModel = &apRace->pSkeletonModel[SEX_MALE];

            NiPointer<NiNode> spNode;
            BSModelDB::DBTraits::ArgsType argstype;
            BSModelDB::Demand(pModel->cModel.QString(), spNode, argstype);

            UpdateRequest request;
            ProcessForwardableRequest(spNode, &request);

            bool update = true;
            NiAVObject* spskeleton = BSUtilities::GetObjectByName(spNode, arBoneName, update, update);
            if (spskeleton)
            {
                bFound = true;
                arReferencePose = spskeleton->m_kWorld;
            }
        }
        return bFound;
    }
}
}   // namespace ns_BSDismember_GetReferencePoseForBone_TESRace_BSFixedString_NiTransform_SEX

// @f4 0x14029c3d0
namespace ns_lambda_aae1f05c_operator_call {
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

struct PackedRotation {
  __m128 row[3];
  __m128 rotate(__m128 v) const {
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    __m128 sum = _mm_add_ps(weighted.row[1], weighted.row[0]);
    return _mm_add_ps(sum, weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
};
// The translation and uniform scale occupy one aligned four-float row.
struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  explicit NiTransform(const AffineMatrix &m) : scale(1.0f) { store(m); }

  NiTransform &operator=(const NiTransform &src) {
    store(src.load());
    return *this;
  }
  AffineMatrix load() const {
    AffineMatrix value;
    value.setVector(vector());
    value.rotation.row[2] = static_cast<__m128>(rotation.row[2]);
    value.rotation.row[0] = static_cast<__m128>(rotation.row[0]);
    value.rotation.row[1] = static_cast<__m128>(rotation.row[1]);
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation.row[0] = value.rotation.row[0];
    rotation.row[1] = value.rotation.row[1];
    rotation.row[2] = value.rotation.row[2];
    setVector(value.vector());
  }
};

struct TransformKey {
  const char *text;
};
struct SourceRecord {
  void *recordHeader[2];
  TransformKey name;
};
struct TransformEntry {
  void *entryData[2];
  NiTransform transform;
};
struct TransformList {
  void *listHeader[2];
  TransformEntry *entries;
};
struct TransformTarget {
  unsigned char state[0x40];
  TransformList *list;
  unsigned char geometry[0x18];
  NiTransform transform;
};
struct TransformLookup;
extern bool BSDismember_GetReferencePoseForBone_TESRace_BSFixedString_NiTransform_SEX(TransformLookup *, const TransformKey &,
                          NiTransform &, unsigned int);
struct TransformSearch {
  TransformLookup *const &lookup;
  const unsigned int &key;
  TransformTarget *const &target;
  unsigned int &index;
};
int lambda_aae1f05c_operator_call(const TransformSearch &search, SourceRecord *const &record) {
  NiTransform found;
  if (record && BSDismember_GetReferencePoseForBone_TESRace_BSFixedString_NiTransform_SEX(search.lookup, record->name, found, search.key)) {
    TransformTarget *target = search.target;
    const NiTransform &rhs = target->list->entries[search.index].transform;
    AffineMatrix product;
    const AffineMatrix right = rhs.load();
    const AffineMatrix left = found.load();
    const PackedRotation &basis = left.rotation;
    product.rotation.row[0] = basis.rotate(right.rotation.row[0]);
    product.rotation.row[1] = basis.rotate(right.rotation.row[1]);
    product.rotation.row[2] = basis.rotate(right.rotation.row[2]);
    const __m128 offset = right.vector();
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0), basis.row[0]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0xaa), basis.row[2]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0x55), basis.row[1]);
    __m128 rotated = _mm_add_ps(_mm_add_ps(y, x), z);
    __m128 factor = _mm_shuffle_ps(left.vector(), left.vector(), 0xff);
    __m128 translation = _mm_and_ps(left.vector(), DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(right.vector(), DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    NiTransform result;
    result = NiTransform(product);
    target->transform.rotation = result.rotation;
    target->transform.translation = result.translation;
    target->transform.scale = result.scale;
    return 0;
  }
  ++search.index;
  return 1;
}
}   // namespace ns_lambda_aae1f05c_operator_call

// @f4 0x14029c6b0
namespace ns_lambda_db6fec29_operator_call {
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};

struct PackedRotation {
  __m128 row[3];
  __m128 rotate(__m128 v) const {
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    __m128 sum = _mm_add_ps(weighted.row[1], weighted.row[0]);
    return _mm_add_ps(sum, weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
};
// The translation and uniform scale occupy one aligned four-float row.
struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  explicit NiTransform(const AffineMatrix &m) : scale(1.0f) { store(m); }

  NiTransform &operator=(const NiTransform &src) {
    store(src.load());
    return *this;
  }
  AffineMatrix load() const {
    AffineMatrix value;
    value.setVector(vector());
    value.rotation.row[2] = static_cast<__m128>(rotation.row[2]);
    value.rotation.row[0] = static_cast<__m128>(rotation.row[0]);
    value.rotation.row[1] = static_cast<__m128>(rotation.row[1]);
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation.row[0] = value.rotation.row[0];
    rotation.row[1] = value.rotation.row[1];
    rotation.row[2] = value.rotation.row[2];
    setVector(value.vector());
  }
};

struct TransformKey {
  const char *text;
};
struct SourceRecord {
  void *recordHeader[2];
  TransformKey name;
};
struct TransformEntry {
  void *entryData[2];
  NiTransform transform;
};
struct TransformList {
  void *listHeader[2];
  TransformEntry *entries;
};
struct TransformTarget {
  unsigned char state[0x40];
  TransformList *list;
  unsigned char geometry[0x18];
  NiTransform transform;
};
struct TransformLookup;
extern bool BSDismember_GetReferencePoseForBone_Actor_BSFixedString_NiTransform(TransformLookup *, const TransformKey &,
                          NiTransform &);
struct TransformSearch {
  TransformLookup *const &lookup;
  TransformTarget *const &target;
  unsigned int &index;
};
int lambda_db6fec29_operator_call(const TransformSearch &search, SourceRecord *const &record) {
  NiTransform found;
  if (record && BSDismember_GetReferencePoseForBone_Actor_BSFixedString_NiTransform(search.lookup, record->name, found)) {
    TransformTarget *target = search.target;
    const NiTransform &rhs = target->list->entries[search.index].transform;
    AffineMatrix product;
    const AffineMatrix right = rhs.load();
    const AffineMatrix left = found.load();
    const PackedRotation &basis = left.rotation;
    product.rotation.row[0] = basis.rotate(right.rotation.row[0]);
    product.rotation.row[1] = basis.rotate(right.rotation.row[1]);
    product.rotation.row[2] = basis.rotate(right.rotation.row[2]);
    const __m128 offset = right.vector();
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0), basis.row[0]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0xaa), basis.row[2]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(offset, offset, 0x55), basis.row[1]);
    __m128 rotated = _mm_add_ps(_mm_add_ps(y, x), z);
    __m128 factor = _mm_shuffle_ps(left.vector(), left.vector(), 0xff);
    __m128 translation = _mm_and_ps(left.vector(), DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(right.vector(), DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    NiTransform result;
    result = NiTransform(product);
    target->transform.rotation = result.rotation;
    target->transform.translation = result.translation;
    target->transform.scale = result.scale;
    return 0;
  }
  ++search.index;
  return 1;
}
}   // namespace ns_lambda_db6fec29_operator_call

// @f4 0x14029c980
namespace ns_lambda_96ea360c_operator_call {
struct Target
{
	void BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry();
};

// src: reasoned - functor: runs BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry on the captured object; always returns 0.
struct DeferredCall
{
	uint32_t lambda_96ea360c_operator_call();

	Target** target;  // 00
};

uint32_t DeferredCall::lambda_96ea360c_operator_call()
{
	(*target)->BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry();
	return 0;
}
}   // namespace ns_lambda_96ea360c_operator_call

// @f4 0x14029f060
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_7f50d6b8 {
extern "C" extern void* FixedStrings_strSkinnedDecalNode;
extern "C" void** BSTObjectArena_Reserve_BSDismemberUtils(void* arr);

struct Inner { uint8_t pad00[0x10]; void* key; };
struct Sub { uint64_t vt; volatile long refCount; uint32_t pad0c; uint8_t pad10[0x18]; Inner* inner; };

struct NiNode;
struct BSGeom {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual Sub* GetSub();
};
struct NiAVObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void* arr;
    uint32_t operator()(BSGeom* g) const {
        Sub* s = g->GetSub();
        if (s && s->inner->key != FixedStrings_strSkinnedDecalNode) {
            void** slot = BSTObjectArena_Reserve_BSDismemberUtils(arr);
            if (slot) {
                *slot = s;
                _InterlockedIncrement(&s->refCount);
            }
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x14029f060
uint32_t Traverse(NiAVObject* obj, Functor& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_7f50d6b8

// @f4 0x14029f140
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_96ea360c {
extern "C" void BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry(void* a, void* g);

struct NiNode;
struct BSGeom {

};
struct NiAVObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void** pTarget;
    uint32_t operator()(BSGeom* g) const {
        BSDismember_CalculateBoneOriginOffset_Actor_BSGeometry(*pTarget, g);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x14029f140
uint32_t Traverse(NiAVObject* obj, Functor& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_96ea360c

// @f4 0x14029f1f0
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7 {
void lambda_2a0e6c0b_operator_call(void* arg1, void* arg2, uint32_t arg3);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(void* object, void* context)
{
    uint32_t result = 0;

    if (object != 0) {
        void* node = ((void* (__fastcall**)(void*))*(void**)object)[4](object);
        if (node != 0) {
            if (*(void**)((char*)node + 0x100) != 0) {
                lambda_2a0e6c0b_operator_call(*(void**)context, node, **(uint32_t**)((char*)context + 8));
            }

            uint32_t count = *(uint16_t*)((char*)node + 0x132);
            uint32_t index = 0;
            if (count != 0) {
                uintptr_t offset = 0;
                do {
                    if (result == 1) {
                        break;
                    }
                    void* child = *(void**)(*(char**)((char*)node + 0x128) + offset);
                    if (child != 0) {
                        result = BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7(child, context);
                    }
                    ++index;
                    offset += 8;
                } while (index < count);
            }
        }
    }

    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_b23c6cc7

// @f4 0x14029f2f0
namespace ns_std_Allocate_BSDismemberUtils {
// The scrap-heap manager and the word holding its one-time setup state.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc(void);
}

// Take a block from the shared scrap heap, setting the manager up on first use.
inline void* ScrapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

void* std_Allocate_BSDismemberUtils(size_t count)
{
    void* ptr = 0;
    if (count == 0)
        ;
    else if (((size_t)(-1) / 40 < count) || (ptr = ScrapAllocate(count * 40)) == 0)
        std::_Xbad_alloc();
    return ptr;
}
}   // namespace ns_std_Allocate_BSDismemberUtils

// @f4 0x14029f360
namespace ns_std_Callable_obj_ApplyX_BSFlattenedBoneTree_int {
struct Arg2;
struct Result0;
struct Object;
struct Type3_8;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
	unsigned __int64 u10;
};

struct Type3_8
{
	unsigned int u0;
};

Result0* BSFlattenedBoneTree_GetBoneNode_int(unsigned __int64, unsigned int);
void lambda_2a0e6c0b_operator_call(unsigned __int64, Result0*, unsigned int);
void BSFlattenedBoneTree_ForEachChild(unsigned __int64, unsigned int, unsigned __int64);

void std_Callable_obj_ApplyX_BSFlattenedBoneTree_int(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned int v0 = apArg2->u0;
	Result0* r0 = BSFlattenedBoneTree_GetBoneNode_int(auiArg1, v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u100)
	{
	lambda_2a0e6c0b_operator_call(apThis->u0, v1, apThis->p8->u0);
	}
	}
	BSFlattenedBoneTree_ForEachChild(auiArg1, v0, apThis->u10);
}
}   // namespace ns_std_Callable_obj_ApplyX_BSFlattenedBoneTree_int

// @f4 0x14029f5f0
namespace ns_BSScrapArray_unsigned_int_ctor_BSScrapArray_u_int {
void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_u_int_BSScrapArrayAllocator(void* apThis);

void* BSScrapArray_unsigned_int_ctor_BSScrapArray_u_int(void* apThis)
{
	BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_u_int_BSScrapArrayAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_unsigned_int_ctor_BSScrapArray_u_int

// @f4 0x14029f610
namespace ns_BSScrapArray_BSDismember_ConnectedTRI_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSDismember_ConnectedTRI_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSDismember_ConnectedTRI_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSDismember_ConnectedTRI_ctor

// @f4 0x14029f640
namespace ns_BSScrapArray_BSDismember_SortedBoneData_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSDismember_SortedBoneData_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSDismember_SortedBoneData_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSDismember_SortedBoneData_ctor

// @f4 0x14029f670
namespace ns_BSStaticStringT_4096_ctor {
struct S {
    char pad00[0x1000];
    uint64_t a1000;
    uint32_t a1008;
};

S* BSStaticStringT_4096_ctor(S* self)
{
    self->a1000 = 0;
    self->a1008 = 0;
    return self;
}
}   // namespace ns_BSStaticStringT_4096_ctor

// @f4 0x14029f690
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_ctor {
struct S {
    char pad00[0x1000];
    uint64_t a1000;
    uint32_t a1008;
};

S* BSStringT_char_4096_FixedLengthMemoryManagementPol_ctor(S* self)
{
    self->a1000 = 0;
    self->a1008 = 0;
    return self;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_ctor

// @f4 0x14029f6b0
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_u_int_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<unsigned int, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14029f6b0
class Unknown {
public:
    // The copy constructor.  src: PC_PDB_2019 0x14029f6b0
    Unknown* BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_u_int_BSScrapArrayAllocator(const Unknown& aCopy);

    const uint32_t* begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return first;
    }
    const uint32_t* end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(uint32_t));
    }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_u_int_BSScrapArrayAllocator(const Unknown& aCopy)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    const uint32_t* item = aCopy.begin();
    const uint32_t* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_u_int_BSScrapArrayAllocator

// @f4 0x14029f7a0
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_ctor

// @f4 0x14029f7d0
namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_ctor

// @f4 0x14029f830
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_ctor

// @f4 0x14029f870
namespace ns_BSTObjectArena_ctor_BSDismemberUtils {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSDismemberUtils(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSDismemberUtils

// @f4 0x14029f8b0
namespace ns_BSTObjectArena_ctor_BSDismemberUtils_2 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSDismemberUtils_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSDismemberUtils_2

// @f4 0x14029f8f0
namespace ns_BSTObjectArenaScrapAlignAlloc_16_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void* apThis);

void* BSTObjectArenaScrapAlignAlloc_16_ctor(void* apThis)
{
	BSTObjectArenaScrapAllocBase_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSTObjectArenaScrapAlignAlloc_16_ctor

// @f4 0x14029f920
namespace ns_NiPointer_BSSubIndexTriShape_ctor {
// An object with an intrusive reference count at +8.
struct RefCounted {
    void* unk00;
    long refCount;
};

// A counted reference to a RefCounted.
struct RefPointer {
    RefPointer(RefCounted* object);

    RefCounted* object;
};

// Takes a new reference to the object.
RefPointer::RefPointer(RefCounted* object) : object(object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_ctor

// @f4 0x14029f940
namespace ns_std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils {
struct Copy3 { uint64_t a; uint64_t b; uint64_t c; };
Copy3* std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils(Copy3* self, Copy3* src)
{
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace ns_std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils

// @f4 0x14029f960
namespace ns_std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils_2 {
struct Copy3 { uint64_t a; uint64_t b; uint64_t c; };
Copy3* std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils_2(Copy3* self, Copy3* src)
{
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace ns_std_Callable_obj_lambda_df3f751e_0_ctor_BSDismemberUtils_2

// @f4 0x14029f980
namespace ns_std_Func_base_ctor {
struct DispatchObject { const void* dispatch; };
extern const char std_Func_base_vftable_3[];

DispatchObject* std_Func_base_ctor(DispatchObject* self)
{
    self->dispatch = std_Func_base_vftable_3;
    return self;
}
}   // namespace ns_std_Func_base_ctor

// @f4 0x14029f990
namespace ns_std_Func_impl_ctor_BSDismemberUtils {
extern char std_Func_impl_vftable_13;
struct Src { uint64_t a, b, c; };
struct Dst { void* vtbl; uint64_t a, b, c; };
Dst* std_Func_impl_ctor_BSDismemberUtils(Dst* self, Src* src)
{
    self->vtbl = &std_Func_impl_vftable_13;
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace ns_std_Func_impl_ctor_BSDismemberUtils

// @f4 0x14029f9c0
namespace ns_std_allocator_ctor_BSDismemberUtils {
// Returns the object itself.
void* std_allocator_ctor_BSDismemberUtils(void* self) { return self; }
}   // namespace ns_std_allocator_ctor_BSDismemberUtils

// @f4 0x14029f9d0
namespace ns_std_allocator_ctor_BSDismemberUtils_2 {
// Returns the object itself.
void* std_allocator_ctor_BSDismemberUtils_2(void* self) { return self; }
}   // namespace ns_std_allocator_ctor_BSDismemberUtils_2

// @f4 0x14029f9e0
namespace ns_std_allocator_ctor_BSDismemberUtils_3 {
// Returns the object itself.
void* std_allocator_ctor_BSDismemberUtils_3(void* self) { return self; }
}   // namespace ns_std_allocator_ctor_BSDismemberUtils_3

// @f4 0x14029f9f0
namespace ns_std_allocator_ctor_BSDismemberUtils_4 {
// Returns the object itself.
void* std_allocator_ctor_BSDismemberUtils_4(void* self) { return self; }
}   // namespace ns_std_allocator_ctor_BSDismemberUtils_4

// @f4 0x14029fa00
namespace ns_BSDismember_ConnectedTRI_ctor_BSDismember_ConnectedTRI {
extern "C" void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_u_int_BSScrapArrayAllocator(void* self, void* src);

extern "C" void* BSDismember_ConnectedTRI_ctor(void* self, void* src)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<uint64_t*>(s);
    BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_u_int_BSScrapArrayAllocator(dst + 8, s + 8);
    dst[0x28] = s[0x28];
    return self;
}
}   // namespace ns_BSDismember_ConnectedTRI_ctor_BSDismember_ConnectedTRI

// @f4 0x14029fa40
namespace ns_BSDismember_ConnectedTRI_ctor_u_int64 {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

namespace BSDismember {
// A TRI file joined to a dismembered part.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ConnectedTRI {
    ConnectedTRI(uint64_t id);

    // BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
    static void BSTArrayBase_ctor(void* array);

    uint64_t id;
    BSScrapArrayAllocator allocator;
    uint8_t items[8];
    bool loaded;
};

// src: modding community (Buffout 4 PDB)
ConnectedTRI::ConnectedTRI(uint64_t id) : id(id)
{
    BSTArrayBase_ctor(items);
    loaded = false;
}
}
}   // namespace ns_BSDismember_ConnectedTRI_ctor_u_int64

// @f4 0x14029fa70
namespace ns_BSDismember_DismembermentData_ctor {
// src: PC_PDB_2019 0x14029fa70
// BSDismember::DismembermentData::DismembermentData(const InitParams& arInitParams): copies the cut transforms and
// plane, resolves the triangle shape's vertex/index streams and allocates one flag byte per triangle.

struct NiMatrix3 {
    __m128 entry[3];

    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& other) {
        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[0])));
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[1])));
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[2])));
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;    // 00
    union {
        struct {
            NiPoint3 m_Translate;  // 30
            float m_fScale;        // 3c
        };
        __m128 m_TranslateScale;
    };

    NiTransform() : m_fScale(1.0f) {}
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate) {
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_TranslateScale), _mm_load_ps(reinterpret_cast<const float*>(&other.m_TranslateScale)));
    }
};

namespace BSGraphics {
struct TriShapeDataAccess {
    void* pDirect;              // 00
    uint8_t unknown08[0x18];    // 08
    uint32_t uiDataOffset;      // 20
    uint32_t unknown24;         // 24
    uint8_t* pData;             // 28
    uint8_t* pFallback;         // 30
};
}

struct IndexBuffer;

struct TriShapeVtbl {
    void* unknownSlots[61];
    IndexBuffer* (*GetCustomIndexBuffer)(void* shape);  // 1e8
};

struct TriShape {
    TriShapeVtbl* vtable;           // 000
    uint8_t unknown008[0x148];      // 008
    uint64_t uiVertexDesc;          // 150
    uint8_t unknown158[0x8];        // 158
    uint32_t uiNumTris;             // 160
    uint8_t unknown164[0x1c];       // 164
    uint32_t uiNumCustomIndices;    // 180
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSGraphics_gRenderer;
extern const __m128 xmm_7f7fffff7f7fffff7f7fffff7f7fffff;
extern const __m128 xmm_ff7fffffff7fffffff7fffffff7fffff;

BSGraphics::TriShapeDataAccess* BSGraphics_Utility_GetTriShapeDataAccess(TriShape* shape, bool create);                                   // Utility::GetTriShapeDataAccess
BSGraphics::TriShapeDataAccess* BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_IndexBuffer_bool(void* renderer, IndexBuffer* buffer, bool create);  // Renderer::GetTriShapeDataAccess
uint64_t BSGeometry_GetVertexDesc(TriShape* shape);                                                                        // BSGeometry::GetVertexDesc
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);                                                             // MemoryManager::UpdateInitState
void* MemoryManager_GetThreadScrapHeap(void* manager);                                                                             // MemoryManager::GetThreadScrapHeap
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, uint64_t size, uint64_t alignment);                                        // ScrapHeap::Allocate

namespace BSDismember {
struct MeatCapData;
void BSDismember_MeatCapData_ctor(MeatCapData* data);  // MeatCapData::MeatCapData

struct MeatCapData {
    MeatCapData() { BSDismember_MeatCapData_ctor(this); }

    uint8_t data[0x347010];
};

struct DismembermentData {
    struct InitParams {
        NiTransform kSharedXForm;   // 00
        NiTransform kOriginOffset;  // 40
        __m128 vCutPos;             // 80
        __m128 vCutNormal;          // 90
        TriShape* pOriginalTri;     // a0
    };

    DismembermentData(const InitParams& arInitParams);

    MeatCapData MCData;                          // 000000
    NiTransform kRefPose;                        // 347010
    NiTransform kSharedXForm;                    // 347050
    NiTransform kOriginOffset;                   // 347090
    __m128 vCutPos;                              // 3470d0
    __m128 vCutNormal;                           // 3470e0
    __m128 vMinExtents;                          // 3470f0
    __m128 vMaxExtents;                          // 347100
    TriShape* pOriginalTri;                      // 347110
    BSGraphics::TriShapeDataAccess* pTriData;    // 347118
    BSGraphics::TriShapeDataAccess* pCustomData; // 347120
    const uint8_t* pVerts;                       // 347128
    const uint8_t* pIndices;                     // 347130
    const uint8_t* pBones;                       // 347138
    uint8_t* pFlags;                             // 347140
    uint64_t uiVertDesc;                         // 347148
    uint32_t uiStride;                           // 347150
    uint32_t uiSegment;                          // 347154
    uint32_t uiSubSegment;                       // 347158
    uint32_t uiNumTris;                          // 34715c
    bool bNoBodyStump;                           // 347160
    bool bForceBody;                             // 347161
    bool bForceLimb;                             // 347162
    bool bValid;                                 // 347163
};

DismembermentData::DismembermentData(const InitParams& arInitParams)
    : kSharedXForm(arInitParams.kSharedXForm),
      kOriginOffset(arInitParams.kOriginOffset),
      vCutPos(arInitParams.vCutPos),
      vCutNormal(arInitParams.vCutNormal),
      pOriginalTri(arInitParams.pOriginalTri),
      pTriData(0),
      pCustomData(0) {
    if (pOriginalTri) {
        pTriData = BSGraphics_Utility_GetTriShapeDataAccess(pOriginalTri, true);
        pVerts = pTriData->pData;
        pBones = pVerts + ((pOriginalTri->uiVertexDesc >> 26) & 0x3c);
        IndexBuffer* customIndices = pOriginalTri->vtable->GetCustomIndexBuffer(pOriginalTri);
        if (customIndices) {
            uiNumTris = pOriginalTri->uiNumCustomIndices / 3;
            pCustomData = BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_IndexBuffer_bool(&BSGraphics_gRenderer, customIndices, true);
            pIndices = pCustomData->pDirect ? pCustomData->pData + pCustomData->uiDataOffset : pCustomData->pFallback;
        } else {
            uiNumTris = pOriginalTri->uiNumTris;
            pIndices = pTriData->pDirect ? pTriData->pData + pTriData->uiDataOffset : pTriData->pFallback;
        }
        uiVertDesc = BSGeometry_GetVertexDesc(pOriginalTri);
        uiStride = static_cast<uint32_t>((uiVertDesc << 2) & 0x3c);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        pFlags = static_cast<uint8_t*>(ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), uiNumTris, 16));
        memset(pFlags, 0, uiNumTris);
        const __m128 minExtents = _mm_load_ps(reinterpret_cast<const float*>(&xmm_7f7fffff7f7fffff7f7fffff7f7fffff));
        const __m128 maxExtents = _mm_load_ps(reinterpret_cast<const float*>(&xmm_ff7fffffff7fffffff7fffffff7fffff));
        _mm_store_ps(reinterpret_cast<float*>(&vMinExtents), minExtents);
        _mm_store_ps(reinterpret_cast<float*>(&vMaxExtents), maxExtents);
    }
}
}
}   // namespace ns_BSDismember_DismembermentData_ctor

// @f4 0x14029fd70
namespace ns_BSDismember_MeatCapData_ctor {
struct Element
{
    uint64_t first;
    uint64_t second;
};

struct Cell
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint8_t unk08[0x200];
};

struct Object
{
    uint8_t unk00[0x20000];
    Element array1[2048];
    Element array2[2048];
    uint8_t unk30000[0xa200];
    Cell array3[6144];
    uint8_t unk346200[0xe00];
    uint32_t field347000;
    uint16_t field347004;
    uint16_t unk347006;
    uint32_t field347008;
};

void BSDismember_MeatCapData_Init(Object* object);

Object* BSDismember_MeatCapData_ctor(Object* object)
{
    uint64_t* first = &object->array1[0].second;
    for (int i = 0x7ff; i >= 0; --i)
    {
        first[-1] = 0;
        first[0] = 0;
        first += 2;
    }

    uint64_t* second = &object->array2[0].second;
    for (int i = 0x7ff; i >= 0; --i)
    {
        second[-1] = 0;
        second[0] = 0;
        second += 2;
    }

    Cell* cell = object->array3;
    for (int i = 0x17ff; i >= 0; --i)
    {
        cell->unk04 = 0;
        cell->unk06 = 0;
        ++cell;
    }

    object->field347000 = 0;
    object->field347004 = 0;
    object->field347008 = 0;
    BSDismember_MeatCapData_Init(object);
    return object;
}
}   // namespace ns_BSDismember_MeatCapData_ctor

// @f4 0x14029fe50
namespace ns_BSDismember_VertexData_ctor {
union __declspec(align(16)) NiColorA
{
public:
    struct
    {
        float r, g, b, a;
    };
    struct
    {
        uint32_t rBits, gBits, bBits, aBits;
    };
    struct
    {
        uint64_t rg;
        uint64_t ba;
    };

    NiColorA()
    {
        rg = 0;
        ba = 0;
    }
};

struct __declspec(align(16)) NiPoint3A
{
    float x, y, z, w;

    NiPoint3A& operator=(const NiPoint3A& value)
    {
        _mm_store_ps(&x, _mm_load_ps(&value.x));
        return *this;
    }
};

union __declspec(align(16)) NiPoint2
{
public:
    struct
    {
        float x, y;
    };
    uint64_t bits;

    NiPoint2& operator=(const NiPoint2& value)
    {
        bits = value.bits;
        return *this;
    }
};

struct __declspec(align(16)) BoneIndex
{
    unsigned char value[4];
};

struct __declspec(align(16)) Index
{
    uint16_t value;
};

union __declspec(align(16)) EyeData
{
    float value;
    uint32_t bits;
};

extern uint32_t NiColorA_WHITE;
extern uint32_t NiColorA_WHITE_g;
extern uint32_t NiColorA_WHITE_b;
extern uint32_t NiColorA_WHITE_a;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern NiPoint2 NiPoint2_ZERO;

namespace BSDismember
{
struct VertexData
{
    NiColorA Color;
    NiColorA BoneWeights;
    NiPoint3A Position;
    NiPoint3A Normal;
    NiPoint3A Binormal;
    NiPoint3A Tangent;
    NiPoint2 TexCoord0;
    NiPoint2 TexCoord1;
    BoneIndex uiBoneIndex;
    Index uiOriginalIndex;
    Index uiMyIndex;
    EyeData fEyeData;

    VertexData();
};

// src: PC_PDB_2019 0x14029fe50
VertexData::VertexData()
{
    __m128 zero = _mm_setzero_ps();
    Color.rBits = NiColorA_WHITE;
    Color.gBits = NiColorA_WHITE_g;
    Color.bBits = NiColorA_WHITE_b;
    const uint32_t alpha = NiColorA_WHITE_a;

    _mm_store_ss(&BoneWeights.r, zero);
    Color.aBits = alpha;
    _mm_store_ss(&BoneWeights.g, zero);
    _mm_store_ss(&BoneWeights.b, zero);
    _mm_store_ss(&BoneWeights.a, zero);

    Tangent.x = NiPoint3_ZERO_2;
    Tangent.y = NiPoint3_ZERO_y;
    Tangent.z = NiPoint3_ZERO_z;
    Position = Normal = Binormal = Tangent;

    TexCoord0 = TexCoord1 = NiPoint2_ZERO;
    memset(uiBoneIndex.value, 0, sizeof(uiBoneIndex.value));
    fEyeData.bits = 0;
    uiMyIndex.value = 0xffff;
}
}
}   // namespace ns_BSDismember_VertexData_ctor

// @f4 0x14029ff10
namespace ns_BSScrapArray_BSDismember_ConnectedTRI_dtor {
void BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_dtor();

void BSScrapArray_BSDismember_ConnectedTRI_dtor(void)
{
    BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_dtor();
    return;
}
}   // namespace ns_BSScrapArray_BSDismember_ConnectedTRI_dtor

// @f4 0x14029ff20
namespace ns_BSScrapArray_BSDismember_SortedBoneData_dtor {
struct BSDismember_SortedBoneData;  // BSDismember::SortedBoneData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>
struct BSDismember_SortedBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSDismember_SortedBoneData_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSDismember_SortedBoneDataArrayScrap::BSScrapArray_BSDismember_SortedBoneData_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSDismember_SortedBoneData_dtor

// @f4 0x14029ff50
namespace ns_BSStaticStringT_4096_dtor {
struct S_14029ff50 { char pad0[0x1000]; void* p; };
void BSStaticStringT_4096_dtor(S_14029ff50* self)
{
    if (self->p)
        self->p = 0;
}
}   // namespace ns_BSStaticStringT_4096_dtor

// @f4 0x14029ff70
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_dtor {
struct S_14029ff70 { char pad0[0x1000]; void* p; };
void BSStringT_char_4096_FixedLengthMemoryManagementPol_dtor(S_14029ff70* self)
{
    if (self->p)
        self->p = 0;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_dtor

// @f4 0x14029ff90
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_dtor {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_dtor(int64_t argument1)
{
  uint32_t *value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = (uint32_t *)(*(int64_t *)(argument1 + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + -4) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1 + -6));
          *value1 = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1));
        value1 = value1 + 0xc;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_dtor

// @f4 0x1402a0010
namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_dtor

// @f4 0x1402a0070
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_dtor {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        ScrapHeap_Deallocate(alloc, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining uint32 items and returns pages via the queue allocator.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        ScrapHeap_Deallocate(alloc, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_dtor

// @f4 0x1402a0190
namespace ns_BSTObjectArena_dtor_BSDismemberUtils {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefObj {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        ScrapHeap_Deallocate(alloc, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases remaining smart-pointer items and returns pages via the queue allocator.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        ScrapHeap_Deallocate(alloc, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSDismemberUtils

// @f4 0x1402a02c0
namespace ns_BSTObjectArena_dtor_BSDismemberUtils_2 {
void BSTObjectArena_Clear_BSDismemberUtils(void*, unsigned char);
void BSTObjectArenaScrapAllocBase_dtor(void*);

void BSTObjectArena_dtor_BSDismemberUtils_2(void* apArg1)
{
    BSTObjectArena_Clear_BSDismemberUtils(apArg1, 1);
    BSTObjectArenaScrapAllocBase_dtor(apArg1);
}
}   // namespace ns_BSTObjectArena_dtor_BSDismemberUtils_2

// @f4 0x1402a0300
namespace ns_NiPointer_BSSubIndexTriShape_dtor {
struct RObj { void (**vt)(RObj*); long ref; };
struct RHold { RObj* p; };
void NiPointer_BSSubIndexTriShape_dtor(RHold* self)
{
    RObj* o = self->p;
    if (o && _InterlockedDecrement(&o->ref) == 0)
        o->vt[1](o);
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_dtor

// @f4 0x1402a0320
namespace ns_std_Func_base_dtor_BSDismemberUtils {
extern void* std_Func_base_vftable_3[];

void std_Func_base_dtor_BSDismemberUtils(void** apObject)
{
	*apObject = std_Func_base_vftable_3;
}
}   // namespace ns_std_Func_base_dtor_BSDismemberUtils

// @f4 0x1402a0330
namespace ns_std_Func_class_dtor_BSDismemberUtils {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSDismemberUtils(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSDismemberUtils

// @f4 0x1402a0370
namespace ns_std_function_dtor_BSDismemberUtils {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSDismemberUtils();
};

void ObjectStub::std_function_dtor_BSDismemberUtils()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSDismemberUtils

// @f4 0x1402a03c0
namespace ns_BSDismember_ConnectedTRI_dtor {
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* param);
    void BSTArrayBase_dtor(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void BSDismember_ConnectedTRI_dtor(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        BSScrapArrayAllocator_Deallocate(sub_obj);
        sub_obj->field_18 = 0;
    }

    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace ns_BSDismember_ConnectedTRI_dtor

// @f4 0x1402a03f0
namespace ns_BSDismember_DismembermentData_dtor {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char BSGraphics_gRenderer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* pool, void* block);

class Holder
{
public:
    void BSDismember_DismembermentData_dtor();

    char pad[0x347118];
    void* blockA;       // 0x347118
    void* blockB;       // 0x347120
    char pad2[0x347140 - 0x347128];
    void* scrapBlock;   // 0x347140
};

void Holder::BSDismember_DismembermentData_dtor()
{
    if (scrapBlock)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), scrapBlock);
    }
    if (blockA)
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, blockA);
    if (blockB)
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, blockB);
}
}   // namespace ns_BSDismember_DismembermentData_dtor

// @f4 0x1402a0520
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_operator_cast_char {
extern char string_2;
struct S_1402a0520 { char pad0[0x1000]; void* p; };
void* BSStringT_char_4096_FixedLengthMemoryManagementPol_operator_cast_char(S_1402a0520* self)
{
    return self->p ? self->p : (void*)&string_2;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_operator_cast_char

// @f4 0x1402a0540
namespace ns_BSTSmartPointer_operator_cast_void_cdecl_void_BSDismemberUtils {
extern void BSTSmartPointerPrivate_IfHelperDummy();
struct S_1402a0540 { void* p; };
void (*BSTSmartPointer_operator_cast_void_cdecl_void_BSDismemberUtils(S_1402a0540* self))()
{
    void (*r)() = &BSTSmartPointerPrivate_IfHelperDummy;
    if (!self->p) r = 0;
    return r;
}
}   // namespace ns_BSTSmartPointer_operator_cast_void_cdecl_void_BSDismemberUtils

// @f4 0x1402a0560
namespace ns_NiPointer_BSSubIndexTriShape_operator_cast_BSSubIndexTriShape {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSSubIndexTriShape_operator_cast_BSSubIndexTriShape(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSSubIndexTriShape_operator_cast_BSSubIndexTriShape

// @f4 0x1402a0570
namespace ns_DirectX_XMVECTORU32_operator_cast_m128 {
// Four floats held as one 16-byte vector.
struct Quad
{
	__m128 m_value;  // 00

	Quad DirectX_XMVECTORU32_operator_cast_m128() const;
};

// Returns a copy of the vector (through the hidden result pointer).
Quad Quad::DirectX_XMVECTORU32_operator_cast_m128() const
{
	Quad result;
	result.m_value = m_value;
	return result;
}
}   // namespace ns_DirectX_XMVECTORU32_operator_cast_m128

// @f4 0x1402a0580
namespace ns_BSTSmartPointer_operator_arrow_BSDismemberUtils {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_BSDismemberUtils(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_BSDismemberUtils

// @f4 0x1402a0590
namespace ns_NiPointer_BSSubIndexTriShape_operator_arrow {
uint64_t NiPointer_BSSubIndexTriShape_operator_arrow(const unsigned char* object)
{
    return *reinterpret_cast<const uint64_t*>(object);
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_operator_arrow

// @f4 0x1402a05a0
namespace ns_BSTArrayConstIterator_NiTransform_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_NiTransform_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayConstIterator_NiTransform_operator_mul

// @f4 0x1402a05b0
namespace ns_BSTArrayIterator_BSDismember_ConnectedTRI_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BSDismember_ConnectedTRI_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_BSDismember_ConnectedTRI_operator_mul

// @f4 0x1402a05c0
namespace ns_NiPointer_BSSkin_BoneData_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSSkin_BoneData_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSSkin_BoneData_operator_mul

// @f4 0x1402a05d0
namespace ns_operator_mul_float_NiColorA {
struct V4_1402a05d0 { float x, y, z, w; };
V4_1402a05d0* operator_mul_float_NiColorA(V4_1402a05d0* self, float s, V4_1402a05d0* src)
{
    *self = *src;
    self->x *= s;
    self->y *= s;
    self->z *= s;
    self->w *= s;
    return self;
}
}   // namespace ns_operator_mul_float_NiColorA

// @f4 0x1402a0620
namespace ns_operator_mul_float_NiPoint2 {
struct V2_1402a0620 { float x, y; };
V2_1402a0620* operator_mul_float_NiPoint2(V2_1402a0620* self, float s, V2_1402a0620* src)
{
    *self = *src;
    self->x *= s;
    self->y *= s;
    return self;
}
}   // namespace ns_operator_mul_float_NiPoint2

// @f4 0x1402a0640
namespace ns_operator_mul_float_NiPoint3A {
struct __declspec(align(16)) V4a { float x, y, z, w; };
V4a* operator_mul_float_NiPoint3A(V4a* self, float s, V4a* src)
{
    __m128 sc = _mm_set1_ps(s);
    __m128 v = _mm_load_ps(&src->x);
    __m128 r = _mm_mul_ps(v, sc);
    _mm_store_ps(&self->x, r);
    return self;
}
}   // namespace ns_operator_mul_float_NiPoint3A

// @f4 0x1402a0660
namespace ns_NiColorA_operator_mul {
struct V4_1402a0660 { float x, y, z, w; };
V4_1402a0660* NiColorA_operator_mul(V4_1402a0660* src, V4_1402a0660* out, float s)
{
    *out = *src;
    out->x *= s;
    out->y *= s;
    out->z *= s;
    out->w *= s;
    return out;
}
}   // namespace ns_NiColorA_operator_mul

// @f4 0x1402a06b0
namespace ns_NiMatrix3_operator_mul_NiPoint3A {
struct __declspec(align(16)) V4a { float x, y, z, w; };
struct __declspec(align(16)) M3_1402a06b0 { V4a c0, c1, c2; };
V4a* NiMatrix3_operator_mul(M3_1402a06b0* m, V4a* out, V4a* v)
{
    __m128 vv = _mm_load_ps(&v->x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    _mm_store_ps(&out->x, r);
    return out;
}
}   // namespace ns_NiMatrix3_operator_mul_NiPoint3A

// @f4 0x1402a06e0
namespace ns_NiTransform_operator_mul_NiPoint3A {
struct __declspec(align(16)) V4a { float x, y, z, w; };
struct __declspec(align(16)) M4_1402a06e0 { V4a c0, c1, c2, c3; };
V4a* NiTransform_operator_mul_NiPoint3A(M4_1402a06e0* m, V4a* out, V4a* v)
{
    __m128 vv = _mm_load_ps(&v->x);
    __m128 c3 = _mm_load_ps(&m->c3.x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    __m128 vw = _mm_shuffle_ps(c3, c3, 0xff);
    r = _mm_mul_ps(r, vw);
    r = _mm_add_ps(r, c3);
    _mm_store_ps(&out->x, r);
    return out;
}
}   // namespace ns_NiTransform_operator_mul_NiPoint3A

// @f4 0x1402a0720
namespace ns_BSTArrayConstIterator_NiTransform_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_NiTransform_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_NiTransform_operator_inc

// @f4 0x1402a0730
namespace ns_BSTArrayIterator_BSDismember_ConnectedTRI_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_BSDismember_ConnectedTRI_operator_inc(Obj* self) { self->m_value += 0x30; return self; }
}   // namespace ns_BSTArrayIterator_BSDismember_ConnectedTRI_operator_inc

// @f4 0x1402a0740
namespace ns_NiColorA_operator_sub {
// NiColorA_operator_sub: four-component float subtraction, returning this minus a_rhs by value.

struct Float4
{
    Float4& operator-=(const Float4& a_rhs)
    {
        x -= a_rhs.x;
        y -= a_rhs.y;
        z -= a_rhs.z;
        w -= a_rhs.w;
        return *this;
    }

    Float4 NiColorA_operator_sub(const Float4& a_rhs) const;

    float x;
    float y;
    float z;
    float w;
};

Float4 Float4::NiColorA_operator_sub(const Float4& a_rhs) const
{
    Float4 result(*this);
    result -= a_rhs;
    return result;
}
}   // namespace ns_NiColorA_operator_sub

// @f4 0x1402a07a0
namespace ns_NiPoint2_operator_sub {
struct Point2 {
    float x;
    float y;

    Point2() {}
    Point2 NiPoint2_operator_sub(const Point2& other) const;
};

// NiPoint2_operator_sub: the difference of two points (this minus other).  src: reasoned name (placeholder kept)
Point2 Point2::NiPoint2_operator_sub(const Point2& other) const
{
    Point2 result = *this;
    result.x -= other.x;
    result.y -= other.y;
    return result;
}
}   // namespace ns_NiPoint2_operator_sub

// @f4 0x1402a07d0
namespace ns_NiColorA_operator_add {
// Four-float addition from the reviewed New Vegas reference.
struct Float4 {
 float r,g,b,a;
 Float4 NiColorA_operator_add(const Float4& d) const;
};
Float4 Float4::NiColorA_operator_add(const Float4& d) const {
 Float4 c=*this;
 c.r+=d.r; c.g+=d.g; c.b+=d.b; c.a+=d.a;
 return c;
}
}   // namespace ns_NiColorA_operator_add

// @f4 0x1402a0830
namespace ns_std_Func_class_operator_call_BSFlattenedBoneTree_int {
// The callable's vtable: slot 2 takes the value and the referenced argument.  src: reasoned name
struct CallableVtbl
{
    void* m_pad00[2];
    void (*slot2)(void* self, int a2, int& a3);   // +0x10
};

// The callable stored by the functor.  src: reasoned name
struct Callable
{
    CallableVtbl* m_pVtable;   // +0x00
};

// The functor that owns the callable.  src: reasoned name
struct Functor
{
    uint8_t   m_pad00[0x18];
    Callable* m_pCallable;     // +0x18
};

// Reports a call on an empty functor.  src: symbol (std::_Xbad_function_call)
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

// Invokes the stored callable.  src: reasoned name
void std_Func_class_operator_call_BSFlattenedBoneTree_int(Functor* self, int a2, int a3)
{
    Callable* pCallable = self->m_pCallable;
    if (pCallable == NULL)
        std::_Xbad_function_call();

    pCallable->m_pVtable->slot2(pCallable, a2, a3);
}
}   // namespace ns_std_Func_class_operator_call_BSFlattenedBoneTree_int

// @f4 0x1402a0870
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSSubIndexTriShape_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BSSubIndexTriShape_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402a08e0
namespace ns_std_Func_base_scalar_deleting_dtor_BSDismemberUtils {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_3;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_BSDismemberUtils(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_3;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSDismemberUtils

// @f4 0x1402a0930
namespace ns_std_Func_impl_scalar_deleting_dtor_BSDismemberUtils {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_3;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_BSDismemberUtils(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_3;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BSDismemberUtils

// @f4 0x1402a0980
namespace ns_BSDismember_ConnectedTRI_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pScrapHeap;         // 00
    void* pBuffer;            // 08
    unsigned int uiCapacity;  // 10
};

// BSTArrayBase::~BSTArrayBase (protected; called by placeholder until BSTArray.h declares it)
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSDismember {
    // src: PC_PDB_2019 (struct and member names, layout)
    struct ConnectedTRI {
        static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        uint64_t uiMyTriID;                    // 00
        BSScrapArray<unsigned int> EdgeIndex;  // 08
        bool bVisited;                         // 28
    };

    // src: PC_PDB_2019 0x1402a0980 (the compiler-generated scalar deleting destructor, emitted by these deletes)
    inline void DeleteConnectedTRIs(ConnectedTRI** appTris)
    {
        for (int i = 0; i < 3; ++i)
            delete appTris[i];
    }

    extern void (*const spfnDeleteConnectedTRIs)(ConnectedTRI**) = &DeleteConnectedTRIs;
}
}   // namespace ns_BSDismember_ConnectedTRI_scalar_deleting_dtor

// @f4 0x1402a0a00
namespace ns_BSDismember_DismembermentData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSDismember_DismembermentData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSDismember_DismembermentData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSDismember_DismembermentData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSDismember_DismembermentData_scalar_deleting_dtor

// @f4 0x1402a0b20
namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Add

// @f4 0x1402a0b80
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_AddUninitialized {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 48);
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1402a0bc0
namespace ns_BSTArray_AddUninitialized_BSDismemberUtils {
struct BSDismember_SortedBoneData;  // BSDismember::SortedBoneData
class ScrapHeap;

// BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>
struct BSDismember_SortedBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDismember_SortedBoneDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSDismember::SortedBoneData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSDismemberUtils

// @f4 0x1402a0c30
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_Clear {
struct ScrapHeap;

template <class Entry>
struct ScrapArray
{
    ScrapHeap* heap;
    Entry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct EntryData;
struct ArrayEntry
{
    uint64_t key;
    ScrapArray<EntryData> values;
    uint64_t entryState;
};

void BSScrapArrayAllocator_Deallocate(void* storage);
void BSTArrayBase_dtor(uint32_t* count);

inline void ClearValues(ScrapArray<EntryData>& values)
{
    if (values.entries)
    {
        BSScrapArrayAllocator_Deallocate(&values);
        values.count = 0;
    }
    BSTArrayBase_dtor(&values.count);
}

void BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_Clear(ScrapArray<ArrayEntry>* array, bool freeStorage)
{
    ArrayEntry* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                ClearValues(entry->values);
                ++entry;
            } while (--remaining);
        }
        if (freeStorage)
            BSScrapArrayAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_Clear

// @f4 0x1402a0cc0
namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSDismember_SortedBoneData_BSScrapArrayAllocator_Clear

// @f4 0x1402a0cf0
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Clear {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);

struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued 32-bit items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_Clear

// @f4 0x1402a0e40
namespace ns_BSTObjectArena_Clear_BSDismemberUtils {
// Hands a page back to the allocator the queue was built with.
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);

struct RefObj {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
};

struct Item {
    RefObj* obj;
};

struct Page {
    enum { ITEMS_PER_PAGE = 32 };

    Item items[ITEMS_PER_PAGE];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    // Drops the front page: the queue either recycles it into the free list or hands it back.
    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Empties the queue: releases every held object, then drains the remaining pages and the free list.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        RefObj* obj = curItem->obj;
        if (obj != NULL) {
            long left = _InterlockedDecrement(&obj->refCount);
            if (left == 0) {
                obj->ReleaseThis();
            }
        }
        Page* cur = head;
        ++curItem;
        if (curItem >= cur->items + Page::ITEMS_PER_PAGE) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSDismemberUtils

// @f4 0x1402a0fa0
namespace ns_BSTObjectArena_Clear_BSDismemberUtils_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSGraphics_gRenderer[];
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_GetThreadScrapHeap(void* mgr);
void __fastcall ScrapHeap_Deallocate(void* heap, void* ptr);
void __fastcall BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* pool, void* ptr);
}

struct Item {
    uint8_t pad0[0x347118];
    void* pA;
    void* pB;
    uint8_t pad1[0x18];
    void* pBuf;
    uint8_t pad2[0x28];

    ~Item() {
        if (pBuf) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
            ScrapHeap_Deallocate(heap, pBuf);
        }
        if (pA) {
            BSGraphics_Renderer_ReleaseTriShapeDataAccess(BSGraphics_gRenderer, pA);
        }
        if (pB) {
            BSGraphics_Renderer_ReleaseTriShapeDataAccess(BSGraphics_gRenderer, pB);
        }
    }
};

struct Page {
    Item items[1];
    Page* next;
};

struct Arena {
    void* pHeap;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0;
            curItem = 0;
            tailNext = &head;
            tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(pHeap, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys all arena objects and optionally frees active and free-list pages.
// src: PC_PDB_2019 0x1402a0fa0
void Arena::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[1]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = 0;
    headPtr = 0;
    curItem = 0;
    tailNext = &head;
    if (freePages) {
        while (freeList != 0) {
            Page* next = freeList->next;
            ScrapHeap_Deallocate(pHeap, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSDismemberUtils_2

// @f4 0x1402a1170
namespace ns_BSTObjectArena_ClearFront_BSDismemberUtils {
// src: reasoned
struct ScrapHeap;

void ScrapHeap_Deallocate(ScrapHeap* heap, void* memory);  // frees a scrap-heap block  src: reasoned

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArenaScrapAlignAlloc<16>)
struct BSTObjectArenaScrapAlignAlloc_1402a1170 {
    ScrapHeap* pHeap;  // src: reasoned

    void Free(void* memory) { ScrapHeap_Deallocate(pHeap, memory); }
};

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArena<unsigned int,BSTObjectArenaScrapAlignAlloc<16>,32>)
struct BSTObjectArena_1402a1170 : BSTObjectArenaScrapAlignAlloc_1402a1170 {
    // src: PC_PDB_2019 0x1402a1170 (BSTObjectArena::Page)
    struct Page {
        unsigned int Data[32];  // src: reasoned
        Page* pNext;            // src: reasoned
    };

    Page* pHead;          // src: PC_PDB_2019 0x1402a1170
    Page** ppTail;        // src: PC_PDB_2019 0x1402a1170
    Page* pCurr;          // src: PC_PDB_2019 0x1402a1170
    Page* pAvail;         // src: PC_PDB_2019 0x1402a1170
    char* pCurrAddPos;    // src: PC_PDB_2019 0x1402a1170
    char* pCurrHeadPos;   // src: PC_PDB_2019 0x1402a1170
    unsigned int Size;    // src: PC_PDB_2019 0x1402a1170

    void BSTObjectArena_ClearFront_BSDismemberUtils(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1402a1170 (BSTObjectArena<...>::ClearFront(abFreeMemory))
void BSTObjectArena_1402a1170::BSTObjectArena_ClearFront_BSDismemberUtils(bool abFreeMemory) {
    pCurrHeadPos += sizeof(unsigned int);
    Page* page = pHead;
    if (pCurrHeadPos >= (char*)&page->pNext) {
        Page* next = page->pNext;
        if (page == pCurr) {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)next;
        }
        if (abFreeMemory) {
            Free(page);
        } else {
            page->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSDismemberUtils

// @f4 0x1402a1200
namespace ns_BSTObjectArena_ClearFront_BSDismemberUtils_2 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_BSDismemberUtils_2(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_BSDismemberUtils_2(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_ClearFront_BSDismemberUtils_2(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_BSDismemberUtils_2(this, a_flag);
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSDismemberUtils_2

// @f4 0x1402a1260
namespace ns_BSTObjectArena_ClearFront_BSDismemberUtils_3 {
struct ScrapHeap;
struct WorkBlock;

struct WorkRecord
{
    std::aligned_storage<0x347170, 8>::type recordState;
};

struct WorkRecordPool
{
    ScrapHeap* heap;
    WorkBlock* firstBlock;
    WorkBlock** tailLink;
    WorkBlock* currentBlock;
    WorkBlock* freeBlocks;
    WorkRecord* nextRecord;
    WorkRecord* firstRecord;
    uint32_t recordCount;

    void BSTObjectArena_ClearFront_BSDismemberUtils_3(bool releaseBlock);
};

void BSDismember_DismembermentData_dtor(WorkRecord* record);
void BSTObjectArena_RemoveHeadPage_BSDismemberUtils_3(WorkRecordPool* pool, bool releaseBlock);

void WorkRecordPool::BSTObjectArena_ClearFront_BSDismemberUtils_3(bool releaseBlock)
{
    BSDismember_DismembermentData_dtor(firstRecord);
    WorkRecord* firstBlockRecord = reinterpret_cast<WorkRecord*>(firstBlock);
    ++firstRecord;
    if (firstRecord >= firstBlockRecord + 1)
        BSTObjectArena_RemoveHeadPage_BSDismemberUtils_3(this, releaseBlock);
    --recordCount;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSDismemberUtils_3

// @f4 0x1402a12b0
namespace ns_BSGeometrySegmentSharedData_ClearValidCutOffsets {
struct FloatRecordCache
{
    void* allocator;
    void* allocation;
    uint32_t capacity;
    uint32_t count;
    size_t allocatedBytes;
    float* values;

    void BSGeometrySegmentSharedData_ClearValidCutOffsets();
};

void FloatRecordCache::BSGeometrySegmentSharedData_ClearValidCutOffsets()
{
    // Reset the cached values while retaining the first two fields of each record.
    for (uint32_t index = 0; index < count; ++index)
    {
        const size_t valuesPerRecord = 10;
        const size_t start = static_cast<size_t>(index) * valuesPerRecord;
        values[start + 2] = FLT_MAX;
        values[start + 3] = FLT_MAX;
        values[start + 4] = FLT_MAX;
        values[start + 5] = FLT_MAX;
        values[start + 6] = FLT_MAX;
        values[start + 7] = FLT_MAX;
        values[start + 8] = FLT_MAX;
        values[start + 9] = FLT_MAX;
    }
}
}   // namespace ns_BSGeometrySegmentSharedData_ClearValidCutOffsets

// @f4 0x1402a1340
namespace ns_NiPoint3A_CloseEnough {
struct __declspec(align(16)) V4a { float x, y, z, w; };
bool NiPoint3A_CloseEnough(V4a* a, V4a* b, float eps)
{
    __m128 av = _mm_load_ps(&a->x);
    __m128 z = _mm_setzero_ps();
    __m128 d = _mm_sub_ps(av, _mm_load_ps(&b->x));
    __m128 ad = _mm_max_ps(_mm_sub_ps(z, d), d);
    __m128 e = _mm_set1_ps(eps);
    __m128 c = _mm_cmple_ps(ad, e);
    return (_mm_movemask_ps(c) & 7) == 7;
}
}   // namespace ns_NiPoint3A_CloseEnough

// @f4 0x1402a1370
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_CopyFrom {
struct S_1402a1370 { char pad0[0x1000]; char* buf; char pad1008[2]; uint16_t size; };
void BSStringT_char_4096_FixedLengthMemoryManagementPol_CopyFrom(S_1402a1370* self, size_t off, char* dst, size_t dstSize)
{
    uint64_t avail = (uint64_t)self->size - off;
    uint64_t n = avail < dstSize ? avail : dstSize;
    char* src = self->buf + off;
    if (dst + dstSize > src && self->buf + n > dst)
        memmove_s(src, n, dst, dstSize);
    else
        memcpy_s(src, n, dst, dstSize);
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_CopyFrom

// @f4 0x1402a13c0
namespace ns_BSTObjectArenaScrapAlignAlloc_16_Deallocate {
void ScrapHeap_Deallocate(void*);

void BSTObjectArenaScrapAlignAlloc_16_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace ns_BSTObjectArenaScrapAlignAlloc_16_Deallocate

// @f4 0x1402a13d0
namespace ns_FixedLengthMemoryManagementPol_char_4096_Deallocate {
// An object whose method hands back an empty pointer through an out parameter.
struct Object {
    void FixedLengthMemoryManagementPol_char_4096_Deallocate(void** out);
};

// Clears the caller's pointer: this object has nothing to return.
void Object::FixedLengthMemoryManagementPol_char_4096_Deallocate(void** out)
{
    *out = nullptr;
}
}   // namespace ns_FixedLengthMemoryManagementPol_char_4096_Deallocate

// @f4 0x1402a13e0
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_DestructItems {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    unsigned capacity;
};

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

namespace BSDismember {
    struct ConnectedTRI {
        const void* triangle;
        BSTArray<unsigned, BSScrapArrayAllocator> connections;
        bool visited;
    };
}

template<>
// src: PC_PDB_2019 0x1402a13e0
void BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    BSDismember::ConnectedTRI* next = static_cast<BSDismember::ConnectedTRI*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ConnectedTRI();
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_DestructItems

// @f4 0x1402a1640
namespace ns_BSFlattenedBoneRef_GetName {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x137];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSFlattenedBoneRef_GetName(Object* apArg1)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (apArg1->m0 != 0)
    {
        if (apArg1->m8 >= 0)
        {
            return (uint8_t*)&apArg1->m0->m148->m90 + ((__int64)apArg1->m8 * 160);
        }
        return &apArg1->m0->m10;
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_BSFlattenedBoneRef_GetName

// @f4 0x1402a1780
namespace ns_BSDismember_MeatCapData_Init {
struct RecS { uint16_t first; char rest[0x206]; };
struct S_1402a1780 {
    char pad0[0x32000];
    uint64_t q[0x400];
    char pad34000[0x3000];
    uint16_t a[0x1800];
    char pad3a000[0x206];
    RecS b[0x1800];
};
void BSDismember_MeatCapData_Init(S_1402a1780* self)
{
    for (int i = 0; i < 0x1800; ++i) {
        self->a[i] = 0xffff;
        self->b[i].first = 0;
    }
    uint64_t* p = self->q;
    for (int i = 0; i < 0x80; ++i) {
        p[0] = 0; p[1] = 0; p[2] = 0;
        p += 8;
        p[-5] = 0; p[-4] = 0; p[-3] = 0; p[-2] = 0; p[-1] = 0;
    }
}
}   // namespace ns_BSDismember_MeatCapData_Init

// @f4 0x1402a1800
namespace ns_BGSBodyPart_IsMeatCapSeverPart {
struct Flags
{
	char pad00[0x114];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool BGSBodyPart_IsMeatCapSeverPart(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_BGSBodyPart_IsMeatCapSeverPart

// @f4 0x1402a1810
namespace ns_BGSBodyPart_IsSeverablePart {
struct Object
{
    bool BGSBodyPart_IsSeverablePart() const;

    uint8_t unk00[0x114];
    bool flag : 1; // 0x114, bit 0
};

// Whether flag bit 0 is set.
bool Object::BGSBodyPart_IsSeverablePart() const
{
    return flag;
}
}   // namespace ns_BGSBodyPart_IsSeverablePart

// @f4 0x1402a1820
namespace ns_NiMatrix3ApplyToV4 {
struct __declspec(align(16)) V4a { float x, y, z, w; };
struct __declspec(align(16)) M3_1402a1820 { V4a c0, c1, c2; };
__m128 NiMatrix3ApplyToV4_NiMatrix3_m128(M3_1402a1820* m, V4a* v)
{
    __m128 vv = _mm_load_ps(&v->x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    return r;
}
}   // namespace ns_NiMatrix3ApplyToV4

// @f4 0x1402a1850
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd

// @f4 0x1402a1860
namespace ns_BSTObjectArena_PageEnd_BSDismemberUtils {
void* BSTObjectArena_PageEnd_BSDismemberUtils(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEnd_BSDismemberUtils

// @f4 0x1402a1870
namespace ns_BSTObjectArena_PageEnd_BSDismemberUtils_2 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_BSDismemberUtils_2(Obj* self) { return (Obj*)((char*)self + 0x347170); }
}   // namespace ns_BSTObjectArena_PageEnd_BSDismemberUtils_2

// @f4 0x1402a1880
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEndT(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_PageEndT

// @f4 0x1402a1890
namespace ns_BSTObjectArena_PageEndT_BSDismemberUtils {
void* BSTObjectArena_PageEndT_BSDismemberUtils(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEndT_BSDismemberUtils

// @f4 0x1402a18a0
namespace ns_DirectX_Internal_PermuteHelper_68_0_0_1_1_Permute {
__m128 DirectX_Internal_PermuteHelper_68_0_0_1_1_Permute(const __m128* left, const __m128* right)
{
    __m128 first = *left;
    return _mm_shuffle_ps(first, *right, _MM_SHUFFLE(1, 0, 1, 0));
}
}   // namespace ns_DirectX_Internal_PermuteHelper_68_0_0_1_1_Permute

// @f4 0x1402a18b0
namespace ns_DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute {
extern __m128 DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute_selectMask;
struct __declspec(align(16)) V4a { float x, y, z, w; };
__m128 DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute(V4a* a, V4a* b)
{
    __m128 vb0 = _mm_load_ps(&b->x);
    __m128 va0 = _mm_load_ps(&a->x);
    __m128 vb = _mm_shuffle_ps(vb0, vb0, 0xe0);
    __m128 va = _mm_shuffle_ps(va0, va0, 0xe0);
    __m128 m = DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute_selectMask;
    __m128 r = _mm_or_ps(_mm_and_ps(vb, m), _mm_andnot_ps(m, va));
    return r;
}
}   // namespace ns_DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute

// @f4 0x1402a18e0
namespace ns_BSSkin_Instance_QBoneData {
struct Object
{
    uint8_t unk00[0x40];
    uint64_t value; // 0x40
};

// Returns the 64-bit field at offset 0x40.
uint64_t BSSkin_Instance_QBoneData(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSSkin_Instance_QBoneData

// @f4 0x1402a18f0
namespace ns_BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismemberUtils {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismemberUtils(Owner* p) { return p->value; }
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismemberUtils

// @f4 0x1402a1900
namespace ns_BSDismember_FindLoopFunctor_QConnected {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int BSDismember_FindLoopFunctor_QConnected(Owner* p) { return p->value; }
}   // namespace ns_BSDismember_FindLoopFunctor_QConnected

// @f4 0x1402a1910
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QEmpty

// @f4 0x1402a1920
namespace ns_BSTObjectArena_QEmpty_BSDismemberUtils {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_BSDismemberUtils();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_BSDismemberUtils()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSDismemberUtils

// @f4 0x1402a1930
namespace ns_BSTObjectArena_QEmpty_BSDismemberUtils_2 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_BSDismemberUtils_2();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_BSDismemberUtils_2()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSDismemberUtils_2

// @f4 0x1402a1940
namespace ns_BSDismember_DismembermentData_QIndex {
// Reasoned: entry i of the 16-bit table at 0x347130.
struct BSDismember_DismembermentData_QIndex_Object
{
    uint16_t BSDismember_DismembermentData_QIndex(uint32_t index) const;

    uint8_t   unk000000[0x347130];
    uint16_t* table; // 0x347130
};

uint16_t BSDismember_DismembermentData_QIndex_Object::BSDismember_DismembermentData_QIndex(uint32_t index) const
{
    return table[index];
}
}   // namespace ns_BSDismember_DismembermentData_QIndex

// @f4 0x1402a1950
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_QMaxLength {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt100A(const uint16_t* fields) {
    return fields[2053];
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_QMaxLength

// @f4 0x1402a1960
namespace ns_BSDismember_DismembermentData_QMeatCapData {
// Returns the object itself.
void* BSDismember_DismembermentData_QMeatCapData(void* self) { return self; }
}   // namespace ns_BSDismember_DismembermentData_QMeatCapData

// @f4 0x1402a1970
namespace ns_TESModel_QModelAsFixedString {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* TESModel_QModelAsFixedString(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_TESModel_QModelAsFixedString

// @f4 0x1402a1980
namespace ns_NiAVObject_QNoDismemberValidity {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_QNoDismemberValidity() const;
};

// The 1-bit field at bit 21.
uint32_t Flags::NiAVObject_QNoDismemberValidity() const
{
    return (bits >> 21) & 1;
}
}   // namespace ns_NiAVObject_QNoDismemberValidity

// @f4 0x1402a1990
namespace ns_BSSkin_Instance_QNumBones {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSSkin_Instance_QNumBones(Owner* p) { return p->value; }
}   // namespace ns_BSSkin_Instance_QNumBones

// @f4 0x1402a19a0
namespace ns_BSSubIndexTriShape_QNumCustomIndices {
struct Obj {
    char m_pad[0x180];
    int m_value;
};

int BSSubIndexTriShape_QNumCustomIndices(Obj* self) { return self->m_value; }
}   // namespace ns_BSSubIndexTriShape_QNumCustomIndices

// @f4 0x1402a19b0
namespace ns_BSDismember_DismembermentData_QOriginalTri {
struct Obj {
    char m_pad_0x0[0x347110];
    void* m_value;
};

void* BSDismember_DismembermentData_QOriginalTri(Obj* self) { return self->m_value; }
}   // namespace ns_BSDismember_DismembermentData_QOriginalTri

// @f4 0x1402a19c0
namespace ns_BSGeometrySegmentData_QProcessedCutOffsets {
struct O_1402a19c0 { char pad0[0x60]; uint8_t flag; };
struct S_1402a19c0 { char pad0[0x10]; O_1402a19c0* o; };
uint32_t BSGeometrySegmentData_QProcessedCutOffsets(S_1402a19c0* self)
{
    return self->o ? self->o->flag : 0;
}
}   // namespace ns_BSGeometrySegmentData_QProcessedCutOffsets

// @f4 0x1402a19d0
namespace ns_BSSkin_Instance_QRootParent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* BSSkin_Instance_QRootParent(UnkObject* self) {
    return self->unk48;
}
}   // namespace ns_BSSkin_Instance_QRootParent

// @f4 0x1402a19e0
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QSize(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlignAlloc_16_32_QSize

// @f4 0x1402a19f0
namespace ns_BSTObjectArena_QSize_BSDismemberUtils {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize_BSDismemberUtils(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_QSize_BSDismemberUtils

// @f4 0x1402a1a00
namespace ns_BSDismember_DismembermentData_QStride {
unsigned int BSDismember_DismembermentData_QStride(void* self)
{
    return *(unsigned int*)((char*)self + 0x347150);
}
}   // namespace ns_BSDismember_DismembermentData_QStride

// @f4 0x1402a1a10
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_QString {
extern char string_2;
struct S_1402a1a10 { char pad0[0x1000]; void* p; };
void* BSStringT_char_4096_FixedLengthMemoryManagementPol_QString(S_1402a1a10* self)
{
    return self->p ? self->p : (void*)&string_2;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_QString

// @f4 0x1402a1a30
namespace ns_BSFlattenedBoneRef_QValid {
// src: reasoned - true when the pointer the argument points at is not null.
bool BSFlattenedBoneRef_QValid(void* const* block)
{
    return block[0] != NULL;
}
}   // namespace ns_BSFlattenedBoneRef_QValid

// @f4 0x1402a1a40
namespace ns_BSDismember_DismembermentData_QVertexDesc {
struct Obj {
    char m_pad_0x0[0x347148];
    void* m_value;
};

void* BSDismember_DismembermentData_QVertexDesc(Obj* self) { return self->m_value; }
}   // namespace ns_BSDismember_DismembermentData_QVertexDesc

// @f4 0x1402a1a50
namespace ns_BSDismember_DismembermentData_QVertices {
struct Obj {
    char m_pad_0x0[0x347128];
    void* m_value;
};

void* BSDismember_DismembermentData_QVertices(Obj* self) { return self->m_value; }
}   // namespace ns_BSDismember_DismembermentData_QVertices

// @f4 0x1402a1a60
namespace ns_NiPointer_BSSubIndexTriShape_Release {
struct RObj { void (**vt)(RObj*); long ref; };
void NiPointer_BSSubIndexTriShape_Release(void* self, RObj* o)
{
    if (o && _InterlockedDecrement(&o->ref) == 0)
        o->vt[1](o);
}
}   // namespace ns_NiPointer_BSSubIndexTriShape_Release

// @f4 0x1402a1a80
namespace ns_BSTObjectArena_RemoveHeadPage_BSDismemberUtils {
struct Pool;
struct Block
{
    Block*& Next()
    {
        const size_t nextOffset = 0x80;
        return *reinterpret_cast<Block**>(reinterpret_cast<unsigned char*>(this) + nextOffset);
    }
};

struct BlockQueue
{
    Pool* pool;
    Block* head;
    Block** insertionLink;
    Block* last;
    Block* recycled;
    Block* readBlock;
    Block* nextReadBlock;
};

void ScrapHeap_Deallocate(Pool* pool, Block* block);

void BSTObjectArena_RemoveHeadPage_BSDismemberUtils(BlockQueue* queue, bool release)
{
    Block*& head = queue->head;
    Block* removed = head;
    Block* next = removed->Next();
    if (removed == queue->last)
    {
        queue->insertionLink = &head;
        queue->readBlock = 0;
        queue->nextReadBlock = 0;
        queue->last = 0;
    }
    else
        queue->nextReadBlock = next;

    if (release)
    {
        ScrapHeap_Deallocate(queue->pool, removed);
        head = next;
    }
    else
    {
        removed->Next() = queue->recycled;
        std::swap(head, next);
        queue->recycled = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSDismemberUtils

// @f4 0x1402a1b00
namespace ns_BSTObjectArena_RemoveHeadPage_BSDismemberUtils_2 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for NiPointer<BSSubIndexTriShape> (8 bytes, read from the page size).  src: reasoned
struct NiPointerBSSubIndexTriShapeItem {
    uint8_t bytes[0x8];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<NiPointerBSSubIndexTriShapeItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSDismemberUtils_2

// @f4 0x1402a1b80
namespace ns_BSTObjectArena_RemoveHeadPage_BSDismemberUtils_3 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void ScrapHeap_Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->ScrapHeap_Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSDismember::DismembermentData (3436912 bytes, read from the page size).  src: reasoned
struct BSDismember_DismembermentDataItem {
    uint8_t bytes[0x347170];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSDismember_DismembermentDataItem, BSTObjectArenaScrapAlignAlloc<16>, 1>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSDismemberUtils_3

// @f4 0x1402a1c00
namespace ns_BSTObjectArena_Reserve_BSDismemberUtils {
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, uint32_t size, uint32_t alignment);

struct BSTObjectArena_Reserve_BSDismemberUtils_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_Reserve_BSDismemberUtils(BSTObjectArena_Reserve_BSDismemberUtils_Struct* self)
{
    uint64_t* node = reinterpret_cast<uint64_t*>(self->unk18);
    if (node == nullptr || self->unk28 == reinterpret_cast<uint64_t>(node) + 0x100)
    {
        uint64_t* next = reinterpret_cast<uint64_t*>(self->unk20);
        if (next != nullptr)
        {
            self->unk20 = next[0x100 / 8];
        }
        else
        {
            next = reinterpret_cast<uint64_t*>(ScrapHeap_Allocate_u_int64_u_int64(reinterpret_cast<void*>(self->unk00), 0x108, 0x10));
        }
        if (next != nullptr)
        {
            uint64_t* link = next + 0x100 / 8;
            *link = 0;
            *reinterpret_cast<uint64_t**>(self->unk10) = next;
            self->unk10 = reinterpret_cast<uint64_t>(link);
        }
        self->unk18 = reinterpret_cast<uint64_t>(next);
        self->unk28 = reinterpret_cast<uint64_t>(next);
        if (self->unk30 == 0)
        {
            self->unk30 = reinterpret_cast<uint64_t>(next);
        }
    }
    uint64_t* result = reinterpret_cast<uint64_t*>(self->unk28);
    ++self->unk38;
    self->unk28 = reinterpret_cast<uint64_t>(result + 1);
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSDismemberUtils

// @f4 0x1402a1c90
namespace ns_BSTObjectArena_Reserve_BSDismemberUtils_2 {
struct ScrapHeap;
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, size_t alignment);

struct WorkRecord
{
    uint8_t storage[0x347170];
};

struct WorkBlock
{
    WorkRecord record;
    WorkBlock* next;
};

struct WorkRecordPool
{
    ScrapHeap* heap;
    WorkBlock* firstBlock;
    WorkBlock** tailLink;
    WorkBlock* currentBlock;
    WorkBlock* freeBlocks;
    WorkRecord* nextRecord;
    WorkRecord* firstRecord;
    uint32_t recordCount;

    WorkRecord* BSTObjectArena_Reserve_BSDismemberUtils_2();
};

WorkRecord* WorkRecordPool::BSTObjectArena_Reserve_BSDismemberUtils_2()
{
    if (!currentBlock || nextRecord == &currentBlock->record + 1)
    {
        WorkBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = static_cast<WorkBlock*>(ScrapHeap_Allocate_u_int64_u_int64(heap, sizeof(WorkBlock), 16));

        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }

        currentBlock = block;
        nextRecord = reinterpret_cast<WorkRecord*>(block);
        if (!firstRecord)
            firstRecord = nextRecord;
    }

    WorkRecord* result = nextRecord;
    ++recordCount;
    nextRecord = reinterpret_cast<WorkRecord*>(reinterpret_cast<uintptr_t>(result) + sizeof(WorkRecord));
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSDismemberUtils_2

// @f4 0x1402a1d30
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_SPrintF {
class BSString
{
public:
	int Format(char* apFormat, char* apArgs);
};

int BSStringT_char_4096_FixedLengthMemoryManagementPol_SPrintF(BSString* apThis, char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	return apThis->Format(apFormat, kArgs);
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x1402a1d60
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_Set {
struct _1402a1d60_StaticString {
    char buf[0x1000];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool _1402a1d60_StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x1000;
        if (maxLen > 0x1000) {
            maxLen = 0x1000;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_Set

// @f4 0x1402a1fc0
namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_VSPrintF {
// A string with 0x1000 bytes of inline storage followed by the active data pointer, its length and its
// capacity.  src: reasoned name
class BSString {
public:
    char inlineBuffer[0x1000];
    char* data;
    uint16_t length;
    uint16_t capacity;

    BSString()
        : data(NULL)
        , length(0)
        , capacity(0)
    {
    }

    __forceinline bool Set(const char* src, size_t count = 0)
    {
        size_t len = src ? strlen(src) : 0;
        size_t needed = (count ? count : len) + 1;
        if (needed > capacity) {
            data = inlineBuffer;
            capacity = 0x1000;
            if (needed > 0x1000)
                needed = 0x1000;
        }
        if (needed <= len)
            len = needed - 1;
        if (!data)
            return len != 0;
        if (!src) {
            if (needed)
                *data = 0;
            length = 0;
        } else {
            uint16_t newLength;
            if (capacity >= 1) {
                size_t n = capacity < len ? capacity : len;
                if (src + len > data && data + n > src)
                    memmove_s(data, n, src, len);
                else
                    memcpy_s(data, n, src, len);
                data[len] = 0;
                newLength = (uint16_t)(len <= 0xFFFF ? len : 0xFFFF);
            } else {
                newLength = 0;
            }
            length = newLength;
        }
        return len != 0;
    }

    int Format(char* format, va_list args);
};

// Formats into a scratch buffer, then hands the text to the inline string.
int BSString::Format(char* format, va_list args)
{
    char buffer[0x1000];
    if (strlen(format) > 0x1000)
        format[0xFFF] = 0;
    int result = vsprintf_s(buffer, 0x1000, format, args);
    Set(buffer);
    return result;
}
}   // namespace ns_BSStringT_char_4096_FixedLengthMemoryManagementPol_VSPrintF
