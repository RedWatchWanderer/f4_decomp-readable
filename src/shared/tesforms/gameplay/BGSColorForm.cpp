// Functions of shared/tesforms/gameplay/BGSColorForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1404a87b0
namespace ns_BGSColorForm_ctor {
struct Member28
{
	char data[0x8];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	void** pVtable20;
	Member28 k28;
	unsigned int u30;
	char pad34[0x4];
	Member38 k38;
	unsigned int u40;
};
void TESForm_ctor(Object* apThis);
extern void* TESFullName_vftable_2[];
void BGSLocalizedString_ctor_void(void* apThis);
extern void* BGSColorForm_vftable[];
extern void* BGSColorForm_vftable_2[];
void TESCondition_ctor(void* apThis);

Object* BGSColorForm_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable20 = TESFullName_vftable_2;
	BGSLocalizedString_ctor_void(&apThis->k28);
	apThis->pVtable = BGSColorForm_vftable;
	apThis->pVtable20 = BGSColorForm_vftable_2;
	TESCondition_ctor(&apThis->k38);
	apThis->u30 = 0;
	apThis->u40 = 0;
	apThis->u1a = 0x89;
	return apThis;
}
}   // namespace ns_BGSColorForm_ctor

// @f4 0x1404a8810
namespace ns_BGSColorForm_InitializeData {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields30And40(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
    *reinterpret_cast<uint32_t*>(fields + 64) = 0;
}
}   // namespace ns_BGSColorForm_InitializeData

// @f4 0x1404a8820
namespace ns_BGSColorForm_ClearData {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
	unsigned int u40;
};

void TESCondition_ClearAllConditionItems(void*);

void BGSColorForm_ClearData(Object* apThis)
{
	apThis->u30 = 0;
	apThis->u40 = 0;
	TESCondition_ClearAllConditionItems(&apThis->k38);
}
}   // namespace ns_BGSColorForm_ClearData

// @f4 0x1404a8840
namespace ns_BGSColorForm_InitItemImpl {
extern "C" void TESCondition_InitItem(void* self, void* arg);
extern "C" void TESForm_SetInitialized(void* self, uint8_t flag);

extern "C" void BGSColorForm_InitItemImpl(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t flags = *reinterpret_cast<uint32_t*>(p + 0x10);
    uint8_t bit = static_cast<uint8_t>(flags >> 3);
    if ((bit & 1) != 0) {
        return;
    }
    TESCondition_InitItem(p + 0x38, self);
    TESForm_SetInitialized(self, 1);
}
}   // namespace ns_BGSColorForm_InitItemImpl

// @f4 0x1404a8880
namespace ns_BGSColorForm_Load {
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
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_CTDA = 0x41445443,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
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
    void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(size_t size, size_t alignment);       // constructor: allocates the buffer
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
    virtual bool Load(TESFile* file);                             // slot 9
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
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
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

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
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
    void LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};


// src: symbol map (TESCondition::Load)
class TESCondition
{
public:
    void Load(TESFile* file);

    void* m_head;       // 00
};

// src: RTTI (BGSColorForm)
class BGSColorForm : public TESForm, public TESFullName
{
public:
    virtual bool Load(TESFile* file);

    uint32_t m_color;               // 30 CNAM
    TESCondition m_conditions;      // 38 CTDA
    uint32_t m_flags;               // 40 FNAM
};

// src: symbol map (BGSColorForm::Load)
bool BGSColorForm::Load(TESFile* file)
{
    if (file->GetTESForm() != 0x89)
        return false;
    LoadForm(file);
    TESForm_SetInitialized(false);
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
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->LoadFullNameChunk(file);
            break;
        case CHUNK_CNAM:
            file->GetChunkData(&m_color, sizeof(m_color));
            break;
        case CHUNK_FNAM:
            file->GetChunkData(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_CTDA:
            m_conditions.Load(file);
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
    return true;
}
}   // namespace ns_BGSColorForm_Load

// @f4 0x1404a8ac0
namespace ns_ConcreteFormFactory_BGSColorForm_137_ctor {
class TESForm;
class BGSColorForm;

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
ConcreteFormFactory<BGSColorForm, 137>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(137, this);
}
}   // namespace ns_ConcreteFormFactory_BGSColorForm_137_ctor

// @f4 0x1404a8b30
namespace ns_ConcreteFormFactory_BGSColorForm_137_dtor {
class TESForm;
class BGSColorForm;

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
ConcreteFormFactory<BGSColorForm, 137>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(137);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSColorForm_137_dtor

// @f4 0x1404a8b90
namespace ns_BGSColorForm_dtor {
struct Member28
{
	char data[0x10];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	void** pVtable20;
	Member28 k28;
	Member38 k38;
};
void TESCondition_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];
void TESForm_dtor(Object* apThis);

void BGSColorForm_dtor(Object* apThis)
{
	TESCondition_dtor(&apThis->k38);
	BSFixedStringCS_dtor(&apThis->k28);
	apThis->pVtable20 = BaseFormComponent_vftable;
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSColorForm_dtor

// @f4 0x1404a8bd0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSColorForm_137_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSColorForm;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSColorForm, 137>* ConcreteFormFactory_BGSColorForm_137_scalar_deleting_dtor(ConcreteFormFactory<BGSColorForm, 137>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSColorForm, 137>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSColorForm_137_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a8c40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSColorForm_137_101_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSColorForm;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSColorForm, 137>* ConcreteObjectFormFactory_BGSColorForm_137_101_4_scalar_deleting_dtor(ConcreteFormFactory<BGSColorForm, 137>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSColorForm, 137>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSColorForm_137_101_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a8cb0
namespace ns_BGSColorForm_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x10];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	void** pVtable20;
	Member28 k28;
	Member38 k38;
};
void TESCondition_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];
void TESForm_dtor(Object* apThis);

Object* BGSColorForm_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	TESCondition_dtor(&apThis->k38);
	BSFixedStringCS_dtor(&apThis->k28);
	apThis->pVtable20 = BaseFormComponent_vftable;
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGSColorForm_scalar_deleting_dtor

// @f4 0x1404a8d30
namespace ns_ConcreteFormFactory_BGSColorForm_137_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
struct BGSLocalizedString;
extern void BGSLocalizedString_ctor_void(BGSLocalizedString*) throw();
struct BGSLocalizedString {
    const char* text;
    BGSLocalizedString() { BGSLocalizedString_ctor_void(this); }
};
class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString strFullName;
};
struct TESCondition;
extern void TESCondition_ctor(TESCondition*) throw();
struct TESConditionItem;
struct TESCondition {
    TESConditionItem* pHead;
    TESCondition() { TESCondition_ctor(this); }
};
class BGSColorForm : public TESForm, public TESFullName {
    union {
        unsigned uiColor;
        float fRemappingIndex;
    };
    TESCondition Conditions;
    unsigned uiFlags;
public:
    BGSColorForm() {
        uiColor = 0;
        uiFlags = 0;
        formType = 137;
    }
    virtual ~BGSColorForm();
};
class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID> class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};
template<>
// src: PC_PDB_2019 0x1404a8d30
TESForm* ConcreteFormFactory<BGSColorForm, 137>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSColorForm), 0, false);
    return new (storage) BGSColorForm;
}
}   // namespace ns_ConcreteFormFactory_BGSColorForm_137_Create

// @f4 0x1404a8dd0
namespace ns_ConcreteFormFactory_BGSColorForm_137_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSColorForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSColorFormFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x89);
}
}   // namespace ns_ConcreteFormFactory_BGSColorForm_137_GetFormID

// @f4 0x1404a8de0
namespace ns_ConcreteFormFactory_BGSColorForm_137_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSColorForm_137_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSColorForm_137_GetFormName

// @f4 0x1404a8df0
namespace ns_ConcreteObjectFormFactory_BGSColorForm_137_101_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSColorForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSColorFormFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSColorForm_137_101_4_GetObjectCategory

// @f4 0x1404a8e00
namespace ns_ConcreteObjectFormFactory_BGSColorForm_137_101_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSColorForm_137_101_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSColorForm_137_101_4_GetObjectName

// @f4 0x1404a8e10
namespace ns_ConcreteObjectFormFactory_BGSColorForm_137_101_4_GetObjectType {
struct Obj
{
    int ConcreteObjectFormFactory_BGSColorForm_137_101_4_GetObjectType();
};

int Obj::ConcreteObjectFormFactory_BGSColorForm_137_101_4_GetObjectType()
{
    return 0x65;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSColorForm_137_101_4_GetObjectType

// @f4 0x1429cfc10
namespace ns_init_sColorFormFactory {
extern void* sColorFormFactory;
extern void* ConcreteObjectFormFactory_BGSColorForm_137_101_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sColorFormFactory();
int atexit_atonexit(void (*apFunc)());

void init_sColorFormFactory()
{
	IFormFactory_RegisterFormFactory(0x89, &sColorFormFactory);
	sColorFormFactory = ConcreteObjectFormFactory_BGSColorForm_137_101_4_vftable;
	atexit_atonexit(atexit_sColorFormFactory);
}
}   // namespace ns_init_sColorFormFactory
