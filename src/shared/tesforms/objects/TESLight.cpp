// Functions of shared/tesforms/objects/TESLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14031f9d0
namespace ns_TESLight_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLight_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESLight_lambda_3917b636_operator_call

// @f4 0x14031fa20
namespace ns_TESLight_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLight_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESLight_lambda_4b841932_operator_call

// @f4 0x14031fca0
namespace ns_TESObjectLIGH_dtor {
struct Base{void** vtable;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;void TESBoundAnimObject_dtor();};
struct Model{void** vtable;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;void BGSModelMaterialSwap_dtor();};
struct Texture{void** vtable;unsigned long long unk08;void TESTexture_dtor();};
struct Message{void** vtable;unsigned long long unk08;unsigned long long unk10;void BGSMessageIcon_dtor();};
struct Weight{void** vtable;unsigned long long unk08;void TESWeightForm_dtor();};
struct Value{void** vtable;unsigned long long unk08;void TESValueForm_dtor();};
struct Destructible{void** vtable;unsigned long long unk08;void BGSDestructibleObjectForm_dtor();};
struct Equip{void** vtable;unsigned long long unk08;};
struct Property{void** vtable;unsigned long long unk08;void BGSPropertySheet_dtor();};
struct OpenClose{void** vtable;};
struct Keyword{void** vtable;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;void BGSKeywordForm_dtor();};
extern void* TESObjectLIGH_vftable_TESBoundAnimObject[];
extern void* TESObjectLIGH_vftable_BGSModelMaterialSwap[];
extern void* TESObjectLIGH_vftable_TESIcon[];
extern void* TESObjectLIGH_vftable_BGSMessageIcon[];
extern void* TESObjectLIGH_vftable_TESWeightForm[];
extern void* TESObjectLIGH_vftable_TESValueForm[];
extern void* TESObjectLIGH_vftable_BGSDestructibleObjectForm[];
extern void* TESObjectLIGH_vftable_BGSEquipType[];
extern void* TESObjectLIGH_vftable_BGSPropertySheet[];
extern void* TESObjectLIGH_vftable_BGSOpenCloseForm[];
extern void* TESObjectLIGH_vftable_BaseFormComponent[];
extern void* TESObjectLIGH_vftable_IKeywordFormBase[];
extern void* BGSOpenCloseForm_vftable[];
extern void* BaseFormComponent_vftable[];
struct Object{Base p0;Model p68;Texture pa8;Message pb8;Weight pd0;Value pe0;Destructible pf0;Equip p100;Property p110;OpenClose p120;Keyword p128;unsigned long long unk148;unsigned long long unk150;unsigned long long unk158;unsigned long long unk160;unsigned long long unk168;unsigned long long unk170;unsigned long long unk178;unsigned long long unk180;unsigned long long unk188;Texture gobo;void TESObjectLIGH_dtor();};
// src: PC_PDB_2019 0x14031fca0
void Object::TESObjectLIGH_dtor(){
p0.vtable=TESObjectLIGH_vftable_TESBoundAnimObject;
p68.vtable=TESObjectLIGH_vftable_BGSModelMaterialSwap;
pa8.vtable=TESObjectLIGH_vftable_TESIcon;
pb8.vtable=TESObjectLIGH_vftable_BGSMessageIcon;
pd0.vtable=TESObjectLIGH_vftable_TESWeightForm;
pe0.vtable=TESObjectLIGH_vftable_TESValueForm;
pf0.vtable=TESObjectLIGH_vftable_BGSDestructibleObjectForm;
p100.vtable=TESObjectLIGH_vftable_BGSEquipType;
p110.vtable=TESObjectLIGH_vftable_BGSPropertySheet;
p120.vtable=TESObjectLIGH_vftable_BGSOpenCloseForm;
p128.vtable=TESObjectLIGH_vftable_BaseFormComponent;
*reinterpret_cast<void***>(&p128.unk08)=TESObjectLIGH_vftable_IKeywordFormBase;gobo.TESTexture_dtor();p128.BGSKeywordForm_dtor();p120.vtable=BGSOpenCloseForm_vftable;p110.BGSPropertySheet_dtor();p100.vtable=BaseFormComponent_vftable;pf0.BGSDestructibleObjectForm_dtor();pe0.TESValueForm_dtor();pd0.TESWeightForm_dtor();pb8.BGSMessageIcon_dtor();pa8.TESTexture_dtor();p68.BGSModelMaterialSwap_dtor();p0.TESBoundAnimObject_dtor();}
}   // namespace ns_TESObjectLIGH_dtor

// @f4 0x14031fe20
namespace ns_TESObjectLIGH_InitializeData {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint32_t unk158;
    float unk15c;
    float unk160;
    uint64_t unk168;
    uint32_t unk170;
    float unk174;
    float unk178;
    float unk17c;
    float unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
};

void TESObjectLIGH_InitializeData(Object* object)
{
    object->unk188 = 0;
    memset(&object->unk148, 0, 0x38);
    object->unk160 = 0.001f;
    object->unk180 = 1.0f;
    object->unk15c = 90.0f;
    object->unk170 = 0;
    object->unk174 = 1.0f;
    object->unk178 = 2.0f;
    object->unk17c = 10.0f;
    object->unk1b0 = 0;
    object->unk1b8 = 0;
}
}   // namespace ns_TESObjectLIGH_InitializeData

// @f4 0x140320470
namespace ns_TESObjectLIGH_InitItemImpl {
// src: PC_PDB_2019 0x140320470
// TESObjectLIGH::InitItemImpl

class TESFile {};

class TESForm {
public:
    virtual ~TESForm() {}
    TESFile* GetFile(int index);
    static void AddCompileIndex(unsigned int& id, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int id);
    void SetInitialized(bool b);

    char pad0[0x10 - 0x8];
    unsigned int flags;
    unsigned int pad1;
};

class BGSSoundDescriptorForm {};
namespace BGSAudio {
BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int id);
}

class BGSLensFlare : public TESForm {
public:
    virtual ~BGSLensFlare() {}
};

class BGSGodRays : public TESForm {
public:
    virtual ~BGSGodRays() {}
};

class TESObjectLIGH : public TESForm {
public:
    virtual void InitItemImpl();

    char pad2[0x188 - 0x18];
    BGSSoundDescriptorForm* pSound;
    char pad3[0x1b0 - 0x190];
    BGSLensFlare* pLensFlare;
    BGSGodRays* pGodRays;
};

void TESObjectLIGH::InitItemImpl()
{
    if ((bool)((flags >> 3) & 1))
        return;

    unsigned int tempint = (unsigned int)pSound;
    if (tempint) {
        TESFile* file = GetFile(-1);
        AddCompileIndex(tempint, file);
        pSound = BGSAudio::GetSoundDescriptor(tempint);
    }

    tempint = (unsigned int)pLensFlare;
    if (tempint) {
        TESFile* file = GetFile(-1);
        AddCompileIndex(tempint, file);
        pLensFlare = dynamic_cast<BGSLensFlare*>(TESForm::GetFormByNumericID(tempint));
    }

    tempint = (unsigned int)pGodRays;
    if (tempint) {
        TESFile* file = GetFile(-1);
        AddCompileIndex(tempint, file);
        pGodRays = dynamic_cast<BGSGodRays*>(TESForm::GetFormByNumericID(tempint));
    }

    SetInitialized(true);
}
}   // namespace ns_TESObjectLIGH_InitItemImpl

// @f4 0x140320970
namespace ns_TESObjectLIGH_SwitchLight {
struct Form
{
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void* unk460();

    uint8_t unk08Data[0xd8];
    Form* form;
};

extern "C" void* TaskQueueInterface_pInstance;

bool BGSOpenCloseForm_SetOpenState(void* object, bool flag, int zero);
bool TESObjectREFR_HasLight(void* object);
void TaskQueueInterface_QueueAddOrRemoveLight(void* manager, void* object, bool mode, int zero);

void TESObjectLIGH_SwitchLight(Object* object, bool flag)
{
    if (object->form->formType != 0x22)
        return;

    if (BGSOpenCloseForm_SetOpenState(object, flag, 0))
        return;

    if (flag && TESObjectREFR_HasLight(object))
    {
        TaskQueueInterface_QueueAddOrRemoveLight(TaskQueueInterface_pInstance, object, false, 0);
        return;
    }

    if (object->unk460() == 0)
        return;
    if (TESObjectREFR_HasLight(object))
        return;

    TaskQueueInterface_QueueAddOrRemoveLight(TaskQueueInterface_pInstance, object, true, 0);
}
}   // namespace ns_TESObjectLIGH_SwitchLight

// @f4 0x140320a00
namespace ns_TESObjectLIGH_HandleOpenStart {
void TESObjectREFR_RemoveLight(void* object, void* argument);

void TESObjectLIGH_HandleOpenStart(void* unused, void* object)
{
    if (object != NULL)
    {
        TESObjectREFR_RemoveLight(object, NULL);
    }
}
}   // namespace ns_TESObjectLIGH_HandleOpenStart

// @f4 0x140320a20
namespace ns_TESObjectLIGH_HandleCloseStart {
extern "C" void TESObjectREFR_AddLight(void* object);

// src: reasoned name
struct Object
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
typedef void* (*VFunc)(void* self);

// src: reasoned name
void TESObjectLIGH_HandleCloseStart(void* self, Object* object)
{
    if (!object)
        return;

    if (((VFunc*)*(void***)object)[140](object))
        TESObjectREFR_AddLight(object);
}
}   // namespace ns_TESObjectLIGH_HandleCloseStart

// @f4 0x140321510
namespace ns_TESObjectLIGH_GetLightAttachNode {
struct SceneNode;
struct FixedString
{
    const char* text;
};

struct SceneOwner
{
    virtual ~SceneOwner();
    virtual void Update();
    virtual void Attach();
    virtual void Detach();
    virtual SceneNode* GetRoot();

    SceneNode* TESObjectLIGH_GetLightAttachNode();
};

struct FindNode
{
    SceneNode*& found;
    const FixedString& name;
    SceneOwner*& owner;
};

extern FixedString FixedStrings_strAttachLightOverride;
extern FixedString FixedStrings_strAttachLight;

void BSVisit_TraverseScenegraphNodes_lambda_94a5d1d5(SceneOwner* owner, const FindNode& visitor);

inline SceneNode* FindNamedNode(SceneOwner* owner, const FixedString& name)
{
    SceneNode* found = 0;
    FindNode visitor = { found, name, owner };
    BSVisit_TraverseScenegraphNodes_lambda_94a5d1d5(owner, visitor);
    return found;
}

SceneNode* SceneOwner::TESObjectLIGH_GetLightAttachNode()
{
    SceneNode* found = FindNamedNode(this, FixedStrings_strAttachLightOverride);
    if (!found)
        found = FindNamedNode(this, FixedStrings_strAttachLight);
    if (!found)
        return GetRoot();
    return found;
}
}   // namespace ns_TESObjectLIGH_GetLightAttachNode

// @f4 0x1403215c0
namespace ns_TESObjectLIGH_StopParticlesRecursive {
struct NiRTTI;
struct NiNode;
struct Geometry;

struct NiObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void* AsObjectGroup();
    virtual NiNode* AsNode();
    virtual void* AsSwitchNode();
    virtual void* AsFadeNode();
    virtual void* AsMultiBoundNode();
    virtual Geometry* AsGeometry();
};

struct Color
{
    float red;
    float green;
    float blue;
};

struct ShaderProperty : NiObject
{
    uint8_t propertyState[0xb0];
    Color* color;
};

struct NiAVObject : NiObject
{
    uint8_t sceneObjectState[0x120];
};

struct NiNode : NiAVObject
{
    struct ChildPointer
    {
        NiAVObject* object;
        NiAVObject* Get() const { return object; }
    };

    ChildPointer* children;
    uint16_t childCapacity;
    uint16_t childLimit;
    uint16_t childCount;
    uint16_t growthIncrement;
};

struct Geometry : NiAVObject
{
    void* vertexData;
    void* effectProperty;
    ShaderProperty* shaderProperty;
};

extern NiRTTI BSLightingShaderProperty_ms_RTTI;
extern Color NiColor_BLACK;

void TESObjectLIGH_StopParticlesRecursive(NiNode* node)
{
    for (uint32_t index = 0; index < node->childLimit; ++index)
    {
        NiAVObject* child = node->children[index].Get();
        if (child)
        {
            if (child->AsNode())
            {
                TESObjectLIGH_StopParticlesRecursive(static_cast<NiNode*>(child));
            }
            else if (child->AsGeometry())
            {
                ShaderProperty* property = static_cast<Geometry*>(child)->shaderProperty;
                if (property && property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
                {
                    *property->color = NiColor_BLACK;
                }
            }
        }
    }
}
}   // namespace ns_TESObjectLIGH_StopParticlesRecursive

// @f4 0x140321690
namespace ns_TESObjectLIGH_FixGravity {
// Does nothing (an empty override or callback).
void TESObjectLIGH_FixGravity()
{
}
}   // namespace ns_TESObjectLIGH_FixGravity

// @f4 0x1403216a0
namespace ns_TESObjectLIGH_Update_REFR_LIGHT {
void TESObjectLIGH_Update_NiPointer();

void TESObjectLIGH_Update_REFR_LIGHT(void)
{
    TESObjectLIGH_Update_NiPointer();
    return;
}
}   // namespace ns_TESObjectLIGH_Update_REFR_LIGHT

// @f4 0x140321b70
namespace ns_TESObjectLIGH_Activate {
struct Actor;
struct Target;
struct Context;

void BGSOpenCloseForm_HandleActivate(Actor* actor, Target* target);

struct CombatController {
    bool TESObjectLIGH_Activate(Actor* actor, Target* target, Context* context, uint32_t flags);
    bool TESBoundObject_Activate(Actor* actor, Target* target, Context* context, uint32_t flags);

    uint8_t unk000[0x154];
    bool IsEnabled() const { return (flags >> 1) & 1; }

    uint32_t flags;
};

// Prepares the target and evaluates it when enabled.
bool CombatController::TESObjectLIGH_Activate(Actor* actor, Target* target, Context* context, uint32_t flags) {
    BGSOpenCloseForm_HandleActivate(actor, target);
    if (!IsEnabled()) {
        return false;
    }
    return TESBoundObject_Activate(actor, target, context, flags);
}
}   // namespace ns_TESObjectLIGH_Activate

// @f4 0x140321d50
namespace ns_TESObjectLIGH_SaveGame {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe0];
	Membere0_Object ke0;
};

void TESForm_SaveGame();
void TESValueForm_SaveGame(void*, unsigned __int64);

void TESObjectLIGH_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	TESForm_SaveGame();
	TESValueForm_SaveGame(&apThis->ke0, auiArg1);
}
}   // namespace ns_TESObjectLIGH_SaveGame

// @f4 0x140321d90
namespace ns_TESObjectLIGH_LoadGame {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe0];
	Membere0_Object ke0;
};

void TESForm_LoadGame();
void TESValueForm_LoadGame(void*, unsigned __int64);

void TESObjectLIGH_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	TESForm_LoadGame();
	TESValueForm_LoadGame(&apThis->ke0, auiArg1);
}
}   // namespace ns_TESObjectLIGH_LoadGame

// @f4 0x140321dd0
namespace ns_TESObjectLIGH_GetEquipSlot {
extern void* LightEquipSlot_pForm;

void* TESObjectLIGH_GetEquipSlot()
{
    return LightEquipSlot_pForm;
}
}   // namespace ns_TESObjectLIGH_GetEquipSlot

// @f4 0x140321de0
namespace ns_TESObjectLIGH_SetEquipSlot {
// Does nothing (an empty override or callback).
void TESObjectLIGH_SetEquipSlot()
{
}
}   // namespace ns_TESObjectLIGH_SetEquipSlot

// @f4 0x140321df0
namespace ns_TESObjectLIGH_GetDesirability {
float TESObjectLIGH_GetDesirability()
{
    return 1e+02f;
}
}   // namespace ns_TESObjectLIGH_GetDesirability

// @f4 0x140321e00
namespace ns_TESObjectLIGH_FixGravityRecursive {
// Does nothing (an empty override or callback).
void TESObjectLIGH_FixGravityRecursive()
{
}
}   // namespace ns_TESObjectLIGH_FixGravityRecursive

// @f4 0x140322280
namespace ns_GetComponentsTESObjectLIGH {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class TESIcon : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class TESWeightForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESValueForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSOpenCloseForm
{
public:
    virtual ~BGSOpenCloseForm();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

// The first part of the class: up to the components this function returns.
class TESObjectLIGH :
    public TESBoundObject,
    public BGSModelMaterialSwap,
    public TESIcon,
    public BGSMessageIcon,
    public TESWeightForm,
    public TESValueForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPropertySheet,
    public BGSOpenCloseForm,
    public BGSKeywordForm
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_CMMS = 0x534d4d43,   // the model
    COMPONENT_ID_CDOF = 0x464f4443,   // the destruction data
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
    COMPONENT_ID_CPRS = 0x53525043,   // the property sheet
    COMPONENT_ID_CWGT = 0x54475743,   // the weight
    COMPONENT_ID_CVAL = 0x4c415643,   // the value
    COMPONENT_ID_CEQT = 0x54514543,   // the equip type
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a light, or null.
BaseFormComponent* GetComponentsLIGH(TESForm* form, unsigned int componentID)
{
    TESObjectLIGH* const item = static_cast<TESObjectLIGH*>(form);
    BaseFormComponent* component = 0;
    if (componentID == COMPONENT_ID_CMMS)
        component = static_cast<BGSModelMaterialSwap*>(item);
    else if (componentID == COMPONENT_ID_CDOF)
        component = static_cast<BGSDestructibleObjectForm*>(item);
    else if (componentID == COMPONENT_ID_CKWD)
        component = static_cast<BGSKeywordForm*>(item);
    else if (componentID == COMPONENT_ID_CPRS)
        component = static_cast<BGSPropertySheet*>(item);
    else if (componentID == COMPONENT_ID_CWGT)
        component = static_cast<TESWeightForm*>(item);
    else if (componentID == COMPONENT_ID_CVAL)
        component = static_cast<TESValueForm*>(item);
    else if (componentID == COMPONENT_ID_CEQT)
        component = static_cast<BGSEquipType*>(item);
    return component;
}
}   // namespace ns_GetComponentsTESObjectLIGH

// @f4 0x140322400
namespace ns_FindOrCreateNodeByName {
// Runs the operation with the context.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphNodes_lambda_94a5d1d5(void* aSelf, void** aContext);

// Runs the operation with a context holding the self pointer.
// src: reasoned name
void* FindOrCreateNodeByName(void* self, void* a2)
{
    void* result = NULL;
    void* context[3];
    context[0] = &result;
    context[1] = a2;
    context[2] = &self;
    BSVisit_TraverseScenegraphNodes_lambda_94a5d1d5(self, context);
    return result;
}
}   // namespace ns_FindOrCreateNodeByName

// @f4 0x140322460
namespace ns_TESLight_lambda_94a5d1d5_operator_call {
struct SceneObject;
struct LoadedNode;
struct ResourceName;
struct LoadContext;

struct ContextProvider;
struct ContextDispatch
{
    void* precedingMethods[4];
    LoadContext* (*getContext)(ContextProvider*);
};

struct ContextProvider
{
    const ContextDispatch* dispatch;
};

struct NodeVisitor
{
    LoadedNode** output;
    ResourceName* name;
    ContextProvider* const* provider;
};

LoadedNode* BSConnectPoint_FindOrCreateNode(SceneObject*, ResourceName*, const char*, LoadContext*, void*);

uint32_t TESLight_lambda_94a5d1d5_operator_call(NodeVisitor* visitor, SceneObject* object)
{
    uint32_t result = 0;
    if (object)
    {
        ContextProvider* provider = *visitor->provider;
        LoadContext* context = provider ? provider->dispatch->getContext(provider) : 0;
        *visitor->output = BSConnectPoint_FindOrCreateNode(object, visitor->name, 0, context, 0);
        if (*visitor->output)
            result = 1;
    }
    return result;
}
}   // namespace ns_TESLight_lambda_94a5d1d5_operator_call

// @f4 0x1403224f0
namespace ns_TESLight_lambda_53d87973_operator_call {
struct Resource;
struct ResourceRegistry;

struct ResourceManager
{
    uint8_t managerState[0x200];
    uint8_t registryStorage;
};

struct ResourceVisitor
{
    uint32_t category;
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(ResourceRegistry* registry, Resource* resource, uint32_t category);

bool TESLight_lambda_53d87973_operator_call(const ResourceVisitor* visitor, Resource* const* entry)
{
    Resource* resource = *entry;
    if (resource)
    {
        ResourceRegistry* registry = reinterpret_cast<ResourceRegistry*>(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->registryStorage);
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(registry, resource, visitor->category);
    }
    return false;
}
}   // namespace ns_TESLight_lambda_53d87973_operator_call

// @f4 0x140322570
namespace ns_TESLight_lambda_415731f3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLight_lambda_415731f3_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESLight_lambda_415731f3_operator_call

// @f4 0x1403225f0
namespace ns_TESLight_lambda_34742e90_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLight_lambda_34742e90_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESLight_lambda_34742e90_operator_call

// @f4 0x1403226c0
namespace ns_TESLight_lambda_8fc70e00_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLight_lambda_8fc70e00_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESLight_lambda_8fc70e00_operator_call

// @f4 0x140322710
namespace ns_TESLight_lambda_8fc70e00_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLight_lambda_8fc70e00_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESLight_lambda_8fc70e00_helper_func_cdecl

// @f4 0x140322790
namespace ns_TESLight_lambda_b6687659_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESLight_lambda_b6687659_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESLight_lambda_b6687659_operator_call

// @f4 0x1403227b0
namespace ns_TESLight_lambda_b6687659_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESLight_lambda_b6687659_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESLight_lambda_b6687659_helper_func_cdecl

// @f4 0x140322800
namespace ns_TESLight_lambda_36399d6b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLight_lambda_36399d6b_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESLight_lambda_36399d6b_operator_call

// @f4 0x140322850
namespace ns_TESLight_lambda_36399d6b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLight_lambda_36399d6b_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESLight_lambda_36399d6b_helper_func_cdecl

// @f4 0x140322940
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_fb7ea562 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_e4f676e7_lambda_63e47329(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_fb7ea562(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_e4f676e7_lambda_63e47329(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_fb7ea562

// @f4 0x1403229c0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_e4f676e7_lambda_63e47329 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_e4f676e7_lambda_63e47329(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_e4f676e7_lambda_63e47329(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_e4f676e7_lambda_63e47329

// @f4 0x140322aa0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLensFlare_DEFINED")
namespace ns_TESForm_InitItemTT_BGSLensFlare {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLensFlare_DEFINED
#define F4_FORM_REFERENCE_BGSLensFlare_DEFINED
class BGSLensFlare : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSLensFlare(FormReference<BGSLensFlare>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSLensFlare*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSLensFlare
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLensFlare_DEFINED")

// @f4 0x140322b20
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_94a5d1d5 {
// BSVisit_TraverseScenegraphNodes_lambda_94a5d1d5: walks a scene graph depth first. Each node is handed to TESLight_lambda_94a5d1d5_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t TESLight_lambda_94a5d1d5_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_94a5d1d5(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = TESLight_lambda_94a5d1d5_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_94a5d1d5(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_94a5d1d5

// @f4 0x140322be0
namespace ns_ConcreteFormFactory_TESObjectLIGH_34_ctor {
class TESForm;
class TESObjectLIGH;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectLIGH, 34>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(34, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectLIGH_34_ctor

// @f4 0x140322cf0
namespace ns_ConcreteFormFactory_TESObjectLIGH_34_dtor {
class TESForm;
class TESObjectLIGH;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectLIGH, 34>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(34);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectLIGH_34_dtor

// @f4 0x140322d60
namespace ns_NiPointer_BSLight_operator_assign_TESLight {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSLight_operator_assign_TESLight(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSLight_operator_assign_TESLight

// @f4 0x140322da0
namespace ns_SettingT_INISettingCollection_operator_assign_int {
void SettingHandlerMap_SettingUpdated(void*, int);

void* SettingT_INISettingCollection_operator_assign_int(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    SettingHandlerMap_SettingUpdated(apArg1, aArg2);
    return apArg1;
}
}   // namespace ns_SettingT_INISettingCollection_operator_assign_int

// @f4 0x140322dc0
namespace ns_SettingT_INISettingCollection_operator_assign_float {
struct FloatHolder {
    void* unk00;
    float value;
};

void SettingHandlerMap_SettingUpdated(FloatHolder* self);

FloatHolder* SettingT_INISettingCollection_operator_assign_float(FloatHolder* self, float value)
{
    self->value = value;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_operator_assign_float

// @f4 0x140322de0
namespace ns_Setting_operator_assign_int {
void SettingHandlerMap_SettingUpdated(void*, int);

void* Setting_operator_assign_int(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    SettingHandlerMap_SettingUpdated(apArg1, aArg2);
    return apArg1;
}
}   // namespace ns_Setting_operator_assign_int

// @f4 0x140322e70
namespace ns_TESForm_DefaultFormIDResolver_BGSLensFlare_operator_call {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSLensFlare_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t TESForm_DefaultFormIDResolver_BGSLensFlare_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSLensFlare_RTTI_Type_Descriptor), 0);
    return callResult2;
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSLensFlare_operator_call

// @f4 0x140322f30
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectLIGH_34_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectLIGH;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectLIGH, 34>* ConcreteFormFactory_TESObjectLIGH_34_scalar_deleting_dtor(ConcreteFormFactory<TESObjectLIGH, 34>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectLIGH, 34>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectLIGH_34_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140322fa0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectLIGH;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectLIGH, 34>* ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_scalar_deleting_dtor(ConcreteFormFactory<TESObjectLIGH, 34>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectLIGH, 34>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140323010
namespace ns_BGSOpenCloseForm_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSOpenCloseForm_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSOpenCloseForm_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSOpenCloseForm_vftable;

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
}   // namespace ns_BGSOpenCloseForm_scalar_deleting_dtor

// @f4 0x140323060
namespace ns_TESObjectLIGH_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct TESObjectLIGH;  // src: PDB 1.10.155

void TESObjectLIGH_dtor(TESObjectLIGH* self);                      // TESObjectLIGH::~TESObjectLIGH  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool shouldFree); // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);           // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// TESObjectLIGH::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
TESObjectLIGH* TESObjectLIGH_scalar_deleting_dtor(TESObjectLIGH* self, int flags)
{
    TESObjectLIGH_dtor(self);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_TESObjectLIGH_scalar_deleting_dtor

// @f4 0x1403230c0
namespace ns_ConcreteFormFactory_TESObjectLIGH_34_Create {
class MemoryManager;
class TESObjectLIGH;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectLIGH* TESObjectLIGH_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectLIGH, static_cast<ENUM_FORM_ID>(34)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectLIGH* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectLIGH* ConcreteFormFactory<TESObjectLIGH, static_cast<ENUM_FORM_ID>(34)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x1c0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectLIGH_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectLIGH_34_Create

// @f4 0x1403231e0
namespace ns_ConcreteFormFactory_TESObjectLIGH_34_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectLIGH factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectLIGHFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x22);
}
}   // namespace ns_ConcreteFormFactory_TESObjectLIGH_34_GetFormID

// @f4 0x1403231f0
namespace ns_ConcreteFormFactory_TESObjectLIGH_34_GetFormName {
class TESObjectLIGHFactory
{
public:
    virtual ~TESObjectLIGHFactory();
    virtual const char* ConcreteFormFactory_TESObjectLIGH_34_GetFormName() const;

private:
    const char* formName;
};

const char* TESObjectLIGHFactory::ConcreteFormFactory_TESObjectLIGH_34_GetFormName() const
{
    return formName;
}
}   // namespace ns_ConcreteFormFactory_TESObjectLIGH_34_GetFormName

// @f4 0x140323200
namespace ns_TESObjectLIGH_GetHemiShadow {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetHemiShadow(Obj* self) { return (self->m_value >> 11) & 1; }
}   // namespace ns_TESObjectLIGH_GetHemiShadow

// @f4 0x140323210
namespace ns_TESObjectLIGH_GetIgnoreRim {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetIgnoreRim(Obj* self) { return (self->m_value >> 19) & 1; }
}   // namespace ns_TESObjectLIGH_GetIgnoreRim

// @f4 0x140323220
namespace ns_TESObjectLIGH_GetIgnoreRoughness {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetIgnoreRoughness(Obj* self) { return (self->m_value >> 18) & 1; }
}   // namespace ns_TESObjectLIGH_GetIgnoreRoughness

// @f4 0x140323230
namespace ns_TESObjectLIGH_GetLensFlare {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

void* TESObjectLIGH_GetLensFlare(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectLIGH_GetLensFlare

// @f4 0x140323240
namespace ns_TESObjectLIGH_GetNearDistance {
struct Obj {
    char m_pad_0x0[0x160];
    float m_value;
};

float TESObjectLIGH_GetNearDistance(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectLIGH_GetNearDistance

// @f4 0x140323250
namespace ns_TESObjectREFR_GetNoLandLighting {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESObjectREFR_GetNoLandLighting(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 17);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESObjectREFR_GetNoLandLighting

// @f4 0x140323260
namespace ns_TESObjectREFR_GetNoWaterLighting {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESObjectREFR_GetNoWaterLighting(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 8);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESObjectREFR_GetNoWaterLighting

// @f4 0x140323270
namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectLIGH factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectLIGHFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_GetObjectCategory

// @f4 0x140323280
namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_GetObjectName

// @f4 0x140323290
namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectLIGH factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(6);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_GetObjectType

// @f4 0x1403232a0
namespace ns_TESObjectLIGH_GetOmniShadow {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetOmniShadow(Obj* self) { return (self->m_value >> 12) & 1; }
}   // namespace ns_TESObjectLIGH_GetOmniShadow

// @f4 0x1403232b0
namespace ns_TESObjectLIGH_GetPortalStrict {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetPortalStrict(Obj* self) { return (self->m_value >> 13) & 1; }
}   // namespace ns_TESObjectLIGH_GetPortalStrict

// @f4 0x1403232c0
namespace ns_TESObjectLIGH_GetPulse {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetPulse(Obj* self) { return (self->m_value >> 7) & 1; }
}   // namespace ns_TESObjectLIGH_GetPulse

// @f4 0x1403232d0
namespace ns_TESObjectLIGH_GetPulseSlow {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetPulseSlow(Obj* self) { return (self->m_value >> 8) & 1; }
}   // namespace ns_TESObjectLIGH_GetPulseSlow

// @f4 0x1403232e0
namespace ns_TESObjectLIGH_GetSpecular {
struct Object;

struct Object
{
	char pad00[0x154];
	unsigned int u154;
};

unsigned int TESObjectLIGH_GetSpecular(Object* apThis)
{

	return ~(apThis->u154 >> 0xf) & 1;
}
}   // namespace ns_TESObjectLIGH_GetSpecular

// @f4 0x1403232f0
namespace ns_TESObjectLIGH_GetSpotNonShadow {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetSpotNonShadow(Obj* self) { return (self->m_value >> 14) & 1; }
}   // namespace ns_TESObjectLIGH_GetSpotNonShadow

// @f4 0x140323300
namespace ns_TESObjectLIGH_GetSpotShadow {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned TESObjectLIGH_GetSpotShadow(Obj* self) { return (self->m_value >> 10) & 1; }
}   // namespace ns_TESObjectLIGH_GetSpotShadow

// @f4 0x140323310
namespace ns_NiSinCosQ {
struct ImageLayout
{
    uint8_t unknown000[0x5c09030];
    uint32_t unknown5c09030[0x200];
    uint32_t unknown5c09830[0x200];
};

extern float real_44000000;
extern float NI_TWO_PI_TESLight;
extern ImageLayout lambda_1472f570_operator_call_helper;

void NiSinCosQ(float value, uint32_t* firstResult, uint32_t* secondResult)
{
    int32_t index = (int32_t)(real_44000000 / NI_TWO_PI_TESLight * value) & 0x1ff;
    *firstResult = lambda_1472f570_operator_call_helper.unknown5c09030[index];
    *secondResult = lambda_1472f570_operator_call_helper.unknown5c09830[index];
}
}   // namespace ns_NiSinCosQ

// @f4 0x140323350
namespace ns_NiSinQ {
extern float real_44000000;
extern float NI_TWO_PI_TESLight;
extern float s_fSinTableA[];

float NiSinQ(float value)
{
    return s_fSinTableA[(int)(real_44000000 / NI_TWO_PI_TESLight * value) & 0x1ff];
}
}   // namespace ns_NiSinQ

// @f4 0x140323380
namespace ns_FixedStrings_QAttachLightOverride {
// src: reasoned name

extern unsigned char FixedStrings_strAttachLightOverride[];

void* FixedStrings_QAttachLightOverride()
{
    return FixedStrings_strAttachLightOverride;
}
}   // namespace ns_FixedStrings_QAttachLightOverride

// @f4 0x140323390
namespace ns_TESObjectLIGH_QGodRayNearClipDistance {
struct Obj {
    char m_pad_0x0[0x17c];
    float m_value;
};

float TESObjectLIGH_QGodRayNearClipDistance(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectLIGH_QGodRayNearClipDistance

// @f4 0x1403233a0
namespace ns_TESObjectLIGH_QGodRays {
struct Obj {
    char m_pad_0x0[0x1b8];
    void* m_value;
};

void* TESObjectLIGH_QGodRays(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectLIGH_QGodRays

// @f4 0x1403233b0
namespace ns_BGSGodRays_QIntensity {
// BGSGodRays_QIntensity: float getter at offset 0x44.
// src: reasoned â€” movss getter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    int pad40;
    float value;
};
float BGSGodRays_QIntensity(Self* self) { return self->value; }
}   // namespace ns_BGSGodRays_QIntensity

// @f4 0x1403233c0
namespace ns_FixedStrings_QTorchFire {
// src: reasoned name

extern unsigned char FixedStrings_strTorchFire[];

void* FixedStrings_QTorchFire()
{
    return FixedStrings_strTorchFire;
}
}   // namespace ns_FixedStrings_QTorchFire

// @f4 0x1403233d0
namespace ns_NiLight_SetAmbientColor {
// NiLight_SetAmbientColor: copies the given three floats (a point) into +0x120.
// src: reasoned (name unknown)
struct Point3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    Point3 point;  // 120

    void NiLight_SetAmbientColor(const Point3& a_point);
};

void Object::NiLight_SetAmbientColor(const Point3& a_point)
{
    point = a_point;
}
}   // namespace ns_NiLight_SetAmbientColor

// @f4 0x1403233f0
namespace ns_NiPointLight_SetAnimOffsets {
struct Object;

struct Object
{
	char pad00[0x17c];
	float f17c;
	float f180;
	float f184;
};

void NiPointLight_SetAnimOffsets(Object* apThis, float afArg1, float afArg2, float afArg3)
{
	apThis->f17c = afArg1;
	apThis->f180 = afArg2;
	apThis->f184 = afArg3;
}
}   // namespace ns_NiPointLight_SetAnimOffsets

// @f4 0x140323410
namespace ns_NiPointLight_SetConstantAttenuation {
struct Object
{
    char pad00[0x170];
    float value;                // 0x170

    void NiPointLight_SetConstantAttenuation(float v);
};

void Object::NiPointLight_SetConstantAttenuation(float v)
{
    value = v;
}
}   // namespace ns_NiPointLight_SetConstantAttenuation

// @f4 0x140323420
namespace ns_NiLight_SetDiffuseColor {
// NiLight_SetDiffuseColor: copies the given three floats (a point) into +0x12C.
// src: reasoned (name unknown)
struct Point3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint32_t unk128;  // 128
    Point3 point;  // 12C

    void NiLight_SetDiffuseColor(const Point3& a_point);
};

void Object::NiLight_SetDiffuseColor(const Point3& a_point)
{
    point = a_point;
}
}   // namespace ns_NiLight_SetDiffuseColor

// @f4 0x140323440
namespace ns_NiLight_SetDimmer {
// NiLight_SetDimmer: sets the float at +0x144.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint32_t unk140;  // 140
    float    value;  // 144

    void NiLight_SetDimmer(float a_value);
};

void Object::NiLight_SetDimmer(float a_value)
{
    value = a_value;
}
}   // namespace ns_NiLight_SetDimmer

// @f4 0x140323450
namespace ns_TESObjectLIGH_SetDynamic {
// TESObjectLIGH_SetDynamic: sets or clears flag 0x1 of the flags at +0x154.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint32_t unk150;  // 150
    uint32_t flags;  // 154

    void TESObjectLIGH_SetDynamic(bool a_set);
};

void Object::TESObjectLIGH_SetDynamic(bool a_set)
{
    if (a_set) {
        flags |= 0x1;
    } else {
        flags &= ~0x1u;
    }
}
}   // namespace ns_TESObjectLIGH_SetDynamic

// @f4 0x140323470
namespace ns_NiTexture_SetFlag {
struct FlagHolder
{
    char pad00[0x18];
    uint32_t flags;     // 0x18

    void NiTexture_SetFlag(uint32_t mask, bool set);
};

// Sets or clears the given flag bits.
void FlagHolder::NiTexture_SetFlag(uint32_t mask, bool set)
{
    if (set)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_NiTexture_SetFlag

// @f4 0x140323480
namespace ns_NiPointLight_SetLinearAttenuation {
// NiPointLight_SetLinearAttenuation: sets the float at +0x174.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint32_t unk170;  // 170
    float    value;  // 174

    void NiPointLight_SetLinearAttenuation(float a_value);
};

void Object::NiPointLight_SetLinearAttenuation(float a_value)
{
    value = a_value;
}
}   // namespace ns_NiPointLight_SetLinearAttenuation

// @f4 0x140323490
namespace ns_TESObjectLIGH_SetSound {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void TESObjectLIGH_SetSound(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_TESObjectLIGH_SetSound

// @f4 0x1403234a0
namespace ns_NiLight_SetSpecularColor {
// NiLight_SetSpecularColor: copies the given three floats (a point) into +0x138.
// src: reasoned (name unknown)
struct Point3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    Point3 point;  // 138

    void NiLight_SetSpecularColor(const Point3& a_point);
};

void Object::NiLight_SetSpecularColor(const Point3& a_point)
{
    point = a_point;
}
}   // namespace ns_NiLight_SetSpecularColor

// @f4 0x1403234c0
namespace ns_NiPointer_NiLight_getPtr {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_NiLight_getPtr(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_NiLight_getPtr

// @f4 0x1429c4230
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLight {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLight();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLight() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLight);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLight

// @f4 0x1429c4260
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESLight {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESLight(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESLight

// @f4 0x1429c4270
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLight {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLight;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLight(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLight

// @f4 0x1429c4280
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESLight {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESLight;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESLight(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESLight

// @f4 0x1429c4290
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLight {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLight;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLight(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLight

// @f4 0x1429c42a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESLight {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESLight;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESLight(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESLight

// @f4 0x1429c42b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESLight {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESLight;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESLight(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESLight

// @f4 0x1429c42c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLight {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLight;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLight(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLight

// @f4 0x1429c42d0
namespace ns_init_ATTENUATION_SETTINGS_bOutQuadInLin {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting ATTENUATION_SETTINGS_bOutQuadInLin;   // INISetting "bOutQuadInLin:bLightAttenuation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_ATTENUATION_SETTINGS_bOutQuadInLin();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bOutQuadInLin:bLightAttenuation": registers it with the INISettingCollection.
// src: STRING "bOutQuadInLin:bLightAttenuation" (the key of the setting at ATTENUATION_SETTINGS_bOutQuadInLin)
void InitINISetting_bOutQuadInLin_bLightAttenuation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&ATTENUATION_SETTINGS_bOutQuadInLin);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_ATTENUATION_SETTINGS_bOutQuadInLin);
}
}   // namespace ns_init_ATTENUATION_SETTINGS_bOutQuadInLin

// @f4 0x1429c4330
namespace ns_init_ATTENUATION_SETTINGS_eLinearMethod {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting ATTENUATION_SETTINGS_eLinearMethod;   // INISetting "uLinearMethod:bLightAttenuation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_ATTENUATION_SETTINGS_eLinearMethod();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uLinearMethod:bLightAttenuation": registers it with the INISettingCollection.
// src: STRING "uLinearMethod:bLightAttenuation" (the key of the setting at ATTENUATION_SETTINGS_eLinearMethod)
void InitINISetting_uLinearMethod_bLightAttenuation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&ATTENUATION_SETTINGS_eLinearMethod);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_ATTENUATION_SETTINGS_eLinearMethod);
}
}   // namespace ns_init_ATTENUATION_SETTINGS_eLinearMethod

// @f4 0x1429c4390
namespace ns_init_ATTENUATION_SETTINGS_eQuadraticMethod {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting ATTENUATION_SETTINGS_eQuadraticMethod;   // INISetting "uQuadraticMethod:bLightAttenuation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_ATTENUATION_SETTINGS_eQuadraticMethod();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uQuadraticMethod:bLightAttenuation": registers it with the INISettingCollection.
// src: STRING "uQuadraticMethod:bLightAttenuation" (the key of the setting at ATTENUATION_SETTINGS_eQuadraticMethod)
void InitINISetting_uQuadraticMethod_bLightAttenuation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&ATTENUATION_SETTINGS_eQuadraticMethod);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_ATTENUATION_SETTINGS_eQuadraticMethod);
}
}   // namespace ns_init_ATTENUATION_SETTINGS_eQuadraticMethod

// @f4 0x1429c43f0
namespace ns_init_ATTENUATION_SETTINGS_fConstantValue {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ATTENUATION_SETTINGS_fConstantValue;
void DestroyINISetting_fConstantValue_bLightAttenuation();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fConstantValue:bLightAttenuation"
void InitINISetting_fConstantValue_bLightAttenuation()
{
    INISettingCollection::Register(&ATTENUATION_SETTINGS_fConstantValue, 0.0f);
    atexit_atonexit(DestroyINISetting_fConstantValue_bLightAttenuation);
}
}   // namespace ns_init_ATTENUATION_SETTINGS_fConstantValue

// @f4 0x1429c4460
namespace ns_init_ATTENUATION_SETTINGS_fLinearRadiusMult {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ATTENUATION_SETTINGS_fLinearRadiusMult;
void DestroyINISetting_fLinearRadiusMult_bLightAttenuation();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fLinearRadiusMult:bLightAttenuation"
void InitINISetting_fLinearRadiusMult_bLightAttenuation()
{
    INISettingCollection::Register(&ATTENUATION_SETTINGS_fLinearRadiusMult, 1.0f);
    atexit_atonexit(DestroyINISetting_fLinearRadiusMult_bLightAttenuation);
}
}   // namespace ns_init_ATTENUATION_SETTINGS_fLinearRadiusMult

// @f4 0x1429c44d0
namespace ns_init_ATTENUATION_SETTINGS_fLinearValue {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ATTENUATION_SETTINGS_fLinearValue;
void DestroyINISetting_fLinearValue_bLightAttenuation();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fLinearValue:bLightAttenuation"
void InitINISetting_fLinearValue_bLightAttenuation()
{
    INISettingCollection::Register(&ATTENUATION_SETTINGS_fLinearValue, 3.0f);
    atexit_atonexit(DestroyINISetting_fLinearValue_bLightAttenuation);
}
}   // namespace ns_init_ATTENUATION_SETTINGS_fLinearValue

// @f4 0x1429c4540
namespace ns_init_ATTENUATION_SETTINGS_fQuadraticRadiusMult {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ATTENUATION_SETTINGS_fQuadraticRadiusMult;
void DestroyINISetting_fQuadraticRadiusMult_bLightAttenuation();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fQuadraticRadiusMult:bLightAttenuation"
void InitINISetting_fQuadraticRadiusMult_bLightAttenuation()
{
    INISettingCollection::Register(&ATTENUATION_SETTINGS_fQuadraticRadiusMult, 1.0f);
    atexit_atonexit(DestroyINISetting_fQuadraticRadiusMult_bLightAttenuation);
}
}   // namespace ns_init_ATTENUATION_SETTINGS_fQuadraticRadiusMult

// @f4 0x1429c45b0
namespace ns_init_ATTENUATION_SETTINGS_fQuadraticValue {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting ATTENUATION_SETTINGS_fQuadraticValue;
void DestroyINISetting_fQuadraticValue_bLightAttenuation();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fQuadraticValue:bLightAttenuation"
void InitINISetting_fQuadraticValue_bLightAttenuation()
{
    INISettingCollection::Register(&ATTENUATION_SETTINGS_fQuadraticValue, 16.0f);
    atexit_atonexit(DestroyINISetting_fQuadraticValue_bLightAttenuation);
}
}   // namespace ns_init_ATTENUATION_SETTINGS_fQuadraticValue

// @f4 0x1429c4620
namespace ns_init_DEG_15_TESLight {
extern float DEG_1_TESLight;
extern float real_41700000;
extern float DEG_15_TESLight;

void init_DEG_15_TESLight()
{
	DEG_15_TESLight = real_41700000 * DEG_1_TESLight;
}
}   // namespace ns_init_DEG_15_TESLight

// @f4 0x1429c4640
namespace ns_init_DEG_1_TESLight {
extern float DEG_TO_RAD_TESLight;
extern float DEG_1_TESLight;

void init_DEG_1_TESLight()
{
    DEG_1_TESLight = DEG_TO_RAD_TESLight;
}
}   // namespace ns_init_DEG_1_TESLight

// @f4 0x1429c4660
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESLight {
extern unsigned char EmptyIdentifierSC_TESLight[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESLight()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESLight, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESLight

// @f4 0x1429c4670
namespace ns_init_LightBoxLink_DO {
extern unsigned char LightBoxLink_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_LightBoxLink_DO();

void init_LightBoxLink_DO()
{
    BGSDefaultObject_ctor(LightBoxLink_DO, "LightBoxLink_DO", 4, "Keyword for linking a light to a light box");
    atexit_atonexit(atexit_LightBoxLink_DO);
}
}   // namespace ns_init_LightBoxLink_DO

// @f4 0x1429c46b0
namespace ns_init_LightEquipSlot {
extern unsigned char LightEquipSlot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_LightEquipSlot();

void init_LightEquipSlot()
{
    BGSDefaultObject_ctor(LightEquipSlot, "Light Equip Slot", 0x7c, "Default Equip Slot for lights");
    atexit_atonexit(atexit_LightEquipSlot);
}
}   // namespace ns_init_LightEquipSlot

// @f4 0x1429c46f0
namespace ns_init_TESObjectLIGHregister {
extern unsigned char TESObjectLIGHregister[];

typedef void (*GetComponentsFunc)(void*, unsigned int);

void __fastcall RegisterComponentAccessFunction_ctor(void* a1, unsigned char a2, GetComponentsFunc a3);
void GetComponentsTESObjectLIGH(void);

void __fastcall init_TESObjectLIGHregister(void)
{
    RegisterComponentAccessFunction_ctor(TESObjectLIGHregister, 0x22u, (GetComponentsFunc)GetComponentsTESObjectLIGH);
}
}   // namespace ns_init_TESObjectLIGHregister

// @f4 0x1429c4710
namespace ns_init_bAttenuationInitialized {
extern unsigned char bAttenuationInitialized;
unsigned char GetAttenuationSettings();

void init_bAttenuationInitialized()
{
    bAttenuationInitialized = GetAttenuationSettings();
}
}   // namespace ns_init_bAttenuationInitialized

// @f4 0x1429c4850
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESLight {
extern float fHk2BSScaleSC_TESLight;
extern float fBS2HkScaleSC_TESLight;

float init_bhkConvert_fBS2HkScaleSC_TESLight()
{
    fBS2HkScaleSC_TESLight = 1.0f / fHk2BSScaleSC_TESLight;
    return 1.0f / fHk2BSScaleSC_TESLight;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESLight

// @f4 0x1429c4870
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLight {
extern float DEG_15_TESLight;
extern float fMaxAngleToConsiderForwardC_TESLight;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLight()
{
    fMaxAngleToConsiderForwardC_TESLight = DEG_15_TESLight;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLight

// @f4 0x1429c4890
namespace ns_init_Movement_Constants_fSmallAngleS_TESLight {
extern float DEG_1_TESLight;
extern float fSmallAngleS_TESLight;

void init_Movement_Constants_fSmallAngleS_TESLight()
{
    fSmallAngleS_TESLight = DEG_1_TESLight;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESLight

// @f4 0x1429c48b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESLight {
extern float DEG_1_TESLight;
extern float fSmallAngleSpeedS_TESLight;

void init_Movement_Constants_fSmallAngleSpeedS_TESLight()
{
    fSmallAngleSpeedS_TESLight = DEG_1_TESLight;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESLight

// @f4 0x1429c48d0
namespace ns_init_sLightFactory {
extern void* sLightFactory;
extern void* ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLightFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLightFactory()
{
	IFormFactory_RegisterFormFactory(0x22, &sLightFactory);
	sLightFactory = ConcreteObjectFormFactory_TESObjectLIGH_34_6_3_vftable;
	atexit_atonexit(atexit_sLightFactory);
}
}   // namespace ns_init_sLightFactory

// @f4 0x1429c4900
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESLight {
extern "C" float fBS2HkScaleSC_TESLight;
extern "C" float vBS2HkScaleSC_TESLight;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESLight;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESLight;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESLight()
{
    float v = fBS2HkScaleSC_TESLight;
    vBS2HkScaleSC_TESLight = v;
    vBS2HkScaleSC_m128_f32_1_TESLight = v;
    vBS2HkScaleSC_m128_f32_2_TESLight = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESLight

// @f4 0x1429c4930
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESLight {
extern "C" float fHk2BSScaleSC_TESLight;
extern "C" float vHk2BSScaleSC_TESLight;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESLight;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESLight;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESLight()
{
    float v = fHk2BSScaleSC_TESLight;
    vHk2BSScaleSC_TESLight = v;
    vHk2BSScaleSC_m128_f32_1_TESLight = v;
    vHk2BSScaleSC_m128_f32_2_TESLight = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESLight

// @f4 0x142b64310
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLight {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLight

// @f4 0x142b64370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESLight

// @f4 0x142b64380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESLight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESLight

// @f4 0x142b64390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESLight

// @f4 0x142b643a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESLight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESLight

// @f4 0x142b643b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESLight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESLight

// @f4 0x142b643c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESLight

// @f4 0x142b643d0
namespace ns_atexit_ATTENUATION_SETTINGS_bOutQuadInLin {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bOutQuadInLin:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_bOutQuadInLin;

// Exit-time destructor of the INI setting "bOutQuadInLin:bLightAttenuation".  src: STRING "bOutQuadInLin:bLightAttenuation" (the setting's key)
void DestroyINISetting_bOutQuadInLin_bLightAttenuation()
{
    ATTENUATION_SETTINGS_bOutQuadInLin.~SettingT();
}
}   // namespace ns_atexit_ATTENUATION_SETTINGS_bOutQuadInLin

// @f4 0x142b64410
namespace ns_atexit_ATTENUATION_SETTINGS_eLinearMethod {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uLinearMethod:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_eLinearMethod;

// Exit-time destructor of the INI setting "uLinearMethod:bLightAttenuation".  src: STRING "uLinearMethod:bLightAttenuation" (the setting's key)
void DestroyINISetting_uLinearMethod_bLightAttenuation()
{
    ATTENUATION_SETTINGS_eLinearMethod.~SettingT();
}
}   // namespace ns_atexit_ATTENUATION_SETTINGS_eLinearMethod

// @f4 0x142b64450
namespace ns_atexit_ATTENUATION_SETTINGS_eQuadraticMethod {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uQuadraticMethod:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_eQuadraticMethod;

// Exit-time destructor of the INI setting "uQuadraticMethod:bLightAttenuation".  src: STRING "uQuadraticMethod:bLightAttenuation" (the setting's key)
void DestroyINISetting_uQuadraticMethod_bLightAttenuation()
{
    ATTENUATION_SETTINGS_eQuadraticMethod.~SettingT();
}
}   // namespace ns_atexit_ATTENUATION_SETTINGS_eQuadraticMethod

// @f4 0x142b64490
namespace ns_atexit_ATTENUATION_SETTINGS_fConstantValue {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fConstantValue:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fConstantValue;

// Exit-time destructor of the INI setting "fConstantValue:bLightAttenuation".  src: STRING "fConstantValue:bLightAttenuation" (the setting's key)
void DestroyINISetting_fConstantValue_bLightAttenuation()
{
    ATTENUATION_SETTINGS_fConstantValue.~SettingT();
}
}   // namespace ns_atexit_ATTENUATION_SETTINGS_fConstantValue

// @f4 0x142b644d0
namespace ns_atexit_ATTENUATION_SETTINGS_fLinearRadiusMult {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLinearRadiusMult:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fLinearRadiusMult;

// Exit-time destructor of the INI setting "fLinearRadiusMult:bLightAttenuation".  src: STRING "fLinearRadiusMult:bLightAttenuation" (the setting's key)
void DestroyINISetting_fLinearRadiusMult_bLightAttenuation()
{
    ATTENUATION_SETTINGS_fLinearRadiusMult.~SettingT();
}
}   // namespace ns_atexit_ATTENUATION_SETTINGS_fLinearRadiusMult

// @f4 0x142b64510
namespace ns_atexit_ATTENUATION_SETTINGS_fLinearValue {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLinearValue:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fLinearValue;

// Exit-time destructor of the INI setting "fLinearValue:bLightAttenuation".  src: STRING "fLinearValue:bLightAttenuation" (the setting's key)
void DestroyINISetting_fLinearValue_bLightAttenuation()
{
    ATTENUATION_SETTINGS_fLinearValue.~SettingT();
}
}   // namespace ns_atexit_ATTENUATION_SETTINGS_fLinearValue

// @f4 0x142b64550
namespace ns_atexit_ATTENUATION_SETTINGS_fQuadraticRadiusMult {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fQuadraticRadiusMult:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fQuadraticRadiusMult;

// Exit-time destructor of the INI setting "fQuadraticRadiusMult:bLightAttenuation".  src: STRING "fQuadraticRadiusMult:bLightAttenuation" (the setting's key)
void DestroyINISetting_fQuadraticRadiusMult_bLightAttenuation()
{
    ATTENUATION_SETTINGS_fQuadraticRadiusMult.~SettingT();
}
}   // namespace ns_atexit_ATTENUATION_SETTINGS_fQuadraticRadiusMult

// @f4 0x142b64590
namespace ns_atexit_ATTENUATION_SETTINGS_fQuadraticValue {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fQuadraticValue:bLightAttenuation".
extern SettingT<INISettingCollection> ATTENUATION_SETTINGS_fQuadraticValue;

// Exit-time destructor of the INI setting "fQuadraticValue:bLightAttenuation".  src: STRING "fQuadraticValue:bLightAttenuation" (the setting's key)
void DestroyINISetting_fQuadraticValue_bLightAttenuation()
{
    ATTENUATION_SETTINGS_fQuadraticValue.~SettingT();
}
}   // namespace ns_atexit_ATTENUATION_SETTINGS_fQuadraticValue

// @f4 0x142b645d0
namespace ns_atexit_LightBoxLink_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LightBoxLink_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_LightBoxLink_DO() { BGSDefaultObject_dtor(&LightBoxLink_DO); }
}   // namespace ns_atexit_LightBoxLink_DO

// @f4 0x142b645e0
namespace ns_atexit_LightEquipSlot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LightEquipSlot;
void BGSDefaultObject_dtor(void *object);

void atexit_LightEquipSlot() { BGSDefaultObject_dtor(&LightEquipSlot); }
}   // namespace ns_atexit_LightEquipSlot
