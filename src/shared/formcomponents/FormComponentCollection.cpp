// Functions of shared/formcomponents/FormComponentCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "shared/TESEnchantableForm.h"
#include "shared/TESLeveledList.h"
#include "shared/TESModel.h"
#include "types/TESAIForm.h"
#include "types/TESActorBaseData.h"
#include "types/TESAttackDamageForm.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSIdleCollection.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/BGSSkinForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSMenuDisplayObject.h"
#include "types/BGSAttackDataForm.h"
#include "types/BGSOverridePackCollection.h"
#include "types/BGSPerkRankArray.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/BGSPropertySheet.h"
#include "types/TESDescription.h"
#include "types/TESFullName.h"
#include "types/TESHealthForm.h"
#include "types/TESProduceForm.h"
#include "types/TESImageSpaceModifiableForm.h"

// @f4 0x140147480
extern "C" {
    void memset_2(void* dest, const void* src, size_t count);
}

void* FormComponentCollection_ctor(void* self) {
    memset(self, 0, 0x170);
    return self;
}

// @f4 0x1401474b0
// Does nothing (an empty override or callback).
void FormComponentCollection_dtor()
{
}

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
class TESBipedModelForm {};
class TESTexture {};
class TESRaceForm {};
class TESSpellList {};
class TESValueForm {};
class TESWeightForm {};
class TESReactionForm {};
template<int Count> class TESImageSpaceModifiableCountForm {};

extern void* TESForm_GetFormComponent_2(TESForm*, unsigned);

struct FormComponentCollection {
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
    void InitFormComponentArray(TESForm* form);
};

void FormComponentCollection::InitFormComponentArray(TESForm* form)
{
    memset(this, 0, sizeof(*this));
    this->form = form;
    aiForm = dynamic_cast<TESAIForm*>(form);
    actorBaseData = dynamic_cast<TESActorBaseData*>(form);
    attackDamageForm = dynamic_cast<TESAttackDamageForm*>(form);
    bipedModelForm = dynamic_cast<TESBipedModelForm*>(form);
    bipedObjectForm = dynamic_cast<BGSBipedObjectForm*>(form);
    cflrComponent = TESForm_GetFormComponent_2(form, 'RLFC');
    ccntComponent = TESForm_GetFormComponent_2(form, 'TNCC');
    appaComponent = TESForm_GetFormComponent_2(form, 'APPA');
    objtComponent = TESForm_GetFormComponent_2(form, 'TJBO');
    if (!objtComponent) objtComponent = form->Methods().GetObjectTemplate(form);
    ptrnComponent = TESForm_GetFormComponent_2(form, 'NRTP');
    if (!ptrnComponent) ptrnComponent = form->Methods().GetPreviewTransform(form);
    cmfiComponent = TESForm_GetFormComponent_2(form, 'IFMC');
    description = dynamic_cast<TESDescription*>(form);
    enchantableForm = dynamic_cast<TESEnchantableForm*>(form);
    fullName = dynamic_cast<TESFullName*>(form);
    healthForm = dynamic_cast<TESHealthForm*>(form);
    texture = dynamic_cast<TESTexture*>(form);
    leveledList = dynamic_cast<TESLeveledList*>(form);
    model = dynamic_cast<TESModel*>(form);
    produceForm = dynamic_cast<TESProduceForm*>(form);
    raceForm = dynamic_cast<TESRaceForm*>(form);
    spellList = dynamic_cast<TESSpellList*>(form);
    valueForm = dynamic_cast<TESValueForm*>(form);
    weightForm = dynamic_cast<TESWeightForm*>(form);
    reactionForm = dynamic_cast<TESReactionForm*>(form);
    idleCollection = dynamic_cast<BGSIdleCollection*>(form);
    destructibleObjectForm = dynamic_cast<BGSDestructibleObjectForm*>(form);
    equipType = dynamic_cast<BGSEquipType*>(form);
    imageSpaceModifiableForm = dynamic_cast<TESImageSpaceModifiableForm*>(form);
    imageSpaceModifiableCountFormFour = dynamic_cast<TESImageSpaceModifiableCountForm<4>*>(form);
    messageIcon = dynamic_cast<BGSMessageIcon*>(form);
    pickupPutdownSounds = dynamic_cast<BGSPickupPutdownSounds*>(form);
    skinForm = dynamic_cast<BGSSkinForm*>(form);
    keywordForm = dynamic_cast<BGSKeywordForm*>(form);
    blockBashData = dynamic_cast<BGSBlockBashData*>(form);
    menuDisplayObject = dynamic_cast<BGSMenuDisplayObject*>(form);
    attackDataForm = dynamic_cast<BGSAttackDataForm*>(form);
    overridePackCollection = dynamic_cast<BGSOverridePackCollection*>(form);
    perkRankArray = dynamic_cast<BGSPerkRankArray*>(form);
    instanceNamingRulesForm = dynamic_cast<BGSInstanceNamingRulesForm*>(form);
    cprsComponent = TESForm_GetFormComponent_2(form, 'SRPC');
    if (!cprsComponent) cprsComponent = dynamic_cast<BGSPropertySheet*>(form);
    cntrComponent = TESForm_GetFormComponent_2(form, 'RTNC');
    ccusComponent = TESForm_GetFormComponent_2(form, 'SUCC');
    catcComponent = TESForm_GetFormComponent_2(form, 'CTAC');
    if (!catcComponent) catcComponent = form->Methods().GetAttachParent(form);
    feimComponent = TESForm_GetFormComponent_2(form, 'MIEF');
}
}   // namespace ns_FormComponentCollection_InitFormComponentArray

// @f4 0x140147ac0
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

// @f4 0x140147b00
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

// @f4 0x140147b40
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

// @f4 0x140147bd0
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
