// Functions of shared/tesforms/world/TESClimate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140398880
namespace ns_TESClimate_ctor {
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

// A texture file name.  src: PC_PDB_2019 (class name)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    uint8_t pad08[0x8];
};
// A form's model.  src: PC_PDB_2019 (class name)
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    virtual ~TESModel();
    uint8_t pad08[0x28];
};
// The weathers a climate picks from.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESWeatherList : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESWeatherList();
    virtual ~TESWeatherList();
    uint8_t pad08[0x8];
};

// A world's sky: its weathers, sun, moons and their timings.  src: PC_PDB_2019 (class name, field names)
class TESClimate : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESClimate();
    virtual ~TESClimate();
    TESModel mNightSky;
    TESWeatherList weatherList;
    TESTexture txSkyObjects[2];
    // Sunrise and sunset times, volatility, and the moons byte (bits 0-5: phase length).  src: PC_PDB_2019 (field
    // name); meaning src: modding community (CLIMATE_DATA)
    unsigned char ucData[6];
};

TESClimate::TESClimate()
{
    formType = 0x3a;
    memset(ucData, 0, sizeof(ucData));
    ucData[5] = (ucData[5] & 0xc3) | 3;
}
}   // namespace ns_TESClimate_ctor

// @f4 0x140398c40
namespace ns_TESClimate_MakeDefault {
class MemoryManager {
  public:
    void *Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void *memory, bool aligned);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);

static inline MemoryManager &GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedString {
    const char *data;

  public:
    BSFixedString &operator=(const char *);
};

class TESForm;
class BaseFormComponent {
  public:
    virtual ~BaseFormComponent();
    virtual unsigned GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent *);
    virtual void CopyComponent(BaseFormComponent *, TESForm *);
};
class TESForm : public BaseFormComponent {
  public:
    virtual ~TESForm();
    static TESForm *GetFormByNumericID(unsigned id);
    void *SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESWeather : public TESForm {};
struct TextureContext {
    unsigned previous;
    TextureContext() : previous(etMemContextS_2) { etMemContextS_2 = 98; }
    ~TextureContext() { etMemContextS_2 = previous; }
};
struct TESTexture : BaseFormComponent {
    BSFixedString TextureName;
    void SetTextureName(const char *name) {
        TextureContext context;
        TextureName = name;
    }
};
namespace BSResource {
struct ID;
}
struct TESModel : BaseFormComponent {
    virtual const char *GetModel() const;
    virtual void SetModel(const char *);
    BSFixedString cModel;
    BSResource::ID *pTexturesA, *pMaterialsA;
    unsigned *pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};
class TESGlobal;
struct WeatherEntry {
    TESWeather *weather;
    unsigned chance;
    TESGlobal *chanceVar;
    void *operator new(size_t size) throw() { return GetMemoryManager().Allocate(size, 0, false); }
    void operator delete(void *ptr) { GetMemoryManager().Deallocate(ptr, false); }
    WeatherEntry() : weather(0), chance(0), chanceVar(0) {}
};
typedef BSSimpleList<WeatherEntry *> WeatherList;
extern void BSSimpleList_WeatherEntry_RemoveAll(WeatherList *, void *, void *);
struct WeatherNode : WeatherList {
    ~WeatherNode() { BSSimpleList_WeatherEntry_RemoveAll(this, 0, 0); }
    void operator delete(void *p) { GetMemoryManager().Deallocate(p, false); }
    void *operator new(size_t size) throw() { return GetMemoryManager().Allocate(size, 0, false); }
    explicit WeatherNode(WeatherEntry *entry) {
        m_item = entry;
        m_pkNext = 0;
    }
};

class TESClimate : public TESForm {
  public:
    TESModel mNightSky;
    WeatherList weatherList;
    TESTexture txSkyObjects[2];
    unsigned char ucData[6];
    void MakeDefault();
};

// src: PC_PDB_2019 0x140398c40
void TESClimate::MakeDefault() {
    txSkyObjects[0].SetTextureName("Sky\\Sun.dds");
    txSkyObjects[1].SetTextureName("Sky\\SunGlare.dds");
    mNightSky.SetModel("Sky\\Stars.nif");
    ucData[0] = 36;
    ucData[1] = 42;
    ucData[2] = 108;
    ucData[3] = 114;
    ucData[4] = 0;
    ucData[5] = 0x80 | 0x40 | 3;

    while (weatherList.m_pkNext) {
        WeatherList *next = weatherList.m_pkNext->m_pkNext;
        weatherList.m_pkNext->m_pkNext = 0;
        delete static_cast<WeatherNode *>(weatherList.m_pkNext);
        weatherList.m_pkNext = next;
    }
    weatherList.m_item = 0;
    WeatherEntry *entry = new WeatherEntry;
    entry->weather = dynamic_cast<TESWeather *>(TESForm::GetFormByNumericID(0x15e));
    entry->chance = 100;
    if (entry->weather) {
        if (weatherList.m_item) {
            WeatherList *node = new WeatherNode(weatherList.m_item);
            node->m_pkNext = weatherList.m_pkNext;
            weatherList.m_pkNext = node;
        }
        weatherList.m_item = entry;
    } else {
        delete entry;
    }
}
}   // namespace ns_TESClimate_MakeDefault

// @f4 0x1403990f0
namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_ctor {
// The constructor of ConcreteObjectFormFactory<TESClimate, 58, 56, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 58 (0x3a); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESClimate;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1403990f0 {
public:
    IFormFactory_1403990f0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1403990f0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1403990f0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1403990f0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1403990f0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_ctor

// @f4 0x140399180
namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_dtor {
// The destructor of ConcreteFormFactory<TESClimate, 58>: clears the factory slot of form type 58 (0x3a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESClimate;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESClimate_58_56_7_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESClimate_58_56_7_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESClimate, 58>::ConcreteObjectFormFactory_TESClimate_58_56_7_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_dtor

// @f4 0x142b68840
namespace ns_atexit_sClimateFactory {
// Destroys the global ConcreteFormFactory<TESClimate, 58>: clears the factory slot of form type 58 (0x3a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESClimate;  // src: RTTI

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

// The global factory for TESClimate (form type 58).
extern ConcreteFormFactory<TESClimate, 58> sClimateFactory;

// Destroys the global factory at shutdown.
void atexit_sClimateFactory()
{
    sClimateFactory.ConcreteFormFactory<TESClimate, 58>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sClimateFactory
