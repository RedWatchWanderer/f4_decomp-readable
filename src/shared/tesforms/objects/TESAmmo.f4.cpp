// Functions of shared/tesforms/objects/TESAmmo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x14030c6b0
namespace ns_TESAmmo_ctor {
class BaseFormComponent {
public:
  virtual ~BaseFormComponent() {}
};
class BSFixedStringCS {
  const char *data;

public:
  ~BSFixedStringCS();
};
class BGSLocalizedString : public BSFixedStringCS { public: BGSLocalizedString(); };
extern void BGSLocalizedString_SetString(BGSLocalizedString *self, const char *apData);
class TESBoundObject {
protected:
  char formData[0x12];
  unsigned char cFormType;
  char boundState[0x4d];

public:
  TESBoundObject();
  virtual ~TESBoundObject();
};
class TESFullName : public BaseFormComponent {
  BGSLocalizedString fullName;
};
class BGSModelMaterialSwap {
  char modelState[0x38];

public:
  BGSModelMaterialSwap();
  virtual ~BGSModelMaterialSwap();
};
class TESTexture {
  BSFixedStringCS textureName;

public:
  virtual ~TESTexture();
};
class TESIcon : public TESTexture { public: TESIcon(); };
class BGSMessageIcon {
  TESIcon icon;

public:
  BGSMessageIcon();
  virtual ~BGSMessageIcon();
};
class TESValueForm {
  unsigned value;

public:
  TESValueForm();
  virtual ~TESValueForm();
};
class BGSDestructibleObjectForm {
  void *destructible;

public:
  BGSDestructibleObjectForm();
  virtual ~BGSDestructibleObjectForm();
};
class BGSPickupPutdownSounds {
  void *pickupSound, *putdownSound;
public:
  BGSPickupPutdownSounds();
  virtual ~BGSPickupPutdownSounds();
};
class TESDescription : public BaseFormComponent {
public:
  TESDescription();
  virtual ~TESDescription();
  char descriptionState[0x10];
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
  void *keywords;
  unsigned numKeywords;

public:
  BGSKeywordForm();
  virtual ~BGSKeywordForm();
};
class TESWeightForm {
  float weight;

public:
  TESWeightForm();
  virtual ~TESWeightForm();
};
class TESModel {
  char modelState[40];

public:
  TESModel();
  virtual ~TESModel();
  virtual void InitializeData();
  virtual void ClearData();
};
class TESAmmo : public TESBoundObject,
                public TESFullName,
                public BGSModelMaterialSwap,
                public TESIcon,
                public BGSMessageIcon,
                public TESValueForm,
                public BGSDestructibleObjectForm,
                public BGSPickupPutdownSounds,
                public TESDescription,
                public BGSKeywordForm,
                public TESWeightForm {
  char data[24];
  BGSLocalizedString ShortDesc;
  TESModel ShellCasing;

public:
  TESAmmo();
  virtual ~TESAmmo();
};

// src: PC_PDB_2019 0x14030c6b0
TESAmmo::TESAmmo() {
  cFormType = 44;
  memset(&data, 0, sizeof(data));
  BGSLocalizedString_SetString(&ShortDesc, 0);
  ShellCasing.ClearData();
}
}   // namespace ns_TESAmmo_ctor

// @f4 0x14030e040
namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_ctor {
// The constructor of ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 44 (0x2c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESAmmo;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14030e040 {
public:
    IFormFactory_14030e040(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14030e040();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14030e040* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14030e040 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14030e040(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_ctor

// @f4 0x14030e210
namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_dtor {
// The destructor of ConcreteFormFactory<TESAmmo, 44>: clears the factory slot of form type 44 (0x2c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESAmmo;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESAmmo_44_20_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESAmmo_44_20_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESAmmo, 44>::ConcreteObjectFormFactory_TESAmmo_44_20_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_dtor

// @f4 0x14030e620
namespace ns_BSTArray_ConstructDefaultItems_TESAmmo {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class bhkPhysicsSystem;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSScrapArray<unsigned int>.
class Unknown_IndexArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_IndexArray(uint32_t count)
    {
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }
};

// bhkUtilFunctions::SystemIndexData.  src: PC_PDB_2019 bhkUtilFunctions::SystemIndexData
struct Unknown_Data {
    Unknown_Data() : pOldSystem(0), BodyIdxA(32) {}

    bhkPhysicsSystem* pOldSystem;
    Unknown_IndexArray BodyIdxA;
};

// A BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14030e620
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::ConstructDefaultItems
    // src: PC_PDB_2019 0x14030e620
    void BSTArray_ConstructDefaultItems_TESAmmo(uint32_t aiStartIndex, uint32_t aiCount);
};

// Default-constructs aiCount items from aiStartIndex on.
void Unknown_Array::BSTArray_ConstructDefaultItems_TESAmmo(uint32_t aiStartIndex, uint32_t aiCount)
{
    Unknown_Data* item = static_cast<Unknown_Data*>(pBuffer) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (item) Unknown_Data;
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_TESAmmo

// @f4 0x1429c3270
namespace ns_init_iMaxArrowsInQuiver {
// src: PC_PDB_2019 0x1429c3270: iMaxArrowsInQuiver. One definition, two functions: its dynamic initializer 0x1429c3270 and its atexit
// destructor 0x142b63ba0.
SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);
}   // namespace ns_init_iMaxArrowsInQuiver

// @f4 0x142b63ba0
namespace ns_atexit_iMaxArrowsInQuiver {
// src: PC_PDB_2019 0x1429c3270: iMaxArrowsInQuiver. One definition, two functions: its dynamic initializer 0x1429c3270 and its atexit
// destructor 0x142b63ba0.
SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);
}   // namespace ns_atexit_iMaxArrowsInQuiver

// @f4 0x142b63be0
namespace ns_atexit_sAmmoFactory {
// Destroys the global ConcreteFormFactory<TESAmmo, 44>: clears the factory slot of form type 44 (0x2c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESAmmo;  // src: RTTI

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

// The global factory for TESAmmo (form type 44).
extern ConcreteFormFactory<TESAmmo, 44> sAmmoFactory;

// Destroys the global factory at shutdown.
void atexit_sAmmoFactory()
{
    sAmmoFactory.ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sAmmoFactory
