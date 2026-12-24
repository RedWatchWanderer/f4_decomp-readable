// Functions of shared/magic/SpellItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x14007d340
namespace ns_SpellItem_ctor {
class BGSEquipSlot;
class BGSPerk;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    void* fullName;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
public:
    MagicItem();

    virtual void InitializeData();

    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
};

class BGSEquipType : public BaseFormComponent
{
public:
    BGSEquipType();

    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void SetEquipSlot(BGSEquipSlot* apSlot);

    BGSEquipSlot* pEquipSlot;
};

class BGSMenuDisplayObject : public BaseFormComponent
{
public:
    BGSMenuDisplayObject();

    void* pMenuDisplayObject;
};

class TESDescription : public BaseFormComponent
{
public:
    TESDescription();

    uint64_t unk08;
    uint64_t unk10;
};

// The default equip slot for spells.
extern BGSEquipSlot* SpellEquipSlot_pForm;

enum
{
    FORM_TYPE_SPELL = 0x19
};

class SpellItem : public MagicItem, public BGSEquipType, public BGSMenuDisplayObject, public TESDescription
{
public:
    struct Data
    {
        Data() : iCostOverride(-1), uiFlags(0), eSpellType(0), fChargeTime(0.0f), eCastingType(3), eDelivery(5), fCastDuration(0.0f) { uint64_t* p = (uint64_t*)&fCastDuration; *p = 0; }

        int32_t iCostOverride;
        uint32_t uiFlags;
        int32_t eSpellType;
        float fChargeTime;
        int32_t eCastingType;
        int32_t eDelivery;
        float fCastDuration;
        float fRange;
        BGSPerk* pCastingPerk;
    };

    SpellItem();

    Data data;
};

// src: PC_PDB_2019 0x14007d340
SpellItem::SpellItem()
{
    formType = FORM_TYPE_SPELL;
    data.iCostOverride = -1;
    data.uiFlags = 0;
    data.eSpellType = 0;
    data.fChargeTime = 0.0f;
    data.eCastingType = 3;
    data.eDelivery = 5;
    data.fRange = 0.0f;
    data.pCastingPerk = 0;
    InitializeData();
    BGSEquipType* pEquipType = this;
    pEquipType->SetEquipSlot(SpellEquipSlot_pForm);
}
}   // namespace ns_SpellItem_ctor

// @f4 0x14007e450
namespace ns_TESFile_GetChunkDataStructStream_SpellItem_Data {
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
void SpellItem_Data_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_SpellItem_Data(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        SpellItem_Data_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_SpellItem_Data

// @f4 0x142b542e0
namespace ns_atexit_sSpellItemFactory {
// Destroys the global ConcreteFormFactory<SpellItem, 25>: clears the factory slot of form type 25 (0x19), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class SpellItem;  // src: RTTI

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

// The global factory for SpellItem (form type 25).
extern ConcreteFormFactory<SpellItem, 25> sSpellItemFactory;

// Destroys the global factory at shutdown.
void atexit_sSpellItemFactory()
{
    sSpellItemFactory.ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sSpellItemFactory
