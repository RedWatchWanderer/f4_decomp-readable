// Functions of game/magic/LightEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x140c61830
namespace ns_LightEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool LightEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_LightEffect_lambda_3917b636_operator_call

// @f4 0x140c61880
namespace ns_LightEffect_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool LightEffect_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_LightEffect_lambda_4b841932_operator_call

// @f4 0x140c618d0
namespace ns_LightEffect_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	volatile unsigned __int64 uiValue;
};
extern void* LightEffect_vftable[];
void ActiveEffect_ctor(Object* apThis);

Object* LightEffect_ctor(Object* apThis)
{
	ActiveEffect_ctor(apThis);
	apThis->pVtable = LightEffect_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_LightEffect_ctor

// @f4 0x140c61910
namespace ns_LightEffect_Instantiate {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct LightEffect {
    void* volatile vtable;
    uint8_t pad[0x90];
    void* volatile m98;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char LightEffect_vftable[];
extern __declspec(thread) int etMemContextS;
void ActiveEffect_ctor(void*, void*, void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

LightEffect* LightEffect_Instantiate(void* apActor, void* apMagicItem, void* apEffectItem)
{
    ContextGuard guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    LightEffect* obj = (LightEffect*)MemoryManager_Instance_cbuffer.Allocate(0xa0, 0, false);
    if (obj)
    {
        ActiveEffect_ctor(obj, apActor, apMagicItem, apEffectItem);
        obj->vtable = (void*)LightEffect_vftable;
        obj->m98 = 0;
        return obj;
    }
    return obj;
}
}   // namespace ns_LightEffect_Instantiate

// @f4 0x140c619e0
namespace ns_LightEffect_SwitchAttachedRoot {
struct TargetNode {
    virtual void vf00() throw() {}
    virtual void vf08() throw() {}
    virtual void vf10() throw() {}
    virtual void vf18() throw() {}
    virtual void vf20() throw() {}
    virtual void vf28() throw() {}
    virtual void vf30() throw() {}
    virtual void vf38() throw() {}
    virtual void vf40() throw() {}
    virtual void vf48() throw() {}
    virtual void vf50() throw() {}
    virtual void vf58() throw() {}
    virtual void vf60() throw() {}
    virtual void vf68() throw() {}
    virtual void vf70() throw() {}
    virtual void vf78() throw() {}
    virtual void vf80() throw() {}
    virtual void vf88() throw() {}
    virtual void vf90() throw() {}
    virtual void vf98() throw() {}
    virtual void vfa0() throw() {}
    virtual void vfa8() throw() {}
    virtual void vfb0() throw() {}
    virtual void vfb8() throw() {}
    virtual void vfc0() throw() {}
    virtual void vfc8() throw() {}
    virtual void vfd0() throw() {}
    virtual void vfd8() throw() {}
    virtual void vfe0() throw() {}
    virtual void vfe8() throw() {}
    virtual void vff0() throw() {}
    virtual void vff8() throw() {}
    virtual void vf100() throw() {}
    virtual void vf108() throw() {}
    virtual void vf110() throw() {}
    virtual void vf118() throw() {}
    virtual void vf120() throw() {}
    virtual void vf128() throw() {}
    virtual void vf130() throw() {}
    virtual void vf138() throw() {}
    virtual void vf140() throw() {}
    virtual void vf148() throw() {}
    virtual void vf150() throw() {}
    virtual void vf158() throw() {}
    virtual void vf160() throw() {}
    virtual void vf168() throw() {}
    virtual void vf170() throw() {}
    virtual void vf178() throw() {}
    virtual void vf180() throw() {}
    virtual void vf188() throw() {}
    virtual void vf190() throw() {}
    virtual void vf198() throw() {}
    virtual void vf1a0() throw() {}
    virtual void vf1a8() throw() {}
    virtual void vf1b0() throw() {}
    virtual void vf1b8() throw() {}
    virtual void vf1c0() throw() {}
    virtual void vf1c8() throw() {}
    virtual void Attach(void* obj, bool flag) throw() {}
};

struct HitEffect {
    virtual void vf00() throw() {}
    virtual void vf08() throw() {}
    virtual void vf10() throw() {}
    virtual void vf18() throw() {}
    virtual TargetNode* GetNode() throw() { return nullptr; }
};

void* MagicTarget_GetTargetAsActor(void* p) throw();
void ActiveEffect_ForEachHitEffect(void* self, void* visitor) throw();

extern char AttachLightHitEffectVisitor_vftable[];
extern char ActiveEffect_ForEachHitEffectVisitor_vftable[];

struct AttachLightHitEffectVisitor {
    void* vftable;
    void* unk08;
    HitEffect* unk10;
    bool unk18;

    AttachLightHitEffectVisitor(void* a) : vftable(AttachLightHitEffectVisitor_vftable), unk08(a), unk10(nullptr), unk18(true) {}
    ~AttachLightHitEffectVisitor() throw() { vftable = ActiveEffect_ForEachHitEffectVisitor_vftable; }
};

class ActiveEffect {
public:
    void LightEffect_SwitchAttachedRoot(void* unused, void* arg3);
};

void ActiveEffect::LightEffect_SwitchAttachedRoot(void* unused, void* arg3)
{
    void* p58 = *(void**)((uint8_t*)this + 0x58);
    if (p58 && MagicTarget_GetTargetAsActor(p58) && *(void**)((uint8_t*)this + 0x98)) {
        HitEffect* result = nullptr;
        {
            AttachLightHitEffectVisitor visitor(arg3);
            ActiveEffect_ForEachHitEffect(this, &visitor);
            if (visitor.unk18) {
                result = visitor.unk10;
            }
        }
        if (result) {
            TargetNode* node = result->GetNode();
            if (node) {
                node->Attach(*(void**)((uint8_t*)this + 0x98), true);
            }
        }
    }
}
}   // namespace ns_LightEffect_SwitchAttachedRoot

// @f4 0x140c61b70
namespace ns_LightEffect_Update {
class MagicTarget;
class LightManager;
class BSLight;
extern LightManager* BSShaderManager_St;   // the light manager
void* ShadowSceneNode_GetLight_NiLight(LightManager* manager, BSLight* light);           // finds the light in the manager
void ShadowSceneNode_AddLight_NiLight(LightManager* manager, BSLight* light, bool flag);  // adds the light
void LightEffect_AttachBestLightEffect(void* value);                                       // the actor-side update

// src: reasoned layout from this function: the target actor (a member at +0x110)
struct LightTargetActor {
    uint8_t unk000[0x110];
    uint8_t unk110[8];   // 110
};
class JetpackActor;
JetpackActor* MagicTarget_GetTargetAsActor(MagicTarget* target);  // the target's actor (declared as in this unit's other drafts)

// src: RTTI (.?AVLightEffect@@, an ActiveEffect); fields from this function
struct LightEffectView {
    uint8_t unk00[0x58];
    MagicTarget* target;   // 58
    uint8_t unk60[0x38];
    BSLight* light;        // 98
};

// src: RTTI (slot 5 of LightEffect's vtable); the function's name is not known. With a light, adds it to the light
// manager when the manager lacks it; without one, updates the target actor's +0x110 member.
void LightEffect_Update(LightEffectView* effect)
{
    if (effect->light) {
        LightManager* manager = BSShaderManager_St;
        if (manager && !ShadowSceneNode_GetLight_NiLight(manager, effect->light)) {
            ShadowSceneNode_AddLight_NiLight(manager, effect->light, true);
        }
    } else if (effect->target) {
        LightTargetActor* actor = reinterpret_cast<LightTargetActor*>(MagicTarget_GetTargetAsActor(effect->target));
        if (actor) {
            LightEffect_AttachBestLightEffect(actor->unk110);
        }
    }
}
}   // namespace ns_LightEffect_Update

// @f4 0x140c61bf0
namespace ns_LightEffect_Start {
class LightEffect;

// src: RTTI (slot 22 of LightEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void LightEffect_Start(LightEffect* object)
{
}
}   // namespace ns_LightEffect_Start

// @f4 0x140c61c00
namespace ns_LightEffect_Finish {
struct Object;
struct Result1;
class Type2_48;

struct Object
{
	char pad00[0x48];
	Type2_48* p48;
	char pad50[0x8];
	unsigned __int64 u58;
};

struct Member110_Result1
{
	char data[0x8];
};

struct Result1
{
	char pad00[0x110];
	Member110_Result1 k110;
};

class Type2_48
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual unsigned int V107();
};

extern unsigned __int64 pPlayer_2;
void LightEffect_DetachLight();
Result1* MagicTarget_GetTargetAsActor(unsigned __int64);
void LightEffect_AttachBestLightEffect(void*);
void PlayerCharacter_SetLightTarget(unsigned __int64, unsigned int);

void LightEffect_Finish(Object* apThis)
{
	LightEffect_DetachLight();
	unsigned __int64 v0 = apThis->u58;
	if (v0)
	{
	Result1* r1 = MagicTarget_GetTargetAsActor(v0);
	Result1* v1 = r1;
	if (v1)
	{
	LightEffect_AttachBestLightEffect(&r1->k110);
	}
	}
	unsigned int r3 = apThis->p48->V107();
	if ((unsigned int)r3)
	{
	PlayerCharacter_SetLightTarget(pPlayer_2, 0);
	return;
	}
}
}   // namespace ns_LightEffect_Finish

// @f4 0x140c61c60
namespace ns_LightEffect_AttachLight {
// src: PC_PDB_2019 0x140c61c60

class NiAVObject {};
class NiLight {};
class BSLight {};
class TESObjectREFR {
public:
    bool HasSpellEffectLight() const;
};

class Actor;

struct ActorVTable {
    char padding[0x460];
    NiAVObject* (*GetAttachNode)(Actor* actor);
};

class Actor {
public:
    ActorVTable* vtable;
};

struct Owner {};
struct RefObject {};

void AddWeightedReference(Owner* owner, RefObject* ref);

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

template <class T>
class NiPointer {
public:
    NiPointer<T>& operator=(T* value);
    T* ptr;
};

class TESObjectLIGH {
public:
    NiLight* GenDynamic(TESObjectREFR* ref, NiAVObject* node, bool first, bool second, bool third, NiPointer<BSLight>* light, float brightness, bool last);
    char padding[0x1a];
    uint8_t lightType;
};

class EffectSetting {
public:
    char padding[0x78];
    TESObjectLIGH* light;
};

// ActiveEffect's fields are modelled up to the light's target and pointer slots.
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    char padding[0x58];
    MagicTarget* target;
    char padding2[0x38];
};

class LightEffect : public ActiveEffect {
public:
    NiPointer<NiLight> spPointLight;
protected:
    void AttachLight();
};

extern int iMagicLightMaxCount_uValue_str;
extern int LightEffect_iLightCount;

NiAVObject* FindAttachNode(LightEffect* effect, NiAVObject* node);

void LightEffect::AttachLight() {
    MagicTarget* const target = this->target;
    Actor* const actor = target ? target->GetTargetAsActor() : 0;
    if (this->spPointLight.ptr) {
        return;
    }
    if (!actor) {
        return;
    }
    if (reinterpret_cast<TESObjectREFR*>(actor)->HasSpellEffectLight()) {
        return;
    }
    if (LightEffect_iLightCount > iMagicLightMaxCount_uValue_str) {
        return;
    }
    EffectSetting* const setting = this->QEffectSetting();
    TESObjectLIGH* const light = setting->light;
    if (!light) {
        return;
    }
    if (light->lightType != 0x22) {
        return;
    }
    NiAVObject* const parent = actor->vtable->GetAttachNode(actor);
    NiAVObject* const node = FindAttachNode(this, parent);
    if (!node) {
        return;
    }
    NiLight* const newLight = light->GenDynamic(reinterpret_cast<TESObjectREFR*>(actor), node, true, true, false, 0, 0.0f, false);
    this->spPointLight = newLight;
    AddWeightedReference(reinterpret_cast<Owner*>(actor), reinterpret_cast<RefObject*>(this->spPointLight.ptr));
    ++LightEffect_iLightCount;
}
}   // namespace ns_LightEffect_AttachLight

// @f4 0x140c61d70
namespace ns_LightEffect_DetachLight {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char LightEffect_iLightCount[];
extern unsigned char TaskQueueInterface_pInstance[];
extern unsigned char BSShaderManager_St[];
__int64 MagicTarget_GetTargetAsActor(__int64);
void TaskQueueInterface_QueueNodeDetach(__int64, __int64);
void TaskQueueInterface_QueueAddOrRemoveLight(__int64, __int64, int, unsigned char);
void ShadowSceneNode_RemoveLight_NiLight(__int64, __int64);

void LightEffect_DetachLight(__int64 obj, __int64 unused, __int64 unused2, unsigned char unused3)
{
    __int64 value2;
    __int64 value4;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value5;
    int value6;
    __int64 value = *(__int64*)((char*)obj + 0x58);
    if (value != 0) {
        value2 = MagicTarget_GetTargetAsActor(value);
    } else {
        value2 = 0;
    }
    __int64 value3 = *(__int64*)((char*)obj + 0x98);
    if (value3 != 0) {
        value4 = *(__int64*)BSShaderManager_St;
        if (value4 != 0) {
            ShadowSceneNode_RemoveLight_NiLight(value4, value3);
        }
        ptr = *(__int64*)((char*)obj + 0x98);
        if (*(__int64*)((char*)ptr + 0x28) != 0) {
            TaskQueueInterface_QueueNodeDetach(*(__int64*)TaskQueueInterface_pInstance, ptr);
        }
        if (value2 != 0) {
            TaskQueueInterface_QueueAddOrRemoveLight(*(__int64*)TaskQueueInterface_pInstance, value2, 0, 1);
        }
        ptr2 = *(__int64*)((char*)obj + 0x98);
        if (ptr2 != 0) {
            *(__int64*)((char*)obj + 0x98) = 0;
            value6 = _InterlockedDecrement((long*)((char*)ptr2 + 8));
            if (value6 == 0) {
                ((VObject*)ptr2)->Unk_01();
            }
        }
        value5 = (unsigned int)*(int*)LightEffect_iLightCount - 1;
        *(int*)LightEffect_iLightCount = (int)value5 < 0 ? 0 : value5;
    }
}
}   // namespace ns_LightEffect_DetachLight

// @f4 0x140c61e30
namespace ns_LightEffect_AttachBestLightEffect {
class ActiveEffect;

// src: reasoned name from the array layout and traversal counter.
struct ActiveEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    ActiveEffect** begin() const
    {
        ActiveEffect** position = nullptr;
        if (size)
            position = static_cast<ActiveEffect**>(data);
        return position;
    }

    ActiveEffect** end() const
    {
        if (!size)
            return nullptr;
        return static_cast<ActiveEffect**>(data) + size;
    }
};

struct ActiveEffectList {
    ActiveEffectArray effects;
    uint8_t traversalCount;
};

// src: RTTI (class name), reasoned names for the virtual interface.
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void TargetSlot1();
    virtual void TargetSlot2();
    virtual void TargetSlot3();
    virtual void TargetSlot4();
    virtual void TargetSlot5();
    virtual void TargetSlot6();
    virtual ActiveEffectList* GetActiveEffectList();
};

// src: RTTI (class name), reasoned names for the observed effect state.
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    uint64_t soundHandle;
    uint64_t soundState;
    void* hitEffect;
    uint64_t casterHandle;
    void* spell;
    void* effect;
    MagicTarget* target;
    void* source;
    void* conditionState;
    void* referenceEffectController;
    uint64_t controllerStateA;
    uint64_t controllerStateB;
    uint64_t controllerStateC;
    uint64_t controllerStateD;
    float elapsedSeconds;
    float duration;
    float magnitude;
    uint32_t flags;
};

// src: RTTI.
class LightEffect : public ActiveEffect {
};

// src: RTTI (class name), reasoned name for the effect archetype.
class EffectSetting {
public:
    enum Archetype {
        kLight = 12
    };

    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t formState;
    const void* nameVtable;
    const char* fullName;
    const void* menuDisplayVtable;
    void* menuDisplayObject;
    const void* keywordVtable;
    const void* keywordInterfaceVtable;
    void* keywords;
    uint64_t keywordCount;
    void* keywordData;
    void* filterValidationFunction;
    void* filterValidationItem;
    uint32_t effectFlags;
    float baseCost;
    void* associatedForm;
    uint32_t associatedSkill;
    uint32_t resistVariable;
    uint32_t numCounterEffects;
    void* castingLight;
    float taperWeight;
    void* hitShader;
    void* enchantShader;
    uint32_t minimumSkill;
    uint32_t spellmakingArea;
    float spellmakingCastingTime;
    float taperCurve;
    float taperDuration;
    float secondActorValueWeight;
    Archetype archetype;
};

EffectSetting* ActiveEffect_QEffectSetting(ActiveEffect* effect);
float ActiveEffect_GetMagnitude(LightEffect* effect);
void LightEffect_AttachLight(LightEffect* effect);
void LightEffect_DetachLight(LightEffect* effect);

// src: reasoned name from the selection of the strongest light effect.
void UpdateStrongestLightEffect(MagicTarget* target)
{
    if (!target)
        return;

    LightEffect* strongest = nullptr;
    ActiveEffectList* list = target->GetActiveEffectList();
    if (!list)
        return;

    ++list->traversalCount;
    ActiveEffect** first = list->effects.begin();
    ActiveEffect** last = list->effects.end();
    for (ActiveEffect** current = first; current != last; ++current) {
        if (*current && ActiveEffect_QEffectSetting(*current)->archetype == EffectSetting::kLight &&
            !(static_cast<uint8_t>((*current)->flags >> 18) & 1)) {
            LightEffect* light = dynamic_cast<LightEffect*>(*current);
            if (strongest) {
                const float strongestMagnitude = ActiveEffect_GetMagnitude(strongest);
                const float lightMagnitude = ActiveEffect_GetMagnitude(light);
                if (strongestMagnitude >= lightMagnitude) {
                    LightEffect_DetachLight(light);
                    continue;
                }
                LightEffect_DetachLight(strongest);
            }
            strongest = light;
        }
    }
    --list->traversalCount;

    if (strongest)
        LightEffect_AttachLight(strongest);
}
}   // namespace ns_LightEffect_AttachBestLightEffect

// @f4 0x140c61f70
namespace ns_LightEffect_FinishLoadGame {
// Finishes loading a light effect from a save game: the base effect's own step, then the effect's virtual at
// +0xB0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;

// Private stand-ins until include/ has the types; virtual slots that no allowed source names are named by their
// vtable offset.
// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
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
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();

    void FinishLoadGame(BGSLoadFormBuffer* buffer);   // ActiveEffect's own step of this virtual
};

// src: RTTI (LightEffect)
class LightEffect : public ActiveEffect
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* buffer);
};

void LightEffect::FinishLoadGame(BGSLoadFormBuffer* buffer)
{
    ActiveEffect::FinishLoadGame(buffer);
    unknown0B0();
}
}   // namespace ns_LightEffect_FinishLoadGame

// @f4 0x140c61fa0
namespace ns_LightEffect_Revert {
void ActiveEffect_Revert(void *effect);
void LightEffect_DetachLight(void *effect);

void LightEffect_Revert(void *effect)
{
    ActiveEffect_Revert(effect);
    LightEffect_DetachLight(effect);
}
}   // namespace ns_LightEffect_Revert

// @f4 0x140c61fd0
namespace ns_CheckLightTarget {
// addr: 0x140c61fd0
// src: Fallout 4 PC_PDB_2019 0x140c61fd0 (CheckLightTarget); RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>)

struct LocalBSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct LocalMagicTarget {
    void* vtbl;
};

struct LocalActor {
    char pad00[0x20];
    LocalBSHandleRefObject handleRef;
    char pad30[0xe0];
    LocalMagicTarget magicTarget;
};

template <class T>
struct LocalNiPointer {
    T* m_pObject;

    ~LocalNiPointer() throw() {
        if (m_pObject) {
            LocalBSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSPointerHandle {
    uint32_t handle;
};

struct MagicItem {
    virtual void V000();
    char pad[1];
};

struct MagicItemVtbl {
    void* slots[0x6b];
    int (*GetLightType)(MagicItem* self);
};

struct CheckTargetArgs {
    LocalMagicTarget* pTarget;
    LocalActor* pCaster;
    float fMagnitude;
    void* pEffectSetting;
    MagicItem* pSpell;
};

struct LocalPlayerCharacter {
    char pad000[0xbb8];
    BSPointerHandle lightTarget;
};

extern LocalPlayerCharacter* pPlayer_2;

// MagicTarget::GetTargetAsActor
LocalActor* MagicTarget_GetTargetAsActor(LocalMagicTarget* self) throw();
// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle& handle, LocalActor*& out) throw();
// MagicTarget::Dispel
void MagicTarget_Dispel_EffectArchetypes(LocalMagicTarget* self, int archetype, LocalActor* caster) throw();
// PlayerCharacter::SetLightTarget
void PlayerCharacter_SetLightTarget(LocalPlayerCharacter* self, LocalActor* actor) throw();

bool CheckLightTarget(CheckTargetArgs& arArgs) {
    LocalActor* pActor = arArgs.pTarget ? MagicTarget_GetTargetAsActor(arArgs.pTarget) : 0;
    if (pActor && (*(MagicItemVtbl**)arArgs.pSpell)->GetLightType(arArgs.pSpell)) {
        BSPointerHandle handle = pPlayer_2->lightTarget;
        LocalNiPointer<LocalActor> spcurrentLightTarget;
        {
            LocalActor* pRaw = 0;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, pRaw);
            spcurrentLightTarget.m_pObject = pRaw;
        }
        if (spcurrentLightTarget.m_pObject) {
            MagicTarget_Dispel_EffectArchetypes(&spcurrentLightTarget.m_pObject->magicTarget, 12, arArgs.pCaster);
        }
        if (spcurrentLightTarget.m_pObject != pActor) {
            PlayerCharacter_SetLightTarget(pPlayer_2, pActor);
        }
    }
    return pActor != 0;
}
}   // namespace ns_CheckLightTarget

// @f4 0x140c620b0
namespace ns_FindAttachNode {
extern "C" void* AttachLightHitEffectVisitor_vftable;
extern "C" void ActiveEffect_ForEachHitEffect(void* self, void* visitor);

struct AttachLightHitEffectVisitor {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" void* FindAttachNode(void* self, void* arg)
{
    AttachLightHitEffectVisitor visitor;
    visitor.vtable = &AttachLightHitEffectVisitor_vftable;
    visitor.unk08 = reinterpret_cast<uint64_t>(arg);
    visitor.unk18 = 1;
    visitor.unk10 = 0;
    ActiveEffect_ForEachHitEffect(self, &visitor);
    void* result = 0;
    if (visitor.unk18 != 0) {
        result = reinterpret_cast<void*>(visitor.unk10);
    }
    return result;
}
}   // namespace ns_FindAttachNode

// @f4 0x140c62110
namespace ns_LightEffect_lambda_1045ff09_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool LightEffect_lambda_1045ff09_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_LightEffect_lambda_1045ff09_operator_call

// @f4 0x140c62190
namespace ns_LightEffect_lambda_30441d57_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool LightEffect_lambda_30441d57_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_LightEffect_lambda_30441d57_operator_call

// @f4 0x140c62210
namespace ns_LightEffect_lambda_27896a19_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool LightEffect_lambda_27896a19_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_LightEffect_lambda_27896a19_operator_call

// @f4 0x140c622a0
namespace ns_LightEffect_lambda_c4bf84cf_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool LightEffect_lambda_c4bf84cf_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_LightEffect_lambda_c4bf84cf_operator_call

// @f4 0x140c622f0
namespace ns_LightEffect_lambda_c4bf84cf_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LightEffect_lambda_c4bf84cf_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_LightEffect_lambda_c4bf84cf_helper_func_cdecl

// @f4 0x140c62370
namespace ns_LightEffect_lambda_9b38825c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool LightEffect_lambda_9b38825c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_LightEffect_lambda_9b38825c_operator_call

// @f4 0x140c62390
namespace ns_LightEffect_lambda_9b38825c_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool LightEffect_lambda_9b38825c_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_LightEffect_lambda_9b38825c_helper_func_cdecl

// @f4 0x140c623c0
namespace ns_LightEffect_lambda_f66c6115_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool LightEffect_lambda_f66c6115_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_LightEffect_lambda_f66c6115_operator_call

// @f4 0x140c62410
namespace ns_LightEffect_lambda_f66c6115_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LightEffect_lambda_f66c6115_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_LightEffect_lambda_f66c6115_helper_func_cdecl

// @f4 0x140c62470
namespace ns_BSTArray_ForEach_LightEffect {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int LightEffect_AttachBestLightVisitor_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_LightEffect(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = LightEffect_AttachBestLightVisitor_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_LightEffect

// @f4 0x140c624e0
namespace ns_ActiveEffectList_ForEach_LightEffect_AttachBestLightVisitor {
class TESObjectREFR;

void BSTArray_ForEach_LightEffect(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_LightEffect_AttachBestLightVisitor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_LightEffect_AttachBestLightVisitor()
{
    unk18++;
    BSTArray_ForEach_LightEffect(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_LightEffect_AttachBestLightVisitor

// @f4 0x140c62500
namespace ns_MagicTarget_ForEachActiveEffect_LightEffect_AttachBestLightVisitor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_LightEffect(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_LightEffect_AttachBestLightVisitor(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_LightEffect(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_LightEffect_AttachBestLightVisitor

// @f4 0x140c62580
namespace ns_LightEffect_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x98];
	NiRefObject* p98;
};
void ActiveEffect_dtor(Object* apThis);

void LightEffect_dtor(Object* apThis)
{
	if (NiRefObject* p98 = apThis->p98)
	{
		if (_InterlockedDecrement(&p98->m_uiRefCount) == 0)
			p98->DeleteThis();
	}
	ActiveEffect_dtor(apThis);
}
}   // namespace ns_LightEffect_dtor

// @f4 0x140c625b0
namespace ns_AttachLightHitEffectVisitor_operator_call {
// src: PC_PDB_2019 0x140c625b0

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class NiAVObject {
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
};

class ReferenceEffect {
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual void ReservedSlot46();
    virtual void ReservedSlot47();
    virtual void ReservedSlot48();
    virtual void ReservedSlot49();
    virtual void ReservedSlot50();
    virtual void ReservedSlot51();
    virtual void ReservedSlot52();
    virtual void ReservedSlot53();
    virtual void ReservedSlot54();
    virtual void ReservedSlot55();
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual void ReservedSlot60();
    virtual void ReservedSlot61();
    virtual void ReservedSlot62();
    virtual void ReservedSlot63();
    virtual void ReservedSlot64();
    virtual NiAVObject* GetAttachRoot();
    virtual bool IsAttached();
};

extern BSFixedString FixedStrings_strAttachLight;
namespace {
class AttachLightHitEffectVisitor {
public:
    virtual BSContainer::ForEachResult operator()(ReferenceEffect& effect);
    NiAVObject* excludedObject;
    NiAVObject* attachObject;
    bool allAttached;
};

BSContainer::ForEachResult AttachLightHitEffectVisitor::operator()(ReferenceEffect& effect)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (effect.IsAttached()) {
        NiAVObject* object = effect.GetAttachRoot();
        NiAVObject* found = object->GetObjectByName(FixedStrings_strAttachLight);
        if (found)
            object = found;
        if (object && object != excludedObject)
            attachObject = object;
        if (attachObject)
            result = BSContainer::kStop;
    } else {
        allAttached = false;
    }
    return result;
}
}
}   // namespace ns_AttachLightHitEffectVisitor_operator_call

// @f4 0x140c62630
namespace ns_AttachLightHitEffectVisitor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachHitEffectVisitor@ActiveEffect@@)
class ActiveEffect {
public:
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
    };
};

// src: RTTI (.?AVAttachLightHitEffectVisitor@?A0xe65fc748@@; in an anonymous namespace in the original)
class AttachLightHitEffectVisitor : public ActiveEffect::ForEachHitEffectVisitor {
public:
    virtual ~AttachLightHitEffectVisitor() {}
};

// src: RTTI (slot 0 of AttachLightHitEffectVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttachLightHitEffectVisitor* object, unsigned int flags)
{
    object->AttachLightHitEffectVisitor::~AttachLightHitEffectVisitor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AttachLightHitEffectVisitor_scalar_deleting_dtor

// @f4 0x140c62680
namespace ns_LightEffect_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void ActiveEffect_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* LightEffect_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[19]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    ActiveEffect_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_LightEffect_scalar_deleting_dtor

// @f4 0x142a96730
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect

// @f4 0x142a96760
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LightEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LightEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LightEffect

// @f4 0x142a96770
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect

// @f4 0x142a96780
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect

// @f4 0x142a96790
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect

// @f4 0x142a967a0
namespace ns_init_DEG_15_LightEffect {
extern float DEG_1_LightEffect;
extern float real_41700000;
extern float DEG_15_LightEffect;

void init_DEG_15_LightEffect()
{
	DEG_15_LightEffect = real_41700000 * DEG_1_LightEffect;
}
}   // namespace ns_init_DEG_15_LightEffect

// @f4 0x142a967c0
namespace ns_init_DEG_1_LightEffect {
extern float DEG_TO_RAD_LightEffect;
extern float DEG_1_LightEffect;

void init_DEG_1_LightEffect()
{
    DEG_1_LightEffect = DEG_TO_RAD_LightEffect;
}
}   // namespace ns_init_DEG_1_LightEffect

// @f4 0x142a967e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LightEffect {
extern unsigned char EmptyIdentifierSC_LightEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LightEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_LightEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LightEffect

// @f4 0x142a967f0
namespace ns_init_bhkConvert_fBS2HkScaleSC_LightEffect {
extern float fHk2BSScaleSC_LightEffect;
extern float fBS2HkScaleSC_LightEffect;

float init_bhkConvert_fBS2HkScaleSC_LightEffect()
{
    fBS2HkScaleSC_LightEffect = 1.0f / fHk2BSScaleSC_LightEffect;
    return 1.0f / fHk2BSScaleSC_LightEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_LightEffect

// @f4 0x142a96810
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LightEffect {
extern float DEG_15_LightEffect;
extern float fMaxAngleToConsiderForwardC_LightEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_LightEffect()
{
    fMaxAngleToConsiderForwardC_LightEffect = DEG_15_LightEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LightEffect

// @f4 0x142a96830
namespace ns_init_Movement_Constants_fSmallAngleS_LightEffect {
extern float DEG_1_LightEffect;
extern float fSmallAngleS_LightEffect;

void init_Movement_Constants_fSmallAngleS_LightEffect()
{
    fSmallAngleS_LightEffect = DEG_1_LightEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_LightEffect

// @f4 0x142a96850
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LightEffect {
extern float DEG_1_LightEffect;
extern float fSmallAngleSpeedS_LightEffect;

void init_Movement_Constants_fSmallAngleSpeedS_LightEffect()
{
    fSmallAngleSpeedS_LightEffect = DEG_1_LightEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LightEffect

// @f4 0x142a96870
namespace ns_init_lightRegistrar {
extern unsigned char lightRegistrar[];

void LightEffect_Instantiate();
void CheckLightTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_lightRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(lightRegistrar, 12, LightEffect_Instantiate, 0, CheckLightTarget);
}
}   // namespace ns_init_lightRegistrar

// @f4 0x142a968a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_LightEffect {
extern float fBS2HkScaleSC_LightEffect;
extern float vBS2HkScaleSC_LightEffect;
extern float vBS2HkScaleSC_m128_f32_1_LightEffect;
extern float vBS2HkScaleSC_m128_f32_2_LightEffect;

void init_bhkConvert_vBS2HkScaleSC_LightEffect()
{
	vBS2HkScaleSC_LightEffect = fBS2HkScaleSC_LightEffect;
	vBS2HkScaleSC_m128_f32_1_LightEffect = fBS2HkScaleSC_LightEffect;
	vBS2HkScaleSC_m128_f32_2_LightEffect = fBS2HkScaleSC_LightEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_LightEffect

// @f4 0x142a968d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_LightEffect {
extern float fHk2BSScaleSC_LightEffect;
extern float vHk2BSScaleSC_LightEffect;
extern float vHk2BSScaleSC_m128_f32_1_LightEffect;
extern float vHk2BSScaleSC_m128_f32_2_LightEffect;

void init_bhkConvert_vHk2BSScaleSC_LightEffect()
{
	vHk2BSScaleSC_LightEffect = fHk2BSScaleSC_LightEffect;
	vHk2BSScaleSC_m128_f32_1_LightEffect = fHk2BSScaleSC_LightEffect;
	vHk2BSScaleSC_m128_f32_2_LightEffect = fHk2BSScaleSC_LightEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_LightEffect

// @f4 0x142bd5350
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LightEffect

// @f4 0x142bd53b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LightEffect

// @f4 0x142bd53c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LightEffect

// @f4 0x142bd53d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LightEffect
