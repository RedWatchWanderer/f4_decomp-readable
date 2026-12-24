// Functions of shared/magic/EnchantmentItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140073440
namespace ns_EnchantmentItem_ctor {
class BaseFormComponent {public: virtual ~BaseFormComponent();};
class TESForm : public BaseFormComponent
{
public:
    void* SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {unsigned char boundLayout[72];};
class TESFullName {public: virtual ~TESFullName(); void* name;};
class IKeywordFormBase {public: virtual ~IKeywordFormBase();};
class BGSKeyword;
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {BGSKeyword** pKeywordsA;unsigned int uiNumKeywords;};
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {};
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
    EffectArray listOfEffects;
    int iHostileCount;
    void* pAVEffectSetting;
    unsigned int uiPreloadCount;
    void* spPreloadedItem;
public:
    class Data {public: int iCostOverride;unsigned int iFlags;Data() : iCostOverride(-1) {}};
    MagicItem();
    virtual void InitializeData();
};
class BGSListForm;
class EnchantmentItem : public MagicItem
{
public:
    class Data : public MagicItem::Data
    {
    public:
        int eCastingType, iChargeOverride, eDelivery, eSpellType;
        float fChargeTime;
        EnchantmentItem* pBaseEnchantment;
        BGSListForm* pWornRestrictions;
        Data() {iChargeOverride=-1;eSpellType=6;eCastingType=3;eDelivery=5;fChargeTime=0;}

    } data;
    EnchantmentItem();
    virtual ~EnchantmentItem();
    virtual void InitializeData()
    {
        data.iCostOverride=-1;
        data.iChargeOverride=-1;
        data.eCastingType=3;
        data.iFlags=0;
        (&data.eDelivery)[0]=5;

        data.fChargeTime=0;
        data.pBaseEnchantment=0;
        data.pWornRestrictions=0;
        MagicItem::InitializeData();
    }
};
// src: PC_PDB_2019 0x140073440
EnchantmentItem::EnchantmentItem() {data.eSpellType=6;cFormType=24;InitializeData();}

}   // namespace ns_EnchantmentItem_ctor

// @f4 0x142b53130
namespace ns_atexit_sEnchantmentFactory {
// Destroys the global ConcreteFormFactory<EnchantmentItem, 24>: clears the factory slot of form type 24 (0x18), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class EnchantmentItem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for EnchantmentItem (form type 24).
extern ConcreteFormFactory<EnchantmentItem, 24> sEnchantmentFactory;

// Destroys the global factory at shutdown.
void atexit_sEnchantmentFactory()
{
    sEnchantmentFactory.ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sEnchantmentFactory
