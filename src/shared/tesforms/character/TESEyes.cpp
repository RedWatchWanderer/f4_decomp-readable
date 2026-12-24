// Functions of shared/tesforms/character/TESEyes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <stddef.h>

// @f4 0x1405a3c00
namespace ns_TESEyes_ctor {
uint64_t TESForm_ctor();
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t TESTexture_ctor(uint64_t);

extern unsigned char TESFullName_vftable[];
extern unsigned char TESEyes_vftable_TESForm[];
extern unsigned char TESEyes_vftable_TESFullName[];
extern unsigned char TESEyes_vftable_TESTexture[];

uint64_t TESEyes_ctor(uint64_t arg1)
{
    TESForm_ctor();
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(TESFullName_vftable);
    BGSLocalizedString_ctor(arg1 + 0x28);
    TESTexture_ctor(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(TESEyes_vftable_TESForm);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 16;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(TESEyes_vftable_TESFullName);
    *reinterpret_cast<uint8_t*>(arg1 + 0x40) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(TESEyes_vftable_TESTexture);
    return arg1;
}
}   // namespace ns_TESEyes_ctor

// @f4 0x1405a3c70
namespace ns_TESEyes_dtor {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	Member28 k28;
	void** pVtable30;
};
extern void* TESEyes_vftable_TESForm[];
extern void* TESEyes_vftable_TESFullName[];
extern void* TESEyes_vftable_TESTexture[];
void TESTexture_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];
void TESForm_dtor(Object* apThis);

void TESEyes_dtor(Object* apThis)
{
	apThis->pVtable = TESEyes_vftable_TESForm;
	apThis->pVtable20 = TESEyes_vftable_TESFullName;
	apThis->pVtable30 = TESEyes_vftable_TESTexture;
	TESTexture_dtor(&apThis->pVtable30);
	BSFixedStringCS_dtor(&apThis->k28);
	apThis->pVtable20 = BaseFormComponent_vftable;
	TESForm_dtor(apThis);
}
}   // namespace ns_TESEyes_dtor

// @f4 0x1405a3cd0
namespace ns_TESEyes_InitializeData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void TESEyes_InitializeData(UnkObject* self) {
    self->unk40 = 0;
}
}   // namespace ns_TESEyes_InitializeData

// @f4 0x1405a3ce0
namespace ns_TESEyes_Load {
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
    CHUNK_ICON = 0x4E4F4349,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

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
    void MemoryManager_AutoScrapBuffer_ctor_uint64(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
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
    virtual void vf008();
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

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    void LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void LoadTextureChunk(TESFile* file);                            // loads ICON

    uint8_t pad08[0x10 - 0x08];
};

class TESEyes : public TESForm, public TESFullName, public TESTexture
{
public:
    bool Load(TESFile* file);

    uint8_t m_flags;    // 40
};

// src: RTTI (TESEyes vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESEyes::Load(TESFile* file)
{
    if (file->GetTESForm() != 0x10)
        return false;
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
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(file->m_chunkSize, 8);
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
        case CHUNK_ICON:
            static_cast<TESTexture*>(this)->LoadTextureChunk(file);
            break;
        case CHUNK_DATA:
            file->GetChunkData(&m_flags, sizeof(m_flags));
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
    return true;
}
}   // namespace ns_TESEyes_Load

// @f4 0x1405a3fe0
namespace ns_ConcreteFormFactory_TESEyes_16_ctor {
class TESForm;
class TESEyes;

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
ConcreteFormFactory<TESEyes, 16>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(16, this);
}
}   // namespace ns_ConcreteFormFactory_TESEyes_16_ctor

// @f4 0x1405a4050
namespace ns_ConcreteFormFactory_TESEyes_16_dtor {
class TESForm;
class TESEyes;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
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
ConcreteFormFactory<TESEyes, 16>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(16);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESEyes_16_dtor

// @f4 0x1405a40c0
namespace ns_ConcreteFormFactory_TESEyes_16_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESEyes_16_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESEyes; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESEyes(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESEyes_16_vftable;
    IFormFactory_UnregisterFormFactory(16);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESEyes_16_scalar_deleting_dtor

// @f4 0x1405a4130
namespace ns_ConcreteObjectFormFactory_TESEyes_16_51_9_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESEyes_16_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESEyes; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESEyes(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESEyes_16_vftable;
    IFormFactory_UnregisterFormFactory(16);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESEyes_16_51_9_scalar_deleting_dtor

// @f4 0x1405a41a0
namespace ns_TESEyes_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// TESEyes (src: RTTI)
struct TESEyes {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESTexture;
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const BaseFormComponent_vftable[];
// src: RTTI vtable ??_7TESEyes@@6B@
extern const void* const TESEyes_vftable_TESForm[];
// src: RTTI vtable ??_7TESEyes@@6BTESFullName@@@
extern const void* const TESEyes_vftable_TESFullName[];
// src: RTTI vtable ??_7TESEyes@@6BTESTexture@@@
extern const void* const TESEyes_vftable_TESTexture[];
void TESTexture_dtor(void* object);
void BSFixedStringCS_dtor(void* object);
void TESForm_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESEyes vtable)
TESEyes* TESEyes_ScalarDeletingDestructor(TESEyes* object, uint32_t flags)
{
    object->vtable = TESEyes_vftable_TESForm;
    object->vtableTESFullName = TESEyes_vftable_TESFullName;
    object->vtableTESTexture = TESEyes_vftable_TESTexture;
    TESTexture_dtor(&object->vtableTESTexture);
    BSFixedStringCS_dtor(object->member28);
    object->vtableTESFullName = BaseFormComponent_vftable;
    TESForm_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESEyes_scalar_deleting_dtor

// @f4 0x1405a4240
namespace ns_ConcreteFormFactory_TESEyes_16_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void TESEyes_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteFormFactory_TESEyes_16_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 72, 0, 0);
    if (result != 0) {
        TESEyes_ctor(result);
    }
}
}   // namespace ns_ConcreteFormFactory_TESEyes_16_Create

// @f4 0x1405a4290
namespace ns_ConcreteFormFactory_TESEyes_16_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESEyes;

const ENUM_FORM_ID kEYES = static_cast<ENUM_FORM_ID>(0x10);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESEyes, kEYES>*)
{
    return kEYES;
}
}   // namespace ns_ConcreteFormFactory_TESEyes_16_GetFormID

// @f4 0x1405a42a0
namespace ns_ConcreteFormFactory_TESEyes_16_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESEyes_16_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESEyes_16_GetFormName

// @f4 0x1405a42b0
namespace ns_ConcreteObjectFormFactory_TESEyes_16_51_9_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESEyes;

const OBJECT_CATEGORY_TYPE kTESEyesObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(9);
typedef ConcreteObjectFormFactory<
    TESEyes, static_cast<ENUM_FORM_ID>(0x10),
    static_cast<OBJECT_TYPE>(51), kTESEyesObjectCategory> TESEyesObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESEyesObjectFactory*)
{
    return kTESEyesObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESEyes_16_51_9_GetObjectCategory

// @f4 0x1405a42c0
namespace ns_ConcreteObjectFormFactory_TESEyes_16_51_9_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESEyes_16_51_9_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESEyes_16_51_9_GetObjectName

// @f4 0x1405a42d0
namespace ns_ConcreteObjectFormFactory_TESEyes_16_51_9_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESEyes;

const OBJECT_TYPE kTESEyesObjectType = static_cast<OBJECT_TYPE>(51);
typedef ConcreteObjectFormFactory<
    TESEyes, static_cast<ENUM_FORM_ID>(0x10),
    kTESEyesObjectType, static_cast<OBJECT_CATEGORY_TYPE>(9)> TESEyesObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESEyesObjectFactory*)
{
    return kTESEyesObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESEyes_16_51_9_GetObjectType

// @f4 0x1429d5990
namespace ns_init_sEyesFactory {
extern void* sEyesFactory;
extern void* ConcreteObjectFormFactory_TESEyes_16_51_9_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sEyesFactory();
int atexit_atonexit(void (*apFunc)());

void init_sEyesFactory()
{
	IFormFactory_RegisterFormFactory(0x10, &sEyesFactory);
	sEyesFactory = ConcreteObjectFormFactory_TESEyes_16_51_9_vftable;
	atexit_atonexit(atexit_sEyesFactory);
}
}   // namespace ns_init_sEyesFactory
