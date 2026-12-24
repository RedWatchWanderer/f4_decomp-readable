// Functions of shared/tesforms/character/TESFaction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <float.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1405a4520
namespace ns_TESFaction_ctor {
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

// A form's reactions to other factions and races.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESReactionForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESReactionForm();
    virtual ~TESReactionForm();
    uint8_t pad08[0x18];
};

class TESNPC;
// One rank of a faction.  src: PC_PDB_2019 (struct name)
struct RANK_DATA;
// A game time used by the AI.  src: PC_PDB_2019 (class name); layout src: reasoned
class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}
    float fTime;
};

// A group actors belong to, with ranks, crimes and vendors.  src: PC_PDB_2019 (class name, field names)
class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESFaction();
    virtual ~TESFaction();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    // A BSTHashMap<const TESNPC*, unsigned int>.  src: PC_PDB_2019 (field name)
    void* pCrimeGoldMap;
    // FACTION_DATA, FACTION_CRIME_DATA and FACTION_VENDOR_DATA (set by InitializeData).  src: PC_PDB_2019 (field names);
    // layout src: reasoned
    uint8_t data[0x8];
    uint8_t CrimeData[0x48];
    uint8_t VendorData[0x38];
    BSSimpleList<RANK_DATA*> m_rankDataList;
    int iMajorCrime;
    int iMinorCrime;
    AITimeStamp fResistArrestTimeStamp;
    float fPCEnemyFlagTimeStamp;
};

TESFaction::TESFaction()
{
    m_rankDataList.m_item = 0;
    m_rankDataList.m_pkNext = 0;
    InitializeData();
    formType = 0xe;
}
}   // namespace ns_TESFaction_ctor

// @f4 0x1405a5790
namespace ns_TESFaction_AddRankData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void* AllocateFromHeap(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct EntryName {
    void BGSLocalizedString_ctor_void();

    void* text;
};

struct EntryData {
    void TESTexture_ctor();

    void* unk00;
    void* unk08;
};

// Entry kept in the owner's list: two names and a data block.
struct Entry {
    static void* operator new(size_t size) { return AllocateFromHeap(size); }
    static void operator delete(void* memory);

    Entry()
    {
        name.BGSLocalizedString_ctor_void();
        label.BGSLocalizedString_ctor_void();
        data.TESTexture_ctor();
    }

    EntryName name;
    EntryName label;
    EntryData data;
};

template <class T> struct SimpleList {
    struct Node {
        static void* operator new(size_t size) { return AllocateFromHeap(size); }
        static void operator delete(void* memory);

        Node(T* value) : item(value), next(0) {}

        T* item;
        Node* next;
    };

    Node head;
};

struct EntryOwner {
    uint8_t unk00[0xe0];
    SimpleList<Entry> entries;

    uint32_t TESFaction_AddRankData();
};

// Creates a new entry, appends it to the list and returns its index.
uint32_t EntryOwner::TESFaction_AddRankData()
{
    uint32_t index = 0;
    Entry* entry = new Entry();
    SimpleList<Entry>::Node* last = 0;
    SimpleList<Entry>::Node* node = &entries.head;
    while (node) {
        SimpleList<Entry>::Node* next = node->next;
        if (!next && !node->item)
            break;
        ++index;
        last = node;
        node = next;
    }
    if (last) {
        if (entry) {
            SimpleList<Entry>::Node* tail = last;
            while (tail->next)
                tail = tail->next;
            if (tail->item)
                tail->next = new SimpleList<Entry>::Node(entry);
            else
                tail->item = entry;
        }
    } else if (entry) {
        SimpleList<Entry>::Node& head = entries.head;
        if (head.item) {
            SimpleList<Entry>::Node* moved = new SimpleList<Entry>::Node(head.item);
            moved->next = head.next;
            head.next = moved;
        }
        head.item = entry;
    }
    return index;
}
}   // namespace ns_TESFaction_AddRankData

// @f4 0x1405a6ad0
namespace ns_TESFile_GetChunkDataStructStream_GROUP_REACTION {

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
void GROUP_REACTION_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_GROUP_REACTION(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        GROUP_REACTION_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_GROUP_REACTION

// @f4 0x1405a7050
namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_ctor {
// The constructor of ConcreteObjectFormFactory<TESFaction, 14, 53, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 14 (0xe); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESFaction;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1405a7050 {
public:
    IFormFactory_1405a7050(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1405a7050();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1405a7050* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1405a7050 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1405a7050(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESFaction, 14, 53, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_ctor

// @f4 0x1405a72e0
namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_dtor {
// The destructor of ConcreteFormFactory<TESFaction, 14>: clears the factory slot of form type 14 (0xe), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESFaction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESFaction_14_53_5_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESFaction_14_53_5_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESFaction, 14>::ConcreteObjectFormFactory_TESFaction_14_53_5_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_dtor

// @f4 0x1429d5b00
namespace ns_init_iDaysToRespawnVendor {
// src: PC_PDB_2019 0x1429d5b00: iDaysToRespawnVendor. One definition, two functions: its dynamic initializer 0x1429d5b00 and its atexit
// destructor 0x142b6e310.
SettingT<GameSettingCollection> iDaysToRespawnVendor("iDaysToRespawnVendor", 1);
}   // namespace ns_init_iDaysToRespawnVendor

// @f4 0x142b6e310
namespace ns_atexit_iDaysToRespawnVendor {
// src: PC_PDB_2019 0x1429d5b00: iDaysToRespawnVendor. One definition, two functions: its dynamic initializer 0x1429d5b00 and its atexit
// destructor 0x142b6e310.
SettingT<GameSettingCollection> iDaysToRespawnVendor("iDaysToRespawnVendor", 1);
}   // namespace ns_atexit_iDaysToRespawnVendor

// @f4 0x142b6e350
namespace ns_atexit_sFactionFactory {
// Destroys the global ConcreteFormFactory<TESFaction, 14>: clears the factory slot of form type 14 (0xe), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESFaction;  // src: RTTI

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

// The global factory for TESFaction (form type 14).
extern ConcreteFormFactory<TESFaction, 14> sFactionFactory;

// Destroys the global factory at shutdown.
void atexit_sFactionFactory()
{
    sFactionFactory.ConcreteFormFactory<TESFaction, 14>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sFactionFactory
