// Functions of shared/tesforms/objects/TESGrass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14031a7b0
namespace ns_TESGrass_ctor {
// addr: 0x14031a7b0
// src: RTTI (TESGrass constructor)

extern void TESBoundObject_ctor(void* object);
extern void TESModel_ctor(void* model);
extern void* TESGrass_vftable_TESBoundObject[];
extern void* TESGrass_vftable_TESModel[];

struct LocalTESGrass
{
    void* vtableTESBoundObject;         // 00
    uint8_t unk08[0x1a - 0x08];         // 08
    uint8_t formType;                   // 1a
    uint8_t unk1b[0x68 - 0x1b];         // 1b
    void* vtableTESModel;               // 68
    uint8_t unk70[0x98 - 0x70];         // 70
    uint8_t density;                    // 98
    uint8_t minSlopeDegrees;            // 99
    uint8_t maxSlopeDegrees;            // 9a
    uint8_t pad9b;                      // 9b
    uint16_t distanceFromWaterLevel;    // 9c
    uint16_t pad9e;                     // 9e
    uint32_t underwater;                // a0
    float positionRange;                // a4
    float heightRange;                  // a8
    float colorRange;                   // ac
    float wavePeriod;                   // b0
    uint8_t flags;                      // b4
};

LocalTESGrass* TESGrass_ctor(LocalTESGrass* self)
{
    TESBoundObject_ctor(self);
    TESModel_ctor(&self->vtableTESModel);
    self->vtableTESBoundObject = TESGrass_vftable_TESBoundObject;
    self->vtableTESModel = TESGrass_vftable_TESModel;
    self->formType = 0x27;
    self->density = 30;
    self->minSlopeDegrees = 0;
    self->maxSlopeDegrees = 90;
    self->distanceFromWaterLevel = 0;
    self->underwater = 0;
    self->positionRange = 32.0f;
    self->heightRange = 0.2f;
    self->colorRange = 0.5f;
    self->wavePeriod = 10.0f;
    self->flags = 0;
    return self;
}
}   // namespace ns_TESGrass_ctor

// @f4 0x14031a850
namespace ns_TESGrass_dtor {
extern "C" void* TESGrass_vftable_TESBoundObject;
extern "C" void* TESGrass_vftable_TESModel;
extern "C" void TESModel_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);

extern "C" void TESGrass_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &TESGrass_vftable_TESBoundObject;
    *reinterpret_cast<void**>(p + 0x68) = &TESGrass_vftable_TESModel;
    TESModel_dtor(p + 0x68);
    TESBoundObject_dtor(p);
}
}   // namespace ns_TESGrass_dtor

// @f4 0x14031a890
namespace ns_TESGrass_SetDensity {
// Sets the density when it is at most 100; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetDensity (src: CommonLibF4 TESBoundObjects.h, slot 68).
class TESGrass
{
public:
    bool SetDensity(uint8_t density);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::SetDensity(uint8_t density)
{
    if (density <= 100)
    {
        data.density = density;
        return true;
    }
    return false;
}
}   // namespace ns_TESGrass_SetDensity

// @f4 0x14031a8b0
namespace ns_TESGrass_SetMinSlopeDegrees {
// Sets the minimum slope when it is at most 90 degrees and not above the maximum; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetMinSlopeDegrees (src: CommonLibF4 TESBoundObjects.h, slot 6A).
class TESGrass
{
public:
    bool SetMinSlopeDegrees(uint8_t degrees);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::SetMinSlopeDegrees(uint8_t degrees)
{
    if (degrees > 90 || degrees > data.maxSlopeDegrees)
        return false;
    data.minSlopeDegrees = degrees;
    return true;
}
}   // namespace ns_TESGrass_SetMinSlopeDegrees

// @f4 0x14031a8d0
namespace ns_TESGrass_SetMaxSlopeDegrees {
// Sets the maximum slope when it is at most 90 degrees and not below the minimum; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetMaxSlopeDegrees (src: CommonLibF4 TESBoundObjects.h, slot 6C).
class TESGrass
{
public:
    bool SetMaxSlopeDegrees(uint8_t degrees);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::SetMaxSlopeDegrees(uint8_t degrees)
{
    if (degrees > 90 || degrees < data.minSlopeDegrees)
        return false;
    data.maxSlopeDegrees = degrees;
    return true;
}
}   // namespace ns_TESGrass_SetMaxSlopeDegrees

// @f4 0x14031a8f0
namespace ns_TESGrass_SetPositionRange {
// Sets the grass's position range when it lies in 0..512 (a NaN fails the test); returns whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-in until include/ has the type; the ranges are fields of the GRAS record's DATA as the modding
// community documents them (UESP, xEdit).
// src: RTTI (TESGrass)
class TESGrass
{
public:
    virtual ~TESGrass();
    bool SetPositionRange(float range);

    unsigned char unknown008[0x9C];
    float positionRange;
    float heightRange;
    float colorRange;
};

bool TESGrass::SetPositionRange(float range)
{
    if (!(range >= 0.0f) || range > 512.0f)
        return false;
    positionRange = range;
    return true;
}
}   // namespace ns_TESGrass_SetPositionRange

// @f4 0x14031a920
namespace ns_TESGrass_SetHeightRange {
// Sets the grass's height range when it lies in 0..1 (a NaN fails the test); returns whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-in until include/ has the type; the ranges are fields of the GRAS record's DATA as the modding
// community documents them (UESP, xEdit).
// src: RTTI (TESGrass)
class TESGrass
{
public:
    virtual ~TESGrass();
    bool SetHeightRange(float range);

    unsigned char unknown008[0x9C];
    float positionRange;
    float heightRange;
    float colorRange;
};

bool TESGrass::SetHeightRange(float range)
{
    if (!(range >= 0.0f) || range > 1.0f)
        return false;
    heightRange = range;
    return true;
}
}   // namespace ns_TESGrass_SetHeightRange

// @f4 0x14031a950
namespace ns_TESGrass_SetColorRange {
// Sets the grass's color range when it lies in 0..1 (a NaN fails the test); returns whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-in until include/ has the type; the ranges are fields of the GRAS record's DATA as the modding
// community documents them (UESP, xEdit).
// src: RTTI (TESGrass)
class TESGrass
{
public:
    virtual ~TESGrass();
    bool SetColorRange(float range);

    unsigned char unknown008[0x9C];
    float positionRange;
    float heightRange;
    float colorRange;
};

bool TESGrass::SetColorRange(float range)
{
    if (!(range >= 0.0f) || range > 1.0f)
        return false;
    colorRange = range;
    return true;
}
}   // namespace ns_TESGrass_SetColorRange

// @f4 0x14031a980
namespace ns_TESGrass_SetWavePeriod {
// Sets the wave period when it is positive; tells whether it was set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its SetWavePeriod (src: CommonLibF4 TESBoundObjects.h, slot 7A).
class TESGrass
{
public:
    bool SetWavePeriod(float period);

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

bool TESGrass::SetWavePeriod(float period)
{
    if (period > 0.0f)
    {
        data.wavePeriod = period;
        return true;
    }
    return false;
}
}   // namespace ns_TESGrass_SetWavePeriod

// @f4 0x14031a9a0
namespace ns_TESGrass_InitializeData {
// Sets a grass form's data to its defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h.
struct GRASS_DATA
{
    int8_t density;
    int8_t minSlopeDegrees;
    int8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass)
class TESGrass
{
public:
    void InitializeData();

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

void TESGrass::InitializeData()
{
    data.density = 30;
    data.minSlopeDegrees = 0;
    data.distanceFromWaterLevel = 0;
    data.underwater = 0;
    data.flags = 0;
    data.maxSlopeDegrees = 90;
    data.positionRange = 32.0f;
    data.heightRange = 0.2f;
    data.colorRange = 0.5f;
    data.wavePeriod = 10.0f;
}
}   // namespace ns_TESGrass_InitializeData

// @f4 0x14031aa00
namespace ns_TESGrass_Load {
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
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b8];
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
    void LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x20 - 0x08];
};

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESModel
{
public:
    virtual ~TESModel();
    void LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

struct GrassData
{
    uint64_t m_values[4];
};

class TESGrass : public TESBoundObject, public TESModel
{
public:
    bool Load(TESFile* file);

    GrassData m_data;   // 98
};

// src: RTTI (TESGrass vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESGrass::Load(TESFile* file)
{
    if (file->GetTESForm() != 0x27)
        return false;
    memset(&m_data, 0, sizeof(m_data));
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
        case CHUNK_DATA:
            LoadData(file, &m_data, sizeof(m_data));
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(file);
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->LoadModelChunk(file);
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
}   // namespace ns_TESGrass_Load

// @f4 0x14031ad40
namespace ns_ConcreteFormFactory_TESGrass_39_ctor {
class TESForm;
class TESGrass;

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
ConcreteFormFactory<TESGrass, 39>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(39, this);
}
}   // namespace ns_ConcreteFormFactory_TESGrass_39_ctor

// @f4 0x14031adb0
namespace ns_ConcreteFormFactory_TESGrass_39_dtor {
class TESForm;
class TESGrass;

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
ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(39);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESGrass_39_dtor

// @f4 0x14031ae08
namespace ns_TESGrass_vector_deleting_dtor {
struct TESGrassPrimaryBase {
    virtual ~TESGrassPrimaryBase();
    char pad[0x60];
};

struct TESGrassSecondaryBase {
    virtual ~TESGrassSecondaryBase();
};

class TESGrass : public TESGrassPrimaryBase, public TESGrassSecondaryBase {
public:
    // src: RTTI 0x14031ae08
    virtual ~TESGrass();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESGrass>();
}   // namespace ns_TESGrass_vector_deleting_dtor

// @f4 0x14031ae20
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESGrass_39_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESGrass;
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

ConcreteFormFactory<TESGrass, 39>* ConcreteFormFactory_TESGrass_39_scalar_deleting_dtor(ConcreteFormFactory<TESGrass, 39>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESGrass_39_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031ae90
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESGrass_39_9_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESGrass;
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

ConcreteFormFactory<TESGrass, 39>* ConcreteObjectFormFactory_TESGrass_39_9_3_scalar_deleting_dtor(ConcreteFormFactory<TESGrass, 39>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESGrass, 39>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESGrass_39_9_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031af00
namespace ns_TESGrass_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// TESGrass (src: RTTI)
struct TESGrass {
    const void* const* vtable;
    char unknown08[0x60];
    const void* const* vtableTESModel;
};

// src: RTTI vtable ??_7TESGrass@@6B@
extern const void* const TESGrass_vftable_TESBoundObject[];
// src: RTTI vtable ??_7TESGrass@@6BTESModel@@@
extern const void* const TESGrass_vftable_TESModel[];
void TESModel_dtor(void* object);
void TESBoundObject_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESGrass vtable)
TESGrass* TESGrass_ScalarDeletingDestructor(TESGrass* object, uint32_t flags)
{
    object->vtable = TESGrass_vftable_TESBoundObject;
    object->vtableTESModel = TESGrass_vftable_TESModel;
    TESModel_dtor(&object->vtableTESModel);
    TESBoundObject_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESGrass_scalar_deleting_dtor

// @f4 0x14031af80
namespace ns_ConcreteFormFactory_TESGrass_39_Create {
class MemoryManager;
class TESGrass;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESGrass* TESGrass_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESGrass, static_cast<ENUM_FORM_ID>(39)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESGrass* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESGrass* ConcreteFormFactory<TESGrass, static_cast<ENUM_FORM_ID>(39)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0xb8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESGrass_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESGrass_39_Create

// @f4 0x14031afd0
namespace ns_TESGrass_GetColorRange {
struct Obj {
    char m_pad_0x0[0xac];
    float m_value;
};

float TESGrass_GetColorRange(Obj* self) { return self->m_value; }
}   // namespace ns_TESGrass_GetColorRange

// @f4 0x14031afe0
namespace ns_TESGrass_GetDensity {
// movzx eax, byte ptr [rcx + 0x98]. // src: reasoned name

unsigned char TESGrass_GetDensity(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x98);
}
}   // namespace ns_TESGrass_GetDensity

// @f4 0x14031aff0
namespace ns_TESGrass_GetDistanceFromWaterLevel {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt9C(const uint16_t* fields) {
    return fields[78];
}
}   // namespace ns_TESGrass_GetDistanceFromWaterLevel

// @f4 0x14031b000
namespace ns_TESGrass_GetFitToSlope {
// Reasoned: bit 2 of the signed flag byte at 0xb4.
struct TESGrass_GetFitToSlope_Object
{
    bool TESGrass_GetFitToSlope() const;

    uint8_t unk000[0xb4];
    char    flags; // 0xb4
};

bool TESGrass_GetFitToSlope_Object::TESGrass_GetFitToSlope() const
{
    return (((uint32_t)flags >> 2) & 1) ? true : false;
}
}   // namespace ns_TESGrass_GetFitToSlope

// @f4 0x14031b010
namespace ns_ConcreteFormFactory_TESGrass_39_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESGrass factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESGrassFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x27);
}
}   // namespace ns_ConcreteFormFactory_TESGrass_39_GetFormID

// @f4 0x14031b020
namespace ns_ConcreteFormFactory_TESGrass_39_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESGrass_39_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESGrass_39_GetFormName

// @f4 0x14031b030
namespace ns_TESGrass_GetHeightRange {
struct Obj {
    char m_pad_0x0[0xa8];
    float m_value;
};

float TESGrass_GetHeightRange(Obj* self) { return self->m_value; }
}   // namespace ns_TESGrass_GetHeightRange

// @f4 0x14031b040
namespace ns_TESGrass_GetMaxSlope {
// The maximum slope in radians.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its GetMaxSlope (src: CommonLibF4 TESBoundObjects.h, slot 6E).
class TESGrass
{
public:
    float GetMaxSlope() const;

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

float TESGrass::GetMaxSlope() const
{
    return static_cast<float>(data.maxSlopeDegrees) * 0.0174532924f;
}
}   // namespace ns_TESGrass_GetMaxSlope

// @f4 0x14031b060
namespace ns_TESGrass_GetMaxSlopeDegrees {
// movzx eax, byte ptr [rcx + 0x9a]. // src: reasoned name

unsigned char TESGrass_GetMaxSlopeDegrees(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x9a);
}
}   // namespace ns_TESGrass_GetMaxSlopeDegrees

// @f4 0x14031b070
namespace ns_TESGrass_GetMinSlope {
// The minimum slope in radians.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its GetMinSlope (src: CommonLibF4 TESBoundObjects.h, slot 6D).
class TESGrass
{
public:
    float GetMinSlope() const;

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

float TESGrass::GetMinSlope() const
{
    return static_cast<float>(data.minSlopeDegrees) * 0.0174532924f;
}
}   // namespace ns_TESGrass_GetMinSlope

// @f4 0x14031b090
namespace ns_TESGrass_GetMinSlopeDegrees {
// movzx eax, byte ptr [rcx + 0x99]. // src: reasoned name

unsigned char TESGrass_GetMinSlopeDegrees(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x99);
}
}   // namespace ns_TESGrass_GetMinSlopeDegrees

// @f4 0x14031b0a0
namespace ns_ConcreteObjectFormFactory_TESGrass_39_9_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESGrass factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESGrassFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_TESGrass_39_9_3_GetObjectCategory

// @f4 0x14031b0b0
namespace ns_ConcreteObjectFormFactory_TESGrass_39_9_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESGrass_39_9_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESGrass_39_9_3_GetObjectName

// @f4 0x14031b0c0
namespace ns_ConcreteObjectFormFactory_TESGrass_39_9_3_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESGrass factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESGrassFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x9);
}
}   // namespace ns_ConcreteObjectFormFactory_TESGrass_39_9_3_GetObjectType

// @f4 0x14031b0d0
namespace ns_TESGrass_GetPositionRange {
struct Obj {
    char m_pad_0x0[0xa4];
    float m_value;
};

float TESGrass_GetPositionRange(Obj* self) { return self->m_value; }
}   // namespace ns_TESGrass_GetPositionRange

// @f4 0x14031b0e0
namespace ns_TESGrass_GetUnderwaterState {
struct ObjectWithValueA0 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *unk58;
  void *unk60;
  void *unk68;
  void *unk70;
  void *unk78;
  void *unk80;
  void *unk88;
  void *unk90;
  void *unk98;
  uint32_t valueA0;
};

uint32_t TESGrass_GetUnderwaterState(const ObjectWithValueA0 *object) {
  return object->valueA0;
}
}   // namespace ns_TESGrass_GetUnderwaterState

// @f4 0x14031b0f0
namespace ns_TESGrass_GetUniformScaling {
// Reasoned: bit 1 of the signed flag byte at 0xb4.
struct TESGrass_GetUniformScaling_Object
{
    bool TESGrass_GetUniformScaling() const;

    uint8_t unk000[0xb4];
    char    flags; // 0xb4
};

bool TESGrass_GetUniformScaling_Object::TESGrass_GetUniformScaling() const
{
    return (((uint32_t)flags >> 1) & 1) ? true : false;
}
}   // namespace ns_TESGrass_GetUniformScaling

// @f4 0x14031b100
namespace ns_TESGrass_GetVertexLighting {
struct Object
{
    bool TESGrass_GetVertexLighting() const;

    uint8_t unk00[0xB4];
    bool flag : 1; // 0xB4, bit 0
};

// Whether flag bit 0 is set.
bool Object::TESGrass_GetVertexLighting() const
{
    return flag;
}
}   // namespace ns_TESGrass_GetVertexLighting

// @f4 0x14031b110
namespace ns_TESGrass_GetWavePeriod {
struct Obj {
    char m_pad_0x0[0xb0];
    float m_value;
};

float TESGrass_GetWavePeriod(Obj* self) { return self->m_value; }
}   // namespace ns_TESGrass_GetWavePeriod

// @f4 0x14031b120
namespace ns_TESGrass_SetDistanceFromWaterLevel {
void TESGrass_SetDistanceFromWaterLevel(void* self, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(self) + 0x9c) = value;
}
}   // namespace ns_TESGrass_SetDistanceFromWaterLevel

// @f4 0x14031b130
namespace ns_TESGrass_SetFitToSlope {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtB4Mask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x4;
    } else {
        fields[180] &= ~0x4;
    }
}
}   // namespace ns_TESGrass_SetFitToSlope

// @f4 0x14031b150
namespace ns_TESGrass_SetUnderwaterState {
struct Obj {
    char m_pad[0xa0];
    int m_value;
};

void TESGrass_SetUnderwaterState(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_TESGrass_SetUnderwaterState

// @f4 0x14031b160
namespace ns_TESGrass_SetUniformScaling {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtB4Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x2;
    } else {
        fields[180] &= ~0x2;
    }
}
}   // namespace ns_TESGrass_SetUniformScaling

// @f4 0x14031b180
namespace ns_TESGrass_SetVertexLighting {
void TESGrass_SetVertexLighting(void *object, bool value) {
  uint8_t *flag =
      reinterpret_cast<uint8_t *>(static_cast<char *>(object) + 0xb4);
  if (value) {
    *flag |= 1;
  } else {
    *flag &= 0xfe;
  }
}
}   // namespace ns_TESGrass_SetVertexLighting

// @f4 0x1429c3d60
namespace ns_init_TESGrass_fWaveOffsetRange {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESGrass_fWaveOffsetRange;
void DestroyINISetting_fWaveOffsetRange_Grass();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWaveOffsetRange:Grass"
void InitINISetting_fWaveOffsetRange_Grass()
{
    INISettingCollection::Register(&TESGrass_fWaveOffsetRange, 1.75f);
    atexit_atonexit(DestroyINISetting_fWaveOffsetRange_Grass);
}
}   // namespace ns_init_TESGrass_fWaveOffsetRange

// @f4 0x1429c3dd0
namespace ns_init_sGrassFactory {
extern void* sGrassFactory;
extern void* ConcreteObjectFormFactory_TESGrass_39_9_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sGrassFactory();
int atexit_atonexit(void (*apFunc)());

void init_sGrassFactory()
{
	IFormFactory_RegisterFormFactory(0x27, &sGrassFactory);
	sGrassFactory = ConcreteObjectFormFactory_TESGrass_39_9_3_vftable;
	atexit_atonexit(atexit_sGrassFactory);
}
}   // namespace ns_init_sGrassFactory

// @f4 0x142b64070
namespace ns_atexit_TESGrass_fWaveOffsetRange {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWaveOffsetRange:Grass".
extern SettingT<INISettingCollection> TESGrass_fWaveOffsetRange;

// Exit-time destructor of the INI setting "fWaveOffsetRange:Grass".  src: STRING "fWaveOffsetRange:Grass" (the setting's key)
void DestroyINISetting_fWaveOffsetRange_Grass()
{
    TESGrass_fWaveOffsetRange.~SettingT();
}
}   // namespace ns_atexit_TESGrass_fWaveOffsetRange
