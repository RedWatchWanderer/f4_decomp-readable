// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <string.h>
#include <cstdint>

// @f4 0x1402b0030
namespace ns_BGSDismembermentManager_FindDismemberBone {
class BSSubIndexTriShape;class NiTransform;struct DISMEMBERMENT_CREATION_DATA;
template<class T>class NiPointer {public:T* pointer;};
struct BoneVisitor {DISMEMBERMENT_CREATION_DATA const* input;NiTransform* transform;bool* found;};
extern int lambda_566f5ad3_operator_call(BoneVisitor*,NiPointer<BSSubIndexTriShape> const*);
template<class T,class A>class BSTArray:public A,public BSTArrayBase {public:
    T const* begin() const { T const* r=0; if(size) r=static_cast<T const*>(data); return r; }
    T const* end() const { T const* r=0; if(size) r=static_cast<T const*>(data)+size; return r; }
};
class BGSDismembermentManager {bool FindDismemberBone(DISMEMBERMENT_CREATION_DATA const&,BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator> const&,NiTransform&);};
// src: PC_PDB_2019 0x1402b0030
bool BGSDismembermentManager::FindDismemberBone(DISMEMBERMENT_CREATION_DATA const& arInput,BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator> const& arShapeArray,NiTransform& boneTransform)
{
    bool bfoundbone=false;
    BoneVisitor visitor={&arInput,&boneTransform,&bfoundbone};
    NiPointer<BSSubIndexTriShape> const* first=arShapeArray.begin(); NiPointer<BSSubIndexTriShape> const* last=arShapeArray.end();
    if(first!=last){for(;first!=last;++first){if(lambda_566f5ad3_operator_call(&visitor,first)!=1)break;} return bfoundbone;}
    return false;
}
}   // namespace ns_BGSDismembermentManager_FindDismemberBone

// @f4 0x1402b00b0
namespace ns_BGSDismembermentManager_FillConstantBuffer {
struct NiPoint4 {
  union {
    __m128 v;
    struct {
      float x, y, z, w;
    };
  };
};

namespace BSDismember {
struct DismemberCSData {
  char pad0[0x20];
  NiPoint4 Rotate[3];
  char pad50[0xd0 - 0x50];
  unsigned int uiData0;
  unsigned int uiData1;
  unsigned __int64 uiBits0;
  unsigned __int64 uiBits1;
  char padE8[0x110 - 0xe8];
  unsigned int uiData2;
  char pad114[0x1d0 - 0x114];
  NiPoint4 Vec0;
  NiPoint4 Vec1;
};
struct ComputeSegmentData {
  unsigned int a, b, c, d;
};
}

class BGSDismembermentManager {
  void FillConstantBuffer(const BSDismember::DismemberCSData &arDismemberData,
                          BSDismember::ComputeSegmentData *const apComputeSegmentData,
                          const unsigned int &numSegments,
                          const unsigned int &aConstantBufferSizeMax,
                          unsigned char *apConstantBuffer);
};

template <class T> static inline void AddToBuffer(unsigned char *apBuffer, unsigned int &auiOffset, const T &aValue) {
  *reinterpret_cast<T *>(apBuffer + auiOffset) = aValue;
  auiOffset += sizeof(T);
}

static inline void AlignBuffer(unsigned int &auiOffset) { auiOffset = (auiOffset + 15) & ~15u; }

// src: PC_PDB_2019 0x1402b00b0
void BGSDismembermentManager::FillConstantBuffer(const BSDismember::DismemberCSData &arDismemberData,
                                                 BSDismember::ComputeSegmentData *const apComputeSegmentData,
                                                 const unsigned int &numSegments,
                                                 const unsigned int &aConstantBufferSizeMax,
                                                 unsigned char *apConstantBuffer) {
  unsigned int uiOffset = 0;
  const unsigned int ui0 = (unsigned int)((arDismemberData.uiBits0 >> 14) & 0x3c);
  const unsigned int ui1 = (unsigned int)((arDismemberData.uiBits0 >> 18) & 0x3c);
  const unsigned int ui2 = (unsigned int)((arDismemberData.uiBits0 >> 6) & 0x3c);
  const unsigned int ui3 = (unsigned int)((arDismemberData.uiBits0 >> 10) & 0x3c);
  const unsigned int ui4 = (unsigned int)((arDismemberData.uiBits0 >> 22) & 0x3c);
  const unsigned int ui5 = (unsigned int)((arDismemberData.uiBits0 >> 26) & 0x3c);
  const unsigned int ui6 = (unsigned int)((arDismemberData.uiBits1 >> 34) & 0x3c);
  const unsigned int uiD0 = arDismemberData.uiData0;
  NiPoint4 tmp;
  tmp.x = arDismemberData.Rotate[0].x;
  tmp.y = arDismemberData.Rotate[1].x;
  (&tmp.z)[0] = arDismemberData.Rotate[2].x;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  tmp.x = arDismemberData.Rotate[0].y;
  tmp.y = arDismemberData.Rotate[1].y;
  tmp.z = arDismemberData.Rotate[2].y;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  tmp.x = arDismemberData.Rotate[0].z;
  tmp.y = arDismemberData.Rotate[1].z;
  tmp.z = arDismemberData.Rotate[2].z;
  AddToBuffer(apConstantBuffer, uiOffset, tmp.v);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.Vec0.v);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.Vec1.v);
  AddToBuffer(apConstantBuffer, uiOffset, uiD0);
  AddToBuffer(apConstantBuffer, uiOffset, ui0);
  AddToBuffer(apConstantBuffer, uiOffset, ui1);
  AddToBuffer(apConstantBuffer, uiOffset, ui2);
  AddToBuffer(apConstantBuffer, uiOffset, ui3);
  AddToBuffer(apConstantBuffer, uiOffset, ui4);
  AddToBuffer(apConstantBuffer, uiOffset, ui5);
  AddToBuffer(apConstantBuffer, uiOffset, ui6);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.uiData1);
  AlignBuffer(uiOffset);
  AddToBuffer(apConstantBuffer, uiOffset, 1u);
  AddToBuffer(apConstantBuffer, uiOffset, numSegments);
  AddToBuffer(apConstantBuffer, uiOffset, arDismemberData.uiData2);
  AlignBuffer(uiOffset);
  for (unsigned int i = 0; i < 12; ++i) {
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].a);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].b);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].c);
    AddToBuffer(apConstantBuffer, uiOffset, apComputeSegmentData[i].d);
  }
}
}   // namespace ns_BGSDismembermentManager_FillConstantBuffer

// @f4 0x1402b04a0
namespace ns_BGSDismembermentManager_ApplyDismemberment {
struct Node;
struct Object2;
struct Manager;
struct Data;

extern uint64_t FixedStrings_strLimbNodeName;

struct Handle
{
    void* unk00;
};

struct Data
{
    uint8_t unk00[0x40];
    Handle handle;
    uint8_t unk48[0x44];
    uint32_t replacementFlag;
    uint8_t unk90[0x0d];
    uint8_t hasFaceFlag;
};

struct RefBase
{
    virtual void unk00_1402b04a0() {}
    virtual void unk08() {}

    long handleRefs;
};

struct Object2
{
    virtual void v000() = 0; virtual void v001() = 0; virtual void v002() = 0; virtual void v003() = 0; virtual void v004() = 0; virtual void v005() = 0; virtual void v006() = 0; virtual void v007() = 0; virtual void v008() = 0; virtual void v009() = 0;
    virtual void v010() = 0; virtual void v011() = 0; virtual void v012() = 0; virtual void v013() = 0; virtual void v014() = 0; virtual void v015() = 0; virtual void v016() = 0; virtual void v017() = 0; virtual void v018() = 0; virtual void v019() = 0;
    virtual void v020() = 0; virtual void v021() = 0; virtual void v022() = 0; virtual void v023() = 0; virtual void v024() = 0; virtual void v025() = 0; virtual void v026() = 0; virtual void v027() = 0; virtual void v028() = 0; virtual void v029() = 0;
    virtual void v030() = 0; virtual void v031() = 0; virtual void v032() = 0; virtual void v033() = 0; virtual void v034() = 0; virtual void v035() = 0; virtual void v036() = 0; virtual void v037() = 0; virtual void v038() = 0; virtual void v039() = 0;
    virtual void v040() = 0; virtual void v041() = 0; virtual void v042() = 0; virtual void v043() = 0; virtual void v044() = 0; virtual void v045() = 0; virtual void v046() = 0; virtual void v047() = 0; virtual void v048() = 0; virtual void v049() = 0;
    virtual void v050() = 0; virtual void v051() = 0; virtual void v052() = 0; virtual void v053() = 0; virtual void v054() = 0; virtual void v055() = 0; virtual void v056() = 0; virtual void v057() = 0; virtual void v058() = 0; virtual void v059() = 0;
    virtual void v060() = 0; virtual void v061() = 0; virtual void v062() = 0; virtual void v063() = 0; virtual void v064() = 0; virtual void v065() = 0; virtual void v066() = 0; virtual void v067() = 0; virtual void v068() = 0; virtual void v069() = 0;
    virtual void v070() = 0; virtual void v071() = 0; virtual void v072() = 0; virtual void v073() = 0; virtual void v074() = 0; virtual void v075() = 0; virtual void v076() = 0; virtual void v077() = 0; virtual void v078() = 0; virtual void v079() = 0;
    virtual void v080() = 0; virtual void v081() = 0; virtual void v082() = 0; virtual void v083() = 0; virtual void v084() = 0; virtual void v085() = 0; virtual void v086() = 0; virtual void v087() = 0; virtual void v088() = 0; virtual void v089() = 0;
    virtual void v090() = 0; virtual void v091() = 0; virtual void v092() = 0; virtual void v093() = 0; virtual void v094() = 0; virtual void v095() = 0; virtual void v096() = 0; virtual void v097() = 0; virtual void v098() = 0; virtual void v099() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0; virtual void v109() = 0;
    virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0; virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0; virtual void v128() = 0; virtual void v129() = 0;
    virtual void v130() = 0; virtual void v131() = 0; virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0; virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0;
    virtual Node* getRoot(void* arg) = 0;

    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1b[0x05];
    RefBase refBase;
};

struct Node
{
    virtual void unk00_1402b04a0() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual Node* getChild() = 0;

    long refCount;
};

struct NodePointer
{
    Node* node;

    NodePointer() {}
    void release()
    {
        Node* held = node;
        if (held)
        {
            long remaining = _InterlockedDecrement(&held->refCount);
            if (remaining == 0)
                held->unk08();
        }
    }
    void assign(Node* next)
    {
        Node* previous = node;
        if (previous != next)
        {
            if (next)
                _InterlockedIncrement(&next->refCount);
            (&node)[0] = next;
            if (previous)
            {
                long remaining = _InterlockedDecrement(&previous->refCount);
                if (remaining == 0)
                    previous->unk08();
            }
        }
    }
};

struct Context
{
    NodePointer* previous;
    Data* data;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(Handle* handle, Object2** out);
Node* BSUtilities_GetObjectByName(Node* root, const uint64_t* name, bool first, bool second);
void NiNode_ForEachChild_lambda_ec2ceb63(Node* node, Context* context);
void TESObjectREFR_FixDisplayedHeadParts(Object2* actor, void* faceNode, bool first, bool second);
NodePointer* BGSDismembermentManager_DoModelSwapDismemberment(Manager* self, NodePointer* out, Data* data);
bool BGSDismembermentManager_DoCut(Manager* self, Data* data, NodePointer* previous);
void BGSDismembermentManager_HandleLimbReplacement(Manager* self, Data* data, NodePointer* current, NodePointer* previous);
void BGSDismembermentManager_FinalizeDismemberment(Manager* self, Data* data, NodePointer* current, NodePointer* previous);
void BSFadeNode_AtomicUpdateGeomArray(Node* node, bool update);

// src: PC_PDB_2019 0x1402b04a0
void BGSDismembermentManager_ApplyDismemberment(Manager* self, Data* data)
{
    NodePointer splimbReplacement;
    NodePointer sppreviousLimbReplacement;
    Object2* actor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&data->handle, &actor);
    if (!actor)
        return;

    Object2* subject = actor->formType == 0x41 ? actor : 0;
    Node* root = subject->getRoot(0);
    if (root)
    {
        (&splimbReplacement.node)[0] = 0;
        (&sppreviousLimbReplacement.node)[0] = 0;

        Node* face = BSUtilities_GetObjectByName(root, &FixedStrings_strLimbNodeName, true, true);
        if (face)
        {
            Node* child = face->getChild();
            if (child)
            {
                Context context;
                (&context.data)[0] = data;
                (&context.previous)[0] = &sppreviousLimbReplacement;
                NiNode_ForEachChild_lambda_ec2ceb63(child, &context);
            }
        }

        if (data->hasFaceFlag)
        {
            if (data->replacementFlag == 1)
                TESObjectREFR_FixDisplayedHeadParts(subject, 0, false, true);
            NodePointer temp;
            NodePointer* result = BGSDismembermentManager_DoModelSwapDismemberment(self, &temp, data);
            splimbReplacement.assign(result->node);
            temp.release();
        }
        else
        {
            BGSDismembermentManager_DoCut(self, data, &sppreviousLimbReplacement);
        }

        BGSDismembermentManager_HandleLimbReplacement(self, data, &splimbReplacement, &sppreviousLimbReplacement);
        BGSDismembermentManager_FinalizeDismemberment(self, data, &splimbReplacement, &sppreviousLimbReplacement);
        BSFadeNode_AtomicUpdateGeomArray(root, false);
        sppreviousLimbReplacement.release();
        splimbReplacement.release();
    }

    RefBase* base = &actor->refBase;
    long remaining = _InterlockedDecrement(&base->handleRefs);
    if ((remaining & 0x3ff) == 0)
        base->unk08();
}
}   // namespace ns_BGSDismembermentManager_ApplyDismemberment

// @f4 0x1402b0b30
namespace ns_BGSDismembermentManager_MergePreviousSeveredLimbs {
class NiObject;
extern void BSTScatterTableBase_dtor_BGSGrassManager_2(void *table);
extern void BSTScatterTableBase_dtor_BGSGrassManager(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_BGSGrassManager(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_BGSGrassManager_2(this);
}

extern const unsigned char BSTScatterTableKernel_deadbeef_38[];
extern const unsigned char BSTScatterTableKernel_deadbeef_39[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_38), m_kProcessMap(BSTScatterTableKernel_deadbeef_39),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

template <class T> class NiPointer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  NiObject *Clone(NiCloningProcess &);
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LinkObject(NiStream &);
  virtual void unresolved_vfunc_28();
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
};
class NiObjectNET : public NiObject {
public:
  char namedObjectState[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *pParent;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  NiNode(unsigned int);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
};
class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct BoneMapNode {
  void *entries[6];
  BoneMapNode *children[7];
  unsigned count;
  unsigned char arenaTail[20];
};
class BoneMap;
extern void BSTBTreePolicy_dtor_BSDismember_2(BoneMap *);
class BoneMap : public BSTObjectArenaScrapAlloc {
public:
  BoneMapNode *root;
  void *extra;
  BoneMap() : root(0), extra(0) {
    BoneMapNode *node = static_cast<BoneMapNode *>(Allocate(128));
    node->count = 0;
    node->children[0] = 0;
    root = node;
  }
  ~BoneMap() { BSTBTreePolicy_dtor_BSDismember_2(this); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
struct DISMEMBERMENT_CREATION_DATA {
  struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
  } ReferencePose;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  NiNode *spModelRoot, *spDismemberBone;
  void *spDismemberTexSet, *spMeatCollarTexSet;
  unsigned char DismemberObject[16];
  void *pDismemberLocation;
  float fCutOffset, fCutRadius, fTessellationFactor;
  int eLimb, eDismemberCause;
  unsigned uiSeg;
  bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
};
struct ActorSceneMethods {
  void *precedingMethods[139];
  NiNode *(*Get3D)(Actor *, bool);
};

extern BSFixedString FixedStrings_strLimbNodeName;
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void FixRootBoneCollision_NiPointer_NiNode(NiPointer<NiNode> &);
extern void bhkUtilFunctions_MoveCollisionToNewObject(NiAVObject *, NiAVObject *);
extern void NiAVObject_DetachFromScenegraph(NiAVObject *);
extern void AIProcess_StoreDismemberedLimbNode(AIProcess *, int, NiNode *);
namespace BSDismember {
struct FindRootFunctor {
  BoneMap &rMap;
  NiNode *pRoot;
  unsigned RootCount;
  bool Find(NiNode *p) { return DoFind(p); }

private:
  bool DoFind(NiNode *);
};
struct CloneBoneFunctor {
  BoneMap &rMap;
  const DISMEMBERMENT_CREATION_DATA &rInput;
  NiCloningProcess &rProc;
  NiNode *pRoot;
  NiNode *pHitBone;
  bool bStopCloning, bFoundHavok;
  CloneBoneFunctor(BoneMap &map, const DISMEMBERMENT_CREATION_DATA &input,
                   NiCloningProcess &proc, NiNode *root)
      : rMap(map), rInput(input), rProc(proc), pRoot(root), pHitBone(0),
        bStopCloning(false), bFoundHavok(false) {}
  NiNode *Clone() { return DoClone(rInput.spModelRoot, false, false); }

private:
  NiNode *DoClone(NiNode *, bool, bool);
};
} // namespace BSDismember
struct CollectBones {
  BoneMap &map;
};
struct MergeBones {
  NiNode *&phitbone;
  NiPointer<NiNode> &root;
};
extern void BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(NiNode *, const CollectBones &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(NiNode *, const CollectBones &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(NiNode *, const MergeBones &);
extern void BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(NiNode *, const MergeBones &);
class BGSDismembermentManager {
  void MergePreviousSeveredLimbs(const DISMEMBERMENT_CREATION_DATA &,
                                 NiPointer<NiNode> &, NiPointer<NiNode> &,
                                 Actor *) throw();
};
// src: PC_PDB_2019 0x1402b0b30
void BGSDismembermentManager::MergePreviousSeveredLimbs(
    const DISMEMBERMENT_CREATION_DATA &arInput, NiPointer<NiNode> &aspLimb,
    NiPointer<NiNode> &aspPrevLimb, Actor *apActor) throw() {
  BoneMap boneMap;
  CollectBones previous = {boneMap};
  BSVisit_TraverseScenegraphGeometries_lambda_c4d368fb(aspPrevLimb.m_pObject, previous);
  CollectBones current = {boneMap};
  BSVisit_TraverseScenegraphGeometries_lambda_ecf340cc(aspLimb.m_pObject, current);
  NiCloningProcess cproc(1.0f);
  cproc.m_eCopyType = 1;
  BSDismember::FindRootFunctor fr = {boneMap, 0, 0};
  if (arInput.spModelRoot)
    fr.Find(arInput.spModelRoot);
  BSDismember::CloneBoneFunctor cb(boneMap, arInput, cproc, fr.pRoot);
  NiPointer<NiNode> sprootBoneParent(cb.Clone());
  NiNode *phitbone = cb.pHitBone;
  MergeBones previousBones = {phitbone, sprootBoneParent};
  BSVisit_TraverseScenegraphGeometries_lambda_d62e5c9d(aspPrevLimb.m_pObject, previousBones);
  MergeBones currentBones = {phitbone, sprootBoneParent};
  BSVisit_TraverseScenegraphGeometries_lambda_4d6011ae(aspLimb.m_pObject, currentBones);
  FixRootBoneCollision_NiPointer_NiNode(sprootBoneParent);
  NiNode *model = apActor ? (*reinterpret_cast<ActorSceneMethods **>(apActor))
                                ->Get3D(apActor, false)
                          : 0;
  NiNode *attach =
      static_cast<NiNode *>(BSUtilities_GetObjectByName(model, FixedStrings_strLimbNodeName, true, true));
  NiAVObject *detached = aspLimb.m_pObject;
  while (detached->pParent && detached->pParent != attach)
    detached = detached->pParent;
  bhkUtilFunctions_MoveCollisionToNewObject(detached, sprootBoneParent.m_pObject);
  NiAVObject_DetachFromScenegraph(detached);
  attach->AttachChild(sprootBoneParent.m_pObject, true);
  if (apActor && apActor->pCurrentProcess)
    AIProcess_StoreDismemberedLimbNode(apActor->pCurrentProcess, arInput.eLimb,
                  sprootBoneParent.m_pObject);
}
}   // namespace ns_BGSDismembermentManager_MergePreviousSeveredLimbs

// @f4 0x1402b0dc0
namespace ns_BGSDismembermentManager_DoModelSwapDismemberment {
class NiObject;
extern void BSTScatterTableBase_dtor_BGSGrassManager_2(void *table);
extern void BSTScatterTableBase_dtor_BGSGrassManager(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_BGSGrassManager(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_BGSGrassManager_2(this);
}

extern const unsigned char BSTScatterTableKernel_deadbeef_38[];
extern const unsigned char BSTScatterTableKernel_deadbeef_39[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_38), m_kProcessMap(BSTScatterTableKernel_deadbeef_39),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

template <class T> class NiPointer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  NiObject *Clone(NiCloningProcess &);
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LinkObject(NiStream &);
  virtual void unresolved_vfunc_28();
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
};
class NiObjectNET : public NiObject {
public:
  char namedObjectState[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *pParent;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  NiNode(unsigned int);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
};
class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct CollisionTreeNode {
  NiPointer<bhkNPCollisionObject> *entries[6];
  CollisionTreeNode *children[7];
  unsigned count;
  unsigned char arenaTail[20];
};
class CollisionSet;
extern void BSTBTreePolicy_dtor_BSDismember(CollisionSet *);
class CollisionSet : public BSTObjectArenaScrapAlloc {
public:
  CollisionTreeNode *root;
  void *extra;
  CollisionSet() : root(0), extra(0) {
    CollisionTreeNode *node = static_cast<CollisionTreeNode *>(Allocate(128));
    node->count = 0;
    node->children[0] = 0;
    root = node;
  }
  ~CollisionSet() { BSTBTreePolicy_dtor_BSDismember(this); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *p = 0) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  void Set(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
struct DISMEMBERMENT_CREATION_DATA {
  struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
  } ReferencePose;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  NiNode *spModelRoot, *spDismemberBone;
  void *spDismemberTexSet, *spMeatCollarTexSet;
  unsigned char DismemberObject[16];
  void *pDismemberLocation;
  float fCutOffset, fCutRadius, fTessellationFactor;
  int eLimb, eDismemberCause;
  unsigned uiSeg;
  bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
};
struct ActorSceneMethods {
  void *precedingMethods[139];
  NiNode *(*Get3D)(Actor *, bool);
};
class BGSBodyPart;
class BGSBodyPartData;
struct BodyPartVisitor {
  const DISMEMBERMENT_CREATION_DATA &input;
  Actor *&actor;
  BGSBodyPart *&bodyPart;
};
struct CollisionVisitor {
  CollisionSet &collisionObjects;
};
class HandleManager;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
  static bool GetSmartPointer(const Handle &aHandle, NiPointer<T> &out) {
    unsigned bits = aHandle.iBits;
    if (bits) {
      unsigned index = bits & 0x1fffff;
      unsigned age = bits & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.pObject));
      if (!(entry.iHandleEntryBits & 0x4000000) ||
          (entry.iHandleEntryBits & 0x3e00000) != age ||
          (out.m_pObject->m_uiRefCount >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.m_pObject != 0;
  }
};
extern BGSBodyPartData *Actor_GetBodyPartData(const Actor *);
extern BGSBodyPart *BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(const BGSBodyPartData *, int);
extern void NiNode_ForEachChild_lambda_1047db3c(NiNode *, BodyPartVisitor &);
extern void BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(NiNode *, CollisionVisitor &);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool,
                                 bool);
extern void NiObjectNET_SetName_NiObjectNET(NiObjectNET *, BSFixedString &);
extern BSFixedString FixedStrings_strLimbNodeName;
class BGSDismembermentManager {
  // Q14: the cloning operation has no exception cleanup.
  NiPointer<NiNode>
  DoModelSwapDismemberment(const DISMEMBERMENT_CREATION_DATA &arInput) throw();
};

// src: PC_PDB_2019 0x1402b0dc0
NiPointer<NiNode> BGSDismembermentManager::DoModelSwapDismemberment(
    const DISMEMBERMENT_CREATION_DATA &arInput) throw() {
  CollisionSet cacheColObjSet;
  NiCloningProcess cloningProcess(1.0f);
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> actorHandle;
  actorHandle.iBits = arInput.hActor.iBits;
  NiPointer<TESObjectREFR> spactorhandle;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(actorHandle,
                                                     spactorhandle);
  Actor *pactor = spactorhandle.m_pObject->cFormType == 65
                      ? static_cast<Actor *>(spactorhandle.m_pObject)
                      : 0;
  NiNode *root =
      (*reinterpret_cast<ActorSceneMethods **>(pactor))->Get3D(pactor, false);
  BGSBodyPartData *parts = Actor_GetBodyPartData(pactor);
  BGSBodyPart *pbodyPart = parts ? BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(parts, arInput.eLimb) : 0;
  if (!arInput.bExplode) {
    BodyPartVisitor visitor = {arInput, pactor, pbodyPart};
    NiNode_ForEachChild_lambda_1047db3c(root, visitor);
  }
  NiPointer<NiNode> copy(
      arInput.spDismemberBone->Clone(cloningProcess)->IsNode());
  CollisionVisitor visitor = {cacheColObjSet};
  BSVisit_TraverseScenegraphNPCollision_lambda_0f436a40(copy.m_pObject, visitor);
  NiAVObject *existing = BSUtilities_GetObjectByName(root, FixedStrings_strLimbNodeName, true, true);
  if (!existing || !existing->IsNode()) {
    void *storage = MemoryManager::Instance().Allocate(320, 16, true);
    NiNode *node = storage ? new (storage) NiNode(0) : 0;
    NiObjectNET_SetName_NiObjectNET(node, FixedStrings_strLimbNodeName);
    root->AttachChild(node, true);
  }
  return copy;
}
}   // namespace ns_BGSDismembermentManager_DoModelSwapDismemberment

// @f4 0x1402b80d0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSDismember {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSDismember

// @f4 0x1402b8200
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSDismember_SeveredLimbData {
class NiAVObject {
public:
    virtual ~NiAVObject();
    volatile long refCount;
};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

namespace BSDismember {
struct SeveredLimbData {
    NiPointer<NiAVObject> limb;
    NiTransform localTransform, worldTransform;
    NiPoint4 linearVelocity, angularVelocity;
    unsigned char flags;
};
}

template <int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator : public BSTArrayHeapAllocator {};
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};
typedef BSDismember::SeveredLimbData Limb;
template <> template <>
// src: PC_PDB_2019 0x1402b8200
void BSTArray<Limb, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const Limb&>(
    unsigned aiStartIndex, unsigned aiCount, const Limb& aP0)
{
    Limb *next = static_cast<Limb*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Limb(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSDismember_SeveredLimbData

// @f4 0x1402b82e0
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSSubIndexTriShape {
struct Ref { void* v; long ref; };
struct C { Ref** arr; };
void BSTArray_ConstructItems_u_int_u_int_BSSubIndexTriShape(C* self, uint32_t idx, uint32_t n, Ref* p)
{
    Ref** slot = self->arr + idx;
    if (!n) return;
    uint64_t cnt = n;
    for (; cnt; --cnt) {
        if (slot) {
            *slot = p;
            if (p) _InterlockedIncrement(&p->ref);
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSSubIndexTriShape

// @f4 0x1402b8310
namespace ns_BSTObjectArena_CopyTo_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16 {
// src: PC_PDB_2019 0x1402b8310

struct HavokBodySaveLoad {
    uint64_t data[7];
};

struct BSTObjectArenaHeapAlloc {};

struct BSTObjectArenaScrapAlloc {
    void* pScrapHeap;
};

template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    struct const_iterator {
        char* pPos;
        Page* pPage;

        const_iterator(char* pos, Page* page) : pPos(pos), pPage(page) {}

        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }

        const_iterator& operator++() {
            char* endBuf = pPage->cBuffer + BufferSizeC;
            pPos += sizeof(T);
            if (pPos >= endBuf) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }

        bool operator!=(const const_iterator& o) const { return pPos != o.pPos; }
    };

    const_iterator begin() const {
        return (pCurrHeadPos == pCurrAddPos)
            ? end()
            : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    const_iterator end() const {
        char* pos = pCurrAddPos;
        if (pCurr) {
            char* endBuf = pCurr->cBuffer + BufferSizeC;
            if (pos >= endBuf && pCurr->pNext) {
                pos = pCurr->pNext->cBuffer;
            }
        }
        return const_iterator(pos, 0);
    }

    __forceinline void FreeHeadPage() {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        pHead->pNext = pAvail;
        pAvail = pHead;
        pHead = next;
    }

    __forceinline void PopFront() {
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage();
        }
        --Size;
    }

    __forceinline void Clear() {
        while (Size != 0) {
            PopFront();
        }
        while (pHead != 0) {
            FreeHeadPage();
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

    uint32_t Add(const T& arItem);

    template <class DestAllocT, uint32_t DestPageCount>
    void CopyTo(BSTObjectArena<T, DestAllocT, DestPageCount>& arDestObjectArena) const;
};

template <>
template <>
void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::CopyTo<
    BSTObjectArenaHeapAlloc,
    16>(
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>& arDestObjectArena) const {
    arDestObjectArena.Clear();
    for (const HavokBodySaveLoad& item : *this) {
        arDestObjectArena.Add(item);
    }
}
}   // namespace ns_BSTObjectArena_CopyTo_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16

// @f4 0x1402b8490
namespace ns_BSTObjectArena_ForEach_lambda_086fc42d {
struct Bound
{
    uint32_t limit;
};

struct Block
{
    uint32_t values[0x20];
    Block* next;
};

struct Object
{
    uint8_t unknown000[8];
    Block* block;
    uint8_t unknown010[0x20];
    uint32_t* current;
    uint32_t count;
};

uint32_t BSTObjectArena_ForEach_lambda_086fc42d(Object* object, Bound* bounds[2])
{
    Block* block = object->block;
    uint32_t remaining = object->count;
    uint32_t* current = object->current;
    uint32_t* end = block->values + 0x20;

    while (remaining != 0)
    {
        Bound* lower = bounds[0];
        uint32_t value = *current;
        --remaining;
        if (lower->limit == (uint32_t)-1 || value < lower->limit)
            lower->limit = value;

        Bound* upper = bounds[1];
        if (upper->limit == (uint32_t)-1 || value > upper->limit)
            upper->limit = value;

        ++current;
        if (current >= end)
        {
            block = block->next;
            if (block != NULL)
            {
                current = block->values;
                end = block->values + 0x20;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_086fc42d

// @f4 0x1402b8510
namespace ns_BSTArray_ForEach_lambda_18a1f8d4 {
struct Item;
struct Context;

uint32_t lambda_18a1f8d4_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_18a1f8d4(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_18a1f8d4_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_18a1f8d4

// @f4 0x1402b8580
namespace ns_BSTArray_ForEach_lambda_1d4dc538 {
// Element type of the pointer array and the context handed to the per-element
// worker; both are opaque here.
struct Element;
struct Context;

// Per-element worker: processes one element, returns 1 to continue the scan.
int lambda_1d4dc538_operator_call(Context* context, Element* element);

// Pointer array: block at +0x00, element count at +0x10.
struct ElementArray {
    Element** data;   // +0x00
    void* allocator;  // +0x08
    uint32_t size;    // +0x10

    bool empty() const { return size == 0; }
    Element** begin() const { return empty() ? 0 : data; }
    Element** end() const { return empty() ? 0 : data + size; }
};

// Calls lambda_1d4dc538_operator_call on every element until one returns something other
// than 1, and returns that value; an empty array or an all-1 array yields 1.
int BSTArray_ForEach_lambda_1d4dc538(ElementArray* self, Context* context)
{
    Element** it = self->begin();
    Element** end = self->end();
    int result = 1;
    while (it != end && (result = lambda_1d4dc538_operator_call(context, *it)) == 1) {
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_1d4dc538

// @f4 0x1402b86c0
namespace ns_BSTArray_ForEach_lambda_566f5ad3 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_566f5ad3_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_566f5ad3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_566f5ad3_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_566f5ad3

// @f4 0x1402b8730
namespace ns_BSTArray_ForEach_lambda_5a24c1c7 {
struct SceneEntry;
struct SceneVisitor;

enum VisitResult { Stop, Continue };

struct SceneEntries
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    SceneEntry* const* GetIterator(uint32_t index) const
    {
        SceneEntry* const* iterator = nullptr;
        if (size != 0)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

VisitResult lambda_5a24c1c7_operator_call(SceneVisitor* visitor, SceneEntry* const* entry);

VisitResult BSTArray_ForEach_lambda_5a24c1c7(const SceneEntries* collection, SceneVisitor* visitor)
{
    VisitResult result = Continue;
    SceneEntry* const* begin = collection->GetIterator(0);
    SceneEntry* const* end = collection->GetIterator(collection->size);
    for (SceneEntry* const* entry = begin; entry != end; ++entry)
    {
        result = lambda_5a24c1c7_operator_call(visitor, entry);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5a24c1c7

// @f4 0x1402b87a0
namespace ns_BSTObjectArena_ForEach_lambda_ba99fd58 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint32_t value);
};

struct Node
{
    Element* elements[0x10];
    Node* next;
};

struct Container
{
    Node* node;
    uint8_t unknown008[0x20];
    Element** element;
    uint32_t count;
};

uint32_t BSTObjectArena_ForEach_lambda_ba99fd58(Container* container)
{
    Node* node = container->node;
    uint32_t count = container->count;
    Element** element = container->element;
    Element** end = node->elements + 0x10;

    while (count != 0)
    {
        Element* current = *element;
        --count;
        current->unknown168(0);
        ++element;
        if (element >= end)
        {
            node = node->next;
            if (node != 0)
            {
                element = node->elements;
                end = node->elements + 0x10;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_ba99fd58

// @f4 0x1402b8820
namespace ns_BSTObjectArena_ForEach_lambda_e8687ea8 {
struct BSFixedString
{
    void* m_data;
};

struct Secondary
{
    uint8_t  unk00[0x128];
    void**   targets;   // +0x128
    uint16_t unk130;    // +0x130
    uint16_t count;     // +0x132
};

struct Visual;

struct Obj
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Secondary* GetSecondary();  // +0x20
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Visual* GetVisual();        // +0x40
};

struct Entry
{
    Obj* object;  // +0x00
    bool           flag;    // +0x08
    uint8_t        pad[7];
};

struct Node
{
    Entry entries[16];
    Node* next;   // +0x100
};

struct List
{
    Node*  head;       // +0x00
    uint8_t          unk08[0x20];
    Entry* current;    // +0x28
    uint32_t         remaining;  // +0x30
};

struct Handle
{
    uint32_t value;
};

struct TaskQueue;

extern BSFixedString BSDismembermentExtraData_sTag;
extern TaskQueue* TaskQueueInterface_pInstance;

extern "C" void* NiObjectNET_GetExtraData(Visual* object, const BSFixedString& name);
extern "C" void  BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(void* data, uint32_t limb);
extern "C" uint32_t BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(void* target, bool* detachFlag);
extern "C" void  TaskQueueInterface_QueueBiped3DDetach(TaskQueue* queue, Handle* handle,
                               Obj* object, bool flag);

// src: PC_PDB_2019 0x1402b8820
int BSTObjectArena_ForEach_lambda_e8687ea8(List* list, uint32_t** source)
{
    Node* node = list->head;
    uint32_t remaining = list->remaining;
    Entry* entry = list->current;
    Entry* end = node->entries + 16;

    while (remaining != 0)
    {
        Obj* object = entry->object;
        bool detach = false;
        memset(&detach, 0, 1);
        --remaining;
        uint32_t limb = 0;

        if (object != 0)
        {
            Visual* visual = object->GetVisual();
            if (visual != 0)
            {
                void* data = NiObjectNET_GetExtraData(visual, BSDismembermentExtraData_sTag);
                if (data != 0)
                {
                    do
                    {
                        BSDismembermentExtraData_ClearAndDetachAllObjectsForBodyPart(data, limb);
                        ++limb;
                    } while (limb < 16);
                }
            }
            else
            {
                Secondary* secondary = object->GetSecondary();
                if (secondary != 0)
                {
                    uint32_t count = secondary->count;
                    uint32_t index = 0;
                    if (count != 0)
                    {
                        uintptr_t offset = 0;
                        do
                        {
                            if (limb == 1)
                                break;
                            void** base = secondary->targets;
                            void* target = *(void**)((char*)base + offset);
                            limb = BSVisit_TraverseScenegraphGeometries_lambda_a2c6cc6d(target, &detach);
                            ++index;
                            offset += sizeof(void*);
                        } while (index < count);
                    }
                }
            }
        }

        {
            Handle handle;
            handle.value = source[0][0];
            TaskQueueInterface_QueueBiped3DDetach(TaskQueueInterface_pInstance, &handle, entry->object, entry->flag);
        }
        ++entry;
        if (entry >= end)
        {
            node = node->next;
            if (node != 0)
            {
                entry = node->entries;
                end = node->entries + 16;
            }
        }
    }

    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_e8687ea8

// @f4 0x1402b89a0
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_95892aa1 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_95892aa1_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_95892aa1(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_95892aa1_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_95892aa1

// @f4 0x1402b8a10
namespace ns_BSTArray_ForEach_lambda_a925fb6c {
struct SceneEntry;
struct SceneVisitor;

enum VisitResult { Stop, Continue };

struct SceneEntries
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    SceneEntry* const* GetIterator(uint32_t index) const
    {
        SceneEntry* const* iterator = nullptr;
        if (size != 0)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

VisitResult lambda_a925fb6c_operator_call(SceneVisitor* visitor, SceneEntry* const* entry);

VisitResult BSTArray_ForEach_lambda_a925fb6c(const SceneEntries* collection, SceneVisitor* visitor)
{
    VisitResult result = Continue;
    SceneEntry* const* begin = collection->GetIterator(0);
    SceneEntry* const* end = collection->GetIterator(collection->size);
    for (SceneEntry* const* entry = begin; entry != end; ++entry)
    {
        result = lambda_a925fb6c_operator_call(visitor, entry);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a925fb6c

// @f4 0x1402b8a80
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_b5afb8ab {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_b5afb8ab_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_b5afb8ab(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_b5afb8ab_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_b5afb8ab

// @f4 0x1402b8af0
namespace ns_BSTArray_ForEach_lambda_b9bbc979 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_b9bbc979_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_b9bbc979(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_b9bbc979_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b9bbc979

// @f4 0x1402b8b60
namespace ns_BSTArray_ForEach_lambda_c90618e4 {
// BSTArray<BSDismember::DismemberCSData*,BSTArrayHeapAllocator>::ForEach<<lambda_c90618e4b80914671ef5f5fa35f54d2d> >
// src: PC_PDB_2019 0x1402b8b60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace BSGraphics {
class StructuredBuffer;
class Renderer
{
public:
    bool IsBufferWritePending(StructuredBuffer& arBuffer);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer; // BSGraphics::Renderer instance

namespace BSDismember {
struct DismemberCSData
{
    char pad[0x100];
    BSGraphics::StructuredBuffer* pBuffer; // +0x100
};
}

// lambda: [&iPending](BSDismember::DismemberCSData* apData)
struct Lambda
{
    int& riPending;
    BSContainer::ForEachResult operator()(BSDismember::DismemberCSData* apData) const
    {
        riPending = BSGraphics_gRenderer.IsBufferWritePending(*apData->pBuffer);
        return (BSContainer::ForEachResult)(riPending == 0);
    }
};

struct DataArray
{
    BSDismember::DismemberCSData** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    BSDismember::DismemberCSData* const* begin() const { return uiSize == 0 ? NULL : pData; }
    BSDismember::DismemberCSData* const* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult BSTArray_ForEach_lambda_c90618e4(const Lambda& functor) const;
};

BSContainer::ForEachResult DataArray::BSTArray_ForEach_lambda_c90618e4(const Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BSDismember::DismemberCSData* const* it = begin(), *const* last = end(); it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c90618e4

// @f4 0x1402b8c70
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da660c44 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_da660c44_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da660c44(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_da660c44_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ForEach_lambda_da660c44

// @f4 0x1402b8ce0
namespace ns_BSTArray_ForEach_lambda_e4217d57 {
struct Item;
struct Context;

uint32_t lambda_e4217d57_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_e4217d57(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_e4217d57_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e4217d57

// @f4 0x1402b8d50
namespace ns_BSTArray_ForEach_lambda_ee2718ad {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

struct NiMatrix3 {  // src: PDB 1.10.155
    float m_pEntry[3][4];
};

struct NiTransform {  // src: PDB 1.10.155
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// One severed limb the manager spawned for a cut.  src: PDB 1.10.155
struct SeveredLimbData {
    void* spLimb;  // NiPointer<BSSubIndexTriShape>
    void* padOwner;
    __declspec(align(16)) NiTransform kSharedBoneXForm;
    NiTransform kOriginOffset;
    NiPoint3 f3CutPos;
    NiPoint3 f3CutDir;
    bool bMeatCollar;
    char padEnd[23];
};

// BSTArray<SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>  src: PDB 1.10.155
class SeveredLimbArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SeveredLimbData* begin() const
    {
        SeveredLimbData* p = nullptr;
        if (size != 0) {
            p = static_cast<SeveredLimbData*>(data);
        }
        return p;
    }

    SeveredLimbData* end() const
    {
        SeveredLimbData* p = nullptr;
        if (size != 0) {
            p = static_cast<SeveredLimbData*>(data) + size;
        }
        return p;
    }
};

// The cut lambda the caller visits the limbs with.  src: PDB 1.10.155
struct CutVisitor {
};

BSContainer::ForEachResult lambda_ee2718ad_operator_call(CutVisitor* visitor, SeveredLimbData* limb);

// BSTArray<SeveredLimbData, ...>::ForEach<cut lambda>  src: PDB 1.10.155
BSContainer::ForEachResult BSTArray_ForEach_lambda_ee2718ad(SeveredLimbArray* limbs, CutVisitor* visitor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SeveredLimbData*it = limbs->begin(), *itEnd = limbs->end(); it != itEnd; ++it) {
        result = lambda_ee2718ad_operator_call(visitor, it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ee2718ad

// @f4 0x1402b8e00
namespace ns_NiNode_ForEachChild_lambda_1047db3c {
class NiRTTI;
class BSDismemberSkinInstance;

extern const NiRTTI BSFlattenedBoneTree_ms_RTTI;   // the RTTI the visit skips (no map name)

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unresolved_vfunc_1();
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> > at NiNode +0x120)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class Actor
{
public:
    bool IsSkinnedToLimb(NiAVObject* apObject, unsigned char aucLimb);
};

class BSDismember
{
public:
    char cPad00[0x50];
    NiAVObject* pSkipObject;   // 0x50
};

struct DismemberLimbData
{
    char cPad000[0x120];
    unsigned char ucLimb;   // 0x120
};

// The closure of the geometry visit's lambda (<lambda_e74b430e2a980466f22f9ed28213d61e>; it captures nothing).
struct lambda_e74b430e2a980466f22f9ed28213d61e
{
};
void BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(NiAVObject* apObject, const lambda_e74b430e2a980466f22f9ed28213d61e& aFunctor);   // BSVisit::TraverseScenegraphGeometries<lambda_e74b...> (no map name)

// The closure of the BSDismember.cpp lambda this visit runs (captures this, the actor and the limb data by reference).
struct lambda_1047db3c21be5c664b63f20e9170f61d
{
    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if (apChild != pThis->pSkipObject && apChild->GetRTTI() != &BSFlattenedBoneTree_ms_RTTI)
        {
            const unsigned char ucLimb = rpLimbData->ucLimb;
            if (rpActor->IsSkinnedToLimb(apChild, ucLimb))
                BSVisit_TraverseScenegraphGeometries_lambda_e74b430e(apChild, lambda_e74b430e2a980466f22f9ed28213d61e());
        }
        return BSContainer::kContinue;
    }

    BSDismember* pThis;
    Actor*& rpActor;
    DismemberLimbData*& rpLimbData;
};

class NiNode : public NiAVObject
{
public:
    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;

    char cPad008[0x118];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

template <class F>
BSContainer::ForEachResult NiNode::ForEachChild(const F& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.GetSize())
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x1402b8e00
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_1047db3c21be5c664b63f20e9170f61d>(
    const lambda_1047db3c21be5c664b63f20e9170f61d& aFunctor) const;
}   // namespace ns_NiNode_ForEachChild_lambda_1047db3c

// @f4 0x1402b8eb0
namespace ns_NiNode_ForEachChild_lambda_ccbfbb41 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A bounding sphere.  src: RTTI (NiBound); layout src: reasoned
struct NiBound {
    float center[3];
    float radius;
};

// The collision object of a scene-graph object.  src: RTTI
class NiCollisionObject;

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI; layout src: modding community (CommonLibF4 NiAVObject)
class NiAVObject {
public:
    uint8_t pad00[0xb0];
    NiBound worldBound;                           // src: reasoned (+0xb0)
    uint8_t padC0[0x40];
    NiPointer<NiCollisionObject> collisionObject;  // src: modding community (CommonLibF4, +0x100)
};

// An array of scene-graph pointers.  src: modding community (Buffout 4 PDB, name); layout src: modding community
// (CommonLibF4 NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

// A scene-graph node with children.  src: RTTI; layout src: reasoned (children at +0x120)
class NiNode : public NiAVObject {
public:
    // NiNode::ForEachChild<_lambda_ba8e1b116edc8d46e41cf1772067fdd2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult NiNode_ForEachChild_lambda_ccbfbb41(F& functor);

    uint8_t pad108[0x18];
    NiTObjectArray<NiPointer<NiAVObject> > children;
};

namespace bhkUtilFunctions {
// bhkUtilFunctions::RemovePhysicsSubSystemFromWorld  // src: modding community (Buffout 4 PDB)
void RemovePhysicsSubSystemFromWorld(NiAVObject& object);
}

// _lambda_ba8e1b116edc8d46e41cf1772067fdd2_: takes the physics of each child out of the world (its type has no name in
// C++).
struct RemovePhysicsBa8e1b11 {
    BSContainer::ForEachResult operator()(NiAVObject* child)
    {
        if (child->collisionObject.get()) {
            bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(*child);
            removed = true;
        }
        return BSContainer::kContinue;
    }

    bool& removed;
};

// Calls the lambda on each child until it says to stop.
template <>
BSContainer::ForEachResult NiNode::NiNode_ForEachChild_lambda_ccbfbb41<RemovePhysicsBa8e1b11>(RemovePhysicsBa8e1b11& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; result == BSContainer::kContinue && i < children.freeIndex; ++i) {
        NiAVObject* child = children.data[i].get();
        if (child) {
            result = functor(child);
        }
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_ccbfbb41

// @f4 0x1402b8f20
namespace ns_NiNode_ForEachChild_lambda_ba8e1b11 {
class NiNode;

namespace BSDismember
{
    class FindRootFunctor
    {
    public:
        bool DoFind(NiNode* node);
    };
}

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

struct NiChildArray
{
    const void* const* vtable;  // 00
    NiAVObject** base;          // 08
    uint16_t maxSize;           // 10
    uint16_t size;              // 12
    uint16_t freeIndex;         // 14
    uint16_t growBy;            // 16
};

struct CountRootsFunctor
{
    BSDismember::FindRootFunctor* finder;  // 00
    int* count;                            // 08

    void operator()(NiAVObject* child)
    {
        NiNode* node = child->IsNode();
        if (node && finder->DoFind(node))
            ++*count;
    }
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk08[0x118];
    NiChildArray children;  // 120

    int ForEachChild(CountRootsFunctor& functor);
};

// Visits every child node with the functor.
int NiNode::ForEachChild(CountRootsFunctor& functor)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= children.size)
            done = true;
        else
        {
            NiAVObject* child = children.base[i];
            if (child)
                functor(child);
            ++i;
        }
    }
    return 1;
}
}   // namespace ns_NiNode_ForEachChild_lambda_ba8e1b11

// @f4 0x1402b8fa0
namespace ns_NiNode_ForEachChild_lambda_cca81bb2 {
class NiNode;

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

// The vtables of the scrap allocator's array functor and of its base.
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'
extern const char BSTArrayBase_IAllocatorFunctor_vftable;   // BSTArrayBase::IAllocatorFunctor::`vftable'

// The scrap allocator's array functor as its two words. The shared header's functor has no destructor, so the
// base vtable reset the functor's destruction leaves behind is written out here.
struct ScrapAllocatorFunctor {
    const void* pVtable;
    BSScrapArrayAllocator* pAllocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem) {
        ScrapAllocatorFunctor functor;
        functor.pVtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.pAllocator = this;
        uint32_t uiIndex = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiCapacity, sizeof(T));
        functor.pVtable = &BSTArrayBase_IAllocatorFunctor_vftable;
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(pData) + uiIndex;
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual NiNode* IsNode();
    virtual NiNode* IsNode() const;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    uint16_t GetSize() const { return m_usSize; }
    const T& GetAt(uint32_t i) const { return m_pBase[i]; }
};

class NiNode;

namespace BSDismember {
    class CloneBoneFunctor {
        NiNode* DoClone(NiNode* apNode, bool abFlagA, bool abFlagB);
        friend struct CloneChildren;
    };

    // The lambda of CloneBoneFunctor that clones each child node into the result array.
    struct CloneChildren {
        CloneBoneFunctor* pThis;
        bool* pFlagA;
        bool* pFlagB;
        bool* pFlagC;
        BSScrapArray<NiNode*>* pClones;

        BSContainer::ForEachResult operator()(NiNode* apChild) const {
            NiNode* pClone = pThis->DoClone(apChild, *pFlagB | *pFlagA, *pFlagC);
            if (pClone) {
                pClones->Add(pClone);
            }
            return BSContainer::kContinue;
        }
    };
}

class NiNode : public NiAVObject {
public:
    // ForEachChild<lambda>, instantiated for the clone lambda (the lambda's name cannot be written).
    BSContainer::ForEachResult ForEachChild(const BSDismember::CloneChildren& aFunctor) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x1402b8fa0
// NiNode::ForEachChild<<lambda_cca81bb2faf6195e0aeb7312a7cff533> >
BSContainer::ForEachResult NiNode::ForEachChild(const BSDismember::CloneChildren& aFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    uint32_t i = 0;
    do {
        if (i >= m_kChildren.GetSize()) break;
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild) {
            NiNode* pNode = pChild->IsNode();
            if (pNode) {
                eResult = aFunctor(pNode);
            }
        }
        ++i;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_cca81bb2

// @f4 0x1402bc0a0
namespace ns_BSTBTreePolicy_EntryAccum_ctor_BSDismember {
uint64_t BSFixedString_ctor_char(uint64_t, uint32_t);

uint64_t BSTBTreePolicy_EntryAccum_ctor_BSDismember(uint64_t arg1)
{
    BSFixedString_ctor_char(arg1, 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    return arg1;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_ctor_BSDismember

// @f4 0x1402bc330
namespace ns_BSDismember_SeveredLimbData_ctor {
struct Object
{
	volatile unsigned __int64 u0;
	char pad08[0x44];
	volatile unsigned int u4c;
	char pad50[0x3c];
	volatile unsigned int u8c;
};


Object* BSDismember_SeveredLimbData_ctor(Object* apThis)
{
	apThis->u4c = 0x3f800000;
	apThis->u0 = 0;
	apThis->u8c = 0x3f800000;
	return apThis;
}
}   // namespace ns_BSDismember_SeveredLimbData_ctor

// @f4 0x1402bc350
namespace ns_hkQuaternionf_ctor_void {
// Returns the object itself.
void* hkQuaternionf_ctor_void(void* self) { return self; }
}   // namespace ns_hkQuaternionf_ctor_void

// @f4 0x1402bc360
namespace ns_hkTransformf_ctor {
struct hkTransformf_ctor_Object;
void hkRotationf_set(hkTransformf_ctor_Object* object, void* arg, const __m128* position);

// Reasoned: sets the position (0x30) then finishes the setup.
struct hkTransformf_ctor_Object
{
    hkTransformf_ctor_Object* hkTransformf_ctor(void* arg, const __m128* position);

    uint8_t unk00[0x30];
    __m128  position; // 0x30
};

hkTransformf_ctor_Object* hkTransformf_ctor_Object::hkTransformf_ctor(void* arg, const __m128* pos)
{
    position = *pos;
    hkRotationf_set(this, arg, pos);
    return this;
}
}   // namespace ns_hkTransformf_ctor

// @f4 0x1402bc390
namespace ns_BSScrapArray_NiNode_dtor {
struct NiNode;  // NiNode
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NiNode*, BSScrapArrayAllocator>
struct NiNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_NiNode_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiNodePtrArrayScrap::BSScrapArray_NiNode_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_NiNode_dtor

// @f4 0x1402bc3c0
namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor {
struct BSDismember_DismemberCSData;  // BSDismember::DismemberCSData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDismember::DismemberCSData*, BSTArrayHeapAllocator>
struct BSDismember_DismemberCSDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDismember_DismemberCSDataPtrArray::BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSDismember_DismemberCSData_BSTArrayHeapAllocator_dtor

// @f4 0x1402bc400
namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_dtor {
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

    void BSTArray_NiNode_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_NiNode_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_NiNode_BSScrapArrayAllocator_dtor

// @f4 0x1402bc430
namespace ns_BSTArray_dtor_BSDismember {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefCounted
{
public:
    virtual void Unused();
    virtual void Destroy();         // vtable slot 1
    long refCount;                  // 0x08
};

struct Element
{
    RefCounted* object;   // 0x00
    char pad[0xb8];

    ~Element() throw()
    {
        RefCounted* obj = object;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            obj->Destroy();
    }
};

class Allocator_BSTAlignedHeapArrayAllocatorBase_dtor
{
public:
    ~Allocator_BSTAlignedHeapArrayAllocatorBase_dtor() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
    uint32_t pad;
};

struct Base_BSTArrayBase_dtor : public BSTArrayBase
{
    ~Base_BSTArrayBase_dtor() throw();
};

class RefArray_BSTArray_dtor_BSDismember : public Allocator_BSTAlignedHeapArrayAllocatorBase_dtor, public Base_BSTArrayBase_dtor
{
public:
    ~RefArray_BSTArray_dtor_BSDismember() throw();
};

RefArray_BSTArray_dtor_BSDismember::~RefArray_BSTArray_dtor_BSDismember() throw()
{
    Element* entry = static_cast<Element*>(data);
    if (entry)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                entry->~Element();
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_dtor_BSDismember

// @f4 0x1402bc4b0
namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor

// @f4 0x1402bc690
namespace ns_BSTBTreePolicy_dtor_BSDismember_2 {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct Node {
    BSFixedString keys[6];
    void* children[7];
    uint32_t count;
};

struct FreeNode {
    uint64_t pad[6];
    FreeNode* next;
};

class Tree {
public:
    void Clear();
    uint64_t pad0;
    uint32_t field_8;
    uint32_t field_c;
    Node* root;
    FreeNode* freeList;
};

void BSTBTreePolicy_ClearNode_BSDismember_2(Tree* t, void** child, uint32_t* out, bool flag);
void BSTObjectArenaScrapAlloc_Deallocate(Tree* t, void* node);
void BSTObjectArenaScrapAllocBase_dtor(Tree* t);

void Tree::Clear()
{
    Node* r = root;
    if (r) {
        uint32_t c = r->count;
        if (c) {
            void** child = r->children;
            BSFixedString* key = r->keys;
            uint32_t out;
            do {
                BSTBTreePolicy_ClearNode_BSDismember_2(this, child, &out, true);
                key->~BSFixedString();
                ++child;
                ++key;
                --c;
            } while (c);
            BSTBTreePolicy_ClearNode_BSDismember_2(this, child, &out, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        field_c -= 6;
    }
    (&root)[0] = nullptr;
    for (FreeNode* fn = freeList; fn; ) {
        FreeNode* cur = fn;
        fn = fn->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
    }
    field_8 = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BSDismember_2

// @f4 0x1402bc7a0
namespace ns_BSTObjectArena_dtor_BSDismember {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A pointer that holds a reference to a Gamebryo object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    T* object;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject {
};
// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1402bc7a0
template <>
BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_dtor_BSDismember

// @f4 0x1402bc8b0
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor {
struct Slot56 {
    uint64_t f0, f1, f2, f3, f4, f5, f6;
};

struct Block {
    Slot56 slots[0x380 / 0x38];
    Block* next;
};

struct BlockQueue_1402bc8b0 {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot56* writeCur;
    Slot56* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    inline void pop_block() {
        Block* blk = head;
        Block* next = blk->next;
        if (blk == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(blk);
        head = next;
    }
    void BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_1402bc8b0::BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor() {
    while (count != 0) {
        ++readCur;
        Slot56* end = reinterpret_cast<Slot56*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_dtor

// @f4 0x1402bc9b0
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_dtor {
struct RefObj {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    RefObj* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[16];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_dtor

// @f4 0x1402bcad0
namespace ns_BSTScatterTableBase_dtor_BSDismember {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TableEntry
{
    uint32_t key;
    void* value;
    TableEntry* next;
};
void BSTScatterTableKernel_NoOpFunctor_BSDismember(const uint32_t* key, void** value);

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* endMarker;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_dtor_BSDismember();
};

inline void FreeTableEntries(TableEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void ScatterTable::BSTScatterTableBase_dtor_BSDismember()
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_BSDismember(&key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeTableEntries(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeIndex = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSDismember

// @f4 0x1402bcc70
namespace ns_BSTAlignedHeapArrayAllocator_Allocator_dtor {
extern "C" void BSTAlignedHeapArrayAllocatorBase_dtor(void* self);
// src: PC_PDB_2019 0x1402bcc70
void BSTAlignedHeapArrayAllocator_Allocator_dtor(void* self) { BSTAlignedHeapArrayAllocatorBase_dtor(self); }
}   // namespace ns_BSTAlignedHeapArrayAllocator_Allocator_dtor

// @f4 0x1402bcc80
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_dtor {
// Object whose vtable is installed here (src: RTTI BSTArrayBase::IAllocatorFunctor).
struct BSTArrayBase_IAllocatorFunctor {
    const void* const* vtable;
};

// vtable of BSTArrayBase::IAllocatorFunctor (src: RTTI .?AUIAllocatorFunctor@BSTArrayBase@@)
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// src: RTTI (constructor of BSTArrayBase::IAllocatorFunctor with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSTArrayBase_IAllocatorFunctor(BSTArrayBase_IAllocatorFunctor* object)
{
    object->vtable = BSTArrayBase_IAllocatorFunctor_vftable;
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_dtor

// @f4 0x1402bcc90
namespace ns_BSDismembermentExtraData_dtor {
extern "C" void BSTArrayBase_dtor(void* base);        // BSTArrayBase::~BSTArrayBase
extern "C" void BSTArrayHeapAllocator_Deallocate(void* allocator);   // BSTArrayHeapAllocator::Deallocate
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
extern "C" void NiExtraData_dtor(void* object);      // NiExtraData::~NiExtraData

struct NiAVObject {
    virtual void unk00();
    virtual void Release();
    volatile long refCount;  // 0x08
};

struct LimbArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

class BSDismembermentExtraData {
public:
    virtual ~BSDismembermentExtraData();  // src: PC_PDB_2019 0x1402bcc90
    char basePad[0x10];                   // vftable at 0, NiExtraData part up to 0x18
    LimbArray limbs[16];        // 0x18, 16 * 0x18
};

// src: PC_PDB_2019 0x1402bcc90
BSDismembermentExtraData::~BSDismembermentExtraData()
{
    LimbArray* array = limbs + 16;
    int index = 15;

    do {
        --array;
        NiAVObject** buffer = static_cast<NiAVObject**>(array->allocator.data);

        if (buffer != nullptr) {
            uint32_t count = array->base.size;
            if (count != 0) {
                uint64_t i = count;
                do {
                    NiAVObject* object = *buffer;
                    if (object != nullptr) {
                        uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
                        if (newRefCount == 0)
                            object->Release();
                    }
                    ++buffer;
                } while (--i != 0);
            }
            BSTArrayHeapAllocator_Deallocate(&array->allocator);
            array->base.size = 0;
        }

        BSTArrayBase_dtor(&array->base);
        BSTArrayHeapAllocator_dtor(&array->allocator);
    } while (--index >= 0);

    NiExtraData_dtor(this);
}
}   // namespace ns_BSDismembermentExtraData_dtor

// @f4 0x1402bcd50
namespace ns_BSShaderMaterialExtraData_dtor {
extern "C" void* BSShaderMaterialExtraData_vftable;
extern "C" void NiExtraData_dtor(void* self);

struct BSShaderMaterialExtraData {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void BSShaderMaterialExtraData_dtor(BSShaderMaterialExtraData* self)
{
    self->vtable = &BSShaderMaterialExtraData_vftable;
    void* p = self->unk18;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void (*Deleter)(void*, int);
        Deleter fn = reinterpret_cast<Deleter>(vtbl[0]);
        fn(p, 1);
    }
    self->unk18 = nullptr;
    NiExtraData_dtor(self);
}
}   // namespace ns_BSShaderMaterialExtraData_dtor

// @f4 0x1402bf000
namespace ns_BSDismember_FindRootFunctor_Find {
uint64_t BSDismember_FindRootFunctor_DoFind();

uint64_t BSDismember_FindRootFunctor_Find(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        BSDismember_FindRootFunctor_DoFind();
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        return value2;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    return value1;
}
}   // namespace ns_BSDismember_FindRootFunctor_Find

// @f4 0x1402bf060
namespace ns_BSTScatterTableKernel_GetAt_BSDismember_3 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSDismember_3(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSDismember_3(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSDismember_3

// @f4 0x1402bf0c0
namespace ns_BSTScatterTableBase_GetAtImpl_BSDismember {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_BSDismember(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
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
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSDismember

// @f4 0x1402bf190
namespace ns_BSTScatterTableKernel_GetNewEntry_BSDismember {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, FinalizeDismembermentData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values FinalizeDismembermentData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSTScatterTableKernel_GetNewEntry_BSDismember(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntryKernel::BSTScatterTableKernel_GetNewEntry_BSDismember(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215FinalizeDismembermentDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSDismember

// @f4 0x1402bf200
namespace ns_BSDismembermentExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSDismembermentExtraData_ms_RTTI;

class BSDismembermentExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDismembermentExtraData::GetRTTI() const
{
    return &BSDismembermentExtraData_ms_RTTI;
}
}   // namespace ns_BSDismembermentExtraData_GetRTTI

// @f4 0x1402bf210
namespace ns_BSDismembermentLimbExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSDismembermentLimbExtraData_ms_RTTI;

class BSDismembermentLimbExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDismembermentLimbExtraData::GetRTTI() const
{
    return &BSDismembermentLimbExtraData_ms_RTTI;
}
}   // namespace ns_BSDismembermentLimbExtraData_GetRTTI

// @f4 0x1402bf220
namespace ns_BSShaderMaterialExtraData_GetRTTI {
class NiRTTI;
extern const NiRTTI BSShaderMaterialExtraData_ms_RTTI;

class BSShaderMaterialExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

const NiRTTI* BSShaderMaterialExtraData::GetRTTI() const
{
    return &BSShaderMaterialExtraData_ms_RTTI;
}
}   // namespace ns_BSShaderMaterialExtraData_GetRTTI

// @f4 0x1402bf230
namespace ns_NiMatrix3_GetRow_u_int_float_float_float {
// Reasoned: three parallel arrays of four; reads all three values at an index.
struct NiMatrix3_GetRow_u_int_float_float_float_Table
{
    void NiMatrix3_GetRow_u_int_float_float_float(uint32_t index, uint32_t* a, uint32_t* b, uint32_t* c) const;

    uint32_t first[4];  // 0x00
    uint32_t second[4]; // 0x10
    uint32_t third[4];  // 0x20
};

void NiMatrix3_GetRow_u_int_float_float_float_Table::NiMatrix3_GetRow_u_int_float_float_float(uint32_t index, uint32_t* a, uint32_t* b, uint32_t* c) const
{
    *a = first[index];
    *b = second[index];
    *c = third[index];
}
}   // namespace ns_NiMatrix3_GetRow_u_int_float_float_float

// @f4 0x1402bf250
namespace ns_NiMatrix3_GetRow_u_int_NiPoint3 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

// Copies one column of the matrix into the point.
void NiMatrix3_GetRow_u_int_NiPoint3(const NiMatrix3* matrix, uint32_t column, NiPoint3* out)
{
    out->x = matrix->entry[0][column];
    out->y = matrix->entry[1][column];
    out->z = matrix->entry[2][column];
}
}   // namespace ns_NiMatrix3_GetRow_u_int_NiPoint3

// @f4 0x1402bf270
namespace ns_BGSCameraShot_GetTargetObject {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[104];
    int value;
};

// Reads the value through argument 1.
int BGSCameraShot_GetTargetObject(Owner* p) { return p->value; }
}   // namespace ns_BGSCameraShot_GetTargetObject

// @f4 0x1402bf280
namespace ns_BSDismembermentLimbExtraData_GetValue {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int BSDismembermentLimbExtraData_GetValue(Owner* p) { return p->value; }
}   // namespace ns_BSDismembermentLimbExtraData_GetValue

// @f4 0x1402bf290
namespace ns_BSTScatterTableKernel_HashToEntry_BSDismember {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSDismember(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSDismember

// @f4 0x1402bf2b0
namespace ns_BSTScatterTableKernel_HashToEntry_BSDismember_2 {
// Forward declarations for types not in shared headers
struct FinalizeDismembermentData; // src: PDB 1.10.155

struct BSUntypedPointerHandle_21_5 // src: PDB 1.10.155
{
    unsigned int iBits;
};

struct BSPointerHandle_TESObjectREFR // src: PDB 1.10.155
    : BSUntypedPointerHandle_21_5
{
};

struct BSTScatterTableDefaultKVStorage_REFR_FinalizeDism // src: PDB 1.10.155
{
    BSPointerHandle_TESObjectREFR Key;
    FinalizeDismembermentData* Value;
};

struct __declspec(align(8)) BSTScatterTableEntry_REFR_FinalizeDism // src: PDB 1.10.155
    : BSTScatterTableDefaultKVStorage_REFR_FinalizeDism
{
    BSTScatterTableEntry_REFR_FinalizeDism* pNext;
};

struct BSTScatterTableKernel_REFR_FinalizeDism // src: PDB 1.10.155
{
    char pad0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry_REFR_FinalizeDism* pTerminator;

    const BSTScatterTableEntry_REFR_FinalizeDism* BSTScatterTableKernel_HashToEntry_BSDismember_2(
        const BSTScatterTableEntry_REFR_FinalizeDism* apTable,
        unsigned int auiHashValue);
};

// HashToEntry: compute the bucket slot for the given hash value // src: PDB 1.10.155
const BSTScatterTableEntry_REFR_FinalizeDism* BSTScatterTableKernel_REFR_FinalizeDism::BSTScatterTableKernel_HashToEntry_BSDismember_2(
    const BSTScatterTableEntry_REFR_FinalizeDism* apTable,
    unsigned int auiHashValue)
{
    return &apTable[auiHashValue & (this->uiSize - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSDismember_2

// @f4 0x1402bf2d0
namespace ns_BSTScatterTableKernel_HashToIndex_BSDismember {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSDismember(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSDismember

// @f4 0x1402bf2e0
namespace ns_BSTArray_InitialReserve_BSDismember {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedArrayForC0ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0xc0);
}
}   // namespace ns_BSTArray_InitialReserve_BSDismember

// @f4 0x1402bf340
namespace ns_NiMatrix3_Inverse_void {
uint64_t NiMatrix3_Inverse_NiMatrix3();

uint64_t NiMatrix3_Inverse_void(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = NiMatrix3_Inverse_NiMatrix3();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return arg2;
    }
    _mm_store_ps(reinterpret_cast<float*>(arg2), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x10), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x20), _mm_setzero_ps());
    return arg2;
}
}   // namespace ns_NiMatrix3_Inverse_void

// @f4 0x1402bf370
namespace ns_NiTransform_InvertNonUniform {
struct Matrix3
{
    float row[3][4];
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct __declspec(align(16)) AlignedVector3
{
    float x;
    float y;
    float z;
};

struct Transform
{
    Matrix3 rotation;
    Vector3 translation;
    float scale;
};

void NiMatrix3_Inverse_NiMatrix3(const Matrix3* input, Matrix3* inverse);

void NiTransform_InvertNonUniform(const Transform* input, Transform* inverse)
{
    NiMatrix3_Inverse_NiMatrix3(&input->rotation, &inverse->rotation);
    const float inverseScale = 1.0f / input->scale;
    inverse->scale = inverseScale;

    const float x = -input->translation.x;
    const float y = -input->translation.y;
    const float z = -input->translation.z;
    const Matrix3& matrix = inverse->rotation;

    AlignedVector3 rotated;
    rotated.x = y * matrix.row[1][0] + x * matrix.row[0][0] + z * matrix.row[2][0];
    rotated.y = y * matrix.row[1][1] + x * matrix.row[0][1] + z * matrix.row[2][1];
    rotated.z = y * matrix.row[1][2] + x * matrix.row[0][2] + z * matrix.row[2][2];

    // Only the three coordinate lanes are stored. The fourth lane is padding.
    const __m128 translated = _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_load1_ps(&inverseScale));
    inverse->translation.x = translated.m128_f32[0];
    inverse->translation.y = translated.m128_f32[1];
    inverse->translation.z = translated.m128_f32[2];
}
}   // namespace ns_NiTransform_InvertNonUniform

// @f4 0x1402bf470
namespace ns_NiMatrix3_MakeYRotation {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DirectX_g_XMIdentityR1;
extern "C" const __m128 DirectX_g_XMNegateZ;

struct XMMATRIX3_ { __m128 r[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DirectX_g_XMMaskX;

inline XMMATRIX_ XMMatrixRotationY_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
    XMMATRIX_ M;
    M.r[2] = vSin;
    M.r[1] = DirectX_g_XMIdentityR1;
    vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
    vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateZ);
    M.r[0] = vSin;
    M.r[3] = DirectX_g_XMMaskX;
    return M;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    void MakeYRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1402bf470
void NiMatrix3::MakeYRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationY_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace ns_NiMatrix3_MakeYRotation

// @f4 0x1402bf4e0
namespace ns_BSTBTreePolicy_MoveToNode_BSDismember {
// BSTBTreePolicy_MoveToNode_BSDismember: copies count items from one block to another, from and to the given indices, in both of the block's
// parallel arrays of seven 8-byte items. The block is a private stand-in; the item type is known only by its width.

struct ItemBlock
{
    uint64_t first[7];
    uint64_t second[7];
};

void BSTBTreePolicy_MoveToNode_BSDismember(ItemBlock* target, uint32_t targetIndex, const ItemBlock* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        size_t size = count * sizeof(uint64_t);
        memcpy_s(&target->first[targetIndex], size, &source->first[sourceIndex], size);
        memcpy_s(&target->second[targetIndex], size, &source->second[sourceIndex], size);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSDismember

// @f4 0x1402bf560
namespace ns_BSTBTreePolicy_MoveToNode_BSDismember_2 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BSDismember_2(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSDismember_2

// @f4 0x1402bf5e0
namespace ns_BSTBTreePolicy_NewNode_BSDismember {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSDismember(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSDismember

// @f4 0x1402bf630
namespace ns_BSTBTreePolicy_NewNode_BSDismember_2 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSDismember_2(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSDismember_2

// @f4 0x1402bf680
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSDismember {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSDismember

// @f4 0x1402bf730
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSDismember {
void BSTScatterTableKernel_NoOpFunctor_BSDismember()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSDismember

// @f4 0x1402bf740
namespace ns_BSTObjectArena_PageEnd_BSDismember {
void* BSTObjectArena_PageEnd_BSDismember(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEnd_BSDismember

// @f4 0x1402bf750
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x380); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEnd

// @f4 0x1402bf760
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x700); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1402bf770
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEnd

// @f4 0x1402bf780
namespace ns_BSTObjectArena_PageEnd_BSDismember_2 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_BSDismember_2(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace ns_BSTObjectArena_PageEnd_BSDismember_2

// @f4 0x1402bf790
namespace ns_BSTObjectArena_PageEndT_BSDismember {
void* BSTObjectArena_PageEndT_BSDismember(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEndT_BSDismember

// @f4 0x1402bf7a0
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEndT(Obj* self) { return (Obj*)((char*)self + 0x380); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaHeapAlloc_16_PageEndT

// @f4 0x1402bf7b0
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEndT(Obj* self) { return (Obj*)((char*)self + 0x700); }
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1402bf7c0
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEndT(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_16_PageEndT

// @f4 0x1402bf7d0
namespace ns_BSTAlignedHeapArrayAllocatorBase_QAllocSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTAlignedHeapArrayAllocatorBase_QAllocSize(Owner* p) { return p->value; }
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_QAllocSize

// @f4 0x1402bf7e0
namespace ns_BSSkin_Instance_QBones {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSSkin_Instance_QBones(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSSkin_Instance_QBones

// @f4 0x1402bf7f0
namespace ns_BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismember {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismember(Owner* p) { return p->value; }
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_QBuffer_BSDismember

// @f4 0x1402bf800
namespace ns_BGSDismembermentManager_DismemberStateRing_QCommitted {
struct Obj {
    char m_pad_0x0[0x8240];
    void* m_value;
};

void* BGSDismembermentManager_DismemberStateRing_QCommitted(Obj* self) { return self->m_value; }
}   // namespace ns_BGSDismembermentManager_DismemberStateRing_QCommitted

// @f4 0x1402bf810
namespace ns_BSTHashMapBase_QContainsKey_BSDismember {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSDismember(void*);

void BSTHashMapBase_QContainsKey_BSDismember(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSDismember(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSDismember

// @f4 0x1402bf820
namespace ns_BSTHashMapBase_QContainsKey_BSFixedString_BSDismember {
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const void* entry;
};
struct BSTObjectArenaScrapAlloc;

namespace BSDismember {
struct BoneMapEntry;
}

template <class Object, class Allocator, unsigned int BlockSize>
class BSTObjectArena {
    struct Block;
    Block* blocks;
    Object* freeList;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const Key& key) const {
        if (root) {
            NoOpFunctor visit;
            return Search(root, key, visit);
        }
        return false;
    }

private:
    struct Node {
        Key keys[6];
        Node* children[7];
        unsigned int size;
    };

    struct NoOpFunctor {
        void operator()(const Node&, unsigned int) const {}
    };

    template <class Visitor>
    static bool Search(const Node* node, const Key& key, Visitor& visit) {
        do {
            const unsigned int size = node->size;
            unsigned int first = 0;
            unsigned int last = size;
            if (size) {
                do {
                    const unsigned int middle = (first + last) / 2;
                    if (key.QString() <= node->keys[middle].QString()) {
                        last = middle;
                    } else {
                        first = middle + 1;
                    }
                } while (first < last);
                if (last < size && node->keys[last] == key) {
                    visit(*node, last);
                    return true;
                }
            }
            node = node->children[last];
        } while (node);
        return false;
    }

    BSTObjectArena<Node, Allocator, BlockSize> arena;
    Node* root;
};

template <class Key, class Value, class Policy>
struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Policy PolicyType;
};

template <class Traits>
class BSTHashMapBase : public Traits::PolicyType {
public:
    bool QContainsKey(const typename Traits::KeyType& key) const;
};

typedef BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry,
                       BSTObjectArenaScrapAlloc, 128, 0> BoneMapPolicy;
typedef BSTHashMapTraits<BSFixedString, unsigned int, BoneMapPolicy> BoneMapTraits;

// src: PC_PDB_2019 0x1402bf820
template <>
bool BSTHashMapBase<BoneMapTraits>::QContainsKey(const BSFixedString& key) const {
    return QContainsKeyImpl(key);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSFixedString_BSDismember

// @f4 0x1402bf840
namespace ns_BSTScatterTableKernel_QContainsKey_BSDismember {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_BSDismember(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSDismember

// @f4 0x1402bf8c0
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSDismember {
struct HashEntry
{
    uint32_t key;                     // 0x00
    char pad04[0xc];
    HashEntry* next;        // 0x10: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry* entries;     // 0x20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool BSTScatterTableBase_QContainsKeyImpl_BSDismember(HashTable* table, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    HashEntry* entry = Find(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSDismember

// @f4 0x1402bfb90
namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate {
struct Object {
    uint8_t unknown000[8];
    void* target;
};

void BSTAlignedHeapArrayAllocatorBase_Reallocate(void* object, uint8_t flag, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);

void BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate(Object* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth)
{
    BSTAlignedHeapArrayAllocatorBase_Reallocate(object->target, 0x10, first, second, third, fourth, fifth);
}
}   // namespace ns_BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate

// @f4 0x1402bfbc0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSDismember {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSDismember_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_BSDismember(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSDismember_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSDismember
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402bfcd0
namespace ns_BSTSmartPointerIntrusiveRefCount_VATSCommand_Release {
// Drops a reference to a counted object (count at +0): when only it and its own self-reference (+0x98 == this)
// remain, the self-reference is broken first (HitData_ClearVATSCommand on +0x20); the last release destroys it
// (VATSCommand_dtor) and frees it to the MemoryManager. Real names unknown.

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct SelfLink
{
    void HitData_ClearVATSCommand() throw();
};

struct Counted
{
    ~Counted() { VATSCommand_dtor(); }
    void VATSCommand_dtor() throw();

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }

    long refCount;                 // 00
    char unk04[0x20 - 0x04];
    SelfLink selfLink;    // 20
    char unk21[0x98 - 0x21];
    Counted* self;        // 98
};

void Release(Counted* object)
{
    if (object) {
        if (object->refCount == 2 && object->self == object)
            object->selfLink.HitData_ClearVATSCommand();
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_VATSCommand_Release

// @f4 0x1402bfd60
namespace ns_BSTHashMapBase_RemoveAt_BSDismember {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_BSDismember(void* table, void* buckets, uint32_t hash, const uint32_t* key, uint64_t& value);

// The counted table sits at 0x08 of the owner; its bucket block is at table+0x20.  src: reasoned name
struct InnerTable {
    char pad00[0x20];
    void* buckets;  // 0x20
};

// The owner of the counted table.  src: reasoned name
struct TableOwner {
    char pad00[8];
    InnerTable table;  // 0x08
};

// Inserts the value under the key's hash.  src: reasoned name
void TableOwner_Insert(TableOwner* self, const uint32_t* key, uint64_t value)
{
    InnerTable* table = &self->table;

    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    uint64_t entry = value;
    BSTScatterTableKernel_ConditionalRemoveAt_BSDismember(table, table->buckets, hash, key, entry);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSDismember

// @f4 0x1402bfdc0
namespace ns_BSTScatterTableKernel_RemoveAt_BSDismember {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSDismember(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSDismember(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSDismember(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSDismember

// @f4 0x1402bfdf0
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSDismember {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_BSDismember(void* table, void* entries, uint32_t hash, const uint32_t* key, void** value);

bool BSTScatterTableBase_RemoveAtImpl_BSDismember(void* table, const uint32_t* key, void* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    void* entries = *reinterpret_cast<void**>(static_cast<uint8_t*>(table) + 0x20);
    void* tmp = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSDismember(table, entries, hash, key, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSDismember

// @f4 0x1402bfe50
namespace ns_BSTObjectArena_RemoveHeadPage_BSDismember {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x100];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_BSDismember(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSDismember

// @f4 0x1402bfed0
namespace ns_BSTObjectArena_RemoveHeadPage_BSDismember_2 {
// Intrusive singly-linked list bookkeeping: takes the head node of the live
// list (link at node+0x380), optionally releases it through the shared heap
// object, otherwise moves it onto the spare list kept in the same header.

struct Node {
    unsigned __int64 unk000;  // +0x000
    unsigned __int64 unk008;  // +0x008
    unsigned __int64 unk010;  // +0x010
    unsigned __int64 unk018;  // +0x018
    unsigned __int64 unk020;  // +0x020
    unsigned __int64 unk028;  // +0x028
    unsigned __int64 unk030;  // +0x030
    unsigned __int64 unk038;  // +0x038
    unsigned __int64 unk040;  // +0x040
    unsigned __int64 unk048;  // +0x048
    unsigned __int64 unk050;  // +0x050
    unsigned __int64 unk058;  // +0x058
    unsigned __int64 unk060;  // +0x060
    unsigned __int64 unk068;  // +0x068
    unsigned __int64 unk070;  // +0x070
    unsigned __int64 unk078;  // +0x078
    unsigned __int64 unk080;  // +0x080
    unsigned __int64 unk088;  // +0x088
    unsigned __int64 unk090;  // +0x090
    unsigned __int64 unk098;  // +0x098
    unsigned __int64 unk0A0;  // +0x0A0
    unsigned __int64 unk0A8;  // +0x0A8
    unsigned __int64 unk0B0;  // +0x0B0
    unsigned __int64 unk0B8;  // +0x0B8
    unsigned __int64 unk0C0;  // +0x0C0
    unsigned __int64 unk0C8;  // +0x0C8
    unsigned __int64 unk0D0;  // +0x0D0
    unsigned __int64 unk0D8;  // +0x0D8
    unsigned __int64 unk0E0;  // +0x0E0
    unsigned __int64 unk0E8;  // +0x0E8
    unsigned __int64 unk0F0;  // +0x0F0
    unsigned __int64 unk0F8;  // +0x0F8
    unsigned __int64 unk100;  // +0x100
    unsigned __int64 unk108;  // +0x108
    unsigned __int64 unk110;  // +0x110
    unsigned __int64 unk118;  // +0x118
    unsigned __int64 unk120;  // +0x120
    unsigned __int64 unk128;  // +0x128
    unsigned __int64 unk130;  // +0x130
    unsigned __int64 unk138;  // +0x138
    unsigned __int64 unk140;  // +0x140
    unsigned __int64 unk148;  // +0x148
    unsigned __int64 unk150;  // +0x150
    unsigned __int64 unk158;  // +0x158
    unsigned __int64 unk160;  // +0x160
    unsigned __int64 unk168;  // +0x168
    unsigned __int64 unk170;  // +0x170
    unsigned __int64 unk178;  // +0x178
    unsigned __int64 unk180;  // +0x180
    unsigned __int64 unk188;  // +0x188
    unsigned __int64 unk190;  // +0x190
    unsigned __int64 unk198;  // +0x198
    unsigned __int64 unk1A0;  // +0x1A0
    unsigned __int64 unk1A8;  // +0x1A8
    unsigned __int64 unk1B0;  // +0x1B0
    unsigned __int64 unk1B8;  // +0x1B8
    unsigned __int64 unk1C0;  // +0x1C0
    unsigned __int64 unk1C8;  // +0x1C8
    unsigned __int64 unk1D0;  // +0x1D0
    unsigned __int64 unk1D8;  // +0x1D8
    unsigned __int64 unk1E0;  // +0x1E0
    unsigned __int64 unk1E8;  // +0x1E8
    unsigned __int64 unk1F0;  // +0x1F0
    unsigned __int64 unk1F8;  // +0x1F8
    unsigned __int64 unk200;  // +0x200
    unsigned __int64 unk208;  // +0x208
    unsigned __int64 unk210;  // +0x210
    unsigned __int64 unk218;  // +0x218
    unsigned __int64 unk220;  // +0x220
    unsigned __int64 unk228;  // +0x228
    unsigned __int64 unk230;  // +0x230
    unsigned __int64 unk238;  // +0x238
    unsigned __int64 unk240;  // +0x240
    unsigned __int64 unk248;  // +0x248
    unsigned __int64 unk250;  // +0x250
    unsigned __int64 unk258;  // +0x258
    unsigned __int64 unk260;  // +0x260
    unsigned __int64 unk268;  // +0x268
    unsigned __int64 unk270;  // +0x270
    unsigned __int64 unk278;  // +0x278
    unsigned __int64 unk280;  // +0x280
    unsigned __int64 unk288;  // +0x288
    unsigned __int64 unk290;  // +0x290
    unsigned __int64 unk298;  // +0x298
    unsigned __int64 unk2A0;  // +0x2A0
    unsigned __int64 unk2A8;  // +0x2A8
    unsigned __int64 unk2B0;  // +0x2B0
    unsigned __int64 unk2B8;  // +0x2B8
    unsigned __int64 unk2C0;  // +0x2C0
    unsigned __int64 unk2C8;  // +0x2C8
    unsigned __int64 unk2D0;  // +0x2D0
    unsigned __int64 unk2D8;  // +0x2D8
    unsigned __int64 unk2E0;  // +0x2E0
    unsigned __int64 unk2E8;  // +0x2E8
    unsigned __int64 unk2F0;  // +0x2F0
    unsigned __int64 unk2F8;  // +0x2F8
    unsigned __int64 unk300;  // +0x300
    unsigned __int64 unk308;  // +0x308
    unsigned __int64 unk310;  // +0x310
    unsigned __int64 unk318;  // +0x318
    unsigned __int64 unk320;  // +0x320
    unsigned __int64 unk328;  // +0x328
    unsigned __int64 unk330;  // +0x330
    unsigned __int64 unk338;  // +0x338
    unsigned __int64 unk340;  // +0x340
    unsigned __int64 unk348;  // +0x348
    unsigned __int64 unk350;  // +0x350
    unsigned __int64 unk358;  // +0x358
    unsigned __int64 unk360;  // +0x360
    unsigned __int64 unk368;  // +0x368
    unsigned __int64 unk370;  // +0x370
    unsigned __int64 unk378;  // +0x378
    Node* next;                // +0x380
};

struct List {
    Node* head;                // +0x00
    List* self;                // +0x08
    Node* end;                 // +0x10
    Node* spare;               // +0x18
    Node* unk20;               // +0x20
    Node* unk28;               // +0x28
};

void BSTObjectArenaHeapAlloc_Deallocate(List* list, Node* node);

void BSTObjectArena_RemoveHeadPage_BSDismember_2(List* list, bool release)
{
    Node* node = list->head;
    Node* next = node->next;
    if (node == list->end) {
        list->self = list;
        list->unk20 = 0;
        list->unk28 = 0;
        list->end = 0;
    } else {
        list->unk28 = next;
    }
    if (release) {
        BSTObjectArenaHeapAlloc_Deallocate(list, node);
        list->head = next;
        return;
    }
    node->next = list->spare;
    Node* old = list->head;
    list->head = next;
    list->spare = old;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSDismember_2

// @f4 0x1402bff50
namespace ns_BSTObjectArena_RemoveHeadPage_BSDismember_3 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x80];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_BSDismember_3(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSDismember_3

// @f4 0x1402bffd0
namespace ns_BSTObjectArena_Reserve_BSDismember {
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve_BSDismember(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 0x100) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 0x100);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 0x108);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 0x100) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 0x100;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 0x10;
    return res;
}
}   // namespace ns_BSTObjectArena_Reserve_BSDismember
