// Functions of shared/tesforms/character/BGSBodyPart in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x14055c0d0
namespace ns_BGSBodyPart_ctor {
class TESForm;
// A string kept once in the global string table.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    void* pData;
};
// A string from a localized strings file.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    void* pData;
};
// The base of the parts a form is built from.  src: PC_PDB_2019 (class name); virtual functions src: modding
// community (CommonLibF4)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};
// A model file name with its texture data.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    char unk08[0x28];
};
// The values of one body part.  src: PC_PDB_2019 (class name); layout src: reasoned
class PART_DATA {
public:
    PART_DATA()
    {
        memset(this, 0, sizeof(*this));
        Initialize();
    }
    // src: PC_PDB_2019 (bound name)
    void Initialize();
    char unk00[0xa8];
};

class BGSArtObject;
class BGSMaterialType;
class BGSTextureSet;
// src: PC_PDB_2019 (namespace name)
namespace BGSBodyPartDefs {
    // The animation variables of a hit reaction.  src: PC_PDB_2019 (struct name); layout src: reasoned (five strings)
    struct HitReactionData {
        BSFixedString unk00;
        BSFixedString unk08;
        BSFixedString unk10;
        BSFixedString unk18;
        BSFixedString unk20;
    };
}

// One part of a body: its names, model and gore data.  src: PC_PDB_2019 (class name, field names)
class BGSBodyPart {
public:
    // src: PC_PDB_2019 (bound name)
    BGSBodyPart();
    BSFixedString NodeName;
    BSFixedString TargetName;
    BSFixedString HitReactionVariablePrefix;
    BGSBodyPartDefs::HitReactionData RuntimeHitReactionData;
    BGSLocalizedString PartName;
    BSFixedString GoreObjectName;
    TESModel ExplosionSpecialDebris;
    PART_DATA Data;
    BGSArtObject* pDismemberBlood;
    BGSMaterialType* pBloodImpactMaterial;
    BGSMaterialType* pOnCrippleBloodImpactMaterial;
    BGSTextureSet* pMeatCapTextureSet;
    BGSTextureSet* pMeatCollarTextureSet;
};

BGSBodyPart::BGSBodyPart()
{
    TESModel* pModel = &ExplosionSpecialDebris;
    pModel->InitializeDataComponent();
    pBloodImpactMaterial = 0;
    pOnCrippleBloodImpactMaterial = 0;
    pDismemberBlood = 0;
    pMeatCapTextureSet = 0;
    pMeatCollarTextureSet = 0;
}
}   // namespace ns_BGSBodyPart_ctor

// @f4 0x14055c2d0
namespace ns_BGSBodyPart_Load {
// Loads one body part (name, node names, part data, model, gore names) from
// the plugin file; old files use an older data layout that is converted.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

struct ScrapBuffer
{
    char* data;
};

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

struct Point3
{
    float x, y, z;
};
extern Point3 NiPoint3_ZERO_2;

struct OldPartData
{
    OldPartData()
        : damageMult(1.0f), unk08(0), unk10(0), scale18(1.0f), unk20(0), unk28(0), scale30(1.0f),
          translate(NiPoint3_ZERO_2), rotate(NiPoint3_ZERO_2), unk50(0), unk58(0), scale60(1.0f),
          flags(0), partType(0xff), healthPercent(5), actorValue(0xff), toHitChance(100),
          unk69(0), unk6a(0), unk6b(0), unk6c(0), unk6d(0), unk6e(0)
    {
    }

    float   damageMult;          // +0x00
    void*   unk08;
    void*   unk10;
    float   scale18;
    void*   unk20;
    void*   unk28;
    float   scale30;             // +0x30
    Point3  translate;           // +0x34
    Point3  rotate;              // +0x40
    void*   unk50;
    void*   unk58;
    float   scale60;             // +0x60
    uint8_t flags;               // +0x64
    uint8_t partType;
    uint8_t healthPercent;
    uint8_t actorValue;
    uint8_t toHitChance;         // +0x68
    uint8_t unk69;
    uint8_t unk6a;
    uint8_t unk6b;
    uint8_t unk6c;
    uint8_t unk6d;
    uint8_t unk6e;
};

class PartModel
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void SetModel(const char* path);   // +0x40
    uint64_t unk08[5];
};

int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_void_u_int(TESFile* file, void* buffer, uint32_t size);
void    TESFile_GetChunkData_char(TESFile* file, char* buffer);
void    BGSLocalizedString_LoadChunk(void* list, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(ScrapBuffer* buffer, size_t size, size_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BSFixedString_operator_assign_BSFixedString_2(BSFixedString* dst, const BSFixedString& src);
const char* BSFixedString_QString(BSFixedString* text);
int     BSFixedString_QLength(BSFixedString* text);
void    TESFile_GetChunkDataStructStream_OLD_PART_DATA(TESFile* file, OldPartData* data);
void    OLD_PART_DATA_CopyTo(OldPartData* from, void* to);
void    TESFile_GetChunkDataStructStream_PART_DATA(TESFile* file, void* data);
void    TESModel_LoadModelChildDataChunk(PartModel* model, TESFile* file);
int     FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

extern BSFixedString FixedStrings_strHitReactionXChainTwist;
extern BSFixedString FixedStrings_strHitReactionYChainTwist;
extern BSFixedString FixedStrings_strHitReactionZChainTwist;

struct BodyPart
{
    bool BGSBodyPart_Load(TESFile* file);

    BSFixedString partNode;      // +0x00
    BSFixedString targetName;    // +0x08
    BSFixedString goreBase;      // +0x10
    BSFixedString unk18;
    BSFixedString unk20;
    BSFixedString goreName1;     // +0x28
    BSFixedString goreName2;     // +0x30
    BSFixedString goreName3;     // +0x38
    uint64_t      unk40;         // +0x40
    BSFixedString limbName;      // +0x48
    PartModel     model;         // +0x50
    uint8_t       data[0xa8];    // +0x80
    uint64_t      unk128;
    uint64_t      unk130;
    uint64_t      unk138;
    uint64_t      unk140;
    uint64_t      unk148;
};

bool BodyPart::BGSBodyPart_Load(TESFile* file)
{
    if (!file)
        return false;

    if (TESFile_GetTESChunk(file) == 0x4e545042)
    {
        BGSLocalizedString_LoadChunk(&unk40, file);
        if (!TESFile_NextChunk(file))
            return false;
    }
    if (TESFile_GetTESChunk(file) == 0x4d414e50)
    {
        if (!TESFile_NextChunk(file))
            return false;
    }
    if (TESFile_GetTESChunk(file) != 0x4e4e5042)
        return false;

    {
        ScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&buffer, file->chunkSize, 8);
        char* text = buffer.data;
        TESFile_GetChunkData_char(file, text);
        BSFixedString_operator_assign_BSFixedString_2(&partNode, BSFixedString(text));
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (!TESFile_NextChunk(file))
        return false;
    if (TESFile_GetTESChunk(file) != 0x544e5042)
        return false;

    {
        ScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&buffer, file->chunkSize, 8);
        char* text = buffer.data;
        TESFile_GetChunkData_char(file, text);
        BSFixedString_operator_assign_BSFixedString_2(&targetName, BSFixedString(text));
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (!TESFile_NextChunk(file))
        return false;
    if (TESFile_GetTESChunk(file) == 0x494e5042)
    {
        if (!TESFile_NextChunk(file))
            return false;
    }
    if (TESFile_GetTESChunk(file) != 0x444e5042)
        return false;

    if (file->version < 0x4e)
    {
        OldPartData old;
        TESFile_GetChunkDataStructStream_OLD_PART_DATA(file, &old);
        OLD_PART_DATA_CopyTo(&old, data);
    }
    else
    {
        TESFile_GetChunkDataStructStream_PART_DATA(file, data);
    }

    if (!TESFile_NextChunk(file))
        return false;
    if (TESFile_GetTESChunk(file) != 0x314d414e)
        return false;

    if (file->chunkSize)
    {
        ScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&buffer, file->chunkSize, 8);
        char* text = buffer.data;
        TESFile_GetChunkData_char(file, text);
        model.SetModel(text);
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (file->version < 3)
    {
        if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != 0x324d414e)
            return file->version < 2;
        if (file->chunkSize)
        {
            ScrapBuffer buffer;
            MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&buffer, file->chunkSize, 8);
            TESFile_GetChunkData_char(file, buffer.data);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
        }
        if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != 0x334d414e)
            return file->version < 2;
        if (file->chunkSize)
        {
            ScrapBuffer buffer;
            MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&buffer, file->chunkSize, 8);
            TESFile_GetChunkData_char(file, buffer.data);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
        }
    }

    if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != 0x344d414e)
        return file->version < 2;

    if (file->chunkSize)
    {
        ScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&buffer, file->chunkSize, 8);
        char* text = buffer.data;
        TESFile_GetChunkData_char(file, text);
        BSFixedString_operator_assign_BSFixedString_2(&limbName, BSFixedString(text));
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != 0x354d414e)
        return true;

    if (file->chunkSize != 0)
        TESModel_LoadModelChildDataChunk(&model, file);

    if (file->version < 0x2a)
        return true;

    char text[0x104];
    char path[0x104];

    if (TESFile_NextChunk(file) && TESFile_GetTESChunk(file) == 0x4d414e45)
    {
        TESFile_GetChunkData_char(file, text);
        BSFixedString_operator_assign_BSFixedString_2(&unk18, BSFixedString(text));
    }
    if (TESFile_NextChunk(file) && TESFile_GetTESChunk(file) == 0x4d414e46)
    {
        TESFile_GetChunkData_char(file, text);
        BSFixedString_operator_assign_BSFixedString_2(&unk20, BSFixedString(text));
    }
    if (TESFile_NextChunk(file))
    {
        if (TESFile_GetTESChunk(file) == 0x4d414e42)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_void_u_int(file, &value, 4);
            unk128 = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == 0x4d414e49)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_void_u_int(file, &value, 4);
            unk130 = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == 0x4d414e4a)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_void_u_int(file, &value, 4);
            unk138 = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == 0x4d414e43)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_void_u_int(file, &value, 4);
            unk140 = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == 0x324d414e)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_void_u_int(file, &value, 4);
            unk148 = value;
            TESFile_NextChunk(file);
        }
    }

    if (TESFile_GetTESChunk(file) != 0x4d414e44)
        return true;

    TESFile_GetChunkData_char(file, text);
    BSFixedString_operator_assign_BSFixedString_2(&goreBase, BSFixedString(text));
    if (BSFixedString_QLength(&goreBase) != 0)
    {
        FormatTextBuffer(path, 0x104, "%s%s", BSFixedString_QString(&goreBase), BSFixedString_QString(&FixedStrings_strHitReactionXChainTwist));
        BSFixedString_operator_assign_BSFixedString_2(&goreName1, BSFixedString(path));
        FormatTextBuffer(path, 0x104, "%s%s", BSFixedString_QString(&goreBase), BSFixedString_QString(&FixedStrings_strHitReactionYChainTwist));
        BSFixedString_operator_assign_BSFixedString_2(&goreName2, BSFixedString(path));
        FormatTextBuffer(path, 0x104, "%s%s", BSFixedString_QString(&goreBase), BSFixedString_QString(&FixedStrings_strHitReactionZChainTwist));
        BSFixedString_operator_assign_BSFixedString_2(&goreName3, BSFixedString(path));
    }
    return true;
}
}   // namespace ns_BGSBodyPart_Load

// @f4 0x14055de80
namespace ns_TESFile_GetChunkDataStructStream_OLD_PART_DATA {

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
void OLD_PART_DATA_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_OLD_PART_DATA(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        OLD_PART_DATA_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_OLD_PART_DATA

// @f4 0x14055df00
namespace ns_TESFile_GetChunkDataStructStream_PART_DATA {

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
void PART_DATA_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_PART_DATA(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        PART_DATA_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_PART_DATA
