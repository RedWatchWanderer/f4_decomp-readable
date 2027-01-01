// Functions of shared/misc/BSMagicShaderParticles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <cstring>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include "BSSpinLock.h"
#include "shared/DispatchView.h"
#include "shared/ManagedObject.h"
#include "shared/PointerEntry.h"
#include "shared/RefBase.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "types/BSMagicShaderParticles.h"
#include "enums/BSVisit.h"
#include "enums/BSResource.h"
#include "enums/NiPSysMeshEmitter_MeshEmissionType.h"

// @f4 0x1401cc590  shared/misc/BSMagicShaderParticles.cpp:124
struct BlockLinks {
    void* spProtoSystem;
    void* spParticlesRoot;
    uint32_t flags;
    uint32_t pad;
    void* pFilter;
};
BlockLinks* BSMagicShaderParticles_ctor(BlockLinks* self) {
    memset(&self->spProtoSystem, 0, 8);
    self->spParticlesRoot = 0;
    self->pFilter = 0;
    self->flags = 0x1000000;
    return self;
}

// @f4 0x1401cc650  shared/misc/BSMagicShaderParticles.cpp:135
namespace ns_BSMagicShaderParticles_Load {
namespace BSModelDB {
struct DBTraits
{
    struct ArgsType
    {
        ArgsType() : pLODFade(), bPostProcess(1), bOnlyIfLoaded(0), bFaceGen(1), bLoadTextures(1), bBlockUntilLoaded(0), bKeepUV(1) {}
        struct LODFade { void* p; } pLODFade;
        uint8_t bPostProcess : 1;
        uint8_t bOnlyIfLoaded : 1;
        uint8_t bFaceGen : 1;
        uint8_t bLoadTextures : 1;
        uint8_t bBlockUntilLoaded : 1;
        uint8_t bKeepUV : 1;
        uint8_t uiRest : 2;
    };
};
}

struct ModelHandle { void* pEntry; };

int BSModelDB_Request(const char* apName, ModelHandle& arHandle, const BSModelDB::DBTraits::ArgsType& arArgs, uint32_t auiPriority);
int BSModelDB_Demand_BSResource(const char* apName, ModelHandle& arHandle, const BSModelDB::DBTraits::ArgsType& arArgs);

class BSMagicShaderParticles
{
public:
    void Load(const char* apSourceNIF, bool abForce);

    ModelHandle spProtoSystem;
    char pad8[8];
    bool bHasData;
};

// src: PC_PDB_2019 0x1401cc650
void BSMagicShaderParticles::Load(const char* apSourceNIF, bool abForce)
{
    BSModelDB::DBTraits::ArgsType kArgs;
    if (!abForce)
        bHasData = BSModelDB_Request(apSourceNIF, spProtoSystem, kArgs, 1) != BSResource::EC_NOT_EXIST;
    else
        bHasData = BSModelDB_Demand_BSResource(apSourceNIF, spProtoSystem, kArgs) != BSResource::EC_NOT_EXIST;
}
}   // namespace ns_BSMagicShaderParticles_Load

// @f4 0x1401cc6c0  shared/misc/BSMagicShaderParticles.cpp:148
namespace ns_BSMagicShaderParticles_QReady {
// Nothing names this function: it reads no data and no string, it has no symbol
// of its own, and the two places that call it name it no better, so it keeps its
// address.
//
// It answers a yes-or-no question about the object it is given.  The gate at
// +0x10 says whether that object holds anything to check.  With the gate unset
// there is nothing there to fail the check, so the answer is yes without looking
// any further.  With the gate set the question belongs to the object held at +0,
// and one that is missing answers no, because only something actually present can
// satisfy the check.
//
// What gets checked is three flags - bits 28, 29 and 30 of a word at +0xc of the
// held object - and two of their eight combinations answer yes: the lower two set
// with the top one clear, or the top one set with the lower two clear.  What those
// three flags mean is not visible from here, so they are left unnamed and only the
// two combinations that answer yes are listed; every other combination, and every
// other part of that word, answers no.
//
// Only the widths the code uses are claimed here: the gate is one byte, the flags
// sit inside a whole word, the held object is reached through a whole pointer, and
// the answer is a byte.  Nothing else about either object is known, so the fields
// before the ones used are left as filler rather than guessed at.
struct BSResource_Entry
{
    char         unused[0x0c];   // nothing before the flags is used here
    unsigned int Ctrl;
};

struct BSMagicShaderParticles
{
    BSResource_Entry* spProtoSystem;
    char     unused[0x08];       // nothing between the two used here is modelled
    bool     bHasData;
    bool QReady();
};

bool BSMagicShaderParticles::QReady()
{
    if (bHasData)
    {
        BSResource_Entry* flagged = spProtoSystem;
        if (flagged != 0)
        {
            switch (flagged->Ctrl & 0x70000000)
            {
                case 0x30000000:
                case 0x40000000:
                    return true;
                default:
                    break;
            }
        }

        return false;
    }

    return true;
}
}   // namespace ns_BSMagicShaderParticles_QReady

// @f4 0x1401cc6f0  shared/misc/BSMagicShaderParticles.cpp:189


struct Object {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void* IsFadeNode() = 0;

    long refCount;
    uint8_t unk0c[0xfc];
    uint64_t flags;
};

struct TESObjectREFR {
    virtual void unk00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;
    virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;
    virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;
    virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;
    virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;
    virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;
    virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0;
    virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0;
    virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;
    virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;
    virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;
    virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;
    virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;
    virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;
    virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;
    virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;
    virtual void IsWater() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void GetRefCount() = 0;
    virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;
    virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;
    virtual void GetFormEditorIDLength() = 0;
    virtual void GetFormEditorID() = 0;
    virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0;
    virtual void IsParentFormTree() = 0;
    virtual void IsFormTypeChild() = 0;
    virtual void LoopingActivate() = 0;
    virtual void Activate() = 0;
    virtual void SetFormID() = 0;
    virtual void GetObjectTypeName() = 0;
    virtual void QAvailableInGame() = 0;
    virtual void GetObjectTemplate() = 0;
    virtual void GetPreviewTransform() = 0;
    virtual void GetSoundTagComponent() = 0;
    virtual void GetFilledSlots() = 0;
    virtual void GetFilledSlotsImpl() = 0;
    virtual void GetDesirability() = 0;
    virtual void Predestroy() = 0;
    virtual void PreModelLoaderQueueing() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void IsTalking() = 0;
    virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0;
    virtual void UpdateSoundCallBack() = 0;
    virtual void SetDialoguewithPlayer() = 0;
    virtual void AddDynamicIdleCRC() = 0;
    virtual void GetPreviousDynamicIdleCRCS() = 0;
    virtual void GetFullLODRef() = 0;
    virtual void SetFullLODRef() = 0;
    virtual void GetSequencer() = 0;
    virtual void QCanUpdateSync() = 0;
    virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0;
    virtual void CheckForCurrentAliasPackage() = 0;
    virtual void GetCurrentScene() = 0;
    virtual void SetCurrentScene() = 0;
    virtual void UpdateInDialogue() = 0;
    virtual void GetExclusiveBranch() = 0;
    virtual void SetExclusiveBranch() = 0;
    virtual void StopCurrentDialogue() = 0;
    virtual void FadeCurrentDialogue() = 0;
    virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0;
    virtual void SetActorCause() = 0;
    virtual void GetActorCause() = 0;
    virtual void GetActorWidthOrRefDiameter() = 0;
    virtual void GetActorHeightOrRefBound() = 0;
    virtual void GetStartingAngle() = 0;
    virtual void GetStartingLocation() = 0;
    virtual void SetStartingPosition() = 0;
    virtual void UpdateRefLight() = 0;
    virtual void RemoveItem() = 0;
    virtual void AddWornOutfitImpl() = 0;
    virtual void AddWornItem() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void SetEquipStateLocked() = 0;
    virtual void SendContainerChangedEvent() = 0;
    virtual void UnequipArmorFromSlot() = 0;
    virtual void RemoveAllObjectsWorn() = 0;
    virtual void PostRemoveWornObject() = 0;
    virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0;
    virtual void AdjustItemWeight() = 0;
    virtual void AddObjecttoContainer() = 0;
    virtual void GetLookingAtLocation() = 0;
    virtual void GetMagicCaster() = 0;
    virtual void GetMagicTarget() = 0;
    virtual void IsChild() = 0;
    virtual void GetTemplateActorBase() = 0;
    virtual void SetTemplateActorBase() = 0;
    virtual void GetFaceNodeSkinned() = 0;
    virtual void GetFaceNode() = 0;
    virtual void ClampToGround() = 0;
    virtual void DetachHavok() = 0;
    virtual void InitHavok() = 0;
    virtual void Load3D() = 0;
    virtual void Release3DRelatedData() = 0;
    virtual void Set3D() = 0;
    virtual void ShouldBackgroundClone() = 0;
    virtual void IsReadyForAttach() = 0;
    virtual void unk458() = 0;
    virtual Object* Get3D() = 0;
};

void BSMagicShaderParticles_Apply_NiNode(void* self, void* value, uint32_t arg3);

void BSMagicShaderParticles::Apply(TESObjectREFR* provider, uint32_t auiBoneDepth)
{
    Object* object = provider->Get3D();
    if (object != 0) {
        _InterlockedIncrement(&object->refCount);
        Object* current = provider->Get3D();
        void* value;
        if (((uint8_t)(current->flags >> 14) & 1) != 0)
            value = current->IsFadeNode();
        else
            value = 0;
        BSMagicShaderParticles_Apply_NiNode(this, value, auiBoneDepth);
        long count0 = _InterlockedDecrement(&object->refCount);
        if (count0 == 0)
            object->DeleteThis();
    }
}


// @f4 0x1401cc8c0  shared/misc/BSMagicShaderParticles.cpp:198
namespace ns_BSMagicShaderParticles_Update3D {
class BSTPointerArray2 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class NiNode;
struct BSMagicShaderParticles {
    void* spProtoSystem;
    NiNode* spParticlesRoot;
    void* third;
    void* pFilter;
    void Update3D(void* target);
};

struct Context {
    BSMagicShaderParticles* __this;
    BSTPointerArray2* emitters;
    void* arNode;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSVisit_TraverseScenegraphAVObjects_lambda_dd558914(void*, Context*);
void SetupMSTarget_NiAVObject_BSTArray(void*, BSTPointerArray2*, void*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

void BSMagicShaderParticles::Update3D(void* arNode)
{
    BSTPointerArray2 emitters;
    BSTArrayHeapAllocator_ctor(&emitters);
    BSTArrayBase_ctor(&emitters);
    Context ctx;
    ctx.__this = this;
    ctx.emitters = &emitters;
    ctx.arNode = arNode;
    BSVisit_TraverseScenegraphAVObjects_lambda_dd558914(spParticlesRoot, &ctx);
    SetupMSTarget_NiAVObject_BSTArray(arNode, &emitters, pFilter);
    if (emitters.data != 0)
    {
        emitters.Deallocate();
        emitters.size = 0;
    }
    BSTArrayBase_dtor(&emitters);
    BSTArrayHeapAllocator_dtor(&emitters);
}
}   // namespace ns_BSMagicShaderParticles_Update3D

// @f4 0x1401cc960  shared/misc/BSMagicShaderParticles.cpp:239
namespace ns_BSMagicShaderParticles_Remove {
struct BSMagicShaderParticles;
struct NodeBase;

struct BSMagicShaderParticles
{
    uint8_t pad0[0x8];
    NodeBase* spParticlesRoot_m_pObject;
    uint8_t pad10[0x1];
    unsigned char bAttached;
    unsigned char bStopped;
    void Remove();
};

struct NiNode;

struct NodeBase
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
    uint8_t padc[0x1c];
    NiNode* m_pkParent;
};

struct BSXFlags
{
    uint8_t pad0[0x18];
    int m_iValue;
};

struct BSFadeNode
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
    uint8_t padc[0xfc];
    __int64 m_uFlags;
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void vf60();
    virtual void DetachChild(NodeBase*);
};

struct StopFlag
{
    bool stopped;
};

extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_4d73cf71(void*, const bool&);
extern "C" BSXFlags* BSXFlags_Find(void*);
extern "C" BSFadeNode* BSFadeNode_FindParentFadeNode(void*);
extern "C" void* BSFadeNode_AtomicUpdateGeomArray(BSFadeNode*, int);

void BSMagicShaderParticles::Remove()
{
    if (bAttached != 0)
    {
        void* value = spParticlesRoot_m_pObject;
        StopFlag flag = {};
        BSVisit_TraverseScenegraphAVObjects_lambda_4d73cf71(value, flag.stopped);
        NodeBase* value9 = (NodeBase *)(spParticlesRoot_m_pObject->m_pkParent);
        if (spParticlesRoot_m_pObject->m_pkParent != 0)
        {
            NiNode* pparent = spParticlesRoot_m_pObject->m_pkParent;
            BSXFlags* result2 = BSXFlags_Find(spParticlesRoot_m_pObject->m_pkParent);
            result2->m_iValue &= -0x401;
            BSFadeNode* result3 = BSFadeNode_FindParentFadeNode(spParticlesRoot_m_pObject);
            if (result3 != 0)
            {
                _InterlockedIncrement((long*)&result3->m_uiRefCount);
            }
            pparent->DetachChild(spParticlesRoot_m_pObject);
            if (result3 != 0)
            {
                result3->m_uFlags &= -0x40000001;
                BSFadeNode_AtomicUpdateGeomArray(result3, 0);
                long count0 = _InterlockedDecrement((long*)&result3->m_uiRefCount);
                if (count0 == 0)
                {
                    result3->DeleteThis();
                }
            }
            value9 = (NodeBase *)(pparent);
        }
    }
    if (spParticlesRoot_m_pObject != 0)
    {
        NodeBase* value10 = spParticlesRoot_m_pObject;
        spParticlesRoot_m_pObject = 0;
        long count1 = _InterlockedDecrement((long*)&value10->m_uiRefCount);
        if (count1 == 0)
        {
            value10->DeleteThis();
        }
    }
    bAttached = 0;
    bStopped = 0;
}
}   // namespace ns_BSMagicShaderParticles_Remove

// @f4 0x1401cca40  shared/misc/BSMagicShaderParticles.cpp:303
namespace ns_BSMagicShaderParticles_Stop {
struct Owner;
struct Tag {}; void BSVisit_TraverseScenegraphAVObjects_lambda_6d1d8229(Owner* owner, const Tag* tag);

// src: reasoned name
struct BSMagicShaderParticles {
    void* spProtoSystem;
    Owner* spParticlesRoot;
    char unknown010[2];
    bool bStopped;

    void BSMagicShaderParticles_Stop();
};

// Starts once.
void BSMagicShaderParticles::BSMagicShaderParticles_Stop()
{
    if (!bStopped) {
        bStopped = true;
        BSVisit_TraverseScenegraphAVObjects_lambda_6d1d8229(spParticlesRoot, &Tag());
    }
}
}   // namespace ns_BSMagicShaderParticles_Stop

// @f4 0x1401cca70  shared/misc/BSMagicShaderParticles.cpp:319
struct UnkObject {
    uint64_t spProtoSystem;
    void* spParticlesRoot;
};

void* BSMagicShaderParticles_QParticleRoot(UnkObject* self) {
    return self->spParticlesRoot;
}

// @f4 0x1401cca80  shared/misc/BSMagicShaderParticles.cpp:30
// src: reasoned — recognizes the object's three supported category values.
bool IsSupportedObjectCategory(const void *object) {
  switch (*(static_cast<const uint8_t *>(object) + 0x158)) {
  case 3:
  case 5:
  case 8:
    return true;
  default:
    return false;
  }
}

// @f4 0x1401ccab0  shared/misc/BSMagicShaderParticles.cpp:38
namespace ns_CreatePositionData {
struct BuiltGeometry;
struct LockRegistry;

// Vertex size and byte offsets of the vertex attributes, unpacked from the packed vertex description.
struct VertexDescInfo
{
    uint32_t VertexSize;
    uint32_t PositionOffset;
    uint32_t NormalOffset;
    uint32_t SkinDataOffset;
};

// Mapped view of the geometry's buffers.
struct TriShapeDataAccess
{
    void* pQuery;
    uint64_t pBuffer;
    uint64_t pVB;
    uint64_t pIB;
    uint32_t uiVBSize;
    char* pData;
    char* pIndices;
};

extern LockRegistry BSGraphics_gRenderer;

BuiltGeometry* BSPositionData_CreateFromVertexIndexData(char* vertices, char* indices, uint32_t vertexCount, uint32_t indexCount,
                             VertexDescInfo* offsets, bool skinned);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(LockRegistry* registry, TriShapeDataAccess* lock);

struct TriShape
{
    uint64_t uiVertexDesc;
    uint8_t reserved008[0x138];
    void* spSkinInstance;
    void* pRendererData;
    uint64_t vertexDesc;
    uint64_t reserved158;
    uint32_t TriangleCount;
    uint16_t VertexCount;

    TriShapeDataAccess* BSGraphics_Utility_GetTriShapeDataAccess(bool forRead);
    BuiltGeometry* CreatePositionData();
};

// Builds a geometry object from the shape's mapped vertex and index data, or returns null without renderer data.
BuiltGeometry* TriShape::CreatePositionData()
{
    uint32_t uinumverts = VertexCount;
    uint32_t uinumindices = TriangleCount * 3;
    if (pRendererData)
    {
        TriShapeDataAccess* pdata = BSGraphics_Utility_GetTriShapeDataAccess(true);
        char* pvdata = pdata->pData;
        char* indexData = pdata->pQuery ? pvdata + pdata->uiVBSize : pdata->pIndices;
        VertexDescInfo vertexDescInfo;
        vertexDescInfo.VertexSize = (uint32_t)((vertexDesc << 2) & 0x3C);
        vertexDescInfo.PositionOffset = (uint32_t)((vertexDesc >> 2) & 0x3C);
        vertexDescInfo.NormalOffset = (uint32_t)((vertexDesc >> 14) & 0x3C);
        bool hasSkinData = spSkinInstance != 0;
        if (hasSkinData)
        {
            vertexDescInfo.SkinDataOffset = (uint32_t)((vertexDesc >> 26) & 0x3C);
        }
        BuiltGeometry* ppd = BSPositionData_CreateFromVertexIndexData(pvdata, indexData, uinumverts, uinumindices, &vertexDescInfo, hasSkinData);
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, pdata);
        return ppd;
    }
    return 0;
}
}   // namespace ns_CreatePositionData

// @f4 0x1401ccbb0  shared/misc/BSMagicShaderParticles.cpp:79
namespace ns_SetupMSTarget {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;


struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;

// The cast queries through IsTriShape follow NiObject vtable order.
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual class NiTriBasedGeom* IsTriBasedGeom();
    virtual class BSTriShape* IsTriShape();
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

namespace BSStringPool { class Entry; }
class NiExtraData : public NiObject { public: BSFixedString m_kName; };

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString&) const;
    bool AddExtraData(NiExtraData*);
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool GetBit(unsigned int bit) const { return ((flags >> bit) & 1) != 0; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiTObjectArray
{
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize, m_usSize;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<class NiProperty> properties[2]; // Alpha and shader properties.
    NiPointer<class NiSkinInstance> skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char geometryType;
};

class BSTriShape : public BSGeometry {};

class BSPositionData : public NiExtraData
{
public:
    uint16_t* uiUnknown18; // meaning unknown
    uint16_t* uiUnknown20; // meaning unknown
    unsigned int uiUnknown28; // meaning unknown
    unsigned int uiUnknown2C; // meaning unknown
    unsigned int uiUnknown30; // meaning unknown
};

class NiPSysMeshEmitter
{
public:
    void AddGeometryEmitter(BSTriShape*);
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

extern BSFixedString MSParticleRootName; // MSParticleRootName
extern BSFixedString BSPositionData_TagS; // BSPositionData extra-data name
BSPositionData* CreatePositionData(BSTriShape*); // CreatePositionData

namespace
{
// src: PC_PDB_2019 0x1401ccbb0
void SetupMSTarget(NiAVObject* apObject, BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>& apEmitters,
                   bool (*apFilter)(NiAVObject*))
{
    if (apObject->m_uFlags.GetBit(10) || (apFilter && !apFilter(apObject)))
        return;

    if (apObject->IsTriShape())
    {
        switch (apObject->IsTriShape()->geometryType)
        {
        case 3:
        case 5:
        case 8:
            break;
        default:
            return;
        }

        BSPositionData* pposData = static_cast<BSPositionData*>(apObject->IsTriShape()->GetExtraData(BSPositionData_TagS));
        if (pposData)
            ++pposData->uiUnknown30;
        else
        {
            pposData = CreatePositionData(apObject->IsTriShape());
            if (!pposData)
                return;
            apObject->AddExtraData(pposData);
        }

        for (auto it = apEmitters.begin(), end = apEmitters.end(); it != end; ++it)
        {
            NiPSysMeshEmitter* pemitter = *it;
            pemitter->AddGeometryEmitter(apObject->IsTriShape());
        }
    }
    else if (apObject->IsNode() && apObject->m_kName.pData != MSParticleRootName.pData)
    {
        NiNode* node = static_cast<NiNode*>(apObject);
        for (unsigned int i = 0; i < node->m_kChildren.m_usSize; ++i)
        {
            NiAVObject* pchild = node->m_kChildren.m_pBase[i].m_pObject;
            if (pchild)
                SetupMSTarget(pchild, apEmitters, apFilter);
        }
    }
}
}
}   // namespace ns_SetupMSTarget

// @f4 0x1401ccd50  shared/misc/BSMagicShaderParticles.cpp:201
namespace ns_BSMagicShaderParticles_lambda_dd558914_operator_call {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The run-time type of a scene graph object: its name and its parent type.  src: PC_PDB_2019 NiRTTI
struct NiRTTI {
    const char* name;
    const NiRTTI* parent;
};

// NiPSysMeshEmitter::ms_RTTI and BSPSysInheritVelocityModifier::ms_RTTI (by the casts that follow them).
extern const NiRTTI NiPSysMeshEmitter_ms_RTTI;
extern const NiRTTI BSPSysInheritVelocityModifier_ms_RTTI;

// A reference-counted scene graph object.  src: PC_PDB_2019 NiObject
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    bool IsKindOf(const NiRTTI& rtti) const
    {
        const NiRTTI* type = GetRTTI();
        while (type) {
            if (type == &rtti) {
                return true;
            }
            type = type->parent;
        }
        return false;
    }

    uint32_t m_uiRefCount;
};

// A counted reference to a scene graph object.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSTriShape : public NiObject {
};

// An array of counted references.  src: PC_PDB_2019 NiTObjectArray
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    void RemoveAll()
    {
        for (uint16_t i = 0; i < m_usSize; ++i) {
            m_pBase[i] = nullptr;
        }
        m_usSize = 0;
        m_usESize = 0;
    }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiAVObject;
class NiParticleSystem;

// A particle system modifier.  src: PC_PDB_2019 NiPSysModifier
class NiPSysModifier : public NiObject {
public:
};

// The emitter that emits from meshes.  src: PC_PDB_2019 NiPSysMeshEmitter
class NiPSysMeshEmitter : public NiPSysModifier {
public:
    char unk10[0xa0 - 0x10];
    bool bGeomListChanged;
    float fSurfaceArea;
    bool bUseEmitterSizeAdjustments;
    NiTObjectArray<NiPointer<BSTriShape> > m_kGeomEmitterArray;
    char unkc8[0xe0 - 0xc8];
    uint32_t m_eInitVelocityType;
    uint32_t m_eEmissionType;
};

// The modifier that hands the emitter's velocity on.  src: f4decomp_symbols.json (SetEmitter)
class BSPSysInheritVelocityModifier : public NiPSysModifier {
public:
    void SetEmitter(NiAVObject* emitter);
};

// A node of a pointer list.  src: PC_PDB_2019 NiTListItem
template <class T>
struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// A list of counted references.  src: PC_PDB_2019 NiTPointerList
template <class T>
class NiTPointerList {
public:
    const T& GetNext(NiTListItem<T>*& pos) const
    {
        const T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    uint32_t m_uiCount;
};

// A particle system.  src: PC_PDB_2019 NiParticleSystem
class NiParticleSystem {
public:
    char unk00[0x170];
    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList;
};

// A scene graph object.  src: PC_PDB_2019 NiAVObject
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual void Unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
};

// The settings the visitor reads.
struct BSMagicShaderParticles {
    char unk00[0x13];
    bool bUseSizeAdjustments;
};

// A BSTArray of mesh emitters on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(NiPSysMeshEmitter* item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(NiPSysMeshEmitter*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            NiPSysMeshEmitter** slot = static_cast<NiPSysMeshEmitter**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// The visitor of BSMagicShaderParticles that points the particle systems of a model at an emitter: mesh emitters
// emit from the given meshes and are collected, velocity modifiers inherit the emitter's velocity.
// src: PC_PDB_2019 0x1401ccd50
class Unknown_Visitor {
public:
    uint32_t BSMagicShaderParticles_lambda_dd558914_operator_call(NiAVObject* apObj);

    BSMagicShaderParticles* __this;
    Unknown_Array* emitters;
    NiAVObject* arNode;
};

uint32_t Unknown_Visitor::BSMagicShaderParticles_lambda_dd558914_operator_call(NiAVObject* apObj)
{
    NiParticleSystem* system = apObj->IsParticleSystem();
    if (system) {
        NiTListItem<NiPointer<NiPSysModifier> >* pos = system->m_kModifierList.m_pkHead;
        while (pos) {
            NiPSysModifier* modifier = system->m_kModifierList.GetNext(pos);
            if (modifier) {
                if (modifier->IsKindOf(NiPSysMeshEmitter_ms_RTTI)) {
                    NiPSysMeshEmitter* meshEmitter = static_cast<NiPSysMeshEmitter*>(modifier);
                    meshEmitter->m_kGeomEmitterArray.RemoveAll();
                    meshEmitter->bGeomListChanged = true;
                    meshEmitter->m_eEmissionType = NiPSysMeshEmitter_MeshEmissionType::NI_EMIT_FROM_FACE_SURFACE;
                    meshEmitter->bUseEmitterSizeAdjustments = __this->bUseSizeAdjustments;
                    emitters->Add(meshEmitter);
                } else if (modifier->IsKindOf(BSPSysInheritVelocityModifier_ms_RTTI)) {
                    static_cast<BSPSysInheritVelocityModifier*>(modifier)->SetEmitter(arNode);
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSMagicShaderParticles_lambda_dd558914_operator_call

// @f4 0x1401ccf30  shared/misc/BSMagicShaderParticles.cpp:245
namespace ns_BSMagicShaderParticles_lambda_4d73cf71_operator_call {
// src: modding community (engine RTTI and particle emitter types)
struct NiRTTI {
    const char* name;
    const NiRTTI* baseType;

    static bool IsKindOf(const NiRTTI* type, const NiRTTI* expected)
    {
        for (; type; type = type->baseType) {
            if (type == expected)
                return true;
        }
        return false;
    }
};

struct NiParticleSystem;
struct NiPSysModifier;
struct NiAVObject;
struct NiObjectNET;

// src: reasoned name (a named attachment shared by mesh users)
struct MeshAttachment {
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t useCount;
};

struct BSFixedString;
extern const BSFixedString BSPositionData_TagS;
extern const NiRTTI NiPSysMeshEmitter_ms_RTTI;
MeshAttachment* NiObjectNET_GetExtraData(NiObjectNET* object, const BSFixedString& name);
void NiObjectNET_RemoveExtraData(NiAVObject* object, const BSFixedString& name);

// src: modding community (vtable slots)
struct NiObject {
    virtual void Reserved00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual NiObjectNET* AsObjectNET();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
};

struct NiAVObject : NiObject {
};

struct NiPSysModifier : NiObject {
};

// src: reasoned name (linked list of particle system modifiers)
struct ParticleModifierEntry {
    ParticleModifierEntry* next;
    ParticleModifierEntry* previous;
    NiPSysModifier* modifier;

    static NiPSysModifier* const& Next(ParticleModifierEntry*& position)
    {
        NiPSysModifier* const& modifier = position->modifier;
        position = position->next;
        return modifier;
    }
};

struct NiParticleSystem : NiObject {
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    ParticleModifierEntry* modifiers;
};

// src: reasoned name (bounded array of emitter meshes)
struct EmitterMeshes {
    void* allocatorVtable;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;

    NiAVObject* At(uint32_t index) const
    {
        return index < size ? data[index] : nullptr;
    }
};

struct NiPSysMeshEmitter : NiPSysModifier {
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    EmitterMeshes meshes;
};

// src: reasoned name (release mesh attachments used by particle emitters)
int ReleaseParticleMeshAttachments(void*, NiObject* apObj)
{
    NiParticleSystem* system = apObj->IsParticleSystem();
    if (system) {
        ParticleModifierEntry* position = system->modifiers;
        while (position) {
            NiPSysModifier* modifier = ParticleModifierEntry::Next(position);
            if (!modifier)
                continue;

            const NiRTTI* type = modifier->GetRTTI();
            if (NiRTTI::IsKindOf(type, &NiPSysMeshEmitter_ms_RTTI)) {
                NiPSysMeshEmitter* emitter = static_cast<NiPSysMeshEmitter*>(modifier);
                const uint32_t count = emitter->meshes.size;
                for (uint32_t index = 0; index < count; ++index) {
                    NiAVObject* mesh = emitter->meshes.At(index);
                    MeshAttachment* attachment = NiObjectNET_GetExtraData(mesh->AsObjectNET(), BSPositionData_TagS);
                    if (attachment) {
                        if (attachment->useCount == 1)
                            NiObjectNET_RemoveExtraData(mesh, BSPositionData_TagS);
                        else
                            --attachment->useCount;
                    }
                }
            }
        }
        return BSVisit::Stop;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSMagicShaderParticles_lambda_4d73cf71_operator_call

// @f4 0x1401cd0b0  shared/misc/BSMagicShaderParticles.cpp:308
namespace ns_BSMagicShaderParticles_lambda_6d1d8229_operator_call {
struct Obj;

struct Vtbl {
    void* unk00[18];
    void* (__fastcall* IsParticleSystem)(Obj* self);
};

struct Obj {
    Vtbl* vtable;
    uint8_t unk08[0x18C];
    uint32_t unk194;
};

extern "C" void* BSMagicShaderParticles_lambda_6d1d8229_operator_call(Obj* self, Obj* apObj)
{
    void* p = apObj->vtable->IsParticleSystem(apObj);
    if (p != nullptr) {
        Obj* q = static_cast<Obj*>(apObj->vtable->IsParticleSystem(apObj));
        q->unk194 = 0;
    }
    return nullptr;
}
}   // namespace ns_BSMagicShaderParticles_lambda_6d1d8229_operator_call

// @f4 0x1401cd0f0  shared/misc/BSMagicShaderParticles.cpp:314
namespace ns_BSMagicShaderParticles_lambda_6d1d8229_helper_func_cdecl {
struct Vtbl {
    uint8_t unk00[0x90];
    void* (__fastcall* fn90)(void* self);
};

struct NiAVObject {
    Vtbl* vtable;
};

extern "C" void* BSMagicShaderParticles_lambda_6d1d8229_helper_func_cdecl(NiAVObject* apObj)
{
    void* p = apObj->vtable->fn90(apObj);
    if (p != nullptr) {
        void* q = apObj->vtable->fn90(apObj);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 0x194) = 0;
    }
    return nullptr;
}
}   // namespace ns_BSMagicShaderParticles_lambda_6d1d8229_helper_func_cdecl

// @f4 0x1401cd150  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSMagicShaderParticles_lambda_4c62fc73_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSMagicShaderParticles_lambda_4c62fc73_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSMagicShaderParticles_lambda_4c62fc73_operator_call

// @f4 0x1401cd1d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSMagicShaderParticles_lambda_58675fe6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BSMagicShaderParticles_lambda_58675fe6_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BSMagicShaderParticles_lambda_58675fe6_operator_call

// @f4 0x1401cd260  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMagicShaderParticles_lambda_4b51aa59_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSMagicShaderParticles_lambda_4b51aa59_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSMagicShaderParticles_lambda_4b51aa59_operator_call

// @f4 0x1401cd2b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMagicShaderParticles_lambda_4b51aa59_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSMagicShaderParticles_lambda_4b51aa59_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSMagicShaderParticles_lambda_4b51aa59_helper_func_cdecl

// @f4 0x1401cd330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMagicShaderParticles_lambda_d5971bbc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSMagicShaderParticles_lambda_d5971bbc_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSMagicShaderParticles_lambda_d5971bbc_operator_call

// @f4 0x1401cd350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMagicShaderParticles_lambda_d5971bbc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSMagicShaderParticles_lambda_d5971bbc_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSMagicShaderParticles_lambda_d5971bbc_helper_func_cdecl

// @f4 0x1401cd380  gamebryo/corelibs/nimain/NiObjectNET.h:127
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* BSMagicShaderParticles_lambda_13df97d2_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}

// @f4 0x1401cd3e0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BSMagicShaderParticles_lambda_13df97d2_helper_func_cdecl {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* BSMagicShaderParticles_lambda_13df97d2_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSMagicShaderParticles_lambda_13df97d2_helper_func_cdecl

// @f4 0x1401cd450  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData {
struct NiExtraData {
    void* field_00;
    unsigned int m_uiRefCount;
};

struct RefPointer {
    RefPointer(NiExtraData* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    NiExtraData* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(RefArray* array, NiExtraData* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[iindex]) RefPointer(aP0);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData

// @f4 0x1401cd600  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_13df97d2 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_13df97d2(SubMap* sub, void* a2, void* a3);

extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct NiObjectNET {
    uint64_t unk00[4];
    SubMap* pExtra;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: PC_PDB_2019 0x1401cd600
void NiObjectNET::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!pExtra) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&pExtra, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_13df97d2(pExtra, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_13df97d2

// @f4 0x1401cd760  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_4d73cf71 {
struct TraversalVisitor;

int BSMagicShaderParticles_lambda_4d73cf71_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_4d73cf71(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = BSMagicShaderParticles_lambda_4d73cf71_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_4d73cf71(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_4d73cf71

// @f4 0x1401cd830  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6d1d8229 {
class NiNode;
struct VisitContext;

// Attached record whose counter this pass resets.
struct ObjectExtra
{
    uint8_t headerData[0x194];
    int counter;  // 0x194
};

// Scene graph object. Only the queries this function uses are named; the slot numbers come from the calls.
class NiAVObject
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual NiNode* IsNode();  // slot 4
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual ObjectExtra* IsParticleSystem();  // slot 18
};

// The node's child list (NiTObjectArray<NiAVObject>, public modding-community layout).
struct NiAVObjectArray
{
    void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t firstFree;
};

class NiNode : public NiAVObject
{
public:
    uint8_t avObjectData[0x118];
    NiAVObjectArray children;  // 0x120
};

// Resets the counter on every object under object; stops once a call returns 1.
int BSVisit_TraverseScenegraphAVObjects_lambda_6d1d8229(NiAVObject* apAVObject, VisitContext* visitor)
{
    int econtrol = 0;
    if (apAVObject)
    {
        if (apAVObject->IsParticleSystem())
            apAVObject->IsParticleSystem()->counter = 0;

        NiNode* pnode = apAVObject->IsNode();
        if (pnode)
        {
            unsigned int icount = pnode->children.firstFree;
            for (unsigned int i = 0; i < icount; ++i)
            {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children.entries[i];
                econtrol = BSVisit_TraverseScenegraphAVObjects_lambda_6d1d8229(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6d1d8229

// @f4 0x1401cd900  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_dd558914 {
struct TraversalVisitor;

int BSMagicShaderParticles_lambda_dd558914_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_dd558914(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        result = BSMagicShaderParticles_lambda_dd558914_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* pnode = apAVObject->GetChildren();
            if (pnode) {
                unsigned int icount = pnode->childCount;
                for (; i < icount && result != 1; ++i) {
                    TraversalNode* child = static_cast<TraversalNode*>(pnode->children[i]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_dd558914(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_dd558914

// @f4 0x1401cd9d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_ctor

// @f4 0x1401cd9f0  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_ctor {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_ctor(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_ctor

// @f4 0x1401cdab0  gamebryo/corelibs/nimain/NiExtraData.h:111
namespace ns_NiExtraDataContainer_ctor {
void BSTArrayHeapAllocator_ctor(void* self) throw();
void BSTArrayBase_ctor(void* self) throw();

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
// BSSpinLock constructed out of line (BSReadWriteLock_ctor).
struct BSSpinLock_BSReadWriteLock_ctor : BSSpinLock
{
    BSSpinLock_BSReadWriteLock_ctor() throw();
};


class NiExtraDataContainer
{
public:
    NiExtraDataContainer* NiExtraDataContainer_ctor(uint32_t count);

    BSTArrayHeapAllocator allocator;      // 0x00
    BSTArrayBase base;                    // 0x10
    char pad14[4];
    BSSpinLock_BSReadWriteLock_ctor Lock;        // 0x18
};

NiExtraDataContainer* NiExtraDataContainer::NiExtraDataContainer_ctor(uint32_t auiCount)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, auiCount, 8);
    Lock.BSSpinLock_BSReadWriteLock_ctor::BSSpinLock_BSReadWriteLock_ctor();
    return this;
}
}   // namespace ns_NiExtraDataContainer_ctor

// @f4 0x1401cdb20  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_dtor {
struct NiPSysMeshEmitter;  // NiPSysMeshEmitter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>
struct NiPSysMeshEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPSysMeshEmitterPtrArray::BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_dtor

// @f4 0x1401cdb60  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor {
struct NiPointer_NiExtraData { RefBase* m_pObject; };

struct BSTArray_NiPointer_NiExtraData {
    NiPointer_NiExtraData* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void BSTArray_NiPointer_NiExtraData::BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor() {
    NiPointer_NiExtraData* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        iSize = 0;
    }
    BSTArrayBase_dtor(&iSize);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor

// @f4 0x1401cdc10  gamebryo/corelibs/nimain/NiExtraData.h:114
namespace ns_NiExtraDataContainer_dtor {
extern "C" void BSReadWriteLock_LockForWrite(void* self);
extern "C" void BSReadWriteLock_UnlockWrite(void* self);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(void* self);

struct NiExtraDataContainer {
    uint8_t unk00[0x18];
    uint8_t lock[0x10];
};

extern "C" void NiExtraDataContainer_dtor(NiExtraDataContainer* self)
{
    uint8_t* lock = self->unk00 + 0x18;
    BSReadWriteLock_LockForWrite(lock);
    if (lock != nullptr) {
        BSReadWriteLock_UnlockWrite(lock);
    }
    BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_NiExtraDataContainer_dtor

// @f4 0x1401cdc90
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_NiExtraData_scalar_deleting_dtor {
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
    long m_uiRefCount;
};
#endif

NiRefObject** NiPointer_NiExtraData_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->m_uiRefCount) == 0) {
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
}   // namespace ns_NiPointer_NiExtraData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1401cdd90  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = item;
        }
    }
    return iindex;
}

// @f4 0x1401cddf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_AddUninitialized {
struct NiPSysMeshEmitter;  // NiPSysMeshEmitter

// BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>
struct NiPSysMeshEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPSysMeshEmitterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPSysMeshEmitter*));
}
}   // namespace ns_BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1401cde30  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerNiExtraData;  // NiPointer<NiExtraData>

// BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>
struct NiPointerNiExtraDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiExtraDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiExtraData>) */);
}
}   // namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1401cdea0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_Clear {
struct NiPSysMeshEmitter;  // NiPSysMeshEmitter

// BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>
struct NiPSysMeshEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPSysMeshEmitterPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPSysMeshEmitter_BSTArrayHeapAllocator_Clear

// @f4 0x1401cded0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Clear {
struct NiPointer_NiExtraData {
    RefBase* m_pObject;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct BSTArray_NiPointer_NiExtraData {
    NiPointer_NiExtraData* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void BSTArray_NiPointer_NiExtraData::BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    NiPointer_NiExtraData* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        iSize = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Clear

// @f4 0x1401cdf80  bscore/BSTArray.inl:1452
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	RefCounted** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}

// @f4 0x1401ce0a0  bscore/BSTArray.inl:1486
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}

// @f4 0x1401ce150  gamebryo/corelibs/nimain/NiTArray.inl:362
// Reference-counted base object; slot 1 of its vtable is the self-delete entry.
struct UnkRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long m_uiRefCount;      // 0x08

    bool DecRefCount() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        return count == 0;
    }
};

// Pointer array with a 16-bit element count.
struct UnkPointerArray {
    uint64_t unk00;         // 0x00
    UnkRefObject** m_pBase;    // 0x08
    uint16_t m_usMaxSize;      // 0x10
    uint16_t m_usSize;          // 0x12
    uint16_t m_usESize;        // 0x14
};

// NiTArray_RemoveAll_BSTriShape: releases every element, then marks the array empty.
void NiTArray_RemoveAll_BSTriShape(UnkPointerArray* self) {
    for (uint16_t i = 0; i < self->m_usSize; ++i) {
        UnkRefObject* item = self->m_pBase[i];
        if (item) {
            self->m_pBase[i] = 0;
            if (item->DecRefCount())
                item->DeleteThis();
        }
    }
    self->m_usSize = 0;
    self->m_usESize = 0;
}

// @f4 0x1401ce1b0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.inl:26
namespace ns_NiPSysMeshEmitter_RemoveAllGeometryEmitters {
// src: PDB 1.10.155 (NiPSysMeshEmitter::RemoveAllGeometryEmitters)

// An object of the engine's reference-counted hierarchy: vtable at +0, count at +8.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount();
    long m_uiRefCount;
};

inline void NiRefObject::DecRefCount()
{
    long lOldCount = _InterlockedDecrement(&m_uiRefCount);
    if (lOldCount == 0)
        DeleteThis();
}

// The engine's fixed-size pointer array: block at +0, then 16-bit capacity, size and grow-by.
struct GeometryEmitterArray {
    NiRefObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usGrowBy;

    uint16_t GetSize() const { return m_usSize; }
    NiRefObject* GetAt(uint16_t usIndex) const { return m_pBase[usIndex]; }
    void SetAt(uint16_t usIndex, NiRefObject* pkValue) { m_pBase[usIndex] = pkValue; }
    void SetSize(uint16_t usSize) { m_usSize = usSize; }
    void SetGrowBy(uint16_t usGrowBy) { m_usGrowBy = usGrowBy; }
};

class NiPSysMeshEmitter {
public:
    void RemoveAllGeometryEmitters();

private:
    uint8_t m_unk000[0xa0];
    bool bGeomListChanged;                              // +0xa0
    uint8_t m_unk0a1[0xb8 - 0xa1];
    GeometryEmitterArray m_kGeometryEmitters;   // +0xb8
};

void NiPSysMeshEmitter::RemoveAllGeometryEmitters()
{
    for (uint16_t i = 0; i < m_kGeometryEmitters.GetSize(); i++)
    {
        NiRefObject* pkEmitter = m_kGeometryEmitters.GetAt(i);
        if (pkEmitter)
        {
            m_kGeometryEmitters.SetAt(i, 0);
            pkEmitter->DecRefCount();
        }
    }

    m_kGeometryEmitters.SetSize(0);
    m_kGeometryEmitters.SetGrowBy(0);
    bGeomListChanged = true;
}
}   // namespace ns_NiPSysMeshEmitter_RemoveAllGeometryEmitters

// @f4 0x1429af9b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSMagicShaderParticles[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSMagicShaderParticles()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSMagicShaderParticles, 0);
}

// @f4 0x1429af9c0  shared/misc/BSMagicShaderParticles.cpp:26
namespace ns_init_MSParticleRootName {
struct BSFixedString;
extern BSFixedString MSParticleRootName;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_MSParticleRootName();
int atexit_atonexit(void (*function)());

// Builds the global "Magic Shader Particles" string and schedules its release.  src: STRING "Magic Shader Particles"
int init_MSParticleRootName()
{
    BSFixedString_ctor_char(&MSParticleRootName, "Magic Shader Particles");
    return atexit_atonexit(atexit_MSParticleRootName);
}
}   // namespace ns_init_MSParticleRootName

// @f4 0x142b59be0
namespace ns_atexit_MSParticleRootName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MSParticleRootName;
void BSFixedString_dtor(void *object);

void atexit_MSParticleRootName() { BSFixedString_dtor(&MSParticleRootName); }
}   // namespace ns_atexit_MSParticleRootName
