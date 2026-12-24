// Functions of bsaudio/xaudio2/BSXAudio2AudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aec220
namespace ns_init_BSCXAPOFactory {
void atexit_BSCXAPOFactory();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSCXAPOFactory()
{
    atexit_atonexit(atexit_BSCXAPOFactory);
}
}   // namespace ns_init_BSCXAPOFactory

// @f4 0x142aec230
namespace ns_init_BSDelayEffect_XAPOCache {
struct GlobalObject;
extern GlobalObject BSDelayEffect_XAPOCache;
void BSCXAPOCache_BSDelayEffect_XAPO_8_ctor(GlobalObject* object);
void atexit_BSDelayEffect_XAPOCache();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSDelayEffect_XAPOCache()
{
    BSCXAPOCache_BSDelayEffect_XAPO_8_ctor(&BSDelayEffect_XAPOCache);
    return atexit_atonexit(atexit_BSDelayEffect_XAPOCache);
}
}   // namespace ns_init_BSDelayEffect_XAPOCache

// @f4 0x142aec250
namespace ns_init_BSDelayEffect_XAPOCreator {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the checker
// binds only placeholders.
// init_BSDelayEffect_XAPOCreator: after BSAudioEffects_BSDelayEffectParams_GetNameS, registers GetBSDelayEffect_XAPOInstance under the key BSAudioEffects_BSDelayEffectParams_GetKeyS gives in the global scatter
// table BSCXAPOFactory_at_8, growing the table until the insertion succeeds. The table (a BSTScatterTable, field names after
// CommonLibF4) and its entries are private stand-ins in own words.

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

struct Registered;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        Registered* value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument starts null.
    bool BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(Entry* table, uint32_t hash, const uint32_t& key, Registered* const& value, Entry*& entry);
    void BSTScatterTableBase_Rehash_BSXAudio2AudioEffect();  // grows the table

    void Insert(const uint32_t& key, Registered* const& value)
    {
        Entry* entry = 0;
        uint32_t hash = HashKey(key);
        while (!BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(entries, hash, key, value, entry))
            BSTScatterTableBase_Rehash_BSXAudio2AudioEffect();
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

extern ScatterTable BSCXAPOFactory_at_8;
extern Registered GetBSDelayEffect_XAPOInstance;

void BSAudioEffects_BSDelayEffectParams_GetNameS();
uint32_t BSAudioEffects_BSDelayEffectParams_GetKeyS();

void init_BSDelayEffect_XAPOCreator()
{
    BSAudioEffects_BSDelayEffectParams_GetNameS();
    BSCXAPOFactory_at_8.Insert(BSAudioEffects_BSDelayEffectParams_GetKeyS(), &GetBSDelayEffect_XAPOInstance);
}
}   // namespace ns_init_BSDelayEffect_XAPOCreator

// @f4 0x142aec310
namespace ns_init_BSDelayEffect_XAPO_RegPropC {
// src: PC_PDB_2019 0x142aec310 (declaration types; members are read and written at byte offsets)

extern __m128 string_1901;
extern __m128 init_BSOverdrive_XAPO_RegPropC_data;
extern __m128 init_BSOverdrive_XAPO_RegPropC_data_2;
extern __m128 init_BSOverdrive_XAPO_RegPropC_data_3;
extern __m128 init_BSOverdrive_XAPO_RegPropC_data_4;
extern __m128 BSDelayEffect_XAPO_RegPropC_CopyrightInfo_0;
extern __m128 BSDelayEffect_XAPO_RegPropC_CopyrightInfo_8;
extern __m128 BSDelayEffect_XAPO_RegPropC_CopyrightInfo_16;
extern __m128 BSDelayEffect_XAPO_RegPropC_CopyrightInfo_24;
extern __m128 BSDelayEffect_XAPO_RegPropC_CopyrightInfo_32;
extern double init_BSOverdrive_XAPO_RegPropC_data_5;
extern double BSDelayEffect_XAPO_RegPropC_CopyrightInfo_40;
extern uint16_t init_BSOverdrive_XAPO_RegPropC_data_7;
extern uint16_t BSDelayEffect_XAPO_RegPropC_CopyrightInfo_46;
extern uint32_t init_BSOverdrive_XAPO_RegPropC_data_6;
extern uint32_t BSDelayEffect_XAPO_RegPropC_CopyrightInfo_44;
extern uint32_t BSDelayEffect_XAPO_RegPropC_Flags;
extern uint32_t BSDelayEffect_XAPO_RegPropC_MinInputBufferCount;
extern uint32_t BSDelayEffect_XAPO_RegPropC_MaxInputBufferCount;
extern uint32_t BSDelayEffect_XAPO_RegPropC_MinOutputBufferCount;
extern uint32_t BSDelayEffect_XAPO_RegPropC_MaxOutputBufferCount;
extern uint64_t BSDelayEffect_XAPO_RegPropC_MajorVersion;
extern uint8_t BSDelayEffect_XAPO_RegPropC_FriendlyName_14[];
extern uint8_t BSDelayEffect_XAPO_RegPropC_CopyrightInfo_47[];
void memset_2(uint8_t*, uint32_t, uint32_t);

void init_BSDelayEffect_XAPO_RegPropC()
{
    __m128 t0;
    __m128 t1;
    uint16_t t2;
    __m128 t3;
    __m128 t4;
    __m128 t5;
    memset_2(BSDelayEffect_XAPO_RegPropC_FriendlyName_14, 0, 0x1e4);
    t0 = string_1901;
    t1 = init_BSOverdrive_XAPO_RegPropC_data;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_44 = init_BSOverdrive_XAPO_RegPropC_data_6;
    t2 = init_BSOverdrive_XAPO_RegPropC_data_7;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_0 = t0;
    t3 = init_BSOverdrive_XAPO_RegPropC_data_2;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_8 = t1;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_46 = (uint16_t)t2;
    t4 = init_BSOverdrive_XAPO_RegPropC_data_3;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_16 = t3;
    t5 = init_BSOverdrive_XAPO_RegPropC_data_4;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_24 = t4;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_32 = t5;
    BSDelayEffect_XAPO_RegPropC_CopyrightInfo_40 = init_BSOverdrive_XAPO_RegPropC_data_5;
    memset_2(BSDelayEffect_XAPO_RegPropC_CopyrightInfo_47, 0, 0x1a2);
    BSDelayEffect_XAPO_RegPropC_MajorVersion = (uint64_t)1;
    BSDelayEffect_XAPO_RegPropC_Flags = 0x3f;
    BSDelayEffect_XAPO_RegPropC_MinInputBufferCount = 1;
    BSDelayEffect_XAPO_RegPropC_MaxInputBufferCount = 1;
    BSDelayEffect_XAPO_RegPropC_MinOutputBufferCount = 1;
    BSDelayEffect_XAPO_RegPropC_MaxOutputBufferCount = 1;
}
}   // namespace ns_init_BSDelayEffect_XAPO_RegPropC

// @f4 0x142aec3f0
namespace ns_init_BSOverdrive_XAPOCache {
// Dynamic initializer: constructs a global object in place, then schedules its destructor at exit.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t BSOverdrive_XAPOCache[];

void BSCXAPOCache_BSOverdrive_XAPO_16_ctor(void* object);   // the object's constructor
void atexit_BSOverdrive_XAPOCache();               // its exit-time destructor
int atexit_atonexit(void (*function)());   // atexit

int init_BSOverdrive_XAPOCache()
{
    BSCXAPOCache_BSOverdrive_XAPO_16_ctor(BSOverdrive_XAPOCache);
    return atexit_atonexit(atexit_BSOverdrive_XAPOCache);
}
}   // namespace ns_init_BSOverdrive_XAPOCache

// @f4 0x142aec410
namespace ns_init_BSOverdrive_XAPOCreator {
// `anonymous namespace'::`dynamic initializer for 'BSOverdrive_XAPOCreator''  // src: PDB 1.10.155

extern unsigned char BSCXAPOFactory_at_8[];       // BSCXAPOFactory scatter table
extern unsigned __int64 BSCXAPOFactory_pTable;      // BSCXAPOFactory table entries

void BSAudioEffects_BSOverdriveParams_GetNameS();                                       // GetNameS
unsigned int BSAudioEffects_BSOverdriveParams_GetKeyS();                               // GetKeyS
void* GetBSOverdrive_XAPOInstance_void();                                      // GetBSOverdrive_XAPOInstance
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned* crc, unsigned key, unsigned seed); // GenerateCRC
void BSTScatterTableBase_Rehash_BSXAudio2AudioEffect(void* table);                            // Rehash

typedef void* (*XapoFactory)();
bool BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(void* table, unsigned __int64 entries, unsigned crc,
                   unsigned* key, XapoFactory* value, XapoFactory* previous); // SetAt

bool init_BSOverdrive_XAPOCreator()
{
    unsigned int aKey;
    unsigned int aiCRC;
    XapoFactory previousValueHandler;
    XapoFactory value;

    BSAudioEffects_BSOverdriveParams_GetNameS();
    value = GetBSOverdrive_XAPOInstance_void;
    unsigned int keyS = BSAudioEffects_BSOverdriveParams_GetKeyS();
    previousValueHandler = nullptr;
    aKey = keyS;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&aiCRC, keyS, 0);
    unsigned int crc = aiCRC;

    bool result = BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(BSCXAPOFactory_at_8, BSCXAPOFactory_pTable, crc, &aKey, &value, &previousValueHandler);
    while (!result)
    {
        BSTScatterTableBase_Rehash_BSXAudio2AudioEffect(BSCXAPOFactory_at_8);
        result = BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(BSCXAPOFactory_at_8, BSCXAPOFactory_pTable, crc, &aKey, &value, &previousValueHandler);
    }
    return result;
}
}   // namespace ns_init_BSOverdrive_XAPOCreator

// @f4 0x142aec4d0
namespace ns_init_BSOverdrive_XAPO_RegPropC {
extern char BSOverdrive_XAPO_RegPropC_FriendlyName_12[0x1e8];
extern __declspec(align(16)) char BSOverdrive_XAPO_RegPropC_CopyrightInfo_0[0x5e];
extern const __declspec(align(16)) char string_1901[0x5e];
extern char BSOverdrive_XAPO_RegPropC_CopyrightInfo_47[0x1a2];
extern uint64_t BSOverdrive_XAPO_RegPropC_MajorVersion;
extern uint32_t BSOverdrive_XAPO_RegPropC_Flags;
extern uint32_t BSOverdrive_XAPO_RegPropC_MinInputBufferCount;
extern uint32_t BSOverdrive_XAPO_RegPropC_MaxInputBufferCount;
extern uint32_t BSOverdrive_XAPO_RegPropC_MinOutputBufferCount;
extern uint32_t BSOverdrive_XAPO_RegPropC_MaxOutputBufferCount;

void init_BSOverdrive_XAPO_RegPropC()
{
    memset(BSOverdrive_XAPO_RegPropC_FriendlyName_12, 0, sizeof(BSOverdrive_XAPO_RegPropC_FriendlyName_12));
    memcpy(BSOverdrive_XAPO_RegPropC_CopyrightInfo_0, string_1901, sizeof(BSOverdrive_XAPO_RegPropC_CopyrightInfo_0));
    memset(BSOverdrive_XAPO_RegPropC_CopyrightInfo_47, 0, sizeof(BSOverdrive_XAPO_RegPropC_CopyrightInfo_47));
    BSOverdrive_XAPO_RegPropC_MajorVersion = 1;
    BSOverdrive_XAPO_RegPropC_Flags = 0x3f;
    BSOverdrive_XAPO_RegPropC_MinInputBufferCount = 1;
    BSOverdrive_XAPO_RegPropC_MaxInputBufferCount = 1;
    BSOverdrive_XAPO_RegPropC_MinOutputBufferCount = 1;
    BSOverdrive_XAPO_RegPropC_MaxOutputBufferCount = 1;
}
}   // namespace ns_init_BSOverdrive_XAPO_RegPropC

// @f4 0x142aec5b0
namespace ns_init_BSStateVariableFilter_XAPOCache {
struct GlobalObject;
extern GlobalObject BSStateVariableFilter_XAPOCache;
void BSCXAPOCache_BSStateVariableFilter_XAPO_16_ctor(GlobalObject* object);
void atexit_BSStateVariableFilter_XAPOCache();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSStateVariableFilter_XAPOCache()
{
    BSCXAPOCache_BSStateVariableFilter_XAPO_16_ctor(&BSStateVariableFilter_XAPOCache);
    return atexit_atonexit(atexit_BSStateVariableFilter_XAPOCache);
}
}   // namespace ns_init_BSStateVariableFilter_XAPOCache

// @f4 0x142aec5d0
namespace ns_init_BSStateVariableFilter_XAPOCreator {
struct Map { char data[0x20]; void* entries; };
extern Map BSCXAPOFactory_at_8;
void GetBSStateVariableFilter_XAPOInstance();
void BSAudioEffects_BSStateVariableFilterParams_GetNameS();
unsigned int BSAudioEffects_BSStateVariableFilterParams_GetKeyS();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* out, unsigned int key, int seed);
bool BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(Map*, void*, unsigned int, unsigned int*, void (**)(), void**);
void BSTScatterTableBase_Rehash_BSXAudio2AudioEffect(Map*);
void init_BSStateVariableFilter_XAPOCreator() {
    BSAudioEffects_BSStateVariableFilterParams_GetNameS();
    void (*fn)() = GetBSStateVariableFilter_XAPOInstance;
    unsigned int key = BSAudioEffects_BSStateVariableFilterParams_GetKeyS();
    void* extra = 0;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hashOut, key, 0);
    unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_BSXAudio2AudioEffect(&BSCXAPOFactory_at_8, BSCXAPOFactory_at_8.entries, hash, &key, &fn, &extra)) {
        BSTScatterTableBase_Rehash_BSXAudio2AudioEffect(&BSCXAPOFactory_at_8);
    }
}
}   // namespace ns_init_BSStateVariableFilter_XAPOCreator

// @f4 0x142aec690
namespace ns_init_BSStateVariableFilter_XAPO_RegPropC {
// XAPO registration properties of the state variable filter effect: class id,
// friendly name, copyright text, then the version and buffer-count limits.
struct CopyrightText  // src: PDB 1.10.155
{
    wchar_t text[47];
};

struct __declspec(align(16)) XAPO_REGISTRATION_PROPERTIES  // src: PDB 1.10.155
{
    unsigned char clsid[16];
    wchar_t FriendlyName[256];
    wchar_t CopyrightInfo[256];
    unsigned int MajorVersion;
    unsigned int MinorVersion;
    unsigned int Flags;
    unsigned int MinInputBufferCount;
    unsigned int MaxInputBufferCount;
    unsigned int MinOutputBufferCount;
    unsigned int MaxOutputBufferCount;
};

extern XAPO_REGISTRATION_PROPERTIES BSStateVariableFilter_XAPO_RegPropC;
extern const __declspec(align(16)) CopyrightText string_1901;

// Dynamic initializer of the state variable filter's registration properties:
// blanks the tail of the friendly name above the first 22 characters, writes
// the copyright notice and its blank tail, then the version and limits.
void init_BSStateVariableFilter_XAPO_RegPropC()  // src: PDB 1.10.155
{
    memset(&BSStateVariableFilter_XAPO_RegPropC.FriendlyName[22], 0, 0x1D4);
    *(CopyrightText*)BSStateVariableFilter_XAPO_RegPropC.CopyrightInfo = string_1901;
    memset(&BSStateVariableFilter_XAPO_RegPropC.CopyrightInfo[47], 0, 0x1A2);
    BSStateVariableFilter_XAPO_RegPropC.MajorVersion = 1;
    BSStateVariableFilter_XAPO_RegPropC.MinorVersion = 0;
    BSStateVariableFilter_XAPO_RegPropC.Flags = 63;
    BSStateVariableFilter_XAPO_RegPropC.MinInputBufferCount = 1;
    BSStateVariableFilter_XAPO_RegPropC.MaxInputBufferCount = 1;
    BSStateVariableFilter_XAPO_RegPropC.MinOutputBufferCount = 1;
    BSStateVariableFilter_XAPO_RegPropC.MaxOutputBufferCount = 1;
}
}   // namespace ns_init_BSStateVariableFilter_XAPO_RegPropC
