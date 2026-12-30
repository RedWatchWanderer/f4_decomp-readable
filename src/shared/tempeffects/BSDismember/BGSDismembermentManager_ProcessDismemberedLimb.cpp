#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "NiPoint4.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"

class BSFixedString {
public:
    const char* data;
    bool operator!=(const BSFixedString& rhs) const { return data != rhs.data; }
};

extern BSFixedString FixedStrings_strLimbNodeName;
extern BSFixedString FixedStrings_strWeapon;
extern float real_3f800000;
extern float fCombatDismemberedHomeRunHeadLift_uValue_str;
extern float fCombatDismemberedHomeRunHeadVelocity_uValue_str;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

namespace BGSBodyPartDefs {
    enum LIMB_ENUM {
        kLimb_Torso = 0
    };
}

enum COL_LAYER {
    kColLayer_Unidentified = 0
};

namespace hknpMotionPropertiesId {
    enum Preset {
        kPreset_Dynamic = 1
    };
}

class NiNode;
class NiAVObject;
class bhkWorld;
class TESObjectREFR;
class Actor;

struct bhkIAddToWorld;

class NiMatrix3 {
public:
    NiPoint4 entry[3];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform() : scale(real_3f800000) {}
    void InvertNonUniform(NiTransform& out) const;
    NiTransform operator*(const NiTransform& rhs) const;
};
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    float pad;

    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
    NiPoint3A operator*(float s) const {
        NiPoint3A res;
        __m128 v = _mm_load_ps(&x);
        __m128 sv = _mm_set1_ps(s);
        _mm_store_ps(&res.x, _mm_mul_ps(v, sv));
        return res;
    }
};

class NiObject : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void VFunc_03();
    virtual NiNode* IsNode();

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0) {
            DeleteThis();
        }
    }
};

class NiObjectNET : public NiObject {
public:
    BSFixedString name;
    uint8_t pad_18[0x10];
};

extern void NiObjectNET_SetName(NiObjectNET*, const BSFixedString&);

class NiAVObject : public NiObjectNET {
public:
    NiNode* parent;
    NiTransform localTransform;
    NiTransform worldTransform;
    uint8_t pad_b0[0x50];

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
    virtual void SetAppCulled(bool);
    void Update(class NiUpdateData&);
};

class NiCollisionObject;
class NiNode : public NiAVObject {
public:
    NiCollisionObject* childrenData;
    uint8_t pad_108[0x2c];
    uint16_t childrenSize;
    uint8_t pad_136[0xa];

    NiNode(unsigned int);

    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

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
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt();
    virtual void VFunc_60();
    virtual void DetachChild(NiAVObject*);
};

template <unsigned int IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& rhs) {
        this->value = rhs.value;
    }
};

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
    bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
    unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
    unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.value)
        {
            const unsigned int uiEntryIndex = arHandle.value & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.value & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (static_cast<unsigned long>(arspSmartPointerOut->m_uiRefCount) >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& reference)
    {
        const unsigned int bits = handle.value;
        if (bits) {
            const unsigned int index = bits & 0x1fffff;
            const unsigned int generation = bits & 0x3e00000;
            const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            reference = static_cast<T*>(static_cast<BSHandleRefObject*>(entry.spPointer));
            if (!(entry.iHandleEntryBits & (1u << 26)) || (entry.iHandleEntryBits & 0x3e00000) != generation ||
                (static_cast<unsigned long>(reference.operator->()->m_uiRefCount) >> 11) != index) {
                handle.value = 0;
                reference = 0;
            }
        } else {
            reference = 0;
        }
        return reference.operator->() != 0;
    }
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct LOADED_REF_DATA {
    uint8_t pad_00[0x20];
    union {
        struct {
            bool bHasCollision : 1;
            bool bHasAddon : 1;
        };
        uint16_t iFlags;
    };
};

struct BipedAnimData {
    uint8_t pad_00[0xe78];
    uint8_t flag_e78;
};


extern BGSEquipIndex BGSEquipIndex_DEFAULT;


class AIProcess {
public:
    uint8_t pad_00[0xdf];
    uint8_t processLevel;

    void DeferHideDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM, NiNode*, NiNode*, bool);
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void VFunc_05();
    virtual void VFunc_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t);
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void VFunc_50();
    virtual void VFunc_51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void VFunc_74();
    virtual void VFunc_75();
    virtual void VFunc_76();
    virtual void VFunc_77();
    virtual void VFunc_78();
    virtual void VFunc_79();
    virtual void VFunc_80();
    virtual void VFunc_81();
    virtual void VFunc_82();
    virtual void VFunc_83();
    virtual void VFunc_84();
    virtual void VFunc_85();
    virtual void VFunc_86();
    virtual void VFunc_87();
    virtual void VFunc_88();
    virtual void VFunc_89();
    virtual void VFunc_90();
    virtual void VFunc_91();
    virtual void VFunc_92();
    virtual void VFunc_93();
    virtual void VFunc_94();
    virtual void VFunc_95();
    virtual void VFunc_96();
    virtual void VFunc_97();
    virtual void VFunc_98();
    virtual void VFunc_99();
    virtual void VFunc_100();
    virtual void VFunc_101();
    virtual void VFunc_102();
    virtual void VFunc_103();
    virtual void VFunc_104();
    virtual void VFunc_105();
    virtual void VFunc_106();
    virtual void VFunc_107();
    virtual void VFunc_108();
    virtual void VFunc_109();
    virtual void VFunc_110();
    virtual void VFunc_111();
    virtual void VFunc_112();
    virtual void VFunc_113();
    virtual void VFunc_114();
    virtual void VFunc_115();
    virtual void VFunc_116();
    virtual void VFunc_117();
    virtual void VFunc_118();
    virtual void VFunc_119();
    virtual void VFunc_120();
    virtual void VFunc_121();
    virtual void VFunc_122();
    virtual void VFunc_123();
    virtual void VFunc_124();
    virtual void VFunc_125();
    virtual void VFunc_126();
    virtual void VFunc_127();
    virtual void VFunc_128();
    virtual void VFunc_129();
    virtual void VFunc_130();
    virtual void VFunc_131();
    virtual void VFunc_132();
    virtual void VFunc_133();
    virtual void VFunc_134();
    virtual void VFunc_135();
    virtual void VFunc_136();
    virtual void VFunc_137();
    virtual void VFunc_138();
    virtual void VFunc_139();
    virtual void VFunc_140();
    virtual void VFunc_141();
    virtual void VFunc_142();
    virtual void VFunc_143();
    virtual void VFunc_144();
    virtual void VFunc_145();
    virtual void VFunc_146();
    virtual void VFunc_147();
    virtual void VFunc_148();
    virtual void VFunc_149();
    virtual void VFunc_150();
    virtual void VFunc_151();
    virtual void VFunc_152();
    virtual void VFunc_153();
    virtual void VFunc_154();
    virtual void VFunc_155();
    virtual void VFunc_156();
    virtual void VFunc_157();
    virtual void VFunc_158();
    virtual void VFunc_159();
    virtual void VFunc_160();
    virtual void VFunc_161();
    virtual BipedAnimData** VFunc_162();

    uint8_t pad_08[0x12];
    uint8_t formType;
    uint8_t pad_1b[0x5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t pad_30[0x18];
    uint8_t animGraphHolder[112];
    TESObjectCELL* parentCell;
    uint8_t pad_c0[0x30];
    LOADED_REF_DATA* loadedData;
    uint8_t pad_f8[0x12];
    uint8_t stateFlag;
    uint8_t pad_10b[0x5];

    virtual NiAVObject* Get3D() const;
    static bool HasAddonFlags(NiNode*);
    bool HasCollision() const { return loadedData ? loadedData->bHasCollision : false; }
    bool HasAddon() const { return loadedData ? loadedData->bHasAddon : false; }
};

class Actor : public TESObjectREFR {
public:
    uint8_t pad_110[0x1f0];
    AIProcess* currentProcess;
    uint8_t pad_308[0x7c];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > attackerHandle;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetKillerHandle() const {
        return attackerHandle;
    }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    bool GetWeaponMovement(BGSEquipIndex, NiPoint3&);
    BSSoundHandle PlaySoundByEditorName(const char*, bool, unsigned int, bool);
    void HideDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM, NiNode*, NiNode*, bool);
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject*, const BSFixedString&, bool, bool);
};

class BipedAnim {
public:
    static void RunBiped3DDetach(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiAVObject*, bool);
};

class TaskQueueInterface {
public:
    void QueueBiped3DDetach(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiAVObject* __restrict, bool);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct DISMEMBERMENT_CREATION_DATA {
    uint8_t pad_00[0x40];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > targetHandle;
    uint8_t pad_44[0x4];
    NiAVObject* headOrRootNode;
    NiNode* limbSourceNode;
    uint8_t pad_58[0x34];
    BGSBodyPartDefs::LIMB_ENUM limbEnum;
    uint32_t dismemberType;
    uint8_t pad_94[0x4];
    bool skipVelocity;
    uint8_t pad_99[0x2];
    bool isDeferred;
    uint8_t pad_9c[0x1];
    bool flag9d;
};

class BGSDismembermentManager {
public:
    void SpawnGoreEffects(const DISMEMBERMENT_CREATION_DATA&, NiPointer<NiNode>&, NiPointer<NiNode>&);
    void AddDismembermentVelocityToLimb(const Actor&, NiAVObject&);
    void ProcessDismemberedLimb(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& aspLimb, NiPointer<NiNode>& aspPrevLimb);
};

namespace {
    bool RemoveCollisionFromChildren(const bhkWorld*, NiNode&, BGSBodyPartDefs::LIMB_ENUM);
}

namespace bhkUtilFunctions {
    void MoveCollisionToNewObject(NiAVObject*, NiAVObject*);
    bool CreateUniquePhysicsSystem(NiAVObject&);
    void SetLayerAndSync(NiAVObject*, COL_LAYER, bool);
    void AddVelocity(NiAVObject*, const NiPoint3&, bool);
    void SyncInstanceTo3d(NiAVObject&, bhkWorld*);
}

class hknpBSWorld;
class bhkWorld {
public:
    uint8_t pad_00[0x60];
    hknpBSWorld* hknpWorld;

    static bool SetDismemberedLimb(NiAVObject*, bool, bool);
    bool AddObjects(NiAVObject*, bool, bool, unsigned int, bool, const bhkIAddToWorld*);
    static bool SetMotion(NiAVObject*, hknpMotionPropertiesId::Preset, bool, bool, bool);
};

extern void hknpBSWorld_markForWrite(void*);
extern void hknpBSWorld_unmarkForRead(void*);
extern void hknpBSWorld_unmarkForWrite(void*);
extern void IAnimationGraphManagerHolder_Retarget3D(void*, bool);
struct PrevLimbFunctor {
    NiPointer<NiNode>* pspPrevLimb;
    explicit PrevLimbFunctor(NiPointer<NiNode>& arspPrevLimb) : pspPrevLimb(&arspPrevLimb) {}
};
struct HeadGroupFunctor {
    unsigned int* pHeadGroup;
    explicit HeadGroupFunctor(unsigned int& arHeadGroup) : pHeadGroup(&arHeadGroup) {}
};
extern void BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3(NiAVObject*, const PrevLimbFunctor&);
extern void BSVisit_TraverseScenegraphAVObjects_lambda_ff083842(NiAVObject*, void*);
extern void BSVisit_TraverseScenegraphNPCollision_lambda_39606f33(NiAVObject*, const HeadGroupFunctor&);
extern void BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60(NiAVObject*, const HeadGroupFunctor&);

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObj);
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        RefCount<T>::Release(ptr);
    }
    T* operator->() const { return ptr; }
};

class VATSCommand {
public:
    uint8_t pad_00[0x8];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > targetHandle;
    BGSBodyPartDefs::LIMB_ENUM limbEnum;
};

class BGSCameraShot {
public:
    uint8_t pad_00[0x64];
    uint32_t locationType;
    uint32_t targetType;

    void SetCameraLocation(NiAVObject*);
    void SetCameraTarget(NiAVObject*);
};

class VATS {
public:
    uint8_t pad_00[0x40];
    uint32_t mode;

    bool GetCurrentAction(BSTSmartPointer<VATSCommand>&) const;
    BGSCameraShot* GetCurrentCamera() const;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;

class NiCamera;
class NiUpdateData {
public:
    float time;
    uint16_t pad_04;
    int16_t pad_04_hi;
    NiCamera* ptr1;
    void* ptr2;
    uint32_t flags;

    NiUpdateData() : time(0.0f), ptr1(0), ptr2(0), flags(0) {}
};

class BSPhysicsWorldLock {
public:
    void* hknpWorld;
    uint32_t mode;

    BSPhysicsWorldLock(bhkWorld* world) : mode(1) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world) {
                hknpWorld = world->hknpWorld;
                if (hknpWorld) {
                    hknpBSWorld_markForWrite(hknpWorld);
                }
            } else {
                hknpWorld = 0;
            }
        } else {
            hknpWorld = 0;
            mode = 2;
        }
    }

    ~BSPhysicsWorldLock() {
        if (hknpWorld) {
            if (mode == 0) {
                hknpBSWorld_unmarkForRead(hknpWorld);
            } else {
                hknpBSWorld_unmarkForWrite(hknpWorld);
            }
        }
    }
};

static inline Actor* CastToActor(TESObjectREFR* ref) {
    return ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

// src: PC_PDB_2019 0x1402adf20
void BGSDismembermentManager::ProcessDismemberedLimb(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& aspLimb, NiPointer<NiNode>& aspPrevLimb)
{
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hcopy(arInput.targetHandle);
    NiPointer<TESObjectREFR> spactorhandle;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcopy, spactorhandle);
    Actor* actor = CastToActor(spactorhandle);
    if (!actor) {
        return;
    }

    NiAVObject* actor3D = actor->TESObjectREFR::Get3D();
    NiAVObject* dismemberObj = BSUtilities::GetObjectByName(actor3D, FixedStrings_strLimbNodeName, true, true);
    NiNode* dismemberNode = dismemberObj ? dismemberObj->IsNode() : 0;
    bhkWorld* world = actor->parentCell->GetHavokWorld();

    bool isHomerun = (arInput.dismemberType == 6);

    if (dismemberNode == 0) {
        dismemberNode = new NiNode(0);
        NiObjectNET_SetName(dismemberNode, FixedStrings_strLimbNodeName);
        static_cast<NiNode*>(actor3D)->AttachChild(dismemberNode, true);
    }

    SpawnGoreEffects(arInput, aspLimb, aspPrevLimb);

    if (aspPrevLimb && aspLimb && aspLimb->name != aspPrevLimb->name) {
        if (actor->stateFlag != 1) {
            BipedAnim::RunBiped3DDetach(actor->GetActorHandle(), aspPrevLimb, false);
        } else {
            TaskQueueInterface_pInstance->QueueBiped3DDetach(actor->GetActorHandle(), aspPrevLimb, false);
        }
        aspPrevLimb = 0;
    }

    if (!aspPrevLimb && arInput.limbSourceNode->childrenData && arInput.limbSourceNode->childrenSize &&
        actor->HasCollision()) {
        RemoveCollisionFromChildren(world, *arInput.limbSourceNode, arInput.limbEnum);
    }

    if (aspLimb != 0) {
        NiAVObject* foundObj = BSUtilities::GetObjectByName(aspLimb, FixedStrings_strWeapon, true, true);
        if (foundObj && foundObj != aspLimb && foundObj->parent && !(*actor->VFunc_162())->flag_e78) {
            foundObj->parent->DetachChild(foundObj);
        }

        if (aspPrevLimb) {
            bhkUtilFunctions::MoveCollisionToNewObject(aspPrevLimb, aspLimb);
            if (spactorhandle->stateFlag != 1) {
                BipedAnim::RunBiped3DDetach(arInput.targetHandle, aspPrevLimb, false);
            } else {
                TaskQueueInterface_pInstance->QueueBiped3DDetach(arInput.targetHandle, aspPrevLimb, false);
            }
        }

        if (!aspPrevLimb) {
            bhkUtilFunctions::CreateUniquePhysicsSystem(*aspLimb);

            NiTransform rot;
            NiTransform rotMult;
            actor3D->worldTransform.InvertNonUniform(rotMult);
            rot = rotMult * arInput.limbSourceNode->worldTransform;
            aspLimb->localTransform = rot;
        }

        if (dismemberNode) {
            dismemberNode->AttachChild(aspLimb, true);
            NiUpdateData UpdateData;
            dismemberNode->Update(UpdateData);
        }

        if (!actor->HasAddon()) {
            bool hasAddon = TESObjectREFR::HasAddonFlags(aspLimb->IsNode());
            if (actor->loadedData) {
                if (hasAddon) {
                    actor->loadedData->iFlags |= 2;
                } else {
                    actor->loadedData->iFlags &= ~2;
                }
            }
        }

        if (!aspPrevLimb) {
            BSPhysicsWorldLock worldLock(world);

            bhkUtilFunctions::SetLayerAndSync(aspLimb, kColLayer_Unidentified, true);
            bhkWorld::SetDismemberedLimb(aspLimb, true, true);
            actor->AddChange(4);
            world->AddObjects(aspLimb, true, false, 0, true, 0);
            bhkWorld::SetMotion(aspLimb, hknpMotionPropertiesId::kPreset_Dynamic, true, true, true);

            if (!arInput.skipVelocity) {
                NiPointer<Actor> spkiller;
                NiPoint3A direction(NiPoint3::ZERO);
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(actor->GetKillerHandle(), spkiller);

                if (isHomerun && spkiller && spkiller->GetWeaponMovement(BGSEquipIndex_DEFAULT, direction)) {
                    direction.z += fCombatDismemberedHomeRunHeadLift_uValue_str;
                    NiPoint3 velocity;
                    velocity = direction * fCombatDismemberedHomeRunHeadVelocity_uValue_str;
                    bhkUtilFunctions::AddVelocity(aspLimb, velocity, false);
                    actor->PlaySoundByEditorName("UIPerkHomerun", false, 0x11, true);
                } else {
                    AddDismembermentVelocityToLimb(*actor, *aspLimb);
                }
            }

            bhkUtilFunctions::SyncInstanceTo3d(*aspLimb, world);
        }
    }

    arInput.limbSourceNode->SetAppCulled(true);

    if (actor->HasCollision() &&
        RemoveCollisionFromChildren(world, *arInput.limbSourceNode, arInput.limbEnum)) {
        IAnimationGraphManagerHolder_Retarget3D(&actor->animGraphHolder, false);
    }

    if (arInput.isDeferred && actor->currentProcess && actor->currentProcess->processLevel <= 1 && aspLimb) {
        actor->currentProcess->DeferHideDismemberedLimb(arInput.limbEnum, arInput.limbSourceNode, aspLimb, arInput.isDeferred);
    } else {
        actor->HideDismemberedLimb(arInput.limbEnum, arInput.limbSourceNode, aspLimb, arInput.isDeferred);
    }

    if (arInput.flag9d && aspPrevLimb) {
        BSVisit_TraverseScenegraphNodes_lambda_9a7bc4a3(aspLimb, PrevLimbFunctor(aspPrevLimb));
    }

    if (!arInput.isDeferred && BSTSingletonSDMBase_pinstanceS_VATS->mode == 1 && aspLimb) {
        BSTSmartPointer<VATSCommand> spcommand;
        if (BSTSingletonSDMBase_pinstanceS_VATS->GetCurrentAction(spcommand) && spcommand->limbEnum == arInput.limbEnum) {
            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(spcommand->targetHandle, sptarget);
            Actor* vatsActor = CastToActor(sptarget);
            if (vatsActor && vatsActor == actor) {
                BGSCameraShot* cam = BSTSingletonSDMBase_pinstanceS_VATS->GetCurrentCamera();
                if (cam) {
                    if (cam->locationType == 2) {
                        cam->SetCameraLocation(aspLimb);
                    }
                    if (cam->targetType == 2) {
                        cam->SetCameraTarget(aspLimb);
                    }
                }
            }
        }
    }

    if (arInput.limbEnum == BGSBodyPartDefs::kLimb_Torso && arInput.isDeferred) {
        struct AVVisitor {
            uint8_t dummy;
        };
        AVVisitor avVisitor = {};
        BSVisit_TraverseScenegraphAVObjects_lambda_ff083842(arInput.headOrRootNode, &avVisitor);

        BSPhysicsWorldLock worldLock(world);
        unsigned int headGroup = 0;
        BSVisit_TraverseScenegraphNPCollision_lambda_39606f33(arInput.headOrRootNode, HeadGroupFunctor(headGroup));
        BSVisit_TraverseScenegraphNPCollision_lambda_8108fa60(dismemberObj, HeadGroupFunctor(headGroup));
    }
}
