// Functions of shared/formcomponents/FormComponentCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>

// @f4 0x140147480
namespace ns_FormComponentCollection_ctor {
extern "C" {
    void memset_2(void* dest, const void* src, size_t count);
}

void* FormComponentCollection_ctor(void* self) {
    memset(self, 0, 0x170);
    return self;
}
}   // namespace ns_FormComponentCollection_ctor

// @f4 0x1401474b0
namespace ns_FormComponentCollection_dtor {
// Does nothing (an empty override or callback).
void FormComponentCollection_dtor()
{
}
}   // namespace ns_FormComponentCollection_dtor

// @f4 0x1401474c0
namespace ns_FormComponentCollection_InitFormComponentArray {
class TESForm;
struct FormMethods {
    void* inherited[68];
    void* (*GetObjectTemplate)(TESForm*);
    void* (*GetPreviewTransform)(TESForm*);
    void* (*GetAttachParent)(TESForm*);
};
class TESForm {
public:
    virtual ~TESForm();
    FormMethods& Methods() { return **reinterpret_cast<FormMethods**>(this); }
};
class TESAIForm {};
class TESActorBaseData {};
class TESAttackDamageForm {};
class TESBipedModelForm {};
class BGSBipedObjectForm {};
class TESDescription {};
class TESEnchantableForm {};
class TESFullName {};
class TESHealthForm {};
class TESTexture {};
class TESLeveledList {};
class TESModel {};
class TESProduceForm {};
class TESRaceForm {};
class TESSpellList {};
class TESValueForm {};
class TESWeightForm {};
class TESReactionForm {};
class BGSIdleCollection {};
class BGSDestructibleObjectForm {};
class BGSEquipType {};
class TESImageSpaceModifiableForm {};
template<int Count> class TESImageSpaceModifiableCountForm {};
class BGSMessageIcon {};
class BGSPickupPutdownSounds {};
class BGSSkinForm {};
class BGSKeywordForm {};
class BGSBlockBashData {};
class BGSMenuDisplayObject {};
class BGSAttackDataForm {};
class BGSOverridePackCollection {};
class BGSPerkRankArray {};
class BGSInstanceNamingRulesForm {};
class BGSPropertySheet {};

extern void* TESForm_GetFormComponent_TESForm_2(TESForm*, unsigned);

struct FormComponents {
    TESForm* form;
    TESAIForm* aiForm;
    TESActorBaseData* actorBaseData;
    TESAttackDamageForm* attackDamageForm;
    TESBipedModelForm* bipedModelForm;
    void* ccntComponent;
    TESDescription* description;
    TESEnchantableForm* enchantableForm;
    TESFullName* fullName;
    TESHealthForm* healthForm;
    TESTexture* texture;
    TESLeveledList* leveledList;
    TESModel* model;
    TESProduceForm* produceForm;
    TESRaceForm* raceForm;
    BGSBipedObjectForm* bipedObjectForm;
    TESSpellList* spellList;
    TESValueForm* valueForm;
    TESWeightForm* weightForm;
    TESReactionForm* reactionForm;
    BGSIdleCollection* idleCollection;
    BGSDestructibleObjectForm* destructibleObjectForm;
    BGSEquipType* equipType;
    void* reservedComponent;
    TESImageSpaceModifiableForm* imageSpaceModifiableForm;
    TESImageSpaceModifiableCountForm<4>* imageSpaceModifiableCountFormFour;
    BGSMessageIcon* messageIcon;
    BGSPickupPutdownSounds* pickupPutdownSounds;
    BGSSkinForm* skinForm;
    BGSKeywordForm* keywordForm;
    BGSBlockBashData* blockBashData;
    BGSMenuDisplayObject* menuDisplayObject;
    BGSAttackDataForm* attackDataForm;
    BGSOverridePackCollection* overridePackCollection;
    BGSPerkRankArray* perkRankArray;
    void* appaComponent;
    void* objtComponent;
    void* ptrnComponent;
    void* cmfiComponent;
    BGSInstanceNamingRulesForm* instanceNamingRulesForm;
    void* cprsComponent;
    void* cflrComponent;
    void* cntrComponent;
    void* ccusComponent;
    void* catcComponent;
    void* feimComponent;
};

void FormComponentCollection_InitFormComponentArray(FormComponents* parts, TESForm* form)
{
    memset(parts, 0, sizeof(*parts));
    parts->form = form;
    parts->aiForm = dynamic_cast<TESAIForm*>(form);
    parts->actorBaseData = dynamic_cast<TESActorBaseData*>(form);
    parts->attackDamageForm = dynamic_cast<TESAttackDamageForm*>(form);
    parts->bipedModelForm = dynamic_cast<TESBipedModelForm*>(form);
    parts->bipedObjectForm = dynamic_cast<BGSBipedObjectForm*>(form);
    parts->cflrComponent = TESForm_GetFormComponent_TESForm_2(form, 'RLFC');
    parts->ccntComponent = TESForm_GetFormComponent_TESForm_2(form, 'TNCC');
    parts->appaComponent = TESForm_GetFormComponent_TESForm_2(form, 'APPA');
    parts->objtComponent = TESForm_GetFormComponent_TESForm_2(form, 'TJBO');
    if (!parts->objtComponent) parts->objtComponent = form->Methods().GetObjectTemplate(form);
    parts->ptrnComponent = TESForm_GetFormComponent_TESForm_2(form, 'NRTP');
    if (!parts->ptrnComponent) parts->ptrnComponent = form->Methods().GetPreviewTransform(form);
    parts->cmfiComponent = TESForm_GetFormComponent_TESForm_2(form, 'IFMC');
    parts->description = dynamic_cast<TESDescription*>(form);
    parts->enchantableForm = dynamic_cast<TESEnchantableForm*>(form);
    parts->fullName = dynamic_cast<TESFullName*>(form);
    parts->healthForm = dynamic_cast<TESHealthForm*>(form);
    parts->texture = dynamic_cast<TESTexture*>(form);
    parts->leveledList = dynamic_cast<TESLeveledList*>(form);
    parts->model = dynamic_cast<TESModel*>(form);
    parts->produceForm = dynamic_cast<TESProduceForm*>(form);
    parts->raceForm = dynamic_cast<TESRaceForm*>(form);
    parts->spellList = dynamic_cast<TESSpellList*>(form);
    parts->valueForm = dynamic_cast<TESValueForm*>(form);
    parts->weightForm = dynamic_cast<TESWeightForm*>(form);
    parts->reactionForm = dynamic_cast<TESReactionForm*>(form);
    parts->idleCollection = dynamic_cast<BGSIdleCollection*>(form);
    parts->destructibleObjectForm = dynamic_cast<BGSDestructibleObjectForm*>(form);
    parts->equipType = dynamic_cast<BGSEquipType*>(form);
    parts->imageSpaceModifiableForm = dynamic_cast<TESImageSpaceModifiableForm*>(form);
    parts->imageSpaceModifiableCountFormFour = dynamic_cast<TESImageSpaceModifiableCountForm<4>*>(form);
    parts->messageIcon = dynamic_cast<BGSMessageIcon*>(form);
    parts->pickupPutdownSounds = dynamic_cast<BGSPickupPutdownSounds*>(form);
    parts->skinForm = dynamic_cast<BGSSkinForm*>(form);
    parts->keywordForm = dynamic_cast<BGSKeywordForm*>(form);
    parts->blockBashData = dynamic_cast<BGSBlockBashData*>(form);
    parts->menuDisplayObject = dynamic_cast<BGSMenuDisplayObject*>(form);
    parts->attackDataForm = dynamic_cast<BGSAttackDataForm*>(form);
    parts->overridePackCollection = dynamic_cast<BGSOverridePackCollection*>(form);
    parts->perkRankArray = dynamic_cast<BGSPerkRankArray*>(form);
    parts->instanceNamingRulesForm = dynamic_cast<BGSInstanceNamingRulesForm*>(form);
    parts->cprsComponent = TESForm_GetFormComponent_TESForm_2(form, 'SRPC');
    if (!parts->cprsComponent) parts->cprsComponent = dynamic_cast<BGSPropertySheet*>(form);
    parts->cntrComponent = TESForm_GetFormComponent_TESForm_2(form, 'RTNC');
    parts->ccusComponent = TESForm_GetFormComponent_TESForm_2(form, 'SUCC');
    parts->catcComponent = TESForm_GetFormComponent_TESForm_2(form, 'CTAC');
    if (!parts->catcComponent) parts->catcComponent = form->Methods().GetAttachParent(form);
    parts->feimComponent = TESForm_GetFormComponent_TESForm_2(form, 'MIEF');
}
}   // namespace ns_FormComponentCollection_InitFormComponentArray

// @f4 0x140147ac0
namespace ns_FormComponentCollection_InitializeDataAllComponents {
extern "C" void FormComponentCollection_InitializeDataAllComponents(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint64_t count = 0x2E;
    do {
        void* obj = *reinterpret_cast<void**>(p);
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            typedef void (*Func)(void*);
            Func fn = reinterpret_cast<Func>(vtable[2]);
            fn(obj);
        }
        p += 8;
    } while (--count);
}
}   // namespace ns_FormComponentCollection_InitializeDataAllComponents

// @f4 0x140147b00
namespace ns_FormComponentCollection_ClearDataAllComponents {
struct Cls {
    void* ptr;
};

extern "C" void FormComponentCollection_ClearDataAllComponents(Cls* self)
{
    Cls* p = self;
    uint64_t count = 0x2E;
    do {
        void* obj = p->ptr;
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[3])(obj);
        }
        ++p;
    } while (--count);
}
}   // namespace ns_FormComponentCollection_ClearDataAllComponents

// @f4 0x140147b40
namespace ns_FormComponentCollection_CopyAllComponents {
struct LinkedComponent
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Relink(LinkedComponent* source, LinkedComponent* root);
    virtual void Copy(LinkedComponent* source);
};

struct ComponentSlotSet
{
    LinkedComponent* components[46];
    void CopyAndRelink(ComponentSlotSet* source);
};

// src: reasoned name; copies 46 optional component slots and relinks each to the destination root.
void ComponentSlotSet::CopyAndRelink(ComponentSlotSet* sourceSet)
{
    if (sourceSet) {
        LinkedComponent** source = sourceSet->components;
        LinkedComponent** destination = components;
        LinkedComponent** root = destination;
        size_t remaining = 46;
        do {
            if (*destination && *source) {
                (*destination)->Copy(*source);
                if (*root)
                    (*destination)->Relink(*source, *root);
            }
            ++destination;
            ++source;
        } while (--remaining);
    }
}
}   // namespace ns_FormComponentCollection_CopyAllComponents

// @f4 0x140147bd0
namespace ns_FormComponentCollection_InitAllComponents {
struct RecordVisitor;
struct RecordGroup {
    virtual void Release();
    virtual void Clear();
    virtual uint32_t GetSize();
    virtual bool IsEmpty();
    virtual void Accept(RecordVisitor*);
};

struct RecordGroups {
    RecordGroup* groups[46];
};

void FormComponentCollection_InitAllComponents(const RecordGroups* collection, RecordVisitor* visitor)
{
    if (visitor) {
        RecordGroup* const* slot = collection->groups;
        size_t remaining = sizeof(collection->groups) / sizeof(*slot);
        do {
            RecordGroup* group = *slot;
            if (group)
                group->Accept(visitor);
            ++slot;
        } while (--remaining);
    }
}
}   // namespace ns_FormComponentCollection_InitAllComponents
