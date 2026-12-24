// Functions of shared/tesforms/gameplay/BGSSoundCategory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "Setting.h"

// @f4 0x1404bcfa0
namespace ns_BGSSoundCategory_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// The sound system's view of a sound category.  src: PC_PDB_2019 (class name)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

// A group of sounds with shared volume settings.  src: PC_PDB_2019 (class name, field names)
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSoundCategory();
    virtual ~BGSSoundCategory();
    BGSSoundCategory* pParentCategory;
    BGSSoundCategory* pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    unsigned int uiAppFlags;
    unsigned short usAttenuation[6];
    unsigned short usStateFlags;
    unsigned short usStaticMult;
    unsigned short usDefaultMenuValue;
};

BGSSoundCategory::BGSSoundCategory()
    : pParentCategory(0), pSliderCategory(0), fVolumeMult(1.0f), fSnapshotMult(1.0f), fCurrCompressionMult(1.0f),
      fFullyCompressedMult(1.0f), fFrequencyMult(1.0f), fMinFrequencyMult(0.1f), uiAppFlags(0), usStateFlags(0),
      usStaticMult(0xffff), usDefaultMenuValue(0xffff)
{
    formType = 0x86;
    memset(usAttenuation, 0, sizeof(usAttenuation));
}
}   // namespace ns_BGSSoundCategory_ctor

// @f4 0x1404bdbc0
namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_ctor {
// The constructor of ConcreteObjectFormFactory<BGSSoundCategory, 134, 96, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 134 (0x86); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSSoundCategory;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404bdbc0 {
public:
    IFormFactory_1404bdbc0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404bdbc0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404bdbc0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404bdbc0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404bdbc0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSSoundCategory, 134, 96, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_ctor

// @f4 0x1404bdd50
namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_dtor {
// The destructor of ConcreteFormFactory<BGSSoundCategory, 134>: clears the factory slot of form type 134 (0x86), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSSoundCategory;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSSoundCategory, 134>::ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundCategory_134_96_8_dtor

// @f4 0x142b6bf40
namespace ns_atexit_sSoundCategoryFactory {
// Destroys the global ConcreteFormFactory<BGSSoundCategory, 134>: clears the factory slot of form type 134 (0x86), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSSoundCategory;  // src: RTTI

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

// The global factory for BGSSoundCategory (form type 134).
extern ConcreteFormFactory<BGSSoundCategory, 134> sSoundCategoryFactory;

// Destroys the global factory at shutdown.
void atexit_sSoundCategoryFactory()
{
    sSoundCategoryFactory.ConcreteFormFactory<BGSSoundCategory, 134>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sSoundCategoryFactory
