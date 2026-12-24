// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x140e7a360
namespace ns_AIProcess_LoadCharController {
// src: PC_PDB_2019 0x140e7a360  AIProcess::LoadCharController (Game/AI/AIProcess_MiddleHigh.cpp)

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
};
class CCVec4 {  // src: reasoned (stand-in for hkVector4f)
public:
    __m128 m_quad;
    CCVec4() {}
    CCVec4(const NiPoint3& p) { m_quad.m128_f32[0] = p.x; m_quad.m128_f32[1] = p.y; m_quad.m128_f32[2] = p.z; m_quad.m128_f32[3] = 0.0f; }
    CCVec4(const NiPoint3& p, float scale_) {
        const float scale = scale_;
        m_quad.m128_f32[0] = scale * p.x;
        m_quad.m128_f32[1] = scale * p.y;
        m_quad.m128_f32[2] = p.z * scale;
        m_quad.m128_f32[3] = 0.0f;
    }
};

class hknpCharacterState {
public:
    enum hknpCharacterStateType { };
};

class bhkCharacterController {
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38(); virtual void VSlot39();
    virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42(); virtual void VSlot43();
    virtual void VSlot44(); virtual void VSlot45(); virtual void VSlot46(); virtual void VSlot47();
    virtual void VSlot48(); virtual void VSlot49(); virtual void VSlot50(); virtual void VSlot51();
    virtual void VSlot52(); virtual void VSlot53(); virtual void VSlot54(); virtual void VSlot55();
    virtual void VSlot56(); virtual void VSlot57();
    virtual void SetLinearVelocityImpl(const CCVec4& v);   // slot 58 (+0x1d0)  // src: reasoned

    void SetTrueState(hknpCharacterState::hknpCharacterStateType s);
    void SetPosition(const NiPoint3& p);
    void SetBumperEnabled(bool b);

    char pad008[0x160 - 8];
    char unk160[0x10];      // +0x160
    char pad170[0x10];
    char unk180[0x10];      // +0x180
    char pad190[0x1e0 - 0x190];
    CCVec4 unk1e0;      // +0x1e0
    char pad1f0[0x250 - 0x1f0];
    char unk250[0xc];       // +0x250
    char pad25c[0x300 - 0x25c];
    uint32_t flags;         // +0x300
    uint32_t wantState;     // +0x304
    char pad308[0x324 - 0x308];
    float f324;
    float f328;
    float f32c;
    float f330;
    float f334;
    float f338;
    float f33c;
};

class MiddleHighProcessData {
public:
    char pad[0x3e0];
    bhkCharacterController* pCharController;   // +0x3e0
};

class ActorStateSub {
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual int GetKnockState();   // slot 36 (+0x120)  // src: reasoned
};

class Actor {
public:
    virtual void VSlot0();
    void SetChaseBip(bool b);
    char pad008[0x128 - 8];
    ActorStateSub state;    // +0x128
};

class Actor_V {   // vtable view of Actor for slot 90 (+0x2d0)
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38(); virtual void VSlot39();
    virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42(); virtual void VSlot43();
    virtual void VSlot44(); virtual void VSlot45(); virtual void VSlot46(); virtual void VSlot47();
    virtual void VSlot48(); virtual void VSlot49(); virtual void VSlot50(); virtual void VSlot51();
    virtual void VSlot52(); virtual void VSlot53(); virtual void VSlot54(); virtual void VSlot55();
    virtual void VSlot56(); virtual void VSlot57(); virtual void VSlot58(); virtual void VSlot59();
    virtual void VSlot60(); virtual void VSlot61(); virtual void VSlot62(); virtual void VSlot63();
    virtual void VSlot64(); virtual void VSlot65(); virtual void VSlot66(); virtual void VSlot67();
    virtual void VSlot68(); virtual void VSlot69(); virtual void VSlot70(); virtual void VSlot71();
    virtual void VSlot72(); virtual void VSlot73(); virtual void VSlot74(); virtual void VSlot75();
    virtual void VSlot76(); virtual void VSlot77(); virtual void VSlot78(); virtual void VSlot79();
    virtual void VSlot80(); virtual void VSlot81(); virtual void VSlot82(); virtual void VSlot83();
    virtual void VSlot84(); virtual void VSlot85(); virtual void VSlot86(); virtual void VSlot87();
    virtual void VSlot88(); virtual void VSlot89();
    virtual bool IsInAir();   // slot 90 (+0x2d0)  // src: reasoned
};

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apBuffer, unsigned int auiSize, unsigned int auiElemSize);
    char pad[40];
};

class BGSLoadFormData {
public:
    Actor* GetActor();
    char pad[40];
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

class AIProcess {
public:
    void LoadCharController(BGSLoadFormBuffer* apLoadGameBuffer);
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

extern const float fBS2HkScaleSC_AIProcess_MiddleHigh;        // fBS2HkScaleSC
extern const CCVec4 g_vectorfConstants_2_m128_f32_0;
extern const __m128 xmm_000000003f8000000000000000000000;

void AIProcess::LoadCharController(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* pActor = apLoadGameBuffer->GetActor();
    if (pMiddleHigh) {
        bhkCharacterController* pController = pMiddleHigh->pCharController;
        if (pController) {
            unsigned char cstate = 0;
            apLoadGameBuffer->LoadDataEndian(&cstate, 1, 1);
            pController->SetTrueState((hknpCharacterState::hknpCharacterStateType)cstate);

            unsigned char cwantState = 0;
            apLoadGameBuffer->LoadDataEndian(&cwantState, 1, 1);
            pController->wantState = cwantState;

            uint32_t iflags = 0;
            apLoadGameBuffer->LoadDataEndian(&iflags, 4, 4);
            pController->flags &= 0x40000000;
            pController->flags |= iflags;
            if (iflags & 0x800) {
                NiPoint3 pos;
                apLoadGameBuffer->LoadDataEndian(&pos, 12, 4);
                pController->SetPosition(pos);
            }

            if (pActor && pActor->state.GetKnockState() == 0)
                pActor->SetChaseBip(false);

            apLoadGameBuffer->LoadDataEndian(pController->unk160, 16, 4);
            apLoadGameBuffer->LoadDataEndian(pController->unk180, 16, 4);
            apLoadGameBuffer->LoadDataEndian(pController->unk250, 12, 4);

            NiPoint3 linearVelocity;
            apLoadGameBuffer->LoadDataEndian(&linearVelocity, 12, 4);
            pController->SetLinearVelocityImpl(CCVec4(linearVelocity, fBS2HkScaleSC_AIProcess_MiddleHigh));

            float ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            if (pActor) {
                pController->f324 = ftemp;
                apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
                pController->f328 = ftemp;
            } else {
                pController->f330 = ftemp;
            }
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f32c = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f334 = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f33c = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f338 = ftemp;

            bool btemp;
            apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
            pController->SetBumperEnabled(btemp);

            if (pActor) {
                int knock = pActor->state.GetKnockState();
                if (knock == 3 || knock == 7) {
                    pController->SetTrueState((hknpCharacterState::hknpCharacterStateType)(((Actor_V*)pActor)->IsInAir() ? 6 : 0));
                    pController->SetLinearVelocityImpl(g_vectorfConstants_2_m128_f32_0);
                    pController->unk1e0.m_quad = xmm_000000003f8000000000000000000000;
                }
            }
        }
    }
}
}   // namespace ns_AIProcess_LoadCharController

// @f4 0x140e7a7b0
namespace ns_AIProcess_GetCurrentEquipmentArray {
void MiddleHighUtil_AddActorWeaponsToTargetKeywords(void* object, void* argument);

void AIProcess_GetCurrentEquipmentArray(void* unused, void* object, void* argument)
{
    if (object != NULL)
    {
        MiddleHighUtil_AddActorWeaponsToTargetKeywords(object, argument);
    }
}
}   // namespace ns_AIProcess_GetCurrentEquipmentArray

// @f4 0x140e7a7d0
namespace ns_AIProcess_SetWeaponBonesCulled {
unsigned __int64 AIProcess_CullWeapons(unsigned __int64, unsigned int);
unsigned __int64 AIProcess_UncullWeapons(unsigned __int64, unsigned int);
unsigned char SetWeaponBonesCulledHelper_Actor_bool(unsigned __int64, unsigned int);

unsigned char AIProcess_SetWeaponBonesCulled(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned char auiArg2, unsigned int auiArg3)
{
	unsigned __int64 v0;
	if ((unsigned char)auiArg2)
	{
	unsigned __int64 r0 = AIProcess_CullWeapons(auiArg0, (unsigned int)auiArg3);
	v0 = r0;
	}
	else
	{
	unsigned __int64 r1 = AIProcess_UncullWeapons(auiArg0, (unsigned int)auiArg3);
	v0 = r1;
	}
	unsigned __int64 v1;
	v1 = v0;
	if ((unsigned char)v0)
	{
	unsigned char r2 = SetWeaponBonesCulledHelper_Actor_bool(auiArg1, (unsigned char)((unsigned char)auiArg2));
	if ((unsigned char)r2)
	{
	return 1;
	}
	v1 = r2;
	}
	return 0;
}
}   // namespace ns_AIProcess_SetWeaponBonesCulled

// @f4 0x140e7a830
namespace ns_AIProcess_UpdateWeaponCullState {
extern "C" void SetWeaponBonesCulledHelper_Actor_bool(void* self, uint8_t flag);

struct AIProcess_UpdateWeaponCullState_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" void AIProcess_UpdateWeaponCullState(AIProcess_UpdateWeaponCullState_Struct* self, void* param_rdx)
{
    uint8_t* ptr = self->unk08;
    uint32_t flag;
    if (ptr != nullptr && ptr[0x498] <= 0) {
        flag = 0;
    } else {
        flag = 1;
    }
    SetWeaponBonesCulledHelper_Actor_bool(param_rdx, (uint8_t)flag);
}
}   // namespace ns_AIProcess_UpdateWeaponCullState

// @f4 0x140e7a870
namespace ns_AIProcess_ResetCullWeapons {
struct AIProcess_ResetCullWeapons_State
{
    uint8_t unk000[0x498];
    uint8_t mode;  // 0x498
    uint8_t unk499;
    uint8_t ready; // 0x49a
};

// Reasoned: resets the state to mode 2.
struct AIProcess_ResetCullWeapons_Owner
{
    void AIProcess_ResetCullWeapons();

    uint64_t             unk00;
    AIProcess_ResetCullWeapons_State* state; // 0x08
};

void AIProcess_ResetCullWeapons_Owner::AIProcess_ResetCullWeapons()
{
    if (state)
    {
        state->ready = 0;
        state->mode = 2;
    }
}
}   // namespace ns_AIProcess_ResetCullWeapons

// @f4 0x140e7a8a0
namespace ns_AIProcess_GetShouldWeaponsBeCulled {
struct AIProcess_GetShouldWeaponsBeCulled_State
{
    uint8_t unk000[0x498];
    uint8_t mode; // 0x498
};

// Reasoned: whether there is no state (0x08) or its mode is nonzero.
struct AIProcess_GetShouldWeaponsBeCulled_Owner
{
    bool AIProcess_GetShouldWeaponsBeCulled() const;

    uint64_t             unk00;
    AIProcess_GetShouldWeaponsBeCulled_State* state; // 0x08
};

bool AIProcess_GetShouldWeaponsBeCulled_Owner::AIProcess_GetShouldWeaponsBeCulled() const
{
    if (!state || state->mode > 0)
        return true;
    return false;
}
}   // namespace ns_AIProcess_GetShouldWeaponsBeCulled

// @f4 0x140e7a8c0
namespace ns_AIProcess_QAnimWeaponCulled {
struct TargetData
{
    uint8_t unk00[0x498];
    uint8_t flag;
};

struct TargetStruct
{
    uint8_t unk00[0x8];
    TargetData* data;
};

extern "C" bool AIProcess_QAnimWeaponCulled(TargetStruct* self)
{
    if (self->data != nullptr)
    {
        if (self->data->flag & 1)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_AIProcess_QAnimWeaponCulled

// @f4 0x140e7a8e0
namespace ns_AIProcess_QCodeWeaponCulled {
struct ContainerStruct
{
    uint8_t unk00[8];
    void* unk08;
};

struct DataStruct
{
    uint8_t unk00[0x498];
    uint8_t unk498;
};

extern "C" uint8_t AIProcess_QCodeWeaponCulled(ContainerStruct* self)
{
    void* data_ptr = self->unk08;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk498;
    }

    return 1;
}
}   // namespace ns_AIProcess_QCodeWeaponCulled

// @f4 0x140e7a900
namespace ns_AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh {
// src: PC_PDB_2019 0x140e7a900

class Actor;
class TESPackage;
class AIProcess;

// The two interrupt slots of a package's interrupt data list.
enum PACK_INTERRUPT_SLOT {
    kInterruptSlot_Reference = 4
};

// A typed reference handle: the raw number handed out by the handle manager.
struct BSPointerHandle {
    unsigned int iBits;
};

class BGSPackageDataList {
};

struct BGSPackageData {
    unsigned char m_pad00[8];
    BGSPackageDataList m_interruptData;
};

struct PACKAGE_DATA {
    unsigned char m_pad00[4];
    unsigned char cPackType;
};

class TESPackage {
public:
    unsigned char m_pad00[0x20];
    PACKAGE_DATA PackData;
};

class AIProcess {
public:
    unsigned char m_pad00[0x28];
    BGSPackageData* m_packageData;

    void InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage,
                                                           TESObjectREFR* apTarget);
};

class Actor {
public:
    unsigned char m_pad00[0x300];
    AIProcess* pCurrentProcess;
    unsigned char m_pad308[0x134];
    unsigned int uiFlags;
};

extern "C" unsigned int TESPackage_QInterruptOverrideType(TESPackage* a_package);
extern "C" void TESPackage_SetInterruptOverrideType(TESPackage* a_package, int a_type);
extern "C" void Actor_EndInterruptPackage(Actor* a_actor, bool a_end);
extern "C" void TESPackage_InitializeChosenPackage(TESPackage* a_package, Actor* a_actor);
extern "C" void AIProcess_StartNewPackage(AIProcess* a_this, Actor* a_actor, TESPackage* a_package);
extern "C" void AIProcess_SetCurrentPackage(AIProcess* a_this, TESPackage* a_package, Actor* a_actor);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(BSPointerHandle* a_handle, TESObjectREFR* a_refr);
extern "C" void BGSPackageDataList_RemapInterruptData(BGSPackageDataList* a_list, unsigned int a_target,
                             unsigned int a_location, BSPointerHandle* a_handle);

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

// AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh  // src: PC_PDB_2019 0x140e7a900
void AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage,
                                                                 TESObjectREFR* apTarget)
{
    if (TESPackage_QInterruptOverrideType(&arPackage) != kInterruptSlot_Reference)
        TESPackage_SetInterruptOverrideType(&arPackage, kInterruptSlot_Reference);
    arActor.uiFlags &= ~1u;
    Actor_EndInterruptPackage(&arActor, false);

    if (TESPackage_QInterruptOverrideType(&arPackage) != kInterruptSlot_Reference)
        TESPackage_SetInterruptOverrideType(&arPackage, kInterruptSlot_Reference);
    arActor.uiFlags &= ~1u;
    Actor_EndInterruptPackage(&arActor, false);

    AIProcess* pCurrentProcess = arActor.pCurrentProcess;
    if (pCurrentProcess != nullptr)
    {
        TESPackage_InitializeChosenPackage(&arPackage, &arActor);
        AIProcess_StartNewPackage(this, &arActor, &arPackage);
        AIProcess_SetCurrentPackage(this, &arPackage, &arActor);
        if (arPackage.PackData.cPackType == 18)
        {
            BGSPackageData* pData = pCurrentProcess->m_packageData;
            if (pData != nullptr)
            {
                BSPointerHandle htarget;
                unsigned int iBits;
                if (apTarget != nullptr && (apTarget->m_uiRefCount & 0x3FF) == 0)
                    iBits = BSUntypedPointerHandle_21_5_hNull;
                else
                {
                    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&htarget, apTarget);
                    iBits = htarget.iBits;
                }
                htarget.iBits = iBits;
                BGSPackageDataList_RemapInterruptData(&pData->m_interruptData, kInterruptSlot_Reference,
                              kInterruptSlot_Reference, &htarget);
            }
        }
    }
}
}   // namespace ns_AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh

// @f4 0x140e7aa10
namespace ns_AIProcess_SetupCharacterControllerForSitSleep {
class NiAVObject;
class bhkWorld;
class TESObjectCELL;
class MiddleHighProcessData;

enum COL_LAYER { COL_LAYER_30 = 30, COL_LAYER_33 = 33 };

class CFilter {
public:
    CFilter() : uiFilter(0) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    COL_LAYER GetLayer() const { return static_cast<COL_LAYER>(uiFilter & 0x7f); }
    unsigned int uiFilter;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const throw();
};

struct hknpMotionPropertiesId {
    enum Preset { STATIC, DYNAMIC, KEYFRAMED };
};
enum BIPED_PART { BIPED_PART_20 = 20 };

class TaskQueueInterface {
public:
    void QueueHavokMotionChange(NiAVObject *__restrict ap3D, hknpMotionPropertiesId::Preset aeType, bool abForce) throw();
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject *apColObj, unsigned int auiFilter) throw();
    void QueueHavokCollisionLayerGroupChange(NiAVObject *__restrict ap3D, COL_LAYER aeLayer, unsigned int aiGroup) throw();
    void QueueHavokAdd(NiAVObject *__restrict ap3D, bhkWorld *apWorld, unsigned int auiGroup, BIPED_PART aIgnorePart) throw();
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class RagdollFurnitureModifier {
public:
    void SetRagdollInFurnitureForScene(NiAVObject &arObject, bool abInFurniture) throw();
};
extern RagdollFurnitureModifier *BSTSingletonSDMBase_pinstanceS_66;

namespace RagdollSystemUtils {
struct SetPhysicsWorldFunctor {
    bhkWorld *pWorld;
    bool bAdd;
};
}

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager() throw();
    template <class F> void ForEachAnimationGraph(F &arFunctor) throw();
    long refCount;
};

struct ManagerPtr {
    BSAnimationGraphManager *ptr;
    ManagerPtr() : ptr(0) {}
    BSAnimationGraphManager *operator->() const { return ptr; }
    ~ManagerPtr() {
        BSAnimationGraphManager *object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};

class IAnimationGraphManagerHolder {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr &arManager) const;
    bool GetAnimationGraphManager(ManagerPtr &arManager) const throw() {
        bool bResult = GetAnimationGraphManagerImpl(arManager);
        return bResult;
    }
};

class TESObjectREFR;
class Actor;
extern NiAVObject *TESObjectREFR_Get3D_void(TESObjectREFR const *self) throw();
extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self) throw();

class TESObjectREFR {
public:
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[0x48 - 0x1b];
    IAnimationGraphManagerHolder animHolder;
    char pad50[0xb8 - 0x50];
    TESObjectCELL *parentCell;
};

class Actor : public TESObjectREFR {
public:
    char padc0[0x43c - 0xc0];
    unsigned int uiFlags43c;
    bool GetFlag(unsigned int bit) const { return ((uiFlags43c >> bit) & 1) != 0; }
    CFilter GetCollisionFilter() const throw();
};

static __forceinline Actor *AsActor(TESObjectREFR *p) { return p->formType == 0x41 ? static_cast<Actor *>(p) : 0; }

class MiddleHighProcessData {
public:
    char pad[0x3e0];
    bhkNPCollisionObject *pCharController;
};

class AIProcess {
public:
    void *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    bool ShouldDisableCharController(const TESObjectREFR *apFurnitureRef, unsigned int aiFurnitureNum) const throw();
    void SetupCharacterControllerForSitSleep(Actor &arActor, TESObjectREFR *apFurniture, unsigned int aiFurnitureID);
};

// src: PC_PDB_2019 0x140e7aa10
void AIProcess::SetupCharacterControllerForSitSleep(Actor &arActor, TESObjectREFR *apFurniture, unsigned int aiFurnitureID) {
    if (pMiddleHigh) {
        Actor *pFurnitureActor = apFurniture ? AsActor(apFurniture) : 0;
        bool bActorFurniture = pFurnitureActor ? pFurnitureActor->GetFlag(1) : false;
        NiAVObject *p3D = TESObjectREFR_Get3D_void(&arActor);
        if (bActorFurniture || ShouldDisableCharController(apFurniture, aiFurnitureID)) {
            bhkWorld *pWorld = arActor.parentCell ? TESObjectCELL_GetbhkWorld(arActor.parentCell) : 0;
            unsigned int uiGroup = arActor.GetCollisionFilter().GetSystemGroup();
            if (bActorFurniture)
                uiGroup = AsActor(apFurniture)->GetCollisionFilter().GetSystemGroup();
            if (p3D)
                BSTSingletonSDMBase_pinstanceS_66->SetRagdollInFurnitureForScene(*p3D, true);
            RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc;
            setWorldFunc.pWorld = 0;
            setWorldFunc.bAdd = false;
            {
                ManagerPtr spManager;
                if (arActor.animHolder.GetAnimationGraphManager(spManager))
                    spManager->ForEachAnimationGraph(setWorldFunc);
            }
            TaskQueueInterface_pInstance->QueueHavokMotionChange(p3D, hknpMotionPropertiesId::KEYFRAMED, false);
            bhkNPCollisionObject *pColObj = pMiddleHigh ? pMiddleHigh->pCharController : 0;
            if (pColObj) {
                CFilter filter = pColObj->GetCollisionFilterInfo();
                if (filter.GetLayer() == COL_LAYER_30)
                    filter.uiFilter |= 0x8000;
                TaskQueueInterface_pInstance->QueueHavokCollisionFilterChange(pColObj, filter.uiFilter);
            }
            TaskQueueInterface_pInstance->QueueHavokCollisionLayerGroupChange(p3D, COL_LAYER_33, uiGroup);
            TaskQueueInterface_pInstance->QueueHavokAdd(p3D, pWorld, 0, BIPED_PART_20);
        }
    }
}
}   // namespace ns_AIProcess_SetupCharacterControllerForSitSleep

// @f4 0x140e7ace0
namespace ns_AIProcess_GetEquippedItemArrayLock {
struct ContainerStruct
{
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void* AIProcess_GetEquippedItemArrayLock(ContainerStruct* self)
{
    void* data_ptr = self->unk08;

    if (data_ptr != nullptr)
    {
        return (void*)((uintptr_t)data_ptr + 0x280);
    }

    return nullptr;
}
}   // namespace ns_AIProcess_GetEquippedItemArrayLock

// @f4 0x140e7ad00
namespace ns_AIProcess_GetEquippedItemArray {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x288.  src: reasoned name
struct Part {
    char unknown000[0x288];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* AIProcess_GetEquippedItemArray() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetEquippedItemArray() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_AIProcess_GetEquippedItemArray

// @f4 0x140e7e530
namespace ns_AIProcess_ProcessFollow_MiddleHigh {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
  public:
    NiPoint3A(float xValue, float yValue, float zValue) {
        x = xValue;
        y = yValue;
        z = zValue;
    }
    float SqrLength() const {
        __m128 v = _mm_load_ps(&x);
        v = _mm_mul_ps(v, v);
        __m128 yz = _mm_shuffle_ps(v, v, 0x99);
        v = _mm_add_ss(v, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(v, yz));
    }
};
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    class TESBoundObject *pObjectReference;
};
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
  public:
    void ReleaseHandleRef() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
  public:
    unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->ReleaseHandleRef();
    }
    NiPointer &operator=(T *other) {
        if (ptr != other) {
            T *old = ptr;
            if (other)
                other->IncRefCount();
            ptr = other;
            if (old)
                old->ReleaseHandleRef();
        }
        return *this;
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    char refBases[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool, bool) const;
    TESWorldSpace *GetWorldspace();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<T *>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandles;
class ActorState {};
extern bool ActorState_DoSetMoveMode(ActorState *, unsigned short);
class Actor : public TESObjectREFR {
  public:
    char actorComponents[0x128 - sizeof(TESObjectREFR)];
    ActorState actorState;
};
class PlayerCharacter : public Actor {
  public:
    bool IsPlayerFollower(Actor *);
    int GetNumberOfFollowers();
};
extern PlayerCharacter *pPlayer_2;
extern int iNumberActorsAllowedToFollowPlayer_uValue_str;
extern float fAIMoveDistanceToRecalcFollowPath_uValue_str;
enum PACK_LOC_TYPE {};
class PackageLocation {
  public:
    PACK_LOC_TYPE GetLocType() const;
};
struct PACKAGE_DATA {
    unsigned iPackFlags;
    char cPackType, cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
class TESPackage : public TESForm {
  public:
    virtual bool IsActorAtLocation(Actor *, bool, float, bool);
    PACKAGE_DATA PackData;
    class TESPackageData *pPackData;
    PackageLocation *pPackLoc;
    void SetWaiting(bool);
    bool GetIsCreated() const;
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
};
class ActorPackage {
  public:
    BSSpinLock PackageLock;
    TESPackage *pPackage;
    void Clear(Actor &);
};
class MiddleHighProcessData {
  public:
    char packageState[0x60];
    ActorPackage RunOncePackage;
    char followState[0xe8 - 0x70];
    NiPoint3 lastSeenPosition;
};
class AIProcess {
  public:
    class MiddleLowProcessData *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    char packageState[0xbc - 0x10];
    BSPointerHandle<TESObjectREFR> hTarget;
    TESPackage *GetPackageThatIsRunning();
    bool SetTargetForPackage(Actor *);
    void AddToProcedureIndexRunning(Actor *, int);
    void SetEvalTimer(float);
    void SetProcedureEvalTimer(float);
    void SetupNewPackage();
    bool CheckforNewPackage(Actor *, bool);
    void ClearCurrentPackage(Actor &);

  private:
    bool SetupPathFinding(Actor *, const NiPoint3 &, TESObjectCELL *, TESWorldSpace *);
    void ProcessFollow_MiddleHigh(Actor *apActor, bool abflag, int emovemode) throw();
};
extern bool Actor_IsPathingComplete(const Actor *);
// src: PC_PDB_2019 0x140e7e530
void AIProcess::ProcessFollow_MiddleHigh(Actor *apActor, bool abflag, int emovemode) throw() {
    TESPackage *package = GetPackageThatIsRunning();
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (package && ((package->PackData.iPackFlags >> 16) & 1)) {
        if (!pPlayer_2->IsPlayerFollower(apActor)) {
            int limit = iNumberActorsAllowedToFollowPlayer_uValue_str;
            if (pPlayer_2->GetNumberOfFollowers() < limit)
                package->SetWaiting(false);
            else
                return;
        } else
            return;
    }
    if (!sptarget.ptr || sptarget.ptr->IsDeleted()) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
        if (sptarget.ptr)
            pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
    }
    if (sptarget.ptr) {
        if (package && package->PackData.cPackType == 1 && package->pPackLoc &&
            package->pPackLoc->GetLocType() < 2 && package->IsActorAtLocation(apActor, false, -1.0f, false)) {
            if (abflag) {
                AddToProcedureIndexRunning(apActor, 1);
                if (package->GetIsCreated()) {
                    if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
                        TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
                        pMiddleHigh->RunOncePackage.Clear(*apActor);
                        SetEvalTimer(0);
                        SetProcedureEvalTimer(0);
                        if (previous)
                            SetupNewPackage();
                    } else
                        ClearCurrentPackage(*apActor);
                    CheckforNewPackage(apActor, false);
                } else
                    Actor_IsPathingComplete(apActor);
            }
        } else {
            float distance = apActor->GetDistanceSqFromReference(sptarget.ptr, false, false, true);
            float radius = 0.0f;
            if (package)
                radius = package->GetPackageRadiusActorToRefTarget(apActor, false);
            const NiPoint3 &from = pMiddleHigh->lastSeenPosition;
            const NiPoint3 &to = sptarget.ptr->data.Location;
            NiPoint3A delta(from.x - to.x, from.y - to.y, from.z - to.z);
            if (delta.SqrLength() > fAIMoveDistanceToRecalcFollowPath_uValue_str * fAIMoveDistanceToRecalcFollowPath_uValue_str ||
                (distance > radius * radius && Actor_IsPathingComplete(apActor))) {
                ActorState_DoSetMoveMode(&apActor->actorState, static_cast<unsigned short>(emovemode));
                TESObjectCELL *cell = sptarget.ptr->pParentCell;
                TESWorldSpace *world = sptarget.ptr->GetWorldspace();
                if (SetupPathFinding(apActor, sptarget.ptr->data.Location, cell, world))
                    pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
            }
        }
    } else if (abflag)
        AddToProcedureIndexRunning(apActor, 1);
}
}   // namespace ns_AIProcess_ProcessFollow_MiddleHigh

// @f4 0x140e7e8b0
namespace ns_AIProcess_ProcessFollowOneHour_MiddleHigh {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(float xValue, float yValue, float zValue) {
    x = xValue;
    y = yValue;
    z = zValue;
  }
  float SqrLength() const {
    __m128 v = _mm_load_ps(&x);
    v = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(v, v, 0x99);
    v = _mm_add_ss(v, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(v, yz));
  }
};
struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
  class TESBoundObject *pObjectReference;
};
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->ReleaseHandleRef();
  }
  NiPointer &operator=(T *other) {
    if (ptr != other) {
      T *old = ptr;
      if (other)
        other->IncRefCount();
      ptr = other;
      if (old)
        old->ReleaseHandleRef();
    }
    return *this;
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refBases[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
  float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool,
                                   bool) const;
  TESWorldSpace *GetWorldspace();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned bits = aHandle.handle;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<T *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
      aHandle.handle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
  bool IsPlayerFollower(Actor *);
  int GetNumberOfFollowers();
};
extern PlayerCharacter *pPlayer_2;
extern int iNumberActorsAllowedToFollowPlayer_uValue_str;
extern float fAIMoveDistanceToRecalcFollowPath_uValue_str;
enum PACK_LOC_TYPE {};
class PackageLocation {
public:
  PACK_LOC_TYPE GetLocType() const;
};
struct PACKAGE_DATA {
  unsigned iPackFlags;
  char cPackType, cInterruptOverrideType;
  unsigned char ucMaxSpeed;
  unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
class TESPackage : public TESForm {
public:
  virtual bool IsActorAtLocation(Actor *, bool, float, bool);
  PACKAGE_DATA PackData;
  class TESPackageData *pPackData;
  PackageLocation *pPackLoc;
  void SetWaiting(bool);
  bool GetIsCreated() const;
  float GetPackageRadiusActorToRefTarget(Actor *, bool);
};
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  void Clear(Actor &);
};
class MiddleHighProcessData {
public:
  char packageState[0x60];
  ActorPackage RunOncePackage;
  char followState[0xe8 - 0x70];
  NiPoint3 lastSeenPosition;
};
class AIProcess {
public:
  class MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  char packageState[0xbc - 0x10];
  BSPointerHandle<TESObjectREFR> hTarget;
  TESPackage *GetPackageThatIsRunning();
  bool SetTargetForPackage(Actor *);
  void AddToProcedureIndexRunning(Actor *, int);
  void SetEvalTimer(float);
  void SetProcedureEvalTimer(float);
  void SetupNewPackage();
  bool CheckforNewPackage(Actor *, bool);
  void ClearCurrentPackage(Actor &);

private:
  bool SetupPathFinding(Actor *, const NiPoint3 &, TESObjectCELL *,
                        TESWorldSpace *);
  bool ProcessFollowOneHour_MiddleHigh(Actor *apActor,
                                       bool abInterateIndex) throw();
};
extern bool Actor_IsPathingComplete(const Actor *);
// src: PC_PDB_2019 0x140e7e8b0
bool AIProcess::ProcessFollowOneHour_MiddleHigh(Actor *apActor,
                                                bool abInterateIndex) throw() {
  TESPackage *package = GetPackageThatIsRunning();
  if (package && ((package->PackData.iPackFlags >> 16) & 1)) {
    if (!pPlayer_2->IsPlayerFollower(apActor)) {
      int limit = iNumberActorsAllowedToFollowPlayer_uValue_str;
      if (pPlayer_2->GetNumberOfFollowers() < limit)
        package->SetWaiting(false);
      else
        return false;
    } else
      return false;
  }
  NiPointer<TESObjectREFR> sptarget;
  ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr || sptarget.ptr->IsDeleted()) {
    SetTargetForPackage(apActor);
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (sptarget.ptr)
      pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
  }
  if (sptarget.ptr) {
    if (package) {
      if (package->PackData.cPackType == 1 && package->pPackLoc &&
          package->pPackLoc->GetLocType() < 2 &&
          package->IsActorAtLocation(apActor, false, -1.0f, false)) {
        if (abInterateIndex) {
          AddToProcedureIndexRunning(apActor, 1);
          if (package->GetIsCreated()) {
            if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
              TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
              pMiddleHigh->RunOncePackage.Clear(*apActor);
              SetEvalTimer(0);
              SetProcedureEvalTimer(0);
              if (previous)
                SetupNewPackage();
            } else
              ClearCurrentPackage(*apActor);
            CheckforNewPackage(apActor, false);
          } else
            Actor_IsPathingComplete(apActor);
        }
      } else {
        float distance = apActor->GetDistanceSqFromReference(
            sptarget.ptr, false, false, true);
        float radius =
            package->GetPackageRadiusActorToRefTarget(apActor, false);
        const NiPoint3 &from = pMiddleHigh->lastSeenPosition;
        const NiPoint3 &to = sptarget.ptr->data.Location;
        NiPoint3A delta(from.x - to.x, from.y - to.y, from.z - to.z);
        if (delta.SqrLength() > fAIMoveDistanceToRecalcFollowPath_uValue_str * fAIMoveDistanceToRecalcFollowPath_uValue_str ||
            (distance > radius * radius && Actor_IsPathingComplete(apActor))) {
          TESObjectCELL *cell = sptarget.ptr->pParentCell;
          TESWorldSpace *world = sptarget.ptr->GetWorldspace();
          if (!SetupPathFinding(apActor, sptarget.ptr->data.Location, cell,
                                world))
            return true;
          pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
        }
      }
    }
  } else if (abInterateIndex)
    AddToProcedureIndexRunning(apActor, 1);
  return false;
}
}   // namespace ns_AIProcess_ProcessFollowOneHour_MiddleHigh
