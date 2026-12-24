// Functions of shared/tesforms/character/BGSNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14056e330
namespace ns_BGSNote_ctor {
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

// A form's weight.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESWeightForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESWeightForm();
    virtual ~TESWeightForm();
    uint8_t pad08[0x8];
};
// A form's value.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESValueForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESValueForm();
    virtual ~TESValueForm();
    uint8_t pad08[0x8];
};
// A form's model.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    virtual ~TESModel();
    uint8_t pad08[0x28];
};
// A form's icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESIcon();
    virtual ~TESIcon();
    uint8_t pad08[0x8];
};
// A form's pick-up and put-down sounds.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPickupPutdownSounds();
    virtual ~BGSPickupPutdownSounds();
    uint8_t pad08[0x10];
};
// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BGSSoundDescriptorForm;
// A note or holotape.  src: PC_PDB_2019 (class name, bases and layout)
class BGSNote : public TESBoundObject, public TESWeightForm, public TESValueForm, public TESModel, public TESFullName,
                public TESIcon, public BGSPickupPutdownSounds {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNote();
    virtual ~BGSNote();

    BSFixedString ProgramFile;               // +F0
    union {
        BGSSoundDescriptorForm* pNoteSound;  // +F8
        uint64_t uiNoteFormID;               // +F8
    };
    char cType;                              // +100
    bool bHasBeenRead;                       // +101
};

// Builds an empty note.
// src: PC_PDB_2019 0x14056e330
BGSNote::BGSNote()
{
    formType = 0x32;
    cType = 1;
    bHasBeenRead = false;
    uiNoteFormID = 0;
}
}   // namespace ns_BGSNote_ctor

// @f4 0x14056e560
namespace ns_BGSNote_Load {
// Loads a note record from the plugin file chunk by chunk.

class TESFile
{
public:
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS_2;

enum MEM_CONTEXT { MEM_CONTEXT_FORMS = 0x62 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS_2;
        etMemContextS_2 = aeContext;
    }
    ~AutoMemContext() { etMemContextS_2 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(uint64_t size, uint64_t align);
        ~AutoScrapBuffer();
        char* data;
    };
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    void* data;
};

class NoteFormBase
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void LoadBounds(TESFile* file);
    virtual void V044();
    virtual void LoadPattern(TESFile* file);
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual bool SetFormEditorID(const char* id);
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void* GetObjectTemplate();

    uint64_t unk08[12];
};

class NoteWeightForm
{
public:
    virtual void Unk00();
    float    weight;             // +0x70
    uint32_t unk0c;
    uint8_t  sound[0x10];        // +0x78
};

class NoteModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
};

class NoteFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class NoteIcon
{
public:
    virtual void Unk00();
    uint64_t path;
};

class BGSNote : public NoteFormBase, public NoteWeightForm, public NoteModel, public NoteFullName, public NoteIcon
{
public:
    virtual bool Load(TESFile* apFile);

    uint64_t unkd8;
    uint64_t pickupSound;        // +0xe0
    uint64_t putdownSound;       // +0xe8
    BSFixedString text;          // +0xf0
    uint64_t data;               // +0xf8
    int8_t   type;               // +0x100
};

class TESForm
{
public:
    static void AddCompileIndex(uint32_t& id, TESFile* file);
};

uint32_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(BGSNote* form, TESFile* file);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_void_u_int(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(BGSNote* form, TESFile* file);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(BGSNote* form, TESFile* file);
void    TESForm_LoadData(BGSNote* form, TESFile* file, void* a, void* b);
void    BGSNote_SetNoteType(BGSNote* form, uint8_t type);
void    TESValueForm_SetFormValue(void* sound, uint32_t value);
void    TESModel_LoadModelChunk(NoteModel* model, TESFile* file);
void    TESFullName_LoadFullNameChunk(NoteFullName* fullName, TESFile* file);
void    TESTexture_LoadTextureChunk(NoteIcon* icon, TESFile* file);

// src: PC_PDB_2019 0x14056e560
bool BGSNote::Load(TESFile* apFile)
{
    AutoMemContext context(MEM_CONTEXT_FORMS, false, 0, 0);
    if (TESFile_GetTESForm(apFile) != 0x32)
        return false;
    TESForm_LoadForm(this, apFile);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        switch (chunk) {
        case 0x444e424f:
            LoadBounds(apFile);
            break;
        case 0x44494445:
            {
                AutoMemContext editorContext(MEM_CONTEXT_FORMS, false, 0, 0);
                MemoryManager::AutoScrapBuffer buffer(apFile->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData_void_u_int(apFile, text, apFile->chunkSize);
                SetFormEditorID(text);
            }
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, apFile);
            break;
        case 0x4d414e59:
            {
                uint32_t uipickupTemp = 0;
                TESFile_GetChunkData_void_u_int(apFile, &uipickupTemp, 4);
                pickupSound = uipickupTemp;
            }
            break;
        case 0x4d414e5a:
            {
                uint32_t uiputdownTemp = 0;
                TESFile_GetChunkData_void_u_int(apFile, &uiputdownTemp, 4);
                putdownSound = uiputdownTemp;
            }
            break;
        case 0x41544144:
            if (apFile->version >= 0x41) {
                TESForm_LoadData(this, apFile, 0, 0);
                break;
            }
        case 0x4d414e44:
            {
                uint8_t ctype = 0;
                TESFile_GetChunkData_void_u_int(apFile, &ctype, 1);
                BGSNote_SetNoteType(this, ctype);
                weight = 0.0f;
                TESValueForm_SetFormValue(sound, 0);
            }
            break;
        case 0x4c4c5546:
            TESFullName_LoadFullNameChunk(static_cast<NoteFullName*>(this), apFile);
            break;
        case 0x4d414e53:
            switch (type) {
            case 0:
                {
                    uint32_t itempint = 0;
                    TESFile_GetChunkData_void_u_int(apFile, &itempint, 4);
                    if (type == 0)
                        data = itempint;
                }
                break;
            case 1:
            case 3:
                {
                    uint32_t uitempInt = 0;
                    TESFile_GetChunkData_void_u_int(apFile, &uitempInt, 4);
                    TESForm::AddCompileIndex(uitempInt, apFile);
                    data = uitempInt;
                }
                break;
            }
            break;
        case 0x4d414e50:
            if (type == 2) {
                char cfile[0x104];
                TESFile_GetChunkData_void_u_int(apFile, cfile, 0x104);
                text = cfile;
            }
            break;
        case 0x4e4f4349:
            TESTexture_LoadTextureChunk(static_cast<NoteIcon*>(this), apFile);
            break;
        case 0x4e525450:
            LoadPattern(apFile);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 0x4c444f4d:
        case 0x54444f4d:
            TESModel_LoadModelChunk(static_cast<NoteModel*>(this), apFile);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
            }
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace ns_BGSNote_Load

// @f4 0x14056ef00
namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_ctor {
// The constructor of ConcreteObjectFormFactory<BGSNote, 50, 54, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 50 (0x32); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSNote;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14056ef00 {
public:
    IFormFactory_14056ef00(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14056ef00();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14056ef00* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14056ef00 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14056ef00(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSNote, 50, 54, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_ctor

// @f4 0x14056ef70
namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_dtor {
// The destructor of ConcreteFormFactory<BGSNote, 50>: clears the factory slot of form type 50 (0x32), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSNote;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSNote_50_54_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSNote_50_54_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSNote, 50>::ConcreteObjectFormFactory_BGSNote_50_54_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_dtor

// @f4 0x14056efe0
namespace ns_ConcreteFormFactory_BGSNote_50_scalar_deleting_dtor {
// Destroys, and when asked frees, ConcreteFormFactory<BGSNote, 50>: clears the factory slot of form type 50 (0x32), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSNote;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
    void* DeletingDestructor(uint32_t a_flags);
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The engine heap.  src: modding community
class MemoryManager {
public:
    void Deallocate(void* a_block, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

// Vtable slot 0 (the scalar deleting destructor): destroys the factory and, when bit 0 of the flags is set,
// returns its memory to the heap.
template <class T, uint32_t FORM_TYPE>
void* ConcreteFormFactory<T, FORM_TYPE>::DeletingDestructor(uint32_t a_flags)
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}

template void* ConcreteFormFactory<BGSNote, 50>::DeletingDestructor(uint32_t a_flags);
}   // namespace ns_ConcreteFormFactory_BGSNote_50_scalar_deleting_dtor

// @f4 0x142b6d560
namespace ns_atexit_sNoteFactory {
// Destroys the global ConcreteFormFactory<BGSNote, 50>: clears the factory slot of form type 50 (0x32), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSNote;  // src: RTTI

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

// The global factory for BGSNote (form type 50).
extern ConcreteFormFactory<BGSNote, 50> sNoteFactory;

// Destroys the global factory at shutdown.
void atexit_sNoteFactory()
{
    sNoteFactory.ConcreteFormFactory<BGSNote, 50>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sNoteFactory
