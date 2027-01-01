// Functions of shared/distantterrain/BGSTerrainUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/OwnerStandIn.h"
#include "types/BGSTerrainUtils.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"

// @f4 0x1407caaa0  shared/distantterrain/BGSTerrainUtils.cpp:174
namespace ns_BGSTerrainUtils_BuildMeshTemporaryFileName {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);

int BGSTerrainUtils_BuildMeshTemporaryFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName,
                  int16_t asCellOriginX, int16_t asCellOriginY, unsigned int auiDimension)
{
    return BSsprintf_char_uint64(apBuf, auiBufLen,
        "Data\\Meshes\\Terrain\\Scratch\\%s.TMP.%u.%i,%i.HEM",
        apWorldName, auiDimension, asCellOriginX, asCellOriginY);
}
}   // namespace ns_BGSTerrainUtils_BuildMeshTemporaryFileName

// @f4 0x1407caae0  shared/distantterrain/BGSTerrainUtils.cpp:180
namespace ns_BGSTerrainUtils_BuildMeshFileName {
int BSsprintf_char_uint64(char* buffer, uint64_t bufferSize, const char* format, ...);

int BGSTerrainUtils_BuildMeshFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName, int16_t asCellOriginX, int16_t asCellOriginY, uint32_t auiDimension)
{
    return BSsprintf_char_uint64(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\%s\\%s.%u.%i.%i.BTR", apWorldName, apWorldName, auiDimension, asCellOriginX, asCellOriginY);
}
}   // namespace ns_BGSTerrainUtils_BuildMeshFileName

// @f4 0x1407cab20  shared/distantterrain/BGSTerrainUtils.cpp:186
namespace ns_BGSTerrainUtils_BuildDiffuseTextureFileName {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainTexturePath(char* apBuf, uint32_t auiBufLen, const char* apWorldName, int16_t asCellOriginX, int16_t asCellOriginY, uint32_t auiDimension) { return FormatTextBuffer(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\%s.%u.%i.%i.DDS", apWorldName, apWorldName, auiDimension, asCellOriginX, asCellOriginY); }
}   // namespace ns_BGSTerrainUtils_BuildDiffuseTextureFileName

// @f4 0x1407cab60  shared/distantterrain/BGSTerrainUtils.cpp:192
namespace ns_BGSTerrainUtils_BuildNormalTextureFileName {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainNormalMapPath(char* apBuf, uint32_t auiBufLen, const char* apWorldName, int16_t asCellOriginX, int16_t asCellOriginY, uint32_t auiDimension) { return FormatTextBuffer(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\%s.%u.%i.%i_msn.DDS", apWorldName, apWorldName, auiDimension, asCellOriginX, asCellOriginY); }
}   // namespace ns_BGSTerrainUtils_BuildNormalTextureFileName

// @f4 0x1407caba0  shared/distantterrain/BGSTerrainUtils.cpp:162
// src: reasoned name


void* BGSTerrainUtils_GetLandNoiseTextureFileName()
{
    return "Textures\\Terrain\\Noise.dds";
}

// @f4 0x1407cabb0  shared/distantterrain/BGSTerrainUtils.cpp:168
// src: reasoned name


void* BGSTerrainUtils_GetLandDetailNormalTextureFileName()
{
    return "Textures\\Terrain\\DetailNormals.dds";
}

// @f4 0x1407cabc0  shared/distantterrain/BGSTerrainUtils.cpp:332
uint32_t BGSTerrainUtils_QObjectDetailLevelForDimension(uint64_t auiDimension)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(auiDimension);
    if (!(value1 == 4)) {
        if (!(value1 == 8)) {
            if (!(value1 == 16)) {
                return (value1 != 0x20) ? 0 : 3;
            }
            return 2;
        }
        return 1;
    }
    return 0;
}

// @f4 0x1407cac00  shared/distantterrain/BGSTerrainUtils.cpp:204

int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);


void BGSTerrainUtils::BuildLocalTerrainMeshFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName, int16_t asCellX, int16_t asCellY)
{
    FormatTextBuffer(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\%s\\Local\\%s.%i.%i.BLT", apWorldName, apWorldName, asCellX, asCellY);
}


// @f4 0x1407cac40  shared/distantterrain/BGSTerrainUtils.cpp:198
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

int BGSTerrainUtils_BuildObjectMeshFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName, int16_t asCellOriginX, int16_t asCellOriginY, uint32_t auiDimension)
{
    return FormatTextBuffer(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\%s\\Objects\\%s.%u.%i.%i.BTO", apWorldName, apWorldName, auiDimension, asCellOriginX, asCellOriginY);
}

// @f4 0x1407cac80  shared/distantterrain/BGSTerrainUtils.cpp:210
namespace ns_BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD texture path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects.DDS"
int BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName(char* apBuf, unsigned int auiBufLen, const char* apWorldName)
{
    return FormatTextBuffer(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects.DDS", apWorldName, apWorldName);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName

// @f4 0x1407cacb0  shared/distantterrain/BGSTerrainUtils.cpp:216
namespace ns_BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD normal map path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects_n.DDS"
int BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName(char* apBuf, unsigned int auiBufLen, const char* apWorldName)
{
    return FormatTextBuffer(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects_n.DDS", apWorldName, apWorldName);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName

// @f4 0x1407cace0  shared/distantterrain/BGSTerrainUtils.cpp:222
namespace ns_BGSTerrainUtils_BuildObjectSpecTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD specular map path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects_s.DDS"
int BGSTerrainUtils_BuildObjectSpecTextureAtlasFileName(char* apBuf, unsigned int auiBufLen, const char* apWorldName)
{
    return FormatTextBuffer(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects_s.DDS", apWorldName, apWorldName);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectSpecTextureAtlasFileName

// @f4 0x1407cad10  shared/distantterrain/BGSTerrainUtils.cpp:258
// src: PDB 1.10.155 name BGSTerrainUtils::BuildTreeMeshFileName.
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int BGSTerrainUtils_BuildTreeMeshFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName, int16_t asCellOriginX, int16_t asCellOriginY, uint32_t auiDimension) { return FormatTextBuffer(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\%s\\Trees\\%s.%u.%i.%i.BTT", apWorldName, apWorldName, auiDimension, asCellOriginX, asCellOriginY); }

// @f4 0x1407cad50  shared/distantterrain/BGSTerrainUtils.cpp:270
namespace ns_BGSTerrainUtils_BuildTreeTextureFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the tree LOD texture path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Trees\%sTreeLOD.DDS"
int BGSTerrainUtils_BuildTreeTextureFileName(char* apBuf, unsigned int auiBufLen, const char* apWorldName)
{
    return FormatTextBuffer(apBuf, auiBufLen, "Data\\Textures\\Terrain\\%s\\Trees\\%sTreeLOD.DDS", apWorldName, apWorldName);
}
}   // namespace ns_BGSTerrainUtils_BuildTreeTextureFileName

// @f4 0x1407cad80  shared/distantterrain/BGSTerrainUtils.cpp:264
namespace ns_BGSTerrainUtils_BuildTreeTypeListFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the tree list path of a worldspace.  src: STRING "Data\Meshes\Terrain\%s\Trees\%s.LST"
int BGSTerrainUtils_BuildTreeTypeListFileName(char* apBuf, unsigned int auiBufLen, const char* apWorldName)
{
    return FormatTextBuffer(apBuf, auiBufLen, "Data\\Meshes\\Terrain\\%s\\Trees\\%s.LST", apWorldName, apWorldName);
}
}   // namespace ns_BGSTerrainUtils_BuildTreeTypeListFileName

// @f4 0x1407cadb0  shared/distantterrain/BGSTerrainUtils.cpp:228
namespace ns_BGSTerrainUtils_BuildDiffuseSourceTextureFileName {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainSourceTexturePath(char* apBuf, uint32_t auiBufLen, const char* apWorldName, int16_t asCellOriginX, int16_t asCellOriginY, uint32_t auiDimension) { return FormatTextBuffer(apBuf, auiBufLen, "..\\Source\\TGATextures\\Terrain\\%s\\%s.%u.%i.%i.tga", apWorldName, apWorldName, auiDimension, asCellOriginX, asCellOriginY); }
}   // namespace ns_BGSTerrainUtils_BuildDiffuseSourceTextureFileName

// @f4 0x1407cadf0  shared/distantterrain/BGSTerrainUtils.cpp:234
// src: PDB 1.10.155 name BGSTerrainUtils::BuildNormalSourceTextureFileName.
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int BGSTerrainUtils_BuildNormalSourceTextureFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName, int16_t asCellOriginX, int16_t asCellOriginY, uint32_t auiDimension) { return FormatTextBuffer(apBuf, auiBufLen, "..\\Source\\TGATextures\\Terrain\\%s\\%s.%u.%i.%i_msn.tga", apWorldName, apWorldName, auiDimension, asCellOriginX, asCellOriginY); }

// @f4 0x1407cae30  shared/distantterrain/BGSTerrainUtils.cpp:240
namespace ns_BGSTerrainUtils_BuildObjectDiffuseSourceTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source texture path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects.tga"
int BGSTerrainUtils_BuildObjectDiffuseSourceTextureAtlasFileName(char* apBuf, unsigned int auiBufLen, const char* apWorldName)
{
    return FormatTextBuffer(apBuf, auiBufLen, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects.tga", apWorldName, apWorldName);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectDiffuseSourceTextureAtlasFileName

// @f4 0x1407cae60  shared/distantterrain/BGSTerrainUtils.cpp:246
namespace ns_BGSTerrainUtils_BuildObjectNormalSourceTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source normal map path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects_n.tga"
int BGSTerrainUtils_BuildObjectNormalSourceTextureAtlasFileName(char* apBuf, unsigned int auiBufLen, const char* apWorldName)
{
    return FormatTextBuffer(apBuf, auiBufLen, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects_n.tga", apWorldName, apWorldName);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectNormalSourceTextureAtlasFileName

// @f4 0x1407cae90  shared/distantterrain/BGSTerrainUtils.cpp:252
namespace ns_BGSTerrainUtils_BuildObjectSpecSourceTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source specular map path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects_s.tga"
int BGSTerrainUtils_BuildObjectSpecSourceTextureAtlasFileName(char* apBuf, unsigned int auiBufLen, const char* apWorldName)
{
    return FormatTextBuffer(apBuf, auiBufLen, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects_s.tga", apWorldName, apWorldName);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectSpecSourceTextureAtlasFileName

// @f4 0x1407caec0  shared/distantterrain/BGSTerrainUtils.cpp:327
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);


void BGSTerrainUtils_BuildVisDataFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName, int16_t ausCellX, int16_t ausCellY)
{
    FormatTextBuffer(apBuf, auiBufLen, "Data\\Vis\\%s\\%s.%i.%i.VIS", apWorldName, apWorldName, ausCellX, ausCellY);
}

// @f4 0x1407cb050  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerrainUtils_lambda_9851a495_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSTerrainUtils_lambda_9851a495_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSTerrainUtils_lambda_9851a495_operator_call

// @f4 0x1407cb120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainUtils_lambda_69bb7b41_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTerrainUtils_lambda_69bb7b41_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTerrainUtils_lambda_69bb7b41_operator_call

// @f4 0x1407cb140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainUtils_lambda_69bb7b41_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSTerrainUtils_lambda_69bb7b41_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTerrainUtils_lambda_69bb7b41_helper_func_cdecl

// @f4 0x1407cb170  bsmain/bstiostream.h:73
void BSIOStreamTraits_Read(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_short(unsigned __int64 auiArg0, unsigned __int64 arVal)
{
	BSIOStreamTraits_Read(auiArg0 + 8, arVal, 2);
	return auiArg0;
}

// @f4 0x142a67d20  shared/distantterrain/BGSTerrainUtils.cpp:23
namespace ns_init_BGSTerrainUtils_LandMutex {
extern unsigned char BGSTerrainUtils_LandMutex[];
extern unsigned char atexit_BGSTerrainUtils_LandMutex[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_BGSTerrainUtils_LandMutex()
{
    InitializeCriticalSection(&BGSTerrainUtils_LandMutex);
    atexit_atonexit((void (*)())&atexit_BGSTerrainUtils_LandMutex);
}
}   // namespace ns_init_BGSTerrainUtils_LandMutex

// @f4 0x142a67d80  shared/distantterrain/BGSTerrainUtils.cpp:530
namespace ns_init_ToggleRefExtraName {
struct BSFixedString;
extern BSFixedString ToggleRefExtraName;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_ToggleRefExtraName();
int atexit_atonexit(void (*function)());

// Builds the global "ToggleRefID" string and schedules its release.  src: STRING "ToggleRefID"
int init_ToggleRefExtraName()
{
    BSFixedString_ctor_char(&ToggleRefExtraName, "ToggleRefID");
    return atexit_atonexit(atexit_ToggleRefExtraName);
}
}   // namespace ns_init_ToggleRefExtraName

// @f4 0x142bbf1e0
namespace ns_atexit_BGSTerrainUtils_LandMutex {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BGSTerrainUtils_LandMutex;

void atexit_BGSTerrainUtils_LandMutex()
{
    DeleteCriticalSection(&BGSTerrainUtils_LandMutex);
}
}   // namespace ns_atexit_BGSTerrainUtils_LandMutex

// @f4 0x142bbf220
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ToggleRefExtraName;
void BSFixedString_dtor(void *object);

void atexit_ToggleRefExtraName() { BSFixedString_dtor(&ToggleRefExtraName); }
