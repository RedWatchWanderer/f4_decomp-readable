// Functions of game/savegame/BGSSaveLoadHeader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <new>
#include "shared/FixedString.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "enums/BSGraphics.h"
#include "enums/UI_SCREENSHOT_TYPE.h"
#include "types/BGSSaveLoadFileEntry.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140ce8ca0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadHeader_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadHeader_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_3917b636_operator_call

// @f4 0x140ce8cf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadHeader_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadHeader_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_4b841932_operator_call

// @f4 0x140ce9160  game/savegame/BGSSaveLoadHeader.cpp:246
namespace ns_BGSSaveLoadHeader_LoadHeaderData {
// Loads a settings record from a save stream: checks the stream header string, then
// reads the version and, from version 11 on, the record's fields into the target.

extern __declspec(thread) int32_t etMemContextS;   // current allocation context of this thread
extern const char* pSaveGameHeaderString;                   // expected header string

struct BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int {
    int32_t x;
    int32_t y;
};
extern BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO;                    // default pair values

struct AllocationContextScope {
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct BGSSaveLoadFile;
struct RecordReader;
struct BGSSaveLoadFileEntry;

void BGSSaveLoadFile_SeekSet(BGSSaveLoadFile* loader, int32_t flags);
void BGSSaveLoadFile_Read(BGSSaveLoadFile* loader, char* buffer, size_t length);
int32_t BGSSaveLoadFile_GetFilePosition(BGSSaveLoadFile* loader);
void BGSLoadGameBuffer_ctor(RecordReader* reader);
void BGSLoadGameBuffer_dtor(RecordReader* reader);
void BGSLoadGameBuffer_Load(RecordReader* reader, BGSSaveLoadFile* loader);
void BGSLoadGameBuffer_LoadDataEndian(RecordReader* reader, void* destination, uint32_t size, uint32_t count);
const char* BGSLoadGameBuffer_LoadStringA_char(RecordReader* reader, char* buffer);
void* TESForm_GetFormByEditorID_char(const char* editorID);
char* operator_new_array(size_t size);
void BGSSaveLoadFileEntry_SetPlayerName(BGSSaveLoadFileEntry* record, const char* text);
void BGSSaveLoadFileEntry_SetLocation(BGSSaveLoadFileEntry* record, const char* text);
void BGSSaveLoadFileEntry_SetPlayTime(BGSSaveLoadFileEntry* record, const char* text);
void BGSSaveLoadFileEntry_SetRaceName(BGSSaveLoadFileEntry* record, char* name);
void BGSSaveLoadFileEntry_SetSaveTime(BGSSaveLoadFileEntry* record, int32_t first, int32_t second);

struct RecordReader {
    void* stream;
    uint64_t Buffer_pBuffer;
    uint64_t Buffer_pScrapHeap;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;

    template <class T> void Read(T& value) { BGSLoadGameBuffer_LoadDataEndian(this, &value, sizeof(T), sizeof(T)); }
};

struct TESFullName {
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void GetFullNameLength();
    virtual const char* GetName();
};

struct NamedForm {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESFullName name;   // 0x20
};

struct Point2 {
    float fLevelProgress;
    float fLevelThreshold;
    Point2() : fLevelProgress(0.0f), fLevelThreshold(0.0f) {}
};

struct BGSSaveLoadFileEntry {
    void* pFileName;
    uint64_t pPlayerName;
    uint64_t pPlayerTitle;
    uint64_t pLocation;
    uint64_t pPlayTime;
    uint64_t pRaceName;
    int32_t iVersion;    // 0x30
    int32_t uiSaveGameNumber;
    int32_t iPlayerLevel;
    Point2 offset;      // 0x3c
    int32_t iScreenshotWidth;
    int32_t iScreenshotHeight;
    int32_t iScreenshotOffset;
    int32_t FileTime_dwLowDateTime;
    int32_t FileTime_dwHighDateTime;
    int32_t SaveTime_dwLowDateTime;
    int32_t SaveTime_dwHighDateTime;
    int32_t iDeviceID;
    uint8_t bLoaded;
    bool bCorrupt;       // 0x65
};

void BGSSaveLoadHeader_LoadHeaderData(BGSSaveLoadFile* apFile, BGSSaveLoadFileEntry& arFileEntry)
{
    AllocationContextScope scope;
    scope.Enter(0x58);
    BGSSaveLoadFile_SeekSet(apFile, 0);
    char ptempString[260] = "";
    BGSSaveLoadFile_Read(apFile, ptempString, static_cast<uint32_t>(strlen(pSaveGameHeaderString)));
    if (strcmp(ptempString, pSaveGameHeaderString) != 0) {
        arFileEntry.bCorrupt = true;
    } else {
        RecordReader loadBuffer;
        BGSLoadGameBuffer_ctor(&loadBuffer);
        BGSLoadGameBuffer_Load(&loadBuffer, apFile);
        int32_t iversion;
        loadBuffer.Read(iversion);
        arFileEntry.iVersion = iversion;
        if (iversion >= 11) {
            unsigned int isaveGameNumber = 0;
            loadBuffer.Read(isaveGameNumber);
            arFileEntry.uiSaveGameNumber = isaveGameNumber;
            BGSSaveLoadFileEntry_SetPlayerName(&arFileEntry, BGSLoadGameBuffer_LoadStringA_char(&loadBuffer, 0));
            unsigned int iplayerLevel = 0;
            loadBuffer.Read(iplayerLevel);
            arFileEntry.iPlayerLevel = iplayerLevel;
            BGSSaveLoadFileEntry_SetLocation(&arFileEntry, BGSLoadGameBuffer_LoadStringA_char(&loadBuffer, 0));
            BGSSaveLoadFileEntry_SetPlayTime(&arFileEntry, BGSLoadGameBuffer_LoadStringA_char(&loadBuffer, 0));
            NamedForm* form = static_cast<NamedForm*>(TESForm_GetFormByEditorID_char(BGSLoadGameBuffer_LoadStringA_char(&loadBuffer, ptempString)));
            if (form) {
                const char* name = form->name.GetName();
                size_t uiraceNameLen = strlen(name);
                char* copy = operator_new_array(uiraceNameLen + 1);
                strcpy_s(copy, uiraceNameLen + 1, name);
                BGSSaveLoadFileEntry_SetRaceName(&arFileEntry, copy);
            }
            int16_t isex = 0;
            loadBuffer.Read(isex);
            float fprogress = 0.0f;
            float fthreshold = 0.0f;
            loadBuffer.Read(fprogress);
            loadBuffer.Read(fthreshold);
            arFileEntry.offset.fLevelProgress = fprogress;
            arFileEntry.offset.fLevelThreshold = fthreshold;
            unsigned int uilowTime;
            loadBuffer.Read(uilowTime);
            unsigned int uihighTime;
            loadBuffer.Read(uihighTime);
            BGSSaveLoadFileEntry_SetSaveTime(&arFileEntry, uilowTime, uihighTime);
            BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int screenShotDims;
            screenShotDims.x = BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO.x;
            screenShotDims.y = BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO.y;
            loadBuffer.Read(screenShotDims.x);
            loadBuffer.Read(screenShotDims.y);
            arFileEntry.iScreenshotWidth = screenShotDims.x;
            arFileEntry.iScreenshotHeight = screenShotDims.y;
            arFileEntry.iScreenshotOffset = BGSSaveLoadFile_GetFilePosition(apFile);
        }
        BGSLoadGameBuffer_dtor(&loadBuffer);
    }
    scope.Leave();
}
}   // namespace ns_BGSSaveLoadHeader_LoadHeaderData

// @f4 0x140ce94c0  game/savegame/BGSSaveLoadHeader.cpp:332
namespace ns_BGSSaveLoadHeader_LoadScreenshot {
struct HeapManager;
struct ScrapHeap;
struct BGSSaveLoadFile;
struct RendererTextures;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern RendererTextures BSGraphics_gRenderer;
extern const char* sSaveGameFaceScreenshotName_uValue_str;
extern const char* sSaveGameScreenshotName_uValue_str;

// A reference-counted texture object.
struct NiTexture {
    virtual ~NiTexture();
    virtual void DeleteThis();

    long m_uiRefCount;          // 08
    uint32_t unk0c;         // 0c
    void* m_kName;            // 10
    void* unk18;            // 18
    NiTexture* m_pkPrev;            // 20
    NiTexture* m_pkNext;            // 28
    void* spStream;            // 30
    void* pRendererTexture;  // 38
};

// A smart pointer to a texture.
struct NiPointer_NiTexture {
    NiTexture* m_pObject;

    NiPointer_NiTexture& operator=(NiTexture* texture)
    {
        NiTexture* old = m_pObject;
        if (old != texture) {
            _InterlockedIncrement(&texture->m_uiRefCount);
            m_pObject = texture;
            if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, uint32_t size, uint32_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* memory);
void BGSSaveLoadFile_SeekSet(BGSSaveLoadFile* reader, uint32_t level);
void BGSSaveLoadFile_Read(BGSSaveLoadFile* reader, void* buffer, uint32_t size);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_dtor(FixedString* string);
NiTexture* NiTexture_CreateEmpty(const FixedString* name, uint32_t flags, uint32_t extra);
void* BSGraphics_Renderer_CreateTextureFromBuffer(RendererTextures* textures, uint32_t width, uint32_t height, const void* pixels, bool a, bool b, uint32_t format, uint32_t usage, bool c);

// Reads one level of an image into scrap memory and wraps it in a new renderer texture.
void BGSSaveLoadHeader_LoadScreenshot(NiPointer_NiTexture* out, BGSSaveLoadFile* apFile, uint32_t aiOffset, uint32_t aiWidth, uint32_t aiHeight, int type, uint32_t aeUsage)
{
    BGSSaveLoadFile_SeekSet(apFile, aiOffset);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    uint32_t size = aiWidth * aiHeight * 4;
    void* pixels = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    BGSSaveLoadFile_Read(apFile, pixels, size);
    NiTexture* psrctex;
    {
        // The texture's name string only lives for the create call.
        FixedString name;
        psrctex = NiTexture_CreateEmpty(BSFixedString_ctor_char(&name, type == UIST_SCENE ? sSaveGameScreenshotName_uValue_str : sSaveGameFaceScreenshotName_uValue_str), 0, 0);
        BSFixedString_dtor(&name);
    }
    psrctex->pRendererTexture = BSGraphics_Renderer_CreateTextureFromBuffer(&BSGraphics_gRenderer, aiWidth, aiHeight, pixels, false, false, aeUsage, BSGraphics::FORMAT_R8G8B8A8_UNORM, false);
    *out = psrctex;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), pixels);
}
}   // namespace ns_BGSSaveLoadHeader_LoadScreenshot

// @f4 0x140ce9630  game/savegame/BGSSaveLoadHeader.cpp:149
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(void* lpSystemTime);
extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const void* lpSystemTime, void* lpFileTime);
extern "C" __declspec(dllimport) int __stdcall LocalFileTimeToFileTime(const void* lpLocalFileTime, void* lpFileTime);

extern "C" int BGSSaveLoadHeader_GetFileCreationDate(void* aFileTime)
{
    uint8_t localSysTime[16];
    uint8_t localFileTime[8];
    GetLocalTime(localSysTime);
    SystemTimeToFileTime(localSysTime, localFileTime);
    return LocalFileTimeToFileTime(localFileTime, aFileTime);
}

// @f4 0x140ce96c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadHeader_lambda_3c80042a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadHeader_lambda_3c80042a_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_3c80042a_operator_call

// @f4 0x140ce9740  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadHeader_lambda_656f2fe7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadHeader_lambda_656f2fe7_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_656f2fe7_operator_call

// @f4 0x140ce97d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadHeader_lambda_c8fe3bdd_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadHeader_lambda_c8fe3bdd_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_c8fe3bdd_operator_call

// @f4 0x140ce97f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadHeader_lambda_c8fe3bdd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadHeader_lambda_c8fe3bdd_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_c8fe3bdd_helper_func_cdecl

// @f4 0x140ce9840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadHeader_lambda_bd60cc0f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadHeader_lambda_bd60cc0f_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_bd60cc0f_operator_call

// @f4 0x140ce9890  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadHeader_lambda_bd60cc0f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadHeader_lambda_bd60cc0f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadHeader_lambda_bd60cc0f_helper_func_cdecl

// @f4 0x140ce9980  game/savegame/BGSSaveLoadFile.h:102
namespace ns_BGSSaveLoadFileEntry_SetLocation {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BGSSaveLoadFileEntry
{
    uint64_t pFileName;
    uint64_t pPlayerName;
    uint64_t pPlayerTitle;
    void* pLocation;
};

extern "C" void BGSSaveLoadFileEntry_SetLocation(BGSSaveLoadFileEntry* self, void* apString)
{
    void* old = self->pLocation;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
    self->pLocation = apString;
}
}   // namespace ns_BGSSaveLoadFileEntry_SetLocation

// @f4 0x140ce99e0  game/savegame/BGSSaveLoadFile.h:103
namespace ns_BGSSaveLoadFileEntry_SetPlayTime {
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void BGSSaveLoadFileEntry_SetPlayTime(BGSSaveLoadFileEntry* self, char* apString)
{
    uint32_t value1 = MemoryManager_Instance_uiinitFence;
    char* value2 = self->pPlayTime;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
    self->pPlayTime = reinterpret_cast<char*>(apString);
}
}   // namespace ns_BGSSaveLoadFileEntry_SetPlayTime

// @f4 0x140ce9a60  game/savegame/BGSSaveLoadFile.h:98
namespace ns_BGSSaveLoadFileEntry_SetPlayerName {
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void BGSSaveLoadFileEntry_SetPlayerName(BGSSaveLoadFileEntry* self, char* apString)
{
    uint32_t value1 = MemoryManager_Instance_uiinitFence;
    char* value2 = self->pPlayerName;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
    self->pPlayerName = reinterpret_cast<char*>(apString);
}
}   // namespace ns_BGSSaveLoadFileEntry_SetPlayerName

// @f4 0x140ce9ac0  game/savegame/BGSSaveLoadFile.h:104
namespace ns_BGSSaveLoadFileEntry_SetRaceName {
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void BGSSaveLoadFileEntry_SetRaceName(BGSSaveLoadFileEntry* self, char* apString)
{
    uint32_t value1 = MemoryManager_Instance_uiinitFence;
    char* value2 = self->pRaceName;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
    self->pRaceName = reinterpret_cast<char*>(apString);
}
}   // namespace ns_BGSSaveLoadFileEntry_SetRaceName

// @f4 0x142a9c9e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadHeader

// @f4 0x142a9ca10  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadHeader()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9ca20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader

// @f4 0x142a9ca30  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader);
}

// @f4 0x142a9ca40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader

// @f4 0x142a9ca50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSaveLoadHeader {
extern float DEG_1_BGSSaveLoadHeader;
extern float DEG_15_BGSSaveLoadHeader;

void init_DEG_15_BGSSaveLoadHeader()
{
	DEG_15_BGSSaveLoadHeader = 15.0f * DEG_1_BGSSaveLoadHeader;
}
}   // namespace ns_init_DEG_15_BGSSaveLoadHeader

// @f4 0x142a9ca70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSSaveLoadHeader {
extern float DEG_TO_RAD_BGSSaveLoadHeader;
extern float DEG_1_BGSSaveLoadHeader;

void init_DEG_1_BGSSaveLoadHeader()
{
    DEG_1_BGSSaveLoadHeader = DEG_TO_RAD_BGSSaveLoadHeader;
}
}   // namespace ns_init_DEG_1_BGSSaveLoadHeader

// @f4 0x142a9ca90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSaveLoadHeader[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadHeader()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSaveLoadHeader, 0);
}

// @f4 0x142a9caa0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadHeader {
extern float fHk2BSScaleSC_BGSSaveLoadHeader;
extern float fBS2HkScaleSC_BGSSaveLoadHeader;

void init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadHeader()
{
    fBS2HkScaleSC_BGSSaveLoadHeader = 1.0f / fHk2BSScaleSC_BGSSaveLoadHeader;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadHeader

// @f4 0x142a9cac0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadHeader {
extern float DEG_15_BGSSaveLoadHeader;
extern float fMaxAngleToConsiderForwardC_BGSSaveLoadHeader;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadHeader()
{
    fMaxAngleToConsiderForwardC_BGSSaveLoadHeader = DEG_15_BGSSaveLoadHeader;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadHeader

// @f4 0x142a9cae0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadHeader {
extern float DEG_1_BGSSaveLoadHeader;
extern float fSmallAngleS_BGSSaveLoadHeader;

void init_Movement_Constants_fSmallAngleS_BGSSaveLoadHeader()
{
    fSmallAngleS_BGSSaveLoadHeader = DEG_1_BGSSaveLoadHeader;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadHeader

// @f4 0x142a9cb00  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSSaveLoadHeader;
extern float fSmallAngleSpeedS_BGSSaveLoadHeader;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadHeader()
{
    fSmallAngleSpeedS_BGSSaveLoadHeader = DEG_1_BGSSaveLoadHeader;
}

// @f4 0x142a9cbe0  bshavok/bhkconvert.h:61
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

// @f4 0x142a9cc10  bshavok/bhkconvert.h:55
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
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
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

// @f4 0x142bd8230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadHeader

// @f4 0x142bd8240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadHeader

// @f4 0x142bd8250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadHeader
