// Functions of shared/tesforms/character/BGSBodyPart in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <string.h>
#include "shared/SaveSource.h"
#include "TESForm.h"
#include "shared/BGSLocalizedString.h"
#include "shared/Point3.h"
#include "types/BGSMaterialType.h"
#include "types/BGSDebris.h"
#include "types/BGSImpactDataSet.h"
#include "types/TESModel.h"

// @f4 0x14055c0d0  shared/tesforms/character/BGSBodyPart.cpp:175
namespace ns_BGSBodyPart_ctor {
// A string kept once in the global string table.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    void* pData;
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

// @f4 0x14055c2d0  shared/tesforms/character/BGSBodyPart.cpp:482
namespace ns_BGSBodyPart_Load {
// Loads one body part (name, node names, part data, model, gore names) from
// the plugin file; old files use an older data layout that is converted.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t m_currentform_sFormVersion;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;          // +0x2b8
};

struct AutoScrapBuffer
{
    char* pPtr;
};

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

extern Point3 NiPoint3_ZERO;

class BGSExplosion;
struct OLD_PART_DATA
{
    OLD_PART_DATA()
        : fDamageMult(1.0f), pExplosionGenericDebris(0), pExplosion(0), fExplosionGenericDebrisScale(1.0f), pDismemberGenericDebris(0), pDismemberExplosion(0), fDismemberGenericDebrisScale(1.0f),
          kGoreTranslate(NiPoint3_ZERO), kGoreRotate(NiPoint3_ZERO), pDismemberImpactDataSet(0), pExplosionImpactDataSet(0), fExplosionSpecialDebrisScale(1.0f),
          cFlags(0), cType(0xff), cHealthPercent(5), cActorValue(0xff), cToHitChance(100),
          cExplosionChance(0), cDismemberGenericDebrisCount(0), cExplosionGenericDebrisCount(0), cDismemberDecalCount(0), cExplosionDecalCount(0), cGeometrySegmentIndex(0)
    {
    }

    float   fDamageMult;          // +0x00
    BGSDebris*   pExplosionGenericDebris;
    BGSExplosion*   pExplosion;
    float   fExplosionGenericDebrisScale;
    BGSDebris*   pDismemberGenericDebris;
    BGSExplosion*   pDismemberExplosion;
    float   fDismemberGenericDebrisScale;             // +0x30
    Point3  kGoreTranslate;           // +0x34
    Point3  kGoreRotate;              // +0x40
    BGSImpactDataSet*   pDismemberImpactDataSet;
    BGSImpactDataSet*   pExplosionImpactDataSet;
    float   fExplosionSpecialDebrisScale;             // +0x60
    uint8_t cFlags;               // +0x64
    uint8_t cType;
    uint8_t cHealthPercent;
    uint8_t cActorValue;
    uint8_t cToHitChance;         // +0x68
    uint8_t cExplosionChance;
    uint8_t cDismemberGenericDebrisCount;
    uint8_t cExplosionGenericDebrisCount;
    uint8_t cDismemberDecalCount;
    uint8_t cExplosionDecalCount;
    uint8_t cGeometrySegmentIndex;
};


int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESFile_GetChunkData_char(TESFile* file, char* buffer);
void    BGSLocalizedString_LoadChunk(void* list, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, size_t size, size_t align);
void    MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void    BSFixedString_operator_assign_2(BSFixedString* dst, const BSFixedString& src);
const char* BSFixedString_QString(BSFixedString* text);
int     BSFixedString_QLength(BSFixedString* text);
void    TESFile_GetChunkDataStructStream_OLD_PART_DATA(TESFile* file, OLD_PART_DATA* data);
void    OLD_PART_DATA_CopyTo(OLD_PART_DATA* from, void* to);
void    TESFile_GetChunkDataStructStream_PART_DATA(TESFile* file, void* data);
void    TESModel_LoadModelChildDataChunk(TESModel* model, TESFile* file);
int     FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

extern BSFixedString FixedStrings_strHitReactionXChainTwist;
extern BSFixedString FixedStrings_strHitReactionYChainTwist;
extern BSFixedString FixedStrings_strHitReactionZChainTwist;

struct BGSBodyPart
{
    bool BGSBodyPart_Load(TESFile* file);

    BSFixedString NodeName;      // +0x00
    BSFixedString TargetName;    // +0x08
    BSFixedString HitReactionVariablePrefix;      // +0x10
    BSFixedString unk18;
    BSFixedString RuntimeHitReactionData_ChainEnd;
    BSFixedString RuntimeHitReactionData_VariableX;     // +0x28
    BSFixedString RuntimeHitReactionData_VariableY;     // +0x30
    BSFixedString RuntimeHitReactionData_VariableZ;     // +0x38
    uint64_t      PartName;         // +0x40
    BSFixedString GoreObjectName;      // +0x48
    TESModel     ExplosionSpecialDebris;         // +0x50
    uint8_t       Data[0xa8];    // +0x80
    uint64_t      pDismemberBlood;
    uint64_t      pBloodImpactMaterial;
    uint64_t      pOnCrippleBloodImpactMaterial;
    uint64_t      pMeatCapTextureSet;
    uint64_t      pMeatCollarTextureSet;
};

bool BGSBodyPart::BGSBodyPart_Load(TESFile* file)
{
    if (!file)
        return false;

    if (TESFile_GetTESChunk(file) == BPTN_ID)
    {
        BGSLocalizedString_LoadChunk(&PartName, file);
        if (!TESFile_NextChunk(file))
            return false;
    }
    if (TESFile_GetTESChunk(file) == PNAM_ID)
    {
        if (!TESFile_NextChunk(file))
            return false;
    }
    if (TESFile_GetTESChunk(file) != BPNN_ID)
        return false;

    {
        AutoScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->m_actualChunkSize, 8);
        char* cbuffer = buffer.pPtr;
        TESFile_GetChunkData_char(file, cbuffer);
        BSFixedString_operator_assign_2(&NodeName, BSFixedString(cbuffer));
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (!TESFile_NextChunk(file))
        return false;
    if (TESFile_GetTESChunk(file) != BPNT_ID)
        return false;

    {
        AutoScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->m_actualChunkSize, 8);
        char* cbuffer = buffer.pPtr;
        TESFile_GetChunkData_char(file, cbuffer);
        BSFixedString_operator_assign_2(&TargetName, BSFixedString(cbuffer));
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (!TESFile_NextChunk(file))
        return false;
    if (TESFile_GetTESChunk(file) == BPNI_ID)
    {
        if (!TESFile_NextChunk(file))
            return false;
    }
    if (TESFile_GetTESChunk(file) != BPND_ID)
        return false;

    if (file->m_currentform_sFormVersion < 0x4e)
    {
        OLD_PART_DATA koldData;
        TESFile_GetChunkDataStructStream_OLD_PART_DATA(file, &koldData);
        OLD_PART_DATA_CopyTo(&koldData, Data);
    }
    else
    {
        TESFile_GetChunkDataStructStream_PART_DATA(file, Data);
    }

    if (!TESFile_NextChunk(file))
        return false;
    if (TESFile_GetTESChunk(file) != NAM1_ID)
        return false;

    if (file->m_actualChunkSize)
    {
        AutoScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->m_actualChunkSize, 8);
        char* cbuffer = buffer.pPtr;
        TESFile_GetChunkData_char(file, cbuffer);
        ExplosionSpecialDebris.SetModel(cbuffer);
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (file->m_currentform_sFormVersion < 3)
    {
        if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != NAM2_ID)
            return file->m_currentform_sFormVersion < 2;
        if (file->m_actualChunkSize)
        {
            AutoScrapBuffer buffer;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->m_actualChunkSize, 8);
            TESFile_GetChunkData_char(file, buffer.pPtr);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
        }
        if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != NAM3_ID)
            return file->m_currentform_sFormVersion < 2;
        if (file->m_actualChunkSize)
        {
            AutoScrapBuffer buffer;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->m_actualChunkSize, 8);
            TESFile_GetChunkData_char(file, buffer.pPtr);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
        }
    }

    if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != NAM4_ID)
        return file->m_currentform_sFormVersion < 2;

    if (file->m_actualChunkSize)
    {
        AutoScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->m_actualChunkSize, 8);
        char* cbuffer = buffer.pPtr;
        TESFile_GetChunkData_char(file, cbuffer);
        BSFixedString_operator_assign_2(&GoreObjectName, BSFixedString(cbuffer));
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != NAM5_ID)
        return true;

    if (file->m_actualChunkSize != 0)
        TESModel_LoadModelChildDataChunk(&ExplosionSpecialDebris, file);

    if (file->m_currentform_sFormVersion < 0x2a)
        return true;

    char cbuffer[0x104];
    char tempName[0x104];

    if (TESFile_NextChunk(file) && TESFile_GetTESChunk(file) == ENAM_ID)
    {
        TESFile_GetChunkData_char(file, cbuffer);
        BSFixedString_operator_assign_2(&unk18, BSFixedString(cbuffer));
    }
    if (TESFile_NextChunk(file) && TESFile_GetTESChunk(file) == FNAM_ID)
    {
        TESFile_GetChunkData_char(file, cbuffer);
        BSFixedString_operator_assign_2(&RuntimeHitReactionData_ChainEnd, BSFixedString(cbuffer));
    }
    if (TESFile_NextChunk(file))
    {
        if (TESFile_GetTESChunk(file) == BNAM_ID)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_uint(file, &value, 4);
            pDismemberBlood = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == INAM_ID)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_uint(file, &value, 4);
            pBloodImpactMaterial = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == JNAM_ID)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_uint(file, &value, 4);
            pOnCrippleBloodImpactMaterial = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == CNAM_ID)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_uint(file, &value, 4);
            pMeatCapTextureSet = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == NAM2_ID)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_uint(file, &value, 4);
            pMeatCollarTextureSet = value;
            TESFile_NextChunk(file);
        }
    }

    if (TESFile_GetTESChunk(file) != DNAM_ID)
        return true;

    TESFile_GetChunkData_char(file, cbuffer);
    BSFixedString_operator_assign_2(&HitReactionVariablePrefix, BSFixedString(cbuffer));
    if (BSFixedString_QLength(&HitReactionVariablePrefix) != 0)
    {
        FormatTextBuffer(tempName, 0x104, "%s%s", BSFixedString_QString(&HitReactionVariablePrefix), BSFixedString_QString(&FixedStrings_strHitReactionXChainTwist));
        BSFixedString_operator_assign_2(&RuntimeHitReactionData_VariableX, BSFixedString(tempName));
        FormatTextBuffer(tempName, 0x104, "%s%s", BSFixedString_QString(&HitReactionVariablePrefix), BSFixedString_QString(&FixedStrings_strHitReactionYChainTwist));
        BSFixedString_operator_assign_2(&RuntimeHitReactionData_VariableY, BSFixedString(tempName));
        FormatTextBuffer(tempName, 0x104, "%s%s", BSFixedString_QString(&HitReactionVariablePrefix), BSFixedString_QString(&FixedStrings_strHitReactionZChainTwist));
        BSFixedString_operator_assign_2(&RuntimeHitReactionData_VariableZ, BSFixedString(tempName));
    }
    return true;
}
}   // namespace ns_BGSBodyPart_Load

// @f4 0x14055de80  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_OLD_PART_DATA {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct BSStreamer_ScrapStreamer
{
    BSStreamer_ScrapStreamer(uint32_t a_size) :
        uiSize(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~BSStreamer_ScrapStreamer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* BufferA;      // 00
    uint32_t uiSize;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct ScrapStreamer
{
    ScrapStreamer(uint32_t a_size) :
        buffer(a_size)
    {}

    BSStreamer_ScrapStreamer buffer;   // 00
    void* pLoc;        // 10
    uint16_t usVersion;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void OLD_PART_DATA_LoadFrom(void* a_target, ScrapStreamer* a_buffer);

bool TESFile_GetChunkDataStructStream_OLD_PART_DATA(SaveSource* a_source, void* aStruct)
{
    ScrapStreamer buffer(a_source->dataSize);
    buffer.pLoc = buffer.buffer.BufferA;
    buffer.usVersion = a_source->version;
    const bool bres = TESFile_GetChunkData_uint(a_source, buffer.buffer.BufferA, buffer.buffer.uiSize);
    if (bres) {
        OLD_PART_DATA_LoadFrom(aStruct, &buffer);
    }
    return bres;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_OLD_PART_DATA

// @f4 0x14055df00  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_PART_DATA {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct BSStreamer_ScrapStreamer
{
    BSStreamer_ScrapStreamer(uint32_t a_size) :
        uiSize(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~BSStreamer_ScrapStreamer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* BufferA;      // 00
    uint32_t uiSize;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct ScrapStreamer
{
    ScrapStreamer(uint32_t a_size) :
        buffer(a_size)
    {}

    BSStreamer_ScrapStreamer buffer;   // 00
    void* pLoc;        // 10
    uint16_t usVersion;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void PART_DATA_LoadFrom(void* a_target, ScrapStreamer* a_buffer);

bool TESFile_GetChunkDataStructStream_PART_DATA(SaveSource* a_source, void* aStruct)
{
    ScrapStreamer buffer(a_source->dataSize);
    buffer.pLoc = buffer.buffer.BufferA;
    buffer.usVersion = a_source->version;
    const bool bres = TESFile_GetChunkData_uint(a_source, buffer.buffer.BufferA, buffer.buffer.uiSize);
    if (bres) {
        PART_DATA_LoadFrom(aStruct, &buffer);
    }
    return bres;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_PART_DATA
