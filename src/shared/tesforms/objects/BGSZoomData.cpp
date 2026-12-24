// Functions of shared/tesforms/objects/BGSZoomData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x140309ab0
namespace ns_BGSZoomData_ctor_void {
extern "C" void TESForm_ctor(void* self);
extern "C" void* BGSZoomData_vftable;

struct BGSZoomData {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" BGSZoomData* BGSZoomData_ctor_void(BGSZoomData* self)
{
    TESForm_ctor(self);
    self->vtable = &BGSZoomData_vftable;
    self->unk20 = 0x3F800000;
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk1a = 0x92;
    return self;
}
}   // namespace ns_BGSZoomData_ctor_void

// @f4 0x140309b00
namespace ns_BGSZoomData_ctor_BGSZoomData {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned __int64 u38;
};

struct Arg1
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned __int64 u38;
};

extern void* BGSZoomData_vftable[];
void TESForm_ctor();

Object* BGSZoomData_ctor_BGSZoomData(Object* apThis, Arg1* apArg1)
{
	TESForm_ctor();
	apThis->pVtable = BGSZoomData_vftable;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	apThis->u2c = apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	apThis->u38 = apArg1->u38;
	apThis->u1a = 0x92;
	return apThis;
}
}   // namespace ns_BGSZoomData_ctor_BGSZoomData

// @f4 0x140309b70
namespace ns_BGSZoomData_InitializeData {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BGSZoomData_InitializeData(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace ns_BGSZoomData_InitializeData

// @f4 0x140309b80
namespace ns_BGSZoomData_InitItemImpl {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESImageSpaceModifier_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void BGSZoomData_InitItemImpl(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    outputValue1 = value2;
    if (value2 == 0) {
        return;
    }
    const uint64_t callResult1 = TESForm_GetFile(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value6 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value6);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESImageSpaceModifier_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = callResult4;
    return;
}
}   // namespace ns_BGSZoomData_InitItemImpl

// @f4 0x140309bf0
namespace ns_BGSZoomData_ClearData {
struct DefaultZoomParameters {
  uint64_t packedFovAndOffset;
  uint64_t packedOffsets;
  uint64_t packedAngles;
  DefaultZoomParameters()
      : packedFovAndOffset(0x3F800000), packedOffsets(0), packedAngles(0) {}
};
// src: RTTI for BGSZoomData, reasoned reset through in-place construction.
void ResetDefaultZoomParameters(void *component) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<void **>(data + 0x38) = 0;
  new (data + 0x20) DefaultZoomParameters();
}
}   // namespace ns_BGSZoomData_ClearData

// @f4 0x140309c20
namespace ns_BGSZoomData_Load {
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
    CHUNK_GNAM = 0x4D414E47,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_void_u_int(void* buffer, uint32_t size);             // reads the current chunk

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

class TESImageSpaceModifier;

// src: PC_PDB_2019
class BGSZoomData : public TESForm
{
public:
    // src: PC_PDB_2019
    struct Data
    {
        float fFOVMult;             // 00
        uint32_t eOverlay;          // 04
        uint32_t iISModFormID;      // 08
        float CameraOffset[3];      // 0c
    };

    virtual bool Load(TESFile* file);

    Data ZoomData;                          // 20 GNAM
    TESImageSpaceModifier* pISMod;          // 38
};

// src: PC_PDB_2019 (BGSZoomData::Load)
bool BGSZoomData::Load(TESFile* file)
{
    LoadForm(file);
    SetInitialized(false);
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
            file->TESFile_GetChunkData_void_u_int(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(file);
            break;
        case CHUNK_GNAM:
            file->TESFile_GetChunkData_void_u_int(&ZoomData, sizeof(ZoomData));
            pISMod = (TESImageSpaceModifier*)(uintptr_t)ZoomData.iISModFormID;
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(file);
            break;
        }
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
}   // namespace ns_BGSZoomData_Load

// @f4 0x140309e00
namespace ns_BGSZoomData_Copy {
extern "C" void TESForm_CopyAllComponents(void* self);

struct BGSZoomData_Copy_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
};

extern "C" void BGSZoomData_Copy(BGSZoomData_Copy_Struct* self, BGSZoomData_Copy_Struct* other)
{
    if (other != nullptr) {
        self->unk20 = other->unk20;
        self->unk24 = other->unk24;
        self->unk28 = other->unk28;
        self->unk2c = other->unk2c;
        self->unk30 = other->unk30;
        self->unk34 = other->unk34;
        self->unk38 = other->unk38;
        TESForm_CopyAllComponents(self);
    }
}
}   // namespace ns_BGSZoomData_Copy

// @f4 0x140309e40
namespace ns_BGSZoomData_Data_ctor_void {
// A scale of one followed by three cleared words.
struct ScaleBlock {
    ScaleBlock();

    float scale;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

ScaleBlock::ScaleBlock() : scale(1.0f), unk04(0), unk08(0), unk10(0)
{
}
}   // namespace ns_BGSZoomData_Data_ctor_void

// @f4 0x140309e60
namespace ns_BGSZoomData_Data_ctor_BGSZoomData_Data {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* BGSZoomData_Data_ctor_BGSZoomData_Data(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace ns_BGSZoomData_Data_ctor_BGSZoomData_Data

// @f4 0x140309e90
namespace ns_BGSZoomData_Data_operator_assign {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* BGSZoomData_Data_operator_assign(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace ns_BGSZoomData_Data_operator_assign

// @f4 0x140309ec0
namespace ns_BGSZoomData_Data_dtor {
// Does nothing (an empty override or callback).
void BGSZoomData_Data_dtor()
{
}
}   // namespace ns_BGSZoomData_Data_dtor

// @f4 0x140309ed0
namespace ns_TESFile_GetChunkDataStruct_BGSZoomData_Data {
void TESFile_GetChunkData_void_u_int(void*, void*, int);

void TESFile_GetChunkDataStruct_BGSZoomData_Data(void* apArg1, void* apArg2)
{
    TESFile_GetChunkData_void_u_int(apArg1, apArg2, 0x18);
}
}   // namespace ns_TESFile_GetChunkDataStruct_BGSZoomData_Data

// @f4 0x140309ee0
namespace ns_ConcreteFormFactory_BGSZoomData_146_ctor {
class TESForm;
class BGSZoomData;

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
ConcreteFormFactory<BGSZoomData, 146>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(146, this);
}
}   // namespace ns_ConcreteFormFactory_BGSZoomData_146_ctor

// @f4 0x140309f50
namespace ns_ConcreteFormFactory_BGSZoomData_146_dtor {
class TESForm;
class BGSZoomData;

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
ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(146);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSZoomData_146_dtor

// @f4 0x140309fc0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSZoomData_146_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSZoomData;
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

ConcreteFormFactory<BGSZoomData, 146>* ConcreteFormFactory_BGSZoomData_146_scalar_deleting_dtor(ConcreteFormFactory<BGSZoomData, 146>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSZoomData_146_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030a030
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSZoomData_146_113_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSZoomData;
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

ConcreteFormFactory<BGSZoomData, 146>* ConcreteObjectFormFactory_BGSZoomData_146_113_4_scalar_deleting_dtor(ConcreteFormFactory<BGSZoomData, 146>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSZoomData_146_113_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030a0a0
namespace ns_BGSZoomData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSZoomData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESForm_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSZoomData_scalar_deleting_dtor

// @f4 0x14030a100
namespace ns_BGSZoomData_Data_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSZoomData_Data_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSZoomData_Data_scalar_deleting_dtor

// @f4 0x14030a150
namespace ns_ConcreteFormFactory_BGSZoomData_146_Create {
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
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct NiPoint3 { float x, y, z; NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {} };
class TESImageSpaceModifier;

class BGSZoomData : public TESForm {
    struct Data {
        float fovMult;
        unsigned overlay, isModFormID;
        NiPoint3 cameraOffset;
        Data() : fovMult(1.0f), overlay(0), isModFormID(0), cameraOffset(0.0f, 0.0f, 0.0f) {}
    };
    Data zoomData;
    TESImageSpaceModifier* isMod;
public:
    BGSZoomData() : isMod(0) { formType = 146; }
    virtual ~BGSZoomData();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x14030a150
TESForm* ConcreteFormFactory<BGSZoomData, 146>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSZoomData), 0, false);
    return new (storage) BGSZoomData;
}
}   // namespace ns_ConcreteFormFactory_BGSZoomData_146_Create

// @f4 0x14030a1d0
namespace ns_ConcreteFormFactory_BGSZoomData_146_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSZoomData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSZoomDataFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x92);
}
}   // namespace ns_ConcreteFormFactory_BGSZoomData_146_GetFormID

// @f4 0x14030a1e0
namespace ns_ConcreteFormFactory_BGSZoomData_146_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSZoomData_146_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSZoomData_146_GetFormName

// @f4 0x14030a1f0
namespace ns_ConcreteObjectFormFactory_BGSZoomData_146_113_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSZoomData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSZoomDataFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSZoomData_146_113_4_GetObjectCategory

// @f4 0x14030a200
namespace ns_ConcreteObjectFormFactory_BGSZoomData_146_113_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSZoomData_146_113_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSZoomData_146_113_4_GetObjectName

// @f4 0x14030a210
namespace ns_ConcreteObjectFormFactory_BGSZoomData_146_113_4_GetObjectType {
class BGSZoomData;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4> {
public:
    virtual unsigned ConcreteObjectFormFactory_BGSZoomData_146_113_4_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4>::ConcreteObjectFormFactory_BGSZoomData_146_113_4_GetObjectType() const
{
    return 113;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSZoomData_146_113_4_GetObjectType

// @f4 0x1429c2ee0
namespace ns_init_sZoomDataFactory {
extern void* sZoomDataFactory;
extern void* ConcreteObjectFormFactory_BGSZoomData_146_113_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sZoomDataFactory();
int atexit_atonexit(void (*apFunc)());

void init_sZoomDataFactory()
{
	IFormFactory_RegisterFormFactory(0x92, &sZoomDataFactory);
	sZoomDataFactory = ConcreteObjectFormFactory_BGSZoomData_146_113_4_vftable;
	atexit_atonexit(atexit_sZoomDataFactory);
}
}   // namespace ns_init_sZoomDataFactory
