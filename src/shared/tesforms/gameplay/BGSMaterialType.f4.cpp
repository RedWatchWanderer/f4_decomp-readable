// Functions of shared/tesforms/gameplay/BGSMaterialType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1404b2eb0
namespace ns_BGSMaterialType_dtor {
// src: PC_PDB_2019 0x1404b2eb0
// virtual BGSMaterialType::~BGSMaterialType() (Shared/TESForms/Gameplay/BGSMaterialType.cpp): drops the material from
// the material-ID map, clears the breakable FX model, then the members and the TESForm base go.

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* _Dst, size_t _DstSize, const void* _Src, size_t _MaxCount);

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;   // 00
};

// src: PC_PDB_2019 (BaseFormComponent: slot 3 is ClearDataComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void VirtualSlot01();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

// src: PC_PDB_2019 (TESModel)
class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel();

    BSFixedString cModel;          // 08
    unsigned int* pTextures;       // 10
    unsigned int* pMaterials;      // 18
    unsigned int* pAddons;         // 20
    char cNumTextures;             // 28
    char cNumAddons;               // 29
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    void* pSourceFiles;            // 08
    unsigned int iFormFlags;       // 10
    unsigned int iFormID;          // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;       // 1a
};

// src: PC_PDB_2019 (NiColor)
struct NiColor
{
    float r, g, b;
};

class BGSImpactDataSet;

// src: PC_PDB_2019
class BGSMaterialType : public TESForm
{
public:
    virtual ~BGSMaterialType();

    TESModel BreakableFXModel;                // 20
    BGSMaterialType* pParentType;             // 50
    BGSImpactDataSet* pHavokImpactDataSet;    // 58
    BSFixedString MaterialName;               // 60
    unsigned int uiMaterialID;                // 68
    NiColor MaterialColor;                    // 6c
    float fBuoyancy;                          // 78
    unsigned int uiFlags;                     // 7c
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, BGSMaterialType*>, the scatter table of materials by ID)
struct MaterialTypeMap
{
    struct Entry
    {
        unsigned int uiKey;           // 00
        BGSMaterialType* pValue;      // 08
        Entry* pNext;                 // 10
    };

    __forceinline bool Remove(unsigned int auiKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry->pNext)
            {
                Entry* pPrev = 0;
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        Entry* pNextEntry = pEntry->pNext;
                        if (pNextEntry == pEOL)
                        {
                            if (pPrev)
                                pPrev->pNext = pEOL;
                            pEntry->pNext = 0;
                        }
                        else
                        {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(Entry), pNextEntry, sizeof(Entry));
                            pNextEntry->pNext = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != pEOL);
            }
        }
        return false;
    }

    unsigned int uiPad00;   // 00
    unsigned int uiSize;    // 04
    unsigned int uiFree;    // 08
    unsigned int uiLastFree;    // 0c
    Entry* pEOL;            // 10
    void* pAllocPad;        // 18
    Entry* pEntries;        // 20
};

extern MaterialTypeMap BGSMaterialType_MaterialIDMap_at_8;   // the materials by ID

BGSMaterialType::~BGSMaterialType()
{
    BGSMaterialType_MaterialIDMap_at_8.Remove(uiMaterialID);
    BaseFormComponent* pModel = &BreakableFXModel;
    pModel->ClearDataComponent();
}
}   // namespace ns_BGSMaterialType_dtor

// @f4 0x1404b2fa0
namespace ns_BGSMaterialType_InitializeData {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();

    const char* data;
};

void BSFixedString_operator_assign_BSFixedString_2(BSFixedString* destination, const BSFixedString& source);

extern const NiPoint3 NiColor_WHITE;

class Resettable {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Reset();
};

struct SoundState {
    uint8_t unk00[0x20];
    Resettable output;
    uint8_t unk28[0x28];
    void* handle;
    void* source;
    BSFixedString name;
    uint32_t flags;
    NiPoint3 position;
    float volume;
    uint32_t state;
};

// Clears the state back to its defaults and resets the output.
void BGSMaterialType_InitializeData(SoundState* state) {
    BSFixedString_operator_assign_BSFixedString_2(&state->name, BSFixedString(0));
    state->handle = 0;
    state->flags = 0;
    state->state = 0;
    state->position = NiColor_WHITE;
    state->source = 0;
    state->volume = 1.0f;
    state->output.Reset();
}
}   // namespace ns_BGSMaterialType_InitializeData

// @f4 0x1404b3c60
namespace ns_ConcreteObjectFormFactory_BGSMaterialType_102_75_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSMaterialType, 102, 75, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 102 (0x66); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMaterialType;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404b3c60 {
public:
    IFormFactory_1404b3c60(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404b3c60();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404b3c60* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404b3c60 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404b3c60(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSMaterialType, 102, 75, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialType_102_75_6_ctor

// @f4 0x1404b3e00
namespace ns_ConcreteObjectFormFactory_BGSMaterialType_102_75_6_dtor {
// The destructor of ConcreteFormFactory<BGSMaterialType, 102>: clears the factory slot of form type 102 (0x66), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSMaterialType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSMaterialType_102_75_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSMaterialType_102_75_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMaterialType, 102>::ConcreteObjectFormFactory_BGSMaterialType_102_75_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialType_102_75_6_dtor

// @f4 0x142b6bb80
namespace ns_atexit_sMaterialTypeFactory {
// Destroys the global ConcreteFormFactory<BGSMaterialType, 102>: clears the factory slot of form type 102 (0x66), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSMaterialType;  // src: RTTI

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

// The global factory for BGSMaterialType (form type 102).
extern ConcreteFormFactory<BGSMaterialType, 102> sMaterialTypeFactory;

// Destroys the global factory at shutdown.
void atexit_sMaterialTypeFactory()
{
    sMaterialTypeFactory.ConcreteFormFactory<BGSMaterialType, 102>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sMaterialTypeFactory
