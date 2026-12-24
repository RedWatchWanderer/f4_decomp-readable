// Functions of shared/tesforms/objects/BGSProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1402f9e20
namespace ns_BGSProjectile_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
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

// A form's model.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    virtual ~TESModel();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    uint8_t pad08[0x28];
};
// A form that is loaded ahead of use.  src: PC_PDB_2019 (class name)
class BGSPreloadable : public BaseFormComponent {
public:
    virtual ~BGSPreloadable();
};

class TESObjectLIGH;
class BGSExplosion;
class BGSSoundDescriptorForm;
class TESObjectWEAP;
class BGSTextureSet;
class BGSCollisionLayer;
class BGSProjectile;
// A projectile's data record.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
// The default relaunch interval, 0.25.  src: reasoned (a constant the game reads from memory)
extern const float fDefaultRelaunchInterval_uValue_str;
struct BGSProjectileData {
    BGSProjectileData()
    {
        explosionProximity = 0.0f;
        explosionTimer = 0.0f;
        flags = 0x10000;
        gravity = 0.0f;
        speed = 1000.0f;
        range = 4000.0f;
        light = 0;
        muzzleFlashLight = 0;
        explosionType = 0;
        activeSoundLoop = 0;
        muzzleFlashDuration = 0.0f;
        fadeOutTime = 0.0f;
        force = 0.0f;
        countdownSound = 0;
        deactivateSound = 0;
        defaultWeaponSource = 0;
        coneSpread = 0.0f;
        collisionRadius = 10.0f;
        lifetime = 0.0f;
        relaunchInterval = fDefaultRelaunchInterval_uValue_str;
        decalData = 0;
        collisionLayer = 0;
        vatsProjectile = 0;
        tracerFrequency = 0;
    }
    uint32_t flags;                          // +00
    float gravity;                           // +04
    float speed;                             // +08
    float range;                             // +0C
    TESObjectLIGH* light;                    // +10
    TESObjectLIGH* muzzleFlashLight;         // +18
    float explosionProximity;                // +20
    float explosionTimer;                    // +24
    BGSExplosion* explosionType;             // +28
    BGSSoundDescriptorForm* activeSoundLoop; // +30
    float muzzleFlashDuration;               // +38
    float fadeOutTime;                       // +3C
    float force;                             // +40
    BGSSoundDescriptorForm* countdownSound;  // +48
    BGSSoundDescriptorForm* deactivateSound; // +50
    TESObjectWEAP* defaultWeaponSource;      // +58
    float coneSpread;                        // +60
    float collisionRadius;                   // +64
    float lifetime;                          // +68
    float relaunchInterval;                  // +6C
    BGSTextureSet* decalData;                // +70
    BGSCollisionLayer* collisionLayer;       // +78
    BGSProjectile* vatsProjectile;           // +80
    int8_t tracerFrequency;                  // +88
};

// A projectile.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable,
                      public BGSDestructibleObjectForm {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProjectile();
    virtual ~BGSProjectile();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    BGSProjectileData Data;     // +C0  src: PC_PDB_2019 (layout)
    TESModel MuzzleFlashModel;  // +150  src: PC_PDB_2019 (layout)
    uint32_t eSoundLevel;       // +180  src: PC_PDB_2019 (layout; a SOUND_LEVEL)
};

// Builds a projectile with the default data, then sets the form type and the data defaults.
// src: PC_PDB_2019 0x1402f9e20
BGSProjectile::BGSProjectile()
{
    formType = 0x33;
    InitializeData();
}
}   // namespace ns_BGSProjectile_ctor

// @f4 0x1402fb590
namespace ns_TESFile_GetChunkDataStructStream_BGSProjectileData {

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
void BGSProjectileData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_BGSProjectileData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        BGSProjectileData_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSProjectileData

// @f4 0x1402fb7a0
namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSProjectile, 51, 32, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 51 (0x33); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSProjectile;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402fb7a0 {
public:
    IFormFactory_1402fb7a0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402fb7a0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1402fb7a0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402fb7a0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402fb7a0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSProjectile, 51, 32, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_ctor

// @f4 0x1402fb810
namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_dtor {
// The destructor of ConcreteFormFactory<BGSProjectile, 51>: clears the factory slot of form type 51 (0x33), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSProjectile;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSProjectile_51_32_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSProjectile_51_32_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSProjectile, 51>::ConcreteObjectFormFactory_BGSProjectile_51_32_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_dtor

// @f4 0x1429c23e0
namespace ns_init_fArrowWobbleCurve {
// src: PC_PDB_2019 0x1429c23e0: fArrowWobbleCurve. One definition, two functions: its dynamic initializer 0x1429c23e0 and its atexit
// destructor 0x142b634e0.
SettingT<GameSettingCollection> fArrowWobbleCurve("fArrowWobbleCurve", 1.0f);
}   // namespace ns_init_fArrowWobbleCurve

// @f4 0x1429c2450
namespace ns_init_fArrowWobbleDuration {
// src: PC_PDB_2019 0x1429c2450: fArrowWobbleDuration. One definition, two functions: its dynamic initializer 0x1429c2450 and its atexit
// destructor 0x142b63520.
SettingT<GameSettingCollection> fArrowWobbleDuration("fArrowWobbleDuration", 1.0f);
}   // namespace ns_init_fArrowWobbleDuration

// @f4 0x1429c24c0
namespace ns_init_fArrowWobblePeriod {
// src: PC_PDB_2019 0x1429c24c0: fArrowWobblePeriod. One definition, two functions: its dynamic initializer 0x1429c24c0 and its atexit
// destructor 0x142b63560.
SettingT<GameSettingCollection> fArrowWobblePeriod("fArrowWobblePeriod", 0.05f);
}   // namespace ns_init_fArrowWobblePeriod

// @f4 0x1429c2550
namespace ns_init_fDefaultRelaunchInterval {
// src: PC_PDB_2019 0x1429c2550: fDefaultRelaunchInterval. One definition, two functions: its dynamic initializer 0x1429c2550 and its atexit
// destructor 0x142b635a0.
SettingT<GameSettingCollection> fDefaultRelaunchInterval("fDefaultRelaunchInterval", 0.25f);
}   // namespace ns_init_fDefaultRelaunchInterval

// @f4 0x142b634a0
namespace ns_atexit_fArrowWobbleAmplitude {
// src: PC_PDB_2019 0x1429c2370: fArrowWobbleAmplitude. One definition, two functions: its dynamic initializer 0x1429c2370 and its atexit
// destructor 0x142b634a0.
SettingT<GameSettingCollection> fArrowWobbleAmplitude("fArrowWobbleAmplitude", 0.1f);
}   // namespace ns_atexit_fArrowWobbleAmplitude

// @f4 0x142b634e0
namespace ns_atexit_fArrowWobbleCurve {
// src: PC_PDB_2019 0x1429c23e0: fArrowWobbleCurve. One definition, two functions: its dynamic initializer 0x1429c23e0 and its atexit
// destructor 0x142b634e0.
SettingT<GameSettingCollection> fArrowWobbleCurve("fArrowWobbleCurve", 1.0f);
}   // namespace ns_atexit_fArrowWobbleCurve

// @f4 0x142b63520
namespace ns_atexit_fArrowWobbleDuration {
// src: PC_PDB_2019 0x1429c2450: fArrowWobbleDuration. One definition, two functions: its dynamic initializer 0x1429c2450 and its atexit
// destructor 0x142b63520.
SettingT<GameSettingCollection> fArrowWobbleDuration("fArrowWobbleDuration", 1.0f);
}   // namespace ns_atexit_fArrowWobbleDuration

// @f4 0x142b63560
namespace ns_atexit_fArrowWobblePeriod {
// src: PC_PDB_2019 0x1429c24c0: fArrowWobblePeriod. One definition, two functions: its dynamic initializer 0x1429c24c0 and its atexit
// destructor 0x142b63560.
SettingT<GameSettingCollection> fArrowWobblePeriod("fArrowWobblePeriod", 0.05f);
}   // namespace ns_atexit_fArrowWobblePeriod

// @f4 0x142b635a0
namespace ns_atexit_fDefaultRelaunchInterval {
// src: PC_PDB_2019 0x1429c2550: fDefaultRelaunchInterval. One definition, two functions: its dynamic initializer 0x1429c2550 and its atexit
// destructor 0x142b635a0.
SettingT<GameSettingCollection> fDefaultRelaunchInterval("fDefaultRelaunchInterval", 0.25f);
}   // namespace ns_atexit_fDefaultRelaunchInterval

// @f4 0x142b635e0
namespace ns_atexit_sProjectileFactory {
// Destroys the global ConcreteFormFactory<BGSProjectile, 51>: clears the factory slot of form type 51 (0x33), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSProjectile;  // src: RTTI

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

// The global factory for BGSProjectile (form type 51).
extern ConcreteFormFactory<BGSProjectile, 51> sProjectileFactory;

// Destroys the global factory at shutdown.
void atexit_sProjectileFactory()
{
    sProjectileFactory.ConcreteFormFactory<BGSProjectile, 51>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sProjectileFactory
