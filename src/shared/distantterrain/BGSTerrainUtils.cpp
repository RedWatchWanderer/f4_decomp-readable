// Functions of shared/distantterrain/BGSTerrainUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407caaa0
namespace ns_BGSTerrainUtils_BuildMeshTemporaryFileName {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);

int BGSTerrainUtils_BuildMeshTemporaryFileName(char* buffer, uint32_t size, const char* name,
                  int16_t a4, int16_t a5, int a6)
{
    return BSsprintf_char_uint64(buffer, size,
        "Data\\Meshes\\Terrain\\Scratch\\%s.TMP.%u.%i,%i.HEM",
        name, a6, a4, a5);
}
}   // namespace ns_BGSTerrainUtils_BuildMeshTemporaryFileName

// @f4 0x1407caae0
namespace ns_BGSTerrainUtils_BuildMeshFileName {
int BSsprintf_char_uint64(char* buffer, uint64_t bufferSize, const char* format, ...);

int BGSTerrainUtils_BuildMeshFileName(char* buffer, uint32_t size, const char* name, int16_t first, int16_t second, uint32_t count)
{
    return BSsprintf_char_uint64(buffer, size, "Data\\Meshes\\Terrain\\%s\\%s.%u.%i.%i.BTR", name, name, count, first, second);
}
}   // namespace ns_BGSTerrainUtils_BuildMeshFileName

// @f4 0x1407cab20
namespace ns_BGSTerrainUtils_BuildDiffuseTextureFileName {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainTexturePath(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "Data\\Textures\\Terrain\\%s\\%s.%u.%i.%i.DDS", name, name, lod, x, y); }
}   // namespace ns_BGSTerrainUtils_BuildDiffuseTextureFileName

// @f4 0x1407cab60
namespace ns_BGSTerrainUtils_BuildNormalTextureFileName {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainNormalMapPath(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "Data\\Textures\\Terrain\\%s\\%s.%u.%i.%i_msn.DDS", name, name, lod, x, y); }
}   // namespace ns_BGSTerrainUtils_BuildNormalTextureFileName

// @f4 0x1407caba0
namespace ns_BGSTerrainUtils_GetLandNoiseTextureFileName {
// src: reasoned name

extern unsigned char str_Textures_Terrain_Noise_dds[];

void* BGSTerrainUtils_GetLandNoiseTextureFileName()
{
    return str_Textures_Terrain_Noise_dds;
}
}   // namespace ns_BGSTerrainUtils_GetLandNoiseTextureFileName

// @f4 0x1407cabb0
namespace ns_BGSTerrainUtils_GetLandDetailNormalTextureFileName {
// src: reasoned name

extern unsigned char str_Textures_Terrain_DetailNormals_dds[];

void* BGSTerrainUtils_GetLandDetailNormalTextureFileName()
{
    return str_Textures_Terrain_DetailNormals_dds;
}
}   // namespace ns_BGSTerrainUtils_GetLandDetailNormalTextureFileName

// @f4 0x1407cabc0
namespace ns_BGSTerrainUtils_QObjectDetailLevelForDimension {
uint32_t BGSTerrainUtils_QObjectDetailLevelForDimension(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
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
}   // namespace ns_BGSTerrainUtils_QObjectDetailLevelForDimension

// @f4 0x1407cac00
namespace ns_BGSTerrainUtils_BuildLocalTerrainMeshFileName {
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

extern const char str_Data_Meshes_Terrain_s_Local_s_i_i_BLT[];

void BGSTerrainUtils_BuildLocalTerrainMeshFileName(char* buffer, uint32_t bufferSize, const char* name, int16_t first, int16_t second)
{
    FormatTextBuffer(buffer, bufferSize, str_Data_Meshes_Terrain_s_Local_s_i_i_BLT, name, name, first, second);
}
}   // namespace ns_BGSTerrainUtils_BuildLocalTerrainMeshFileName

// @f4 0x1407cac40
namespace ns_BGSTerrainUtils_BuildObjectMeshFileName {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

int BGSTerrainUtils_BuildObjectMeshFileName(char* buffer, uint32_t size, const char* worldName, int16_t x, int16_t y, uint32_t level)
{
    return FormatTextBuffer(buffer, size, "Data\\Meshes\\Terrain\\%s\\Objects\\%s.%u.%i.%i.BTO", worldName, worldName, level, x, y);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectMeshFileName

// @f4 0x1407cac80
namespace ns_BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD texture path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects.DDS"
int BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects.DDS", worldSpace, worldSpace);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectDiffuseTextureAtlasFileName

// @f4 0x1407cacb0
namespace ns_BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD normal map path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects_n.DDS"
int BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects_n.DDS", worldSpace, worldSpace);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectNormalTextureAtlasFileName

// @f4 0x1407cace0
namespace ns_BGSTerrainUtils_BuildObjectSpecTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD specular map path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Objects\%s.Objects_s.DDS"
int BGSTerrainUtils_BuildObjectSpecTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Objects\\%s.Objects_s.DDS", worldSpace, worldSpace);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectSpecTextureAtlasFileName

// @f4 0x1407cad10
namespace ns_BGSTerrainUtils_BuildTreeMeshFileName {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainTreePath(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "Data\\Meshes\\Terrain\\%s\\Trees\\%s.%u.%i.%i.BTT", name, name, lod, x, y); }
}   // namespace ns_BGSTerrainUtils_BuildTreeMeshFileName

// @f4 0x1407cad50
namespace ns_BGSTerrainUtils_BuildTreeTextureFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the tree LOD texture path of a worldspace.  src: STRING "Data\Textures\Terrain\%s\Trees\%sTreeLOD.DDS"
int BGSTerrainUtils_BuildTreeTextureFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Textures\\Terrain\\%s\\Trees\\%sTreeLOD.DDS", worldSpace, worldSpace);
}
}   // namespace ns_BGSTerrainUtils_BuildTreeTextureFileName

// @f4 0x1407cad80
namespace ns_BGSTerrainUtils_BuildTreeTypeListFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the tree list path of a worldspace.  src: STRING "Data\Meshes\Terrain\%s\Trees\%s.LST"
int BGSTerrainUtils_BuildTreeTypeListFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "Data\\Meshes\\Terrain\\%s\\Trees\\%s.LST", worldSpace, worldSpace);
}
}   // namespace ns_BGSTerrainUtils_BuildTreeTypeListFileName

// @f4 0x1407cadb0
namespace ns_BGSTerrainUtils_BuildDiffuseSourceTextureFileName {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainSourceTexturePath(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "..\\Source\\TGATextures\\Terrain\\%s\\%s.%u.%i.%i.tga", name, name, lod, x, y); }
}   // namespace ns_BGSTerrainUtils_BuildDiffuseSourceTextureFileName

// @f4 0x1407cadf0
namespace ns_BGSTerrainUtils_BuildNormalSourceTextureFileName {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
int FormatTerrainSourceNormalMapPath(char* buf, uint32_t size, const char* name, int16_t x, int16_t y, uint32_t lod) { return FormatTextBuffer(buf, size, "..\\Source\\TGATextures\\Terrain\\%s\\%s.%u.%i.%i_msn.tga", name, name, lod, x, y); }
}   // namespace ns_BGSTerrainUtils_BuildNormalSourceTextureFileName

// @f4 0x1407cae30
namespace ns_BGSTerrainUtils_BuildObjectDiffuseSourceTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source texture path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects.tga"
int BGSTerrainUtils_BuildObjectDiffuseSourceTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects.tga", worldSpace, worldSpace);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectDiffuseSourceTextureAtlasFileName

// @f4 0x1407cae60
namespace ns_BGSTerrainUtils_BuildObjectNormalSourceTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source normal map path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects_n.tga"
int BGSTerrainUtils_BuildObjectNormalSourceTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects_n.tga", worldSpace, worldSpace);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectNormalSourceTextureAtlasFileName

// @f4 0x1407cae90
namespace ns_BGSTerrainUtils_BuildObjectSpecSourceTextureAtlasFileName {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// Builds the object LOD source specular map path of a worldspace.  src: STRING "..\Source\TGATextures\Terrain\%s\Objects\%s.Objects_s.tga"
int BGSTerrainUtils_BuildObjectSpecSourceTextureAtlasFileName(char* buffer, unsigned int bufferSize, const char* worldSpace)
{
    return FormatTextBuffer(buffer, bufferSize, "..\\Source\\TGATextures\\Terrain\\%s\\Objects\\%s.Objects_s.tga", worldSpace, worldSpace);
}
}   // namespace ns_BGSTerrainUtils_BuildObjectSpecSourceTextureAtlasFileName

// @f4 0x1407caec0
namespace ns_BGSTerrainUtils_BuildVisDataFileName {
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

extern const char str_Data_Vis_s_s_i_i_VIS[];

void BGSTerrainUtils_BuildVisDataFileName(char* buffer, uint32_t bufferSize, const char* name, int16_t first, int16_t second)
{
    FormatTextBuffer(buffer, bufferSize, str_Data_Vis_s_s_i_i_VIS, name, name, first, second);
}
}   // namespace ns_BGSTerrainUtils_BuildVisDataFileName

// @f4 0x1407cb050
namespace ns_BGSTerrainUtils_lambda_9851a495_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSTerrainUtils_lambda_9851a495_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSTerrainUtils_lambda_9851a495_operator_call

// @f4 0x1407cb120
namespace ns_BGSTerrainUtils_lambda_69bb7b41_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTerrainUtils_lambda_69bb7b41_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSTerrainUtils_lambda_69bb7b41_operator_call

// @f4 0x1407cb140
namespace ns_BGSTerrainUtils_lambda_69bb7b41_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSTerrainUtils_lambda_69bb7b41_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSTerrainUtils_lambda_69bb7b41_helper_func_cdecl

// @f4 0x1407cb170
namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_short {
void BSIOStreamTraits_Read(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_short(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSIOStreamTraits_Read(auiArg0 + 8, auiArg1, 2);
	return auiArg0;
}
}   // namespace ns_BSTIOStream_TIStream_BSIOStreamTraits_operator_shr_short

// @f4 0x142a67d20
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

// @f4 0x142a67d80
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
namespace ns_atexit_ToggleRefExtraName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ToggleRefExtraName;
void BSFixedString_dtor(void *object);

void atexit_ToggleRefExtraName() { BSFixedString_dtor(&ToggleRefExtraName); }
}   // namespace ns_atexit_ToggleRefExtraName
