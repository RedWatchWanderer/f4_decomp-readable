// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include <new>

// @f4 0x1403cf160
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_NiNode_ForEachChild_lambda_0693e0c7 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;
class NiAlphaProperty;
class NiCollisionObject;
class NiCullingProcess;
class NiObject;
class NiTimeController;
class NiExtraDataContainer;
class NiUpdateData;
class PerformOpFunc;
class NiAVObject;
class NiCamera;
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class BSShaderProperty {
  public:
    char propertyData[0x30];
    uint64_t ulFlags;
};
class NiObject : public NiRefObject {
  public:
    virtual NiRTTI const *GetRTTI() const;
    virtual NiNode const *IsNode() const;
    virtual NiNode *IsNode();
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
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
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
    BSFixedString m_kName;
    NiTimeController *m_spControllers;
    NiExtraDataContainer *pExtra;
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
    virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid);
    virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData *apData);
    virtual void UpdateTransformAndBounds(NiUpdateData &arData);
    virtual void UpdateTransforms(NiUpdateData &arData);
    virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    NiNode *m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject *m_spCollisionObject;
    uint64_t m_uFlags, uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};
class BSGeometry : public NiAVObject {
  public:
    NiBound kModelBound;
    BSShaderProperty *spProperties[2];
};
struct ChildArray {
    virtual ~ChildArray();
    NiAVObject **m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
  public:
    virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
    ChildArray m_kChildren;
    unsigned DirtyState;
    float fMeshLODFadeAmount;
};
class BSFadeNode : public NiNode {
  public:
    char fadeData[0x80];
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0x10, true); }
    static void operator delete(void *memory, size_t) { MemoryManager::Instance().Deallocate(memory, true); }
    BSFadeNode();
};
class BSLeafAnimNode : public BSFadeNode {
  public:
    float fSqrDistanceToCamera;
    float fLeafAmplitudeRefr;
    float fLeafFrequency;
    float fRunningTime, fPreviousTimer;
    char tail[12];
    BSLeafAnimNode();
};
class NiExtraData : public NiRefObject {};
class LeafAnimationData : public NiExtraData {
  public:
    char animationData[0x90];
    float amplitude;
    float frequency;
};
class NiUpdateData {
  public:
    float fTime;
    NiCamera *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class BSPortalGraph;
class TESWorldSpace;
struct LOADED_CELL_DATA {
    char pad[0xc0];
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> PreCombinedA;
    char pad2[0x1b8 - 0xc0 - 0x18];
    BSPortalGraph *spPortalGraph;
};
struct TESObjectCELL {
    char pad[0x14];
    unsigned iFormID;
    char pad18[0x28];
    unsigned short sCellFlags;
    char pad42[0x86];
    TESWorldSpace *pWorldSpace;
    LOADED_CELL_DATA *pLoadedData;
};

extern NiExtraData *NiObjectNET_GetExtraData(const NiObjectNET *self, const BSFixedString &key);
extern int BSsprintf_char_u_int64_char(char *dest, unsigned long long size, const char *format, ...);
extern void NiObjectNET_SetName_NiObjectNET_2(NiObjectNET *self, BSFixedString &&name);
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &data);
// The LOD multiplier is passed as a 32-bit enum with value 6.
extern void BSFadeNode_SetLODMultType(BSFadeNode *self, int multType);
extern void ConfigureFadeNodeRange_BSFadeNode_float_bool(BSFadeNode &node, float width, bool maxRange);
extern BSPortalGraph *TESWorldSpace_GetPortalGraph(TESWorldSpace *self);
extern void BSPortalGraph_AttachAlwaysRenderChild(BSPortalGraph *self, NiAVObject *child);
// Add receives the address of a one-pointer argument and releases it on return.
// Expose the pointer by reference because the caller takes the reference before storing the copy.
extern unsigned BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> *self,
                              BSFadeNode *const &value);

extern BSFixedString BSPackedCombinedGeomDataExtra_TagS;
extern const float real_45000000;
extern unsigned uGridsToLoad_uValue_str;
extern const char string_179[sizeof("%08X_%08X_OC_%u")];

namespace BSContainer {
enum ForEachResult : int { kStop, kContinue };
}
struct CreateFadeNode {
    TESObjectCELL **ppCell;
    unsigned *pUnique;
    unsigned *pCounter;
    NiAVObject **ppSource;
    NiNode **ppParent;
    BSContainer::ForEachResult operator()(NiAVObject *child) const;
};

static bool IsFlagSet(const NiAVObject *o) { return (o->m_uFlags >> 12) & 1; }

__forceinline BSContainer::ForEachResult CreateFadeNode::operator()(NiAVObject *child) const {
    BSGeometry *geometry = child->IsGeometry();
    BSShaderProperty *shader = geometry ? geometry->spProperties[1] : 0;
    NiPointer<BSFadeNode> pFade;
    if (shader && (shader->ulFlags & 0x2000000000000000ULL) > 0) {
        pFade = new BSLeafAnimNode();
        float range[2] = {0.0f, 0.0f};
        const LeafAnimationData *ed =
            static_cast<const LeafAnimationData *>(NiObjectNET_GetExtraData(geometry, BSPackedCombinedGeomDataExtra_TagS));
        if (ed) {
            range[0] = ed->amplitude;
            range[1] = ed->frequency;
        }
        BSLeafAnimNode *leaf = static_cast<BSLeafAnimNode *>(&*pFade);
        leaf->fLeafAmplitudeRefr = range[0];
        leaf->fLeafFrequency = range[1];
    } else {
        pFade = new BSFadeNode();
    }
    char name[0x104];
    unsigned counter = (*pCounter)++;
    BSsprintf_char_u_int64_char(name, sizeof(name), string_179, (*ppCell)->iFormID & 0xffffff, *pUnique, counter);
    NiObjectNET_SetName_NiObjectNET_2(pFade, BSFixedString(name));
    pFade->AttachChild(child, true);
    if (IsFlagSet(*ppSource))
        pFade->m_uFlags |= 0x1000;
    else
        pFade->m_uFlags &= ~0x1000ULL;
    NiUpdateData kUpdate;
    NiAVObject_Update(pFade, kUpdate);
    if (!(real_45000000 >= pFade->m_kWorldBound.m_fRadius))
        BSFadeNode_SetLODMultType(pFade, 6);
    ConfigureFadeNodeRange_BSFadeNode_float_bool(*pFade, (float)uGridsToLoad_uValue_str, false);
    if (*ppParent) {
        (*ppParent)->AttachChild(pFade, true);
    } else {
        TESObjectCELL *cell = *ppCell;
        BSPortalGraph *graph;
        if (cell->pLoadedData && cell->pLoadedData->spPortalGraph)
            graph = cell->pLoadedData->spPortalGraph;
        else if (!(cell->sCellFlags & 1) && cell->pWorldSpace)
            graph = TESWorldSpace_GetPortalGraph(cell->pWorldSpace);
        else
            graph = 0;
        BSPortalGraph_AttachAlwaysRenderChild(graph, pFade);
    }
    // Transfer one reference to Add. The local still owns its original reference.
    pFade->IncRefCount();
    TESObjectCELL *cell = *ppCell;
    BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode(&cell->pLoadedData->PreCombinedA, pFade);
    return BSContainer::kContinue;
}
// NiNode::ForEachChild returns the visitor result. The capture type represents the inlined child operation.
BSContainer::ForEachResult NiNode_ForEachChild_lambda_0693e0c7(const NiNode *self, const CreateFadeNode &aFunctor) {
    unsigned i = 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (result && i < self->m_kChildren.m_usSize) {
        NiAVObject *child = self->m_kChildren.m_pBase[i];
        if (child) {
            result = aFunctor(child);
        }
        ++i;
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_0693e0c7
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
