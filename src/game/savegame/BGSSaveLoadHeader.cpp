// Functions of game/savegame/BGSSaveLoadHeader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <new>

// @f4 0x140ce8ca0
namespace ns_BGSSaveLoadHeader_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadHeader_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_3917b636_operator_call

// @f4 0x140ce8cf0
namespace ns_BGSSaveLoadHeader_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadHeader_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_4b841932_operator_call

// @f4 0x140ce9160
namespace ns_BGSSaveLoadHeader_LoadHeaderData {
// Loads a settings record from a save stream: checks the stream header string, then
// reads the version and, from version 11 on, the record's fields into the target.

extern __declspec(thread) int32_t etMemContextS;   // current allocation context of this thread
extern const char* pSaveGameHeaderString;                   // expected header string

struct StoredPair {
    int32_t first;
    int32_t second;
};
extern StoredPair BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO;                    // default pair values

struct AllocationContextScope {
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct SaveLoader;
struct RecordReader;
struct LoadedRecord;

void BGSSaveLoadFile_SeekSet(SaveLoader* loader, int32_t flags);
void BGSSaveLoadFile_Read(SaveLoader* loader, char* buffer, size_t length);
int32_t BGSSaveLoadFile_GetFilePosition(SaveLoader* loader);
void BGSLoadGameBuffer_ctor(RecordReader* reader);
void BGSLoadGameBuffer_dtor(RecordReader* reader);
void BGSLoadGameBuffer_Load(RecordReader* reader, SaveLoader* loader);
void BGSLoadGameBuffer_LoadDataEndian(RecordReader* reader, void* destination, uint32_t size, uint32_t count);
const char* BGSLoadGameBuffer_LoadStringA_char(RecordReader* reader, char* buffer);
void* TESForm_GetFormByEditorID_char(const char* editorID);
char* operator_new_array(size_t size);
void BGSSaveLoadFileEntry_SetPlayerName(LoadedRecord* record, const char* text);
void BGSSaveLoadFileEntry_SetLocation(LoadedRecord* record, const char* text);
void BGSSaveLoadFileEntry_SetPlayTime(LoadedRecord* record, const char* text);
void BGSSaveLoadFileEntry_SetRaceName(LoadedRecord* record, char* name);
void BGSSaveLoadFileEntry_SetSaveTime(LoadedRecord* record, int32_t first, int32_t second);

struct RecordReader {
    void* stream;
    uint64_t position;
    uint64_t size;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;

    template <class T> void Read(T& value) { BGSLoadGameBuffer_LoadDataEndian(this, &value, sizeof(T), sizeof(T)); }
};

struct NamedObject {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetName();
};

struct NamedForm {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NamedObject name;   // 0x20
};

struct Point2 {
    float x;
    float y;
    Point2() : x(0.0f), y(0.0f) {}
};

struct LoadedRecord {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int32_t version;    // 0x30
    int32_t unk34;
    int32_t unk38;
    Point2 offset;      // 0x3c
    int32_t unk44;
    int32_t unk48;
    int32_t unk4C;
    int32_t unk50;
    int32_t unk54;
    int32_t unk58;
    int32_t unk5C;
    int32_t unk60;
    uint8_t unk64;
    bool invalid;       // 0x65
};

void BGSSaveLoadHeader_LoadHeaderData(SaveLoader* loader, LoadedRecord* record)
{
    AllocationContextScope scope;
    scope.Enter(0x58);
    BGSSaveLoadFile_SeekSet(loader, 0);
    char header[260] = "";
    BGSSaveLoadFile_Read(loader, header, static_cast<uint32_t>(strlen(pSaveGameHeaderString)));
    if (strcmp(header, pSaveGameHeaderString) != 0) {
        record->invalid = true;
    } else {
        RecordReader reader;
        BGSLoadGameBuffer_ctor(&reader);
        BGSLoadGameBuffer_Load(&reader, loader);
        int32_t version;
        reader.Read(version);
        record->version = version;
        if (version >= 11) {
            int32_t unk34 = 0;
            reader.Read(unk34);
            record->unk34 = unk34;
            BGSSaveLoadFileEntry_SetPlayerName(record, BGSLoadGameBuffer_LoadStringA_char(&reader, 0));
            int32_t unk38 = 0;
            reader.Read(unk38);
            record->unk38 = unk38;
            BGSSaveLoadFileEntry_SetLocation(record, BGSLoadGameBuffer_LoadStringA_char(&reader, 0));
            BGSSaveLoadFileEntry_SetPlayTime(record, BGSLoadGameBuffer_LoadStringA_char(&reader, 0));
            NamedForm* form = static_cast<NamedForm*>(TESForm_GetFormByEditorID_char(BGSLoadGameBuffer_LoadStringA_char(&reader, header)));
            if (form) {
                const char* name = form->name.GetName();
                size_t length = strlen(name);
                char* copy = operator_new_array(length + 1);
                strcpy_s(copy, length + 1, name);
                BGSSaveLoadFileEntry_SetRaceName(record, copy);
            }
            int16_t unused = 0;
            reader.Read(unused);
            float offsetX = 0.0f;
            float offsetY = 0.0f;
            reader.Read(offsetX);
            reader.Read(offsetY);
            record->offset.x = offsetX;
            record->offset.y = offsetY;
            int32_t first;
            reader.Read(first);
            int32_t second;
            reader.Read(second);
            BGSSaveLoadFileEntry_SetSaveTime(record, first, second);
            StoredPair pair;
            pair.first = BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO.first;
            pair.second = BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO.second;
            reader.Read(pair.first);
            reader.Read(pair.second);
            record->unk44 = pair.first;
            record->unk48 = pair.second;
            record->unk4C = BGSSaveLoadFile_GetFilePosition(loader);
        }
        BGSLoadGameBuffer_dtor(&reader);
    }
    scope.Leave();
}
}   // namespace ns_BGSSaveLoadHeader_LoadHeaderData

// @f4 0x140ce94c0
namespace ns_BGSSaveLoadHeader_LoadScreenshot {
struct HeapManager;
struct ScrapHeap;
struct ImageReader;
struct RendererTextures;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern RendererTextures BSGraphics_gRenderer;
extern const char* sSaveGameFaceScreenshotName_uValue_str;
extern const char* sSaveGameScreenshotName_uValue_str;

// An interned engine string (one pointer).
struct FixedString {
    const char* data;
};

// A reference-counted texture object.
struct Texture {
    virtual ~Texture();
    virtual void DeleteThis();

    long refCount;          // 08
    uint32_t unk0c;         // 0c
    void* unk10;            // 10
    void* unk18;            // 18
    void* unk20;            // 20
    void* unk28;            // 28
    void* unk30;            // 30
    void* rendererTexture;  // 38
};

// A smart pointer to a texture.
struct TexturePointer {
    Texture* object;

    TexturePointer& operator=(Texture* texture)
    {
        Texture* old = object;
        if (old != texture) {
            _InterlockedIncrement(&texture->refCount);
            object = texture;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, uint32_t size, uint32_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* memory);
void BGSSaveLoadFile_SeekSet(ImageReader* reader, uint32_t level);
void BGSSaveLoadFile_Read(ImageReader* reader, void* buffer, uint32_t size);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_dtor(FixedString* string);
Texture* NiTexture_CreateEmpty(const FixedString* name, uint32_t flags, uint32_t extra);
void* BSGraphics_Renderer_CreateTextureFromBuffer(RendererTextures* textures, uint32_t width, uint32_t height, const void* pixels, bool a, bool b, uint32_t format, uint32_t usage, bool c);

// Reads one level of an image into scrap memory and wraps it in a new renderer texture.
void BGSSaveLoadHeader_LoadScreenshot(TexturePointer* out, ImageReader* reader, uint32_t level, uint32_t width, uint32_t height, int alternate, uint32_t format)
{
    BGSSaveLoadFile_SeekSet(reader, level);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    uint32_t size = width * height * 4;
    void* pixels = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    BGSSaveLoadFile_Read(reader, pixels, size);
    Texture* texture;
    {
        // The texture's name string only lives for the create call.
        FixedString name;
        texture = NiTexture_CreateEmpty(BSFixedString_ctor_char(&name, alternate == 0 ? sSaveGameScreenshotName_uValue_str : sSaveGameFaceScreenshotName_uValue_str), 0, 0);
        BSFixedString_dtor(&name);
    }
    texture->rendererTexture = BSGraphics_Renderer_CreateTextureFromBuffer(&BSGraphics_gRenderer, width, height, pixels, false, false, format, 0x1c, false);
    *out = texture;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), pixels);
}
}   // namespace ns_BGSSaveLoadHeader_LoadScreenshot

// @f4 0x140ce9630
namespace ns_BGSSaveLoadHeader_GetFileCreationDate {
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(void* lpSystemTime);
extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const void* lpSystemTime, void* lpFileTime);
extern "C" __declspec(dllimport) int __stdcall LocalFileTimeToFileTime(const void* lpLocalFileTime, void* lpFileTime);

extern "C" int BGSSaveLoadHeader_GetFileCreationDate(void* out)
{
    uint8_t systemTime[16];
    uint8_t fileTime[8];
    GetLocalTime(systemTime);
    SystemTimeToFileTime(systemTime, fileTime);
    return LocalFileTimeToFileTime(fileTime, out);
}
}   // namespace ns_BGSSaveLoadHeader_GetFileCreationDate

// @f4 0x140ce96c0
namespace ns_BGSSaveLoadHeader_lambda_3c80042a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadHeader_lambda_3c80042a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_3c80042a_operator_call

// @f4 0x140ce9740
namespace ns_BGSSaveLoadHeader_lambda_656f2fe7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadHeader_lambda_656f2fe7_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_656f2fe7_operator_call

// @f4 0x140ce97d0
namespace ns_BGSSaveLoadHeader_lambda_c8fe3bdd_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadHeader_lambda_c8fe3bdd_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_c8fe3bdd_operator_call

// @f4 0x140ce97f0
namespace ns_BGSSaveLoadHeader_lambda_c8fe3bdd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadHeader_lambda_c8fe3bdd_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_c8fe3bdd_helper_func_cdecl

// @f4 0x140ce9840
namespace ns_BGSSaveLoadHeader_lambda_bd60cc0f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadHeader_lambda_bd60cc0f_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_bd60cc0f_operator_call

// @f4 0x140ce9890
namespace ns_BGSSaveLoadHeader_lambda_bd60cc0f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadHeader_lambda_bd60cc0f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_bd60cc0f_helper_func_cdecl

// @f4 0x140ce9980
namespace ns_BGSSaveLoadFileEntry_SetLocation {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BGSSaveLoadFileEntry_SetLocation_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void BGSSaveLoadFileEntry_SetLocation(BGSSaveLoadFileEntry_SetLocation_Struct* self, void* param_rdx)
{
    void* old = self->unk18;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
    self->unk18 = param_rdx;
}
}   // namespace ns_BGSSaveLoadFileEntry_SetLocation

// @f4 0x140ce99e0
namespace ns_BGSSaveLoadFileEntry_SetPlayTime {
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_SetPlayTime(char* arg0, char* arg1)
{
    uint32_t value1 = MemoryManager_Instance_uiinitFence;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value1 != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
    *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
}
}   // namespace ns_BGSSaveLoadFileEntry_SetPlayTime

// @f4 0x140ce9a60
namespace ns_BGSSaveLoadFileEntry_SetPlayerName {
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_SetPlayerName(char* arg0, char* arg1)
{
    uint32_t value1 = MemoryManager_Instance_uiinitFence;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
}
}   // namespace ns_BGSSaveLoadFileEntry_SetPlayerName

// @f4 0x140ce9ac0
namespace ns_BGSSaveLoadFileEntry_SetRaceName {
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_SetRaceName(char* arg0, char* arg1)
{
    uint32_t value1 = MemoryManager_Instance_uiinitFence;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
    *reinterpret_cast<char**>((arg0 + 0x28)) = arg1;
}
}   // namespace ns_BGSSaveLoadFileEntry_SetRaceName

// @f4 0x142a9c9e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader

// @f4 0x142a9ca10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadHeader {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadHeader()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadHeader

// @f4 0x142a9ca20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader

// @f4 0x142a9ca30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader

// @f4 0x142a9ca40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader

// @f4 0x142a9ca50
namespace ns_init_DEG_15_BGSSaveLoadHeader {
extern float DEG_1_BGSSaveLoadHeader;
extern float real_41700000;
extern float DEG_15_BGSSaveLoadHeader;

void init_DEG_15_BGSSaveLoadHeader()
{
	DEG_15_BGSSaveLoadHeader = real_41700000 * DEG_1_BGSSaveLoadHeader;
}
}   // namespace ns_init_DEG_15_BGSSaveLoadHeader

// @f4 0x142a9ca70
namespace ns_init_DEG_1_BGSSaveLoadHeader {
extern float DEG_TO_RAD_BGSSaveLoadHeader;
extern float DEG_1_BGSSaveLoadHeader;

void init_DEG_1_BGSSaveLoadHeader()
{
    DEG_1_BGSSaveLoadHeader = DEG_TO_RAD_BGSSaveLoadHeader;
}
}   // namespace ns_init_DEG_1_BGSSaveLoadHeader

// @f4 0x142a9ca90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadHeader {
extern unsigned char EmptyIdentifierSC_BGSSaveLoadHeader[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadHeader()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSaveLoadHeader, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadHeader

// @f4 0x142a9caa0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadHeader {
extern float fHk2BSScaleSC_BGSSaveLoadHeader;
extern float fBS2HkScaleSC_BGSSaveLoadHeader;

float init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadHeader()
{
    fBS2HkScaleSC_BGSSaveLoadHeader = 1.0f / fHk2BSScaleSC_BGSSaveLoadHeader;
    return 1.0f / fHk2BSScaleSC_BGSSaveLoadHeader;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadHeader

// @f4 0x142a9cac0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadHeader {
extern float DEG_15_BGSSaveLoadHeader;
extern float fMaxAngleToConsiderForwardC_BGSSaveLoadHeader;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadHeader()
{
    fMaxAngleToConsiderForwardC_BGSSaveLoadHeader = DEG_15_BGSSaveLoadHeader;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadHeader

// @f4 0x142a9cae0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadHeader {
extern float DEG_1_BGSSaveLoadHeader;
extern float fSmallAngleS_BGSSaveLoadHeader;

void init_Movement_Constants_fSmallAngleS_BGSSaveLoadHeader()
{
    fSmallAngleS_BGSSaveLoadHeader = DEG_1_BGSSaveLoadHeader;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadHeader

// @f4 0x142a9cb00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadHeader {
extern float DEG_1_BGSSaveLoadHeader;
extern float fSmallAngleSpeedS_BGSSaveLoadHeader;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadHeader()
{
    fSmallAngleSpeedS_BGSSaveLoadHeader = DEG_1_BGSSaveLoadHeader;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadHeader

// @f4 0x142a9cbe0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadHeader {
extern float fBS2HkScaleSC_BGSSaveLoadHeader;
extern float vBS2HkScaleSC_BGSSaveLoadHeader;
extern float vBS2HkScaleSC_m128_f32_1_BGSSaveLoadHeader;
extern float vBS2HkScaleSC_m128_f32_2_BGSSaveLoadHeader;

void init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadHeader()
{
	vBS2HkScaleSC_BGSSaveLoadHeader = fBS2HkScaleSC_BGSSaveLoadHeader;
	vBS2HkScaleSC_m128_f32_1_BGSSaveLoadHeader = fBS2HkScaleSC_BGSSaveLoadHeader;
	vBS2HkScaleSC_m128_f32_2_BGSSaveLoadHeader = fBS2HkScaleSC_BGSSaveLoadHeader;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadHeader

// @f4 0x142a9cc10
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadHeader {
extern float fHk2BSScaleSC_BGSSaveLoadHeader;
extern float vHk2BSScaleSC_BGSSaveLoadHeader;
extern float vHk2BSScaleSC_m128_f32_1_BGSSaveLoadHeader;
extern float vHk2BSScaleSC_m128_f32_2_BGSSaveLoadHeader;

void init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadHeader()
{
	vHk2BSScaleSC_BGSSaveLoadHeader = fHk2BSScaleSC_BGSSaveLoadHeader;
	vHk2BSScaleSC_m128_f32_1_BGSSaveLoadHeader = fHk2BSScaleSC_BGSSaveLoadHeader;
	vHk2BSScaleSC_m128_f32_2_BGSSaveLoadHeader = fHk2BSScaleSC_BGSSaveLoadHeader;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadHeader

// @f4 0x142bd81d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader

// @f4 0x142bd8230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader

// @f4 0x142bd8240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader

// @f4 0x142bd8250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader
