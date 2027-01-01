// Functions of gamebryo/corelibs/nimain/BSFlattenedBoneTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <math.h>
#include <stddef.h>
#include <cmath>
#include "NiPointer.h"
#include "NiExtraData.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"

// @f4 0x141ba1910  gamebryo/corelibs/nimain/BSFlattenedBoneTree.cpp:472
namespace ns_BSFlattenedBoneTree_GetOrCreateBoneNode_int {
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
  NiPoint4 &operator=(const NiPoint4 &o) {
    Set(o.x, o.y, o.z, o.w);
    return *this;
  }
};
struct NiMatrix3 {
  NiPoint4 m_pEntry[3];
};
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiNode;
struct NiRefObject;
struct NiDispatch {
  void *deletingDestructor;
  void (*deleteThis)(NiRefObject *);
  void *objectMethods[43];
  void (*setAppCulled)(NiNode *, bool);
  void *updateMethods[12];
  void (*attachChild)(NiNode *, NiNode *, bool);
};
struct NiRefObject {
  NiDispatch *methods;
  volatile long references;
  unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
  unsigned long DecRefCount() {
    unsigned long remaining = _InterlockedDecrement(&references);
    if (remaining == 0)
      methods->deleteThis(this);
    return remaining;
  }
};
struct ChildArray {
  void *methods;
  NiNode **data;
  unsigned short capacity, freeIndex, size, growBy;
};
class NiTimeController;
class NiNode : public NiRefObject {
public:
  void AttachChild(NiNode *child, bool firstAvailable) {
    methods->attachChild(this, child, firstAvailable);
  }
  const char *m_kName;
  NiTimeController* m_spControllers;
  NiExtraDataContainer* pExtra;
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  NiBound m_kWorldBound;
  NiTransform m_kPreviousWorld;
  NiCollisionObject* m_spCollisionObject;
  unsigned __int64 m_uFlags;
  unsigned __int64  uiUserData;
  float fFadeAmount;
  unsigned meshLOD;
  ChildArray m_kChildren;
  long DirtyState;
  float fMeshLODFadeAmount;
};
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
struct MemoryManager {
  void *Allocate(size_t size, unsigned alignment, bool aligned);
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
  }
};
extern BSFixedString BSBoneMap_TagS;
extern NiNode *NiNode_ctor(void *, unsigned);
extern void NiObjectNET_SetName(NiNode *, BSFixedString &&);
extern NiExtraData *NiObjectNET_GetExtraData(NiNode *, const BSFixedString &);
extern void BSBoneMap_AddBone(NiExtraData *, NiNode *);

struct FlattenedBone {
  NiTransform Local, World;
  short iParent, iFirstChild;
  unsigned short uiChildCount;
  short iNextSibling;
  NiPointer<NiNode> spGBNode;
  BSFixedString Name;
  bool bDeferredAttach;
};

struct BSFlattenedBoneTree : NiNode {
  NiNode *GetOrCreateBoneNode(int aiBone, bool &arDefer);
  NiNode *GetBoneNode(int i) const {
    NiNode *node = 0;
    if (i >= 0) {
      const FlattenedBone *bone = &pBoneA[i];
      if (bone->spGBNode != 0)
        node = bone->spGBNode;
    } else
      return const_cast<BSFlattenedBoneTree *>(this);
    return node;
  }
  int iBoneCount;
  int iExpandedBoneCount;
  FlattenedBone *pBoneA;
};

// src: PC_PDB_2019 0x141ba1910
NiNode *BSFlattenedBoneTree::GetOrCreateBoneNode(int aiBone, bool &arDefer) {
  NiNode *pCur = GetBoneNode(aiBone);
  if (!pCur) {
    NiNode *pNode = 0;
    FlattenedBone &rbone = pBoneA[aiBone];
    NiNode *pparentNode = GetOrCreateBoneNode(rbone.iParent, arDefer);
    void *storage =
        MemoryManager::GetSingleton()->Allocate(sizeof(NiNode), 16, true);
    if (storage)
      pNode = NiNode_ctor(storage, 0);
    if (arDefer) {
      rbone.bDeferredAttach = true;
      m_uFlags |= 1ULL << 50;
      arDefer = false;
    } else {
      pparentNode->AttachChild(pNode, true);
    }
    rbone.spGBNode = pNode;
    ++iExpandedBoneCount;
    NiObjectNET_SetName(pNode, static_cast<BSFixedString &&>(rbone.Name));
    pNode->m_kLocal.m_Rotate = rbone.Local.m_Rotate;
    pNode->m_kLocal.m_Translate = rbone.Local.m_Translate;
    pNode->m_kLocal.m_fScale = fabsf(rbone.Local.m_fScale);
    pNode->m_kWorld = rbone.World;
    if (m_pkParent) {
      NiExtraData *pData = NiObjectNET_GetExtraData(m_pkParent, BSBoneMap_TagS);
      if (pData)
        BSBoneMap_AddBone(pData, pNode);
    }
    return pNode;
  }
  return pCur;
}
}   // namespace ns_BSFlattenedBoneTree_GetOrCreateBoneNode_int

// @f4 0x142aeeb70  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_BSFlattenedBoneTree;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_BSFlattenedBoneTree()
{
    float divisor = 0.959066f;
    float factor = 1.000311f;
    ISQRT_ADDITIVE_CONSTANT_BSFlattenedBoneTree = factor / sqrtf(divisor);
}

// @f4 0x142aeeb90  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_BSFlattenedBoneTree;

void init_ISQRT_FACTOR_BSFlattenedBoneTree()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSFlattenedBoneTree = result;
}
