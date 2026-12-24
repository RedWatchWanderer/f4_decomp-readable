// Functions of shared/tesforms/world/TESWaterForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140489ba0
namespace ns_TESWaterForm_ctor {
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

// A form's texture.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    uint8_t pad08[0x8];
};

// A colour with alpha.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct NiColorA {
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
};
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

// The settings of the water shader.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
struct WaterShaderData {
    WaterShaderData() { Initialize(); }
    // src: PC_PDB_2019 (bound name)
    void Initialize();
    uint8_t pad00[0xD0];
};

class BGSMaterialType;
class BGSSoundDescriptorForm;
class SpellItem;
class NiTexture;
class TESObjectACTI;
class BSWaterShaderMaterial;
class TESImageSpace;
// A kind of water.  src: PC_PDB_2019 (class name, bases and layout)
class TESWaterForm : public TESForm, public TESFullName {
public:
    // src: PC_PDB_2019 (bound name)
    TESWaterForm();
    virtual ~TESWaterForm();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    bool bNeedUpdate;                             // +30
    NiColorA fTexScroll0;                         // +34
    NiColorA fTexScroll1;                         // +44
    NiColorA fTexScroll2;                         // +54
    TESTexture NoiseTexture0;                     // +68
    TESTexture NoiseTexture1;                     // +78
    TESTexture NoiseTexture2;                     // +88
    uint8_t cAlpha;                               // +98
    uint8_t cFlags;                               // +99
    BGSMaterialType* pMaterialType;               // +A0
    BGSSoundDescriptorForm* pWaterSound;          // +A8
    WaterShaderData Data;                         // +B0
    TESWaterForm* pWaterWeatherControl[3];        // +180
    int32_t iCurrentTextureSelect01;              // +198
    int32_t iCurrentTextureSelect02;              // +19C
    uint32_t fFrequencyX;                         // +1A0
    uint32_t fFrequencyY;                         // +1A4
    int32_t iOctaves;                             // +1A8
    float fAmplitude;                             // +1AC
    float fLacunarity;                            // +1B0
    float fBias;                                  // +1B4
    float fGain;                                  // +1B8
    SpellItem* pConsumeSpell;                     // +1C0
    SpellItem* pContactSpell;                     // +1C8
    NiPointer<NiTexture> spNoiseTexture0;         // +1D0
    NiPointer<NiTexture> spNoiseTexture1;         // +1D8
    NiPointer<NiTexture> spNoiseTexture2;         // +1E0
    TESObjectACTI* pPlaceableAutoWater;           // +1E8
    TESObjectACTI* pPlaceableLODWater;            // +1F0
    BSWaterShaderMaterial* pWaterShaderMaterial;  // +1F8
    bool bResetNoiseTextures;                     // +200
    TESImageSpace* pImageSpace;                   // +208
    NiPoint3 kLinearVelocity;                     // +210
    NiPoint3 kAngularVelocity;                    // +21C
};

// Builds an empty kind of water, then sets the data and noise defaults.
// src: PC_PDB_2019 0x140489ba0
TESWaterForm::TESWaterForm()
{
    formType = 0x57;
    InitializeData();
    iCurrentTextureSelect01 = 0;
    iCurrentTextureSelect02 = 0;
    fFrequencyX = 9;
    fFrequencyY = 9;
    iOctaves = 4;
    fAmplitude = 0.5f;
    fLacunarity = 2.0f;
    fBias = 0.5f;
    fGain = 0.5f;
    pContactSpell = 0;
    pConsumeSpell = 0;
    bNeedUpdate = true;
    bResetNoiseTextures = false;
    pPlaceableAutoWater = 0;
    pPlaceableLODWater = 0;
    pWaterShaderMaterial = 0;
}
}   // namespace ns_TESWaterForm_ctor

// @f4 0x14048b500
namespace ns_TESFile_GetChunkDataStructStream_WaterShaderData {

// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool TESFile_GetChunkData_void_u_int(SaveSource* a_source, void* a_data, uint32_t a_size);
void WaterShaderData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_WaterShaderData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        WaterShaderData_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_WaterShaderData

// @f4 0x14048b710
namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_ctor {
// The constructor of ConcreteObjectFormFactory<TESWaterForm, 87, 29, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 87 (0x57); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESWaterForm;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14048b710 {
public:
    IFormFactory_14048b710(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14048b710();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14048b710* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14048b710 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14048b710(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESWaterForm, 87, 29, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_ctor

// @f4 0x14048b780
namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_dtor {
// The destructor of ConcreteFormFactory<TESWaterForm, 87>: clears the factory slot of form type 87 (0x57), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESWaterForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESWaterForm_87_29_7_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESWaterForm_87_29_7_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESWaterForm, 87>::ConcreteObjectFormFactory_TESWaterForm_87_29_7_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_dtor

// @f4 0x142b6acc0
namespace ns_atexit_sWaterTypeFactory {
// Destroys the global ConcreteFormFactory<TESWaterForm, 87>: clears the factory slot of form type 87 (0x57), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESWaterForm;  // src: RTTI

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

// The global factory for TESWaterForm (form type 87).
extern ConcreteFormFactory<TESWaterForm, 87> sWaterTypeFactory;

// Destroys the global factory at shutdown.
void atexit_sWaterTypeFactory()
{
    sWaterTypeFactory.ConcreteFormFactory<TESWaterForm, 87>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sWaterTypeFactory
