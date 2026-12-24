// Functions of shared/tesforms/character/BGSAssociationType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14055b010
namespace ns_BGSAssociationType_ctor {
// The BGSAssociationType vtable.  src: RTTI (??_7BGSAssociationType@@6B@)
extern "C" char BGSAssociationType_vftable[];

// Constructs the base form object.  src: reasoned name
extern "C" void TESForm_ctor(void* self);

// Constructs one inline string element.  src: reasoned name
extern "C" void BSFixedStringCS_ctor_void(void* element);

// Finishes initialisation of the association type.  src: reasoned name
extern "C" void BGSAssociationType_InitializeData(void* self);

// An association type with four inline strings.  src: reasoned name
struct BGSAssociationType {
    void* vtable;       // +0x00
    char pad08[0x12];   // +0x08
    uint8_t field1a;    // +0x1a
    char pad1b[5];      // +0x1b
    void* strings[4];   // +0x20
};

// Builds an association type: base object, vtable, four strings and the
// default type byte.  src: reasoned name
BGSAssociationType* BuildAssociationType(BGSAssociationType* self)
{
    TESForm_ctor(self);
    self->vtable = BGSAssociationType_vftable;

    void** element = &self->strings[0];
    int remaining = 3;
    do {
        BSFixedStringCS_ctor_void(element);
        ++element;
    } while (--remaining >= 0);

    self->field1a = 0x7F;
    BGSAssociationType_InitializeData(self);
    return self;
}
}   // namespace ns_BGSAssociationType_ctor

// @f4 0x14055b080
namespace ns_BGSAssociationType_dtor {
extern void* BGSAssociationType_vftable[]; // ??_7BGSAssociationType@@6B@

// src: Bethesda's BSFixedString
struct BSFixedString_14055b080
{
    void BSFixedStringCS_dtor(); // destructor
    void* data;
};

// src: RTTI
class BGSAssociationType
{
public:
    void BGSAssociationType_dtor();
    void TESForm_ClearData(); // releases the form's data
    void TESForm_dtor(); // TESForm destructor

    void**                  vtable;   // 0x00
    uint8_t                 unk08[0x18];
    BSFixedString_14055b080 names[4]; // 0x20: parent/child titles, male and female
};

// Destructor.
void BGSAssociationType::BGSAssociationType_dtor()
{
    vtable = BGSAssociationType_vftable;
    TESForm_ClearData();
    BSFixedString_14055b080* name = names + 4;
    for (int32_t i = 3; i >= 0; --i)
        (--name)->BSFixedStringCS_dtor();
    TESForm_dtor();
}
}   // namespace ns_BGSAssociationType_dtor

// @f4 0x14055b0e0
namespace ns_BGSAssociationType_InitializeData {
// src: RTTI (BGSAssociationType vtable, slot 7 = TESForm::InitializeData, as bound for TESWeather). Clears the flags
// and resets the four association titles (parent/child x male/female) to empty case-sensitive strings.

class BSFixedStringCS;
BSFixedStringCS* BSFixedStringCS_ctor_char(BSFixedStringCS* string, const char* text) throw();          // BSFixedStringCS(const char*) constructor, returns the string
void BSFixedStringCS_dtor(BSFixedStringCS* string) throw();                                 // ~BSFixedStringCS
BSFixedStringCS* BSFixedStringCS_operator_assign_BSFixedString_2(BSFixedStringCS* string, const BSFixedStringCS& rhs) throw(); // operator=

class BSFixedStringCS
{
public:
    BSFixedStringCS() {}
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
    BSFixedStringCS& operator=(const BSFixedStringCS& rhs) { BSFixedStringCS_operator_assign_BSFixedString_2(this, rhs); return *this; }

    void* data;
};

class BGSAssociationType
{
public:
    virtual ~BGSAssociationType();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();

    char unk08[0x20 - 0x08];
    BSFixedStringCS associationTitles[2][2];   // 20
    uint32_t flags;                            // 40
};

void BGSAssociationType::InitializeData()
{
    flags = 0;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
        {
            BSFixedStringCS empty;
            associationTitles[i][j] = *BSFixedStringCS_ctor_char(&empty, 0);
        }
}
}   // namespace ns_BGSAssociationType_InitializeData

// @f4 0x14055b160
namespace ns_BGSAssociationType_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_MPRT = 0x5452504D,
    CHUNK_FPRT = 0x54525046,
    CHUNK_MCHT = 0x5448434D,
    CHUNK_FCHT = 0x54484346,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(size_t size, uint32_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS_2;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS_2) { etMemContextS_2 = type; }
    void Restore() { etMemContextS_2 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

// stand-in: BSFixedString (constructor, assignment and destructor not bound yet; called by placeholder)
struct BSFixedString
{
    BSFixedString* BSFixedStringCS_ctor_char(const char* string);           // constructor, returns this
    void BSFixedStringCS_operator_assign_BSFixedString_2(const BSFixedString& other);             // operator=
    void BSFixedStringCS_dtor();                                       // destructor

    const char* m_data;
};

class BGSAssociationType : public TESForm
{
public:
    bool Load(TESFile* file);

    BSFixedString m_maleParentTitle;    // 20
    BSFixedString m_femaleParentTitle;  // 28
    BSFixedString m_maleChildTitle;     // 30
    BSFixedString m_femaleChildTitle;   // 38
    uint32_t m_flags;                   // 40
};

// src: RTTI (BGSAssociationType vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSAssociationType::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    if (file->GetTESForm() != 0x7f) {
        outer.Restore();
        return false;
    }
    LoadForm(file);
    ChunkID chunk = file->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(file);
            break;
        }
        case CHUNK_MPRT: {
            char title[0x104];
            file->GetChunkData(title, sizeof(title));
            BSFixedString string;
            m_maleParentTitle.BSFixedStringCS_operator_assign_BSFixedString_2(*string.BSFixedStringCS_ctor_char(title));
            string.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_FPRT: {
            char title[0x104];
            file->GetChunkData(title, sizeof(title));
            BSFixedString string;
            m_femaleParentTitle.BSFixedStringCS_operator_assign_BSFixedString_2(*string.BSFixedStringCS_ctor_char(title));
            string.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_MCHT: {
            char title[0x104];
            file->GetChunkData(title, sizeof(title));
            BSFixedString string;
            m_maleChildTitle.BSFixedStringCS_operator_assign_BSFixedString_2(*string.BSFixedStringCS_ctor_char(title));
            string.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_FCHT: {
            char title[0x104];
            file->GetChunkData(title, sizeof(title));
            BSFixedString string;
            m_femaleChildTitle.BSFixedStringCS_operator_assign_BSFixedString_2(*string.BSFixedStringCS_ctor_char(title));
            string.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_DATA:
            file->GetChunkData(&m_flags, 4);
            break;
        case CHUNK_STCP:
            LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->GetTESChunk();
    }
    SetInitialized(true);
    outer.Restore();
    return true;
}
}   // namespace ns_BGSAssociationType_Load

// @f4 0x14055b480
namespace ns_BGSAssociationType_GetAssociationLabel {
uint64_t BSFixedStringCS_QString(uint64_t);

void BGSAssociationType_GetAssociationLabel(int64_t argument1,int argument2,int argument3)

{
  char *destination1;

  destination1 = (char *)BSFixedStringCS_QString((uint64_t)(argument1 + ((int64_t)argument3 + ((int64_t)argument2 + 2) * 2) *
                                                 8));
  if (((destination1 == (char *)0x0) || (*destination1 == '\0')) && (argument3 == 1)) {
    BSFixedStringCS_QString((uint64_t)(argument1 + ((int64_t)argument2 + 2) * 0x10));
  }
  return;
}
}   // namespace ns_BGSAssociationType_GetAssociationLabel

// @f4 0x14055b4e0
namespace ns_ConcreteFormFactory_BGSAssociationType_127_ctor {
class TESForm;
class BGSAssociationType;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAssociationType, 127>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(127, this);
}
}   // namespace ns_ConcreteFormFactory_BGSAssociationType_127_ctor

// @f4 0x14055b550
namespace ns_ConcreteFormFactory_BGSAssociationType_127_dtor {
class TESForm;
class BGSAssociationType;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAssociationType, 127>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(127);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSAssociationType_127_dtor

// @f4 0x14055b5b0
namespace ns_ConcreteFormFactory_BGSAssociationType_127_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class BGSAssociationType;
class IFormFactory;
void IFormFactory_dtor(IFormFactory* factory) throw();
void IFormFactory_UnregisterFormFactory(uint8_t formType) throw();

class __declspec(novtable) IFormFactory
{
public:
    virtual ~IFormFactory() throw()
    {
        IFormFactory_dtor(this);
    }
};

template<class Form, unsigned int FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual __forceinline ~ConcreteFormFactory() throw()
    {
        IFormFactory_UnregisterFormFactory(FormType);
    }
};

class AssociationTypeFactory : public ConcreteFormFactory<BGSAssociationType, 0x7f>
{
public:
    AssociationTypeFactory* ConcreteFormFactory_BGSAssociationType_127_scalar_deleting_dtor(uint32_t flags);
};

AssociationTypeFactory* AssociationTypeFactory::ConcreteFormFactory_BGSAssociationType_127_scalar_deleting_dtor(uint32_t flags)
{
    this->ConcreteFormFactory<BGSAssociationType, 0x7f>::~ConcreteFormFactory();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_ConcreteFormFactory_BGSAssociationType_127_scalar_deleting_dtor

// @f4 0x14055b620
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSAssociationType {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSAssociationType (form type 0x7f).
struct BGSAssociationTypeFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSAssociationType_127_vftable; // ConcreteFormFactory<BGSAssociationType, 127> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSAssociationTypeFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSAssociationType, 127, 82, 5> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSAssociationTypeFormFactory* ConcreteObjectFormFactory_BGSAssociationType_ScalarDeletingDestructor(BGSAssociationTypeFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSAssociationType_127_vftable;
    IFormFactory_UnregisterFormFactory(0x7f);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSAssociationType

// @f4 0x14055b690
namespace ns_BGSAssociationType_scalar_deleting_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char BGSAssociationType_vftable[];

struct SubObj
{
    uint64_t unk00;
};

struct AssocObj
{
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    SubObj subs[4];
};

void TESForm_ClearData(AssocObj* object);
void BSFixedStringCS_dtor(SubObj* sub);
void TESForm_dtor(AssocObj* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

AssocObj* BGSAssociationType_scalar_deleting_dtor(AssocObj* object, int flags)
{
    object->vftable = BGSAssociationType_vftable;
    TESForm_ClearData(object);

    SubObj* current = &object->subs[4];
    int count = 3;
    do {
        --current;
        BSFixedStringCS_dtor(current);
    } while (--count >= 0);

    TESForm_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BGSAssociationType_scalar_deleting_dtor

// @f4 0x14055b730
namespace ns_ConcreteFormFactory_BGSAssociationType_127_Create {
class MemoryManager;
class BGSAssociationType;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAssociationType* BGSAssociationType_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSAssociationType, static_cast<ENUM_FORM_ID>(127)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSAssociationType* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSAssociationType* ConcreteFormFactory<BGSAssociationType, static_cast<ENUM_FORM_ID>(127)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x48;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSAssociationType_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSAssociationType_127_Create

// @f4 0x14055b780
namespace ns_ConcreteFormFactory_BGSAssociationType_127_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSAssociationType;

const ENUM_FORM_ID kASTP = static_cast<ENUM_FORM_ID>(0x7F);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSAssociationType, kASTP>*)
{
    return kASTP;
}
}   // namespace ns_ConcreteFormFactory_BGSAssociationType_127_GetFormID

// @f4 0x14055b790
namespace ns_ConcreteFormFactory_BGSAssociationType_127_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSAssociationType_127_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSAssociationType_127_GetFormName

// @f4 0x14055b7a0
namespace ns_ConcreteObjectFormFactory_BGSAssociationType_127_82_5_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSAssociationType;

const OBJECT_CATEGORY_TYPE kBGSAssociationTypeObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSAssociationType, static_cast<ENUM_FORM_ID>(0x7F),
    static_cast<OBJECT_TYPE>(82), kBGSAssociationTypeObjectCategory> BGSAssociationTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSAssociationTypeObjectFactory*)
{
    return kBGSAssociationTypeObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAssociationType_127_82_5_GetObjectCategory

// @f4 0x14055b7b0
namespace ns_ConcreteObjectFormFactory_BGSAssociationType_127_82_5_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSAssociationType_127_82_5_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAssociationType_127_82_5_GetObjectName

// @f4 0x14055b7c0
namespace ns_ConcreteObjectFormFactory_BGSAssociationType_127_82_5_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSAssociationType;

const OBJECT_TYPE kBGSAssociationTypeObjectType = static_cast<OBJECT_TYPE>(82);
typedef ConcreteObjectFormFactory<
    BGSAssociationType, static_cast<ENUM_FORM_ID>(0x7F),
    kBGSAssociationTypeObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSAssociationTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSAssociationTypeObjectFactory*)
{
    return kBGSAssociationTypeObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAssociationType_127_82_5_GetObjectType

// @f4 0x1429d2aa0
namespace ns_init_sFactory {
extern void* sFactory;
extern void* ConcreteObjectFormFactory_BGSAssociationType_127_82_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sFactory();
int atexit_atonexit(void (*apFunc)());

void init_sFactory()
{
	IFormFactory_RegisterFormFactory(0x7f, &sFactory);
	sFactory = ConcreteObjectFormFactory_BGSAssociationType_127_82_5_vftable;
	atexit_atonexit(atexit_sFactory);
}
}   // namespace ns_init_sFactory
