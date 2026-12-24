// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <io.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140cec3b0
namespace ns_lambda_3917b636_operator_call_BGSSaveLoadManager {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BGSSaveLoadManager(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSSaveLoadManager

// @f4 0x140cec400
namespace ns_lambda_4b841932_operator_call_BGSSaveLoadManager {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSSaveLoadManager(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSSaveLoadManager

// @f4 0x140cec450
namespace ns_BGSSaveLoadThread_ThreadProc {
void BGSSaveLoadThread_ExecuteTask(char*);
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadThread_ThreadProc(char* arg0, char* arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x50));
    if (value1 != 0) {
        char* m2;
        m2 = arg0;
        uint32_t m3;
        m3 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arg1));
        for (;;) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x58));
            uint32_t value5 = m3 | 0xffffffff;
            reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value4, value5, 0);
            BGSSaveLoadThread_ExecuteTask(arg0);
            uint8_t value8 = *reinterpret_cast<uint8_t*>((arg0 + 0x50));
            if (value8 == 0) {
                break;
            }
            continue;
        }
    }
    return 0;
}
}   // namespace ns_BGSSaveLoadThread_ThreadProc

// @f4 0x140cec490
namespace ns_BGSSaveLoadThread_RequestTask {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Waiter
{
    virtual void Unknown00();
    virtual bool Poll(void* arg);       // 0x08
};

struct Owner
{
    char pad00[0x58];
    void* event;                        // 0x58
    char pad60[0x20];
    Waiter waiter;            // 0x80

    void BGSSaveLoadThread_RequestTask(void* arg);
};

void Owner::BGSSaveLoadThread_RequestTask(void* arg)
{
    while (!waiter.Poll(arg))
    {
    }
    SetEvent(event);
}
}   // namespace ns_BGSSaveLoadThread_RequestTask

// @f4 0x140ceca80
namespace ns_BGSSaveLoadManager_Destroy {
struct Object{virtual ~Object();};extern Object* pSaveLoadManager_2;void BGSSaveLoadManager_Destroy(){delete pSaveLoadManager_2;pSaveLoadManager_2=0;}
}   // namespace ns_BGSSaveLoadManager_Destroy

// @f4 0x140cecab0
namespace ns_BGSSaveLoadManager_GetSaveDirectoryPath {
extern char BSUtilities_pPersonalPath[];
extern char* sLocalSavePath_uValue_str;
extern void* imp_CreateDirectoryA;
extern void* imp_strcat_s;
extern void* imp_strcpy_s;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadManager_GetSaveDirectoryPath(void* arg0, void* arg1)
{
    reinterpret_cast<void (*)(void*, uint32_t, char*)>(imp_strcpy_s)(arg1, 0x104, BSUtilities_pPersonalPath);
    char* value2 = sLocalSavePath_uValue_str;
    reinterpret_cast<void (*)(void*, uint32_t, char*)>(imp_strcat_s)(arg1, 0x104, value2);
    reinterpret_cast<void (*)(void*, uint32_t)>(imp_CreateDirectoryA)(arg1, 0);
}
}   // namespace ns_BGSSaveLoadManager_GetSaveDirectoryPath

// @f4 0x140cecb00
namespace ns_BGSSaveLoadManager_GetFullFileName {
void BGSSaveLoadManager_GetFullFileName(void* object, const char* source, char* buffer)
{
    strcpy_s(buffer, 0x104, source);
    size_t length = strlen(buffer);
    if (length < 4 || _stricmp(buffer + length - 4, ".fos") != 0)
        strcat_s(buffer, 0x104, ".fos");
}
}   // namespace ns_BGSSaveLoadManager_GetFullFileName

// @f4 0x140cecb70
namespace ns_BGSSaveLoadManager_GetFullPath {
extern "C" {
__declspec(dllimport) errno_t strcpy_s(char* dst, size_t count, const char* src);
__declspec(dllimport) errno_t strcat_s(char* dst, size_t count, const char* src);
__declspec(dllimport) int _stricmp(const char* lhs, const char* rhs);
__declspec(dllimport) int CreateDirectoryA(const char* path, void* security);
}

extern char BSUtilities_pPersonalPath[];
extern char* sLocalSavePath_uValue_str;

class BGSSaveLoadManager {
public:
    void GetFullPath(char const* apFileName, char* apFullPath, bool abWrite);
};

// Builds the complete save-file path from a file name and the saves directory.
// src: PC_PDB_2019 0x140cecb70
void BGSSaveLoadManager::GetFullPath(char const* apFileName, char* apFullPath, bool abWrite)
{
    char pfileName[260];
    char psavesDirectory[260];

    strcpy_s(pfileName, sizeof(pfileName), apFileName);
    size_t nameLength = strlen(pfileName);
    if (nameLength < 4 || _stricmp(pfileName + nameLength - 4, ".fos") != 0)
        strcat_s(pfileName, sizeof(pfileName), ".fos");

    strcpy_s(psavesDirectory, sizeof(psavesDirectory), BSUtilities_pPersonalPath);
    strcat_s(psavesDirectory, sizeof(psavesDirectory), sLocalSavePath_uValue_str);
    CreateDirectoryA(psavesDirectory, nullptr);

    strcpy_s(apFullPath, sizeof(psavesDirectory), psavesDirectory);
    strcat_s(apFullPath, sizeof(psavesDirectory), pfileName);
    if (abWrite)
        strcat_s(apFullPath, sizeof(psavesDirectory), ".tmp");
}
}   // namespace ns_BGSSaveLoadManager_GetFullPath

// @f4 0x140cecc80
namespace ns_BGSSaveLoadManager_OpenSaveFile {
extern "C" __declspec(dllimport) int _access(const char*,int);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char*);
struct File{void BGSSaveLoadFile_SetSaveFileName(const char*);void BGSSaveLoadFile_Open();};
File* BGSSaveLoadFile_CreateFileA(const char*,bool,unsigned);
struct Manager{void BGSSaveLoadManager_GetFullPath(const char*,char*,bool);File* BGSSaveLoadManager_OpenSaveFile(const char*,bool,int,int);};
File* Manager::BGSSaveLoadManager_OpenSaveFile(const char* name,bool write,int bufferType,int device){char fullPath[260];BGSSaveLoadManager_GetFullPath(name,fullPath,write);unsigned bufferSize;if(bufferType==0)bufferSize=0x10000;else if(bufferType==1)bufferSize=0x200000;else bufferSize=0x10000;if(write){if(_access(fullPath,0)!=-1)DeleteFileA(fullPath);}File* file=BGSSaveLoadFile_CreateFileA(fullPath,write,bufferSize);if(file){file->BGSSaveLoadFile_SetSaveFileName(name);file->BGSSaveLoadFile_Open();}return file;}
}   // namespace ns_BGSSaveLoadManager_OpenSaveFile

// @f4 0x140cecd40
#pragma push_macro("FILE_ATTRIBUTE_READONLY")
#pragma push_macro("MAX_PATH")
namespace ns_BGSSaveLoadManager_CloseSaveFile {
// Save-file backup rotation: before a save is written, the existing file and its
// older ".bak", ".bak.bak", ... copies are shifted one step down the chain.

#define MAX_PATH 260
#define FILE_ATTRIBUTE_READONLY 0x00000001

extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesA(const char* fileName);
extern "C" __declspec(dllimport) int __stdcall SetFileAttributesA(const char* fileName, unsigned long attributes);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char* fileName);

struct MemoryManager;
struct SaveLoadManager;

extern MemoryManager MemoryManager_Instance_cbuffer;  // the game heap
extern int MemoryManager_Instance_uiinitFence;            // heap init state (2 = ready)
extern int iSaveGameBackupCount_uValue_str;            // number of backup copies to keep

void BGSSaveLoadFile_dtor(char* fileName);
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);
void MemoryManager_Deallocate(MemoryManager* heap, void* block, bool aligned);
void BGSSaveLoadManager_GetFullPath(SaveLoadManager* manager, const char* fileName, char* fullPath, bool forSave);

void BGSSaveLoadManager_CloseSaveFile(SaveLoadManager* manager, char* fileName, bool rotateBackups)
{
    char nameCopy[MAX_PATH];
    strcpy_s(nameCopy, MAX_PATH, fileName);

    if (fileName) {
        BGSSaveLoadFile_dtor(fileName);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, fileName, false);
    }

    if (rotateBackups) {
        char fullPath[MAX_PATH];
        BGSSaveLoadManager_GetFullPath(manager, nameCopy, fullPath, rotateBackups);

        // the path without its 4-character extension
        char basePath[MAX_PATH];
        strcpy_s(basePath, MAX_PATH, fullPath);
        basePath[strlen(basePath) - 4] = '\0';

        for (int level = iSaveGameBackupCount_uValue_str - 1; level >= 0; --level) {
            char source[MAX_PATH];
            strcpy_s(source, MAX_PATH, basePath);
            for (int i = 0; i < level; ++i) {
                strcat_s(source, MAX_PATH, ".bak");
            }

            char target[MAX_PATH];
            strcpy_s(target, MAX_PATH, source);
            strcat_s(target, MAX_PATH, ".bak");

            if (_access(source, 0) != -1) {
                if (_access(target, 0) != -1) {
                    SetFileAttributesA(target, GetFileAttributesA(target) & ~FILE_ATTRIBUTE_READONLY);
                    DeleteFileA(target);
                }
                rename(source, target);
            }
        }

        rename(fullPath, basePath);
        strcpy_s(fullPath, MAX_PATH, basePath);
    }
}
}   // namespace ns_BGSSaveLoadManager_CloseSaveFile
#pragma pop_macro("FILE_ATTRIBUTE_READONLY")
#pragma pop_macro("MAX_PATH")

// @f4 0x140cecf50
namespace ns_BGSSaveLoadManager_DeleteSaveFile {
extern "C" {
__declspec(dllimport) int strcpy_s(char*, size_t, const char*);
__declspec(dllimport) int strcat_s(char*, size_t, const char*);
__declspec(dllimport) int _stricmp(const char*, const char*);
__declspec(dllimport) int CreateDirectoryA(const char*, void*);
__declspec(dllimport) int DeleteFileA(const char*);
}

extern const char string_781[];   // "-SAVE-"
extern const char string_782[];   // ".fos"
extern char BSUtilities_pPersonalPath[];         // personal path
extern const char* sLocalSavePath_uValue_str;    // local save path
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char*, unsigned*);
void MemoryManager_Deallocate(void*, void*, bool);

struct BSSaveDataSystemUtility
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int GetSaveDataEntries(const char*, void*, int);
};
BSSaveDataSystemUtility* BSSaveDataSystemUtility_QInstance(void);

struct BGSSaveLoadManager
{
    char pad00[0x60];
    char* pMostRecentSaveGame;       // 0x60
    char pad68[0xc0];
    bool bHasSaveData;               // 0x128

    void DeleteSaveFile(const char*, int, bool);
};

void BGSSaveLoadManager::DeleteSaveFile(const char* apFileName, int aiDeviceID, bool abSkipRemainingSavesCheck) // src: PC_PDB_2019 0x140cecf50
{
    char Destination[272];
    char PathName[272];
    char pfullFileName[272];

    strcpy_s(Destination, 0x104, apFileName);
    size_t nameLength = strlen(Destination);
    if (nameLength < 4 || _stricmp(Destination + nameLength - 4, string_782) != 0)
        strcat_s(Destination, 0x104, string_782);

    strcpy_s(PathName, 0x104, BSUtilities_pPersonalPath);
    strcat_s(PathName, 0x104, sLocalSavePath_uValue_str);
    CreateDirectoryA(PathName, nullptr);

    strcpy_s(pfullFileName, 0x104, PathName);
    strcat_s(pfullFileName, 0x104, Destination);
    DeleteFileA(pfullFileName);

    char* mostRecentSaveGame = pMostRecentSaveGame;
    if (mostRecentSaveGame != nullptr && *mostRecentSaveGame != 0)
    {
        if (strcmp(apFileName, mostRecentSaveGame) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, mostRecentSaveGame, false);
            pMostRecentSaveGame = nullptr;
        }
    }

    if (!abSkipRemainingSavesCheck)
    {
        BSSaveDataSystemUtility* utility = BSSaveDataSystemUtility_QInstance();
        bHasSaveData = utility->GetSaveDataEntries(string_781, nullptr, 0) != 0;
    }
}
}   // namespace ns_BGSSaveLoadManager_DeleteSaveFile

// @f4 0x140cf3050
namespace ns_BGSSaveLoadManager_SendSaveLoadMessageEvent {
extern "C" void* BSTSingletonSDMBase_pinstanceS_173;
extern "C" void* BSTSingletonSDMBase_pinstanceS_8;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_72;
extern "C" void* BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(void* a, void* b);
extern "C" void BSTEventSource_SaveLoadMessageTypeEvent_Notify(void* self, void* arg);

extern "C" void BGSSaveLoadManager_SendSaveLoadMessageEvent(void* self, uint32_t value)
{
    struct {
        uint32_t value;
        uint8_t flag;
    } arg;
    arg.value = value;
    arg.flag = 1;
    void* p = BSTSingletonSDMBase_pinstanceS_173;
    if (p == nullptr) {
        p = BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_72, static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_8) + 0x10);
        BSTSingletonSDMBase_pinstanceS_173 = p;
    }
    BSTEventSource_SaveLoadMessageTypeEvent_Notify(static_cast<uint8_t*>(p) + 0x10, &arg);
}
}   // namespace ns_BGSSaveLoadManager_SendSaveLoadMessageEvent

// @f4 0x140cf30a0
namespace ns_BGSSaveLoadManager_SysUtilSaveCompleteCallback {
// src: reasoned from the save and load cleanup, callback, and completion flag.
struct SaveLoadState {
    // Unidentified state preceding the completion fields.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    bool cleanupComplete;
    void (*completionCallback)(uint32_t result, const void* context);

    // Unidentified state between the callback and the buffer fields.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    uint32_t bufferCount;
    uint32_t : 32;
    uint64_t : 64;
    void* buffer;
};

// src: reasoned from the two values passed with the notification.
struct SaveLoadNotification {
    uint32_t kind;
    bool completed;
};

// src: reasoned from the embedded objects passed to initialization and dispatch.
struct SaveLoadNotificationSource {
    uint64_t : 64;
};

struct SaveLoadNotificationContext {
    uint64_t : 64;
};

struct SaveLoadNotificationRegistration {
    uint64_t : 64;
};

struct SaveLoadNotificationOwner {
    uint64_t : 64;
    uint64_t : 64;
    SaveLoadNotificationSource source;
};

struct SaveLoadContextOwner {
    uint64_t : 64;
    uint64_t : 64;
    SaveLoadNotificationContext context;
};

extern SaveLoadState* pSaveLoadManager_2;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern SaveLoadNotificationOwner* BSTSingletonSDMBase_pinstanceS_173;
extern SaveLoadContextOwner* BSTSingletonSDMBase_pinstanceS_8;
extern SaveLoadNotificationRegistration BSTSingletonSDMOpStaticBuffer_cBuffer_72;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void BGSSaveLoadManager_CleanUpSaveLoadFile(SaveLoadState* state);
void* BSSystemUtility_QInstance();
void BSSystemUtility_SetLostFocus(void* object, bool enabled);
SaveLoadNotificationOwner* BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(SaveLoadNotificationRegistration* registration,
                                        SaveLoadNotificationContext* context);
void BSTEventSource_SaveLoadMessageTypeEvent_Notify(SaveLoadNotificationSource* source, const SaveLoadNotification* notification);

// src: reasoned from the buffer cleanup and completion notification.
void BGSSaveLoadManager_SysUtilSaveCompleteCallback(uint32_t result, const void* context)
{
    pSaveLoadManager_2->bufferCount = 0;
    void* buffer = pSaveLoadManager_2->buffer;
    if (buffer) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(buffer, false);
        pSaveLoadManager_2->buffer = 0;
    }

    BGSSaveLoadManager_CleanUpSaveLoadFile(pSaveLoadManager_2);
    BSSystemUtility_SetLostFocus(BSSystemUtility_QInstance(), false);

    if (pSaveLoadManager_2 && pSaveLoadManager_2->completionCallback) {
        pSaveLoadManager_2->completionCallback(result, context);
    }

    if (pSaveLoadManager_2) {
        pSaveLoadManager_2->cleanupComplete = true;
    }

    SaveLoadNotification notification = {3, true};
    if (!BSTSingletonSDMBase_pinstanceS_173) {
        BSTSingletonSDMBase_pinstanceS_173 = BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_72, &BSTSingletonSDMBase_pinstanceS_8->context);
    }
    BSTEventSource_SaveLoadMessageTypeEvent_Notify(&BSTSingletonSDMBase_pinstanceS_173->source, &notification);
}
}   // namespace ns_BGSSaveLoadManager_SysUtilSaveCompleteCallback

// @f4 0x140cf31d0
namespace ns_BGSSaveLoadManager_SysUtilLoadCompleteCallback {
extern "C" void BGSSaveLoadManager_CleanUpSaveLoadFile(void* self);
extern "C" void* BSSystemUtility_QInstance();
extern "C" void BSSystemUtility_SetLostFocus(void* owner, uint8_t mode);
extern "C" void* pSaveLoadManager_2;

struct Cls {
    uint8_t unk00[0x58];
    uint8_t unk58;
    uint8_t unk59[0xd7];
    void* unk130;
    uint8_t unk138;
    uint8_t unk139;
    uint8_t unk13a[0xe];
    void (*unk148)(int, void*);
};

struct Sub {
    uint8_t unk00[0x108];
    void* unk108;
};

struct Inner {
    uint8_t unk00[0xa80];
    uint8_t unk_a80;
};

extern "C" void BGSSaveLoadManager_SysUtilLoadCompleteCallback(int mode, void* arg)
{
    if (mode != 0) {
        void* p = pSaveLoadManager_2;
        if (p != nullptr) {
            BGSSaveLoadManager_CleanUpSaveLoadFile(p);
        }
    } else {
        Cls* p = static_cast<Cls*>(pSaveLoadManager_2);
        if (p != nullptr) {
            p->unk139 = 1;
            Cls* q = static_cast<Cls*>(pSaveLoadManager_2);
            void* r = q->unk130;
            if (r != nullptr) {
                Sub* s = static_cast<Sub*>(r);
                void* t = s->unk108;
                if (t != nullptr) {
                    Inner* u = static_cast<Inner*>(t);
                    q->unk58 = u->unk_a80;
                }
            }
        }
    }
    void* owner = BSSystemUtility_QInstance();
    BSSystemUtility_SetLostFocus(owner, 0);
    Cls* p = static_cast<Cls*>(pSaveLoadManager_2);
    if (p != nullptr) {
        void (*cb)(int, void*) = p->unk148;
        if (cb != nullptr) {
            cb(mode, arg);
            p = static_cast<Cls*>(pSaveLoadManager_2);
        }
        if (p != nullptr) {
            p->unk138 = 1;
        }
    }
}
}   // namespace ns_BGSSaveLoadManager_SysUtilLoadCompleteCallback

// @f4 0x140cf3290
namespace ns_BGSSaveLoadManager_SysUtilDeleteCompleteCallback {
char* BSSaveDataSystemUtility_QInstance();
extern char* pSaveLoadManager_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadManager_SysUtilDeleteCompleteCallback()
{
    char* result1 = BSSaveDataSystemUtility_QInstance();
    char* value2 = *reinterpret_cast<char**>(result1);
    uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*, const char*, uint32_t, uint32_t)>(result1))[5](result1, "-SAVE-", 0, 0);
    char* value4 = pSaveLoadManager_2;
    bool value5 = result3 != 0;
    *reinterpret_cast<uint8_t*>((value4 + 0x128)) = value5;
}
}   // namespace ns_BGSSaveLoadManager_SysUtilDeleteCompleteCallback

// @f4 0x140cf32d0
namespace ns_lambda_fe721b8e_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_fe721b8e_operator_call: notify the optional object, then report success.
int lambda_fe721b8e_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_lambda_fe721b8e_operator_call

// @f4 0x140cf3300
namespace ns_lambda_fe721b8e_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_fe721b8e_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_fe721b8e_helper_func_cdecl

// @f4 0x140cf3350
namespace ns_TranslateFileIDToPlayerID {
extern unsigned int ModdedSaveFlag_2; // src: PC_PDB_2019 ModdedSaveFlag
extern unsigned int SurvivalSaveFlag_2; // src: PC_PDB_2019 SurvivalSaveFlag

namespace
{
// src: PC_PDB_2019 0x140cf3350
unsigned __int64 TranslateFileIDToPlayerID(const char* apFileID)
{
    unsigned __int64 playerID = 0;
    if (apFileID && *apFileID)
    {
        char* pend = nullptr;
        playerID = _strtoui64(apFileID, &pend, 16);
        if (pend - apFileID != 8)
            playerID = 0;
        else if (pend)
        {
            if (*pend == 'S')
            {
                playerID |= static_cast<unsigned __int64>(SurvivalSaveFlag_2) << 32;
                ++pend;
            }
            if (*pend == 'M')
                playerID |= static_cast<unsigned __int64>(ModdedSaveFlag_2) << 32;
        }
    }
    return playerID;
}
}
}   // namespace ns_TranslateFileIDToPlayerID

// @f4 0x140cf3520
namespace ns_GenerateMetadata {
struct OwnedObject;

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern const char string_2[];
extern const char string_13[];
extern const char string_35[];
extern void* pSaveLoadManager_2;
extern void* BSTSingletonSDMBase_pinstanceS_17;
extern void* pPlayer_2;

struct SaveString {
    uint8_t data[0x108];
};

struct SaveFileEntry {
    uint8_t unk00[0x18];
    char* name;
    uint8_t unk20[0x44];
    uint8_t flag;
    uint8_t unk65[0x0b];
    SaveString metadata;
    void* unk178;
    uint32_t unk180;
};

struct SaveFile {
    char name[0x100];
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void BGSSaveLoadFileEntry_ctor(SaveFileEntry* entry, const char* name, int flags);
void BGSSaveLoadHeader_LoadHeaderData(SaveFile* file, SaveFileEntry* entry);
bool BGSSaveLoadManager_IsSaveFileNameCustom(void* manager, const char* name);
const char* BGSSaveLoadFileEntry_GetPlayerName(SaveFileEntry* entry);
void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(SaveString* str, const char* text);
void BGSSaveLoadFileEntry_LoadData_void(SaveFileEntry* entry);
const char* BGSSaveLoadFileEntry_GetPlayTime(SaveFileEntry* entry);
bool TESDataHandler_CheckModsLoaded(void* handler, bool checkAll);
int PlayerCharacter_GetDifficultyLevel(void* player);
void BGSSaveLoadFileEntry_dtor(SaveFileEntry* entry);

void GenerateMetadata(SaveFile* file)
{
    SaveFileEntry entry;
    BGSSaveLoadFileEntry_ctor(&entry, string_2, 0);
    BGSSaveLoadHeader_LoadHeaderData(file, &entry);

    if (BGSSaveLoadManager_IsSaveFileNameCustom(pSaveLoadManager_2, file->name)) {
        size_t length = strlen(file->name);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        char* copy = (char*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, length + 1, 0, false);
        strcpy_s(copy, length + 1, file->name);
        char* oldName = entry.name;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)oldName, 0);
        entry.name = copy;
    }

    entry.flag = 1;
    entry.unk178 = 0;
    entry.unk180 = 0;

    const char* playerName = BGSSaveLoadFileEntry_GetPlayerName(&entry);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "name");
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, string_13);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, playerName);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, string_35);

    char* currentName = entry.name;
    if (!currentName)
        BGSSaveLoadFileEntry_LoadData_void(&entry);
    currentName = entry.name;

    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "location");
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, string_13);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, currentName);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, string_35);

    const char* playtime = BGSSaveLoadFileEntry_GetPlayTime(&entry);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "playtime");
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, string_13);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, playtime);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, string_35);

    if (TESDataHandler_CheckModsLoaded(BSTSingletonSDMBase_pinstanceS_17, true)) {
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "modded");
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, string_13);
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "true");
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, string_35);
    }

    if (PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6) {
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "survival");
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, string_13);
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "true");
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, string_35);
    }

    entry.unk178 = 0;
    BGSSaveLoadFileEntry_dtor(&entry);
}
}   // namespace ns_GenerateMetadata

// @f4 0x140cf3800
namespace ns_lambda_e339fd25_operator_call {
extern "C" void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(void* self, void* arg);
extern "C" void* string_13;
extern "C" void* string_35;

struct Cls {
    void* ptr;
};

extern "C" void lambda_e339fd25_operator_call(Cls* self, void* a2, void* a3)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(self->ptr, a2);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(self->ptr, &string_13);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(self->ptr, a3);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(self->ptr, &string_35);
}
}   // namespace ns_lambda_e339fd25_operator_call

// @f4 0x140cf3860
namespace ns_nsBGSSaveLoadManager_GetPlayerIDFromFileName {
extern "C" {
extern const char string_780[];
void memset_2(void*, int, unsigned __int64);
void SavefileMetadata_FillDataFromFileName(void*, const char*);
void SavefileMetadata_dtor(void*);
unsigned __int64 TranslateFileIDToPlayerID_char(const char*);
}

// SavefileMetadata  // src: PDB 1.10.155
struct __declspec(align(4)) SavefileMetadata {
    char FileNameA[260];
    unsigned int CreationTimestampLow;
    unsigned int CreationTimestampHigh;
    unsigned __int64 PlayerLevel;
    unsigned int FilenameVersion;
    unsigned int SaveGameNumber;
    unsigned __int64 PlayerID;
    char* PlayerNameString;
    unsigned short PlayerNameLength;
    unsigned short PlayerNameCapacity;
    unsigned char PlayerNamePadding[4];
    char* PlayerLocIdString;
    unsigned short PlayerLocIdLength;
    unsigned short PlayerLocIdCapacity;
    unsigned char PlayerLocIdPadding[4];
    char* PlayTimeString;
    unsigned short PlayTimeLength;
    unsigned short PlayTimeCapacity;
    unsigned char PlayTimePadding[4];
    bool IsValid;
    bool HasSaveNumber;
    bool NeedsSync;
    bool Modded;
    bool Survival;

    ~SavefileMetadata() { SavefileMetadata_dtor(this); }
};

// nsBGSSaveLoadManager::GetPlayerIDFromFileName  // src: PDB 1.10.155
unsigned __int64 nsBGSSaveLoadManager__GetPlayerIDFromFileName(const char* apFilename)
{
    SavefileMetadata nameParser;
    nameParser.PlayerLevel = 0;
    nameParser.FilenameVersion = 0;
    nameParser.SaveGameNumber = 0;
    nameParser.PlayerID = 0;
    nameParser.PlayerNameString = nullptr;
    nameParser.PlayerNameLength = 0;
    nameParser.PlayerNameCapacity = 0;
    nameParser.PlayerLocIdString = nullptr;
    nameParser.PlayerLocIdLength = 0;
    nameParser.PlayerLocIdCapacity = 0;
    nameParser.PlayTimeString = nullptr;
    nameParser.PlayTimeLength = 0;
    nameParser.PlayTimeCapacity = 0;
    nameParser.IsValid = false;
    nameParser.HasSaveNumber = false;
    nameParser.NeedsSync = false;
    nameParser.Modded = false;
    nameParser.Survival = false;
    memset_2(&nameParser, 0, 0x104);

    SavefileMetadata_FillDataFromFileName(&nameParser, apFilename);
    unsigned __int64 playerId = nameParser.PlayerID;
    if (playerId == 0)
    {
        playerId = 0;
        if (nameParser.FileNameA[0] != 0)
        {
            const char* separator = strpbrk(nameParser.FileNameA, string_780);
            if (separator != nullptr)
            {
                playerId = TranslateFileIDToPlayerID_char(separator + 1);
            }
        }
    }
    return playerId;
}
}   // namespace ns_nsBGSSaveLoadManager_GetPlayerIDFromFileName

// @f4 0x140cf3920
namespace ns_OnSaveGameToDiskCompleted {
// src: reasoned name
struct Part {
    char unknown000[1];
};

// src: reasoned name
struct Manager {
    char unknown000[0x10];
    Part part;
};

// src: reasoned name
struct Heap {
    char unknown000[0x10];
    Part pool;
};

// src: reasoned name
struct Request {
    int kind;
    bool immediate;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_173;
extern Heap* BSTSingletonSDMBase_pinstanceS_8;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_72[];

Manager* BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(char* storage, Part* pool);
void BSTEventSource_SaveLoadMessageTypeEvent_Notify(Part* part, Request* request);

// Sends a kind-3 request to the manager, creating the manager on first use.
struct Source;
void OnSaveGameToDiskCompleted(Source* source)
{
    Request request = { 3, true };
    Manager* manager = BSTSingletonSDMBase_pinstanceS_173;
    if (!manager) {
        manager = BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_72, &BSTSingletonSDMBase_pinstanceS_8->pool);
        BSTSingletonSDMBase_pinstanceS_173 = manager;
    }
    BSTEventSource_SaveLoadMessageTypeEvent_Notify(&manager->part, &request);
}
}   // namespace ns_OnSaveGameToDiskCompleted

// @f4 0x140cf3a20
namespace ns_LoadGameJob_JobFn {
uint8_t BGSSaveLoadManager_DoLoadGame(void* source, void* destination, uint32_t count, uint32_t mode, uint8_t primary, uint8_t secondary);

struct Object {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019;
    uint8_t unknown01a;
};

uint8_t LoadGameJob_JobFn(Object* object)
{
    uint8_t result = BGSSaveLoadManager_DoLoadGame(object->unknown000, object->unknown008, object->unknown010, object->unknown014, object->unknown018, object->unknown019);
    object->unknown01a = result;
    return result;
}
}   // namespace ns_LoadGameJob_JobFn

// @f4 0x140cf3a70
namespace ns_LoadGameJob_Run {
extern "C" void LoadGameJob_JobFn();
extern "C" void BSJobs_JobList_AddJob(void* self, void* fn, void* args, uint32_t flags);
extern "C" void BSJobs_JobList_Submit(void* self, uint32_t a, uint32_t b);
extern "C" bool BSJobs_JobList_TryWait(void* self);
extern "C" void BSJobs_JobList_Reset(void* self);
extern "C" void Main_ProcessWindowsMessages();

extern "C" uint8_t LoadGameJob_JList[];

struct Args {
    void* p20;
    void* p28;
    uint32_t u30;
    uint32_t u34;
    uint8_t b38;
    uint8_t b39;
    uint8_t b3a;
};

extern "C" uint8_t LoadGameJob_Run(void* a1, void* a2, uint32_t a3, uint32_t a4, uint8_t a5, uint8_t a6)
{
    Args args;
    args.p20 = a1;
    args.p28 = a2;
    args.u30 = a3;
    args.u34 = a4;
    args.b38 = a5;
    args.b39 = a6;
    args.b3a = 0;
    BSJobs_JobList_AddJob(LoadGameJob_JList, reinterpret_cast<void*>(LoadGameJob_JobFn), &args, 0);
    BSJobs_JobList_Submit(LoadGameJob_JList, 0, 0);
    if (!BSJobs_JobList_TryWait(LoadGameJob_JList)) {
        do {
            Main_ProcessWindowsMessages();
        } while (!BSJobs_JobList_TryWait(LoadGameJob_JList));
    }
    BSJobs_JobList_Reset(LoadGameJob_JList);
    return args.b3a;
}
}   // namespace ns_LoadGameJob_Run

// @f4 0x140cf4260
namespace ns_lambda_79152dff_operator_call {
struct _140cf4260_Loc {
    uint8_t pad0[0x50];
    _140cf4260_Loc* parent;
};

extern "C" {
_140cf4260_Loc* TESObjectCELL_GetLocation(void* pCell);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
void BSTScatterTableBase_Rehash_BGSSaveLoadManager_2(void* pBase);
}

struct _140cf4260_Entry {
    _140cf4260_Loc* key;
    _140cf4260_Entry* next;
    __forceinline _140cf4260_Entry(_140cf4260_Loc* k, _140cf4260_Entry* n) : key(k), next(n) {}
};

struct _140cf4260_Table {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    _140cf4260_Entry* sentinel;
    uint64_t pad20;
    _140cf4260_Entry* entries;

    static __forceinline uint32_t Hash(_140cf4260_Loc* k) {
        uint32_t uiHash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&uiHash, (uint64_t)k, 0);
        return uiHash;
    }

    __forceinline _140cf4260_Entry* GetFreeEntry(_140cf4260_Entry* pEntries) {
        _140cf4260_Entry* pSpare = 0;
        if (freeCount) {
            uint32_t uiMask = capacity - 1;
            do {
                freeIdx = (freeIdx - 1) & uiMask;
                _140cf4260_Entry* pCand = &pEntries[freeIdx];
                if (!pCand->next) {
                    pSpare = pCand;
                }
            } while (!pSpare);
            --freeCount;
        }
        return pSpare;
    }

    __forceinline int SetAtIfNotPresent(_140cf4260_Entry* pEntries, uint32_t uiHash, _140cf4260_Loc* k) {
        int result = 0;
        if (pEntries) {
            _140cf4260_Entry* pSlot = &pEntries[(capacity - 1) & uiHash];
            if (!pSlot->next) {
                new (pSlot) _140cf4260_Entry(k, sentinel);
                --freeCount;
                result = 1;
            } else {
                _140cf4260_Entry* pCur = pSlot;
                bool bFound = false;
                do {
                    if (pCur->key == k) {
                        bFound = true;
                        break;
                    }
                    pCur = pCur->next;
                } while (pCur != sentinel);
                if (bFound) {
                    result = -1;
                } else {
                    _140cf4260_Entry* pSpare = GetFreeEntry(pEntries);
                    if (pSpare) {
                        uint32_t uiHomeHash = Hash(pSlot->key);
                        _140cf4260_Entry* pHome = &pEntries[(capacity - 1) & uiHomeHash];
                        if (pSlot == pHome) {
                            new (pSpare) _140cf4260_Entry(k, pSlot->next);
                            pSlot->next = pSpare;
                        } else {
                            _140cf4260_Entry* pPrev = pHome;
                            while (pPrev->next != pSlot) {
                                pPrev = pPrev->next;
                            }
                            memcpy_s(pSpare, sizeof(_140cf4260_Entry), pSlot, sizeof(_140cf4260_Entry));
                            pPrev->next = pSpare;
                            new (pSlot) _140cf4260_Entry(k, sentinel);
                        }
                        result = 1;
                    }
                }
            }
        }
        return result;
    }

    __forceinline void Insert(_140cf4260_Loc* k) {
        uint32_t uiHash = Hash(k);
        while (!SetAtIfNotPresent(entries, uiHash, k)) {
            BSTScatterTableBase_Rehash_BGSSaveLoadManager_2(&pad08);
        }
    }
};

struct _140cf4260_Ctx {
    _140cf4260_Table* table;
};

// Inserts a cell's location and all parent locations into the location scatter set.
// src: PC_PDB_2019 0x140cf4260
uint32_t CollectLocations(_140cf4260_Ctx* pCtx, void* pCell) {
    _140cf4260_Loc* pLoc = TESObjectCELL_GetLocation(pCell);
    while (pLoc) {
        pCtx->table->Insert(pLoc);
        pLoc = pLoc->parent;
    }
    return 1;
}
}   // namespace ns_lambda_79152dff_operator_call

// @f4 0x140cf4410
namespace ns_lambda_8b713c8c_operator_call {
void BGSLocation_HandleLocationLoad(void*, void*);

int lambda_8b713c8c_operator_call(void* apArg1, void* apArg2)
{
    BGSLocation_HandleLocationLoad(apArg2, apArg2);
    return 1;
}
}   // namespace ns_lambda_8b713c8c_operator_call

// @f4 0x140cf4430
namespace ns_lambda_8b713c8c_helper_func_cdecl {
void BGSLocation_HandleLocationLoad();

int lambda_8b713c8c_helper_func_cdecl()
{
    BGSLocation_HandleLocationLoad();
    return 1;
}
}   // namespace ns_lambda_8b713c8c_helper_func_cdecl

// @f4 0x140cf4460
namespace ns_lambda_50a8b7ee_operator_call {
// src: PC_PDB_2019 0x140cf4460 (declaration types; members are read and written at byte offsets)

uint8_t* ExtraDataList_GetPrimitive(uint8_t*);

struct Flags
{
    uint8_t pad0[0x20];
    volatile uint8_t flags;
};

static inline bool TestBit(const uint8_t& v, int n) { return ((v >> n) & 1) != 0; }
static inline bool TestBitU(const uint32_t& v, int n) { return ((v >> n) & 1) != 0; }

uint32_t lambda_50a8b7ee_operator_call(uint64_t a0, uint8_t* a1)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* r1;
    if (((uint64_t)a1 != (uint64_t)0)) {
        if ((*(uint64_t*)(a1 + 0xf0) != (uint64_t)0)) {
            bool set = (((Flags*)((uint8_t*)*(uint64_t*)(a1 + 0xf0)))->flags & 1) != 0;
            if (set) {
                t0 = *(uint64_t*)(a1 + 0x100);
                r1 = ExtraDataList_GetPrimitive((uint8_t*)t0);
                if (((uint64_t)r1 != (uint64_t)0)) {
                    if ((*(uint64_t*)(a1 + 0xe0) != (uint64_t)0)) {
                        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1 + 0xe0) + 0x1a) == (uint8_t)0x1b)) {
                            ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x420))(a1, 0);
                            ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x428))(a1);
                        }
                    }
                }
            }
        }
        v0 = a1;
    } else {
        v0 = 0;
    }
    return 1;
}
}   // namespace ns_lambda_50a8b7ee_operator_call

// @f4 0x140cf44d0
namespace ns_lambda_50a8b7ee_helper_func_cdecl {
// src: PC_PDB_2019 0x140cf44d0 (declaration types; members are read and written at byte offsets)

uint8_t* ExtraDataList_GetPrimitive(uint8_t*);

struct Flags
{
    uint8_t pad0[0x20];
    volatile uint8_t flags;
};

uint32_t lambda_50a8b7ee_helper_func_cdecl(uint8_t* a0)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* r1;
    if (((uint64_t)a0 != (uint64_t)0)) {
        if ((*(uint64_t*)(a0 + 0xf0) != (uint64_t)0)) {
            bool set = (((Flags*)((uint8_t*)*(uint64_t*)(a0 + 0xf0)))->flags & 1) != 0;
            if (set) {
                t0 = *(uint64_t*)(a0 + 0x100);
                r1 = ExtraDataList_GetPrimitive((uint8_t*)t0);
                if (((uint64_t)r1 != (uint64_t)0)) {
                    if ((*(uint64_t*)(a0 + 0xe0) != (uint64_t)0)) {
                        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0xe0) + 0x1a) == (uint8_t)0x1b)) {
                            ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x420))(a0, 0);
                            ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a0) + 0x428))(a0);
                        }
                    }
                }
            }
        }
        v0 = a0;
    } else {
        v0 = 0;
    }
    return 1;
}
}   // namespace ns_lambda_50a8b7ee_helper_func_cdecl

// @f4 0x140cf48b0
namespace ns_SaveFileSort {
struct TimeHolder {
    uint8_t unknown000[0x50];
    FILETIME time;
};

int SaveFileSort_BGSSaveLoadFileEntry_BGSSaveLoadFileEntry(TimeHolder* object, TimeHolder* other)
{
    FILETIME firstTime = object->time;
    FILETIME secondTime = other->time;
    return CompareFileTime(&firstTime, &secondTime);
}
}   // namespace ns_SaveFileSort

// @f4 0x140cf4900
namespace ns_lambda_269d1226_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_269d1226_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_269d1226_operator_call

// @f4 0x140cf4980
namespace ns_lambda_18ce1de4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_18ce1de4_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_18ce1de4_operator_call

// @f4 0x140cf4a00
namespace ns_lambda_6c3b4e24_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6c3b4e24_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_6c3b4e24_operator_call

// @f4 0x140cf4a80
namespace ns_lambda_c19700c3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c19700c3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_c19700c3_operator_call

// @f4 0x140cf4b00
namespace ns_lambda_1eb61cc6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1eb61cc6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_1eb61cc6_operator_call

// @f4 0x140cf4b90
namespace ns_lambda_e17b6006_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_e17b6006_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_e17b6006_operator_call

// @f4 0x140cf4bb0
namespace ns_lambda_e17b6006_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_e17b6006_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_e17b6006_helper_func_cdecl

// @f4 0x140cf4c00
namespace ns_lambda_9f01363e_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9f01363e_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_9f01363e_operator_call

// @f4 0x140cf4c50
namespace ns_lambda_9f01363e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9f01363e_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_9f01363e_helper_func_cdecl

// @f4 0x140cf4cb0
namespace ns_lambda_8a94cc13_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_8a94cc13_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_8a94cc13_operator_call

// @f4 0x140cf4d00
namespace ns_lambda_8a94cc13_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8a94cc13_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_8a94cc13_helper_func_cdecl

// @f4 0x140cf4d60
namespace ns_lambda_8a01280b_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_8a01280b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_8a01280b_operator_call

// @f4 0x140cf4d80
namespace ns_lambda_8a01280b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_8a01280b_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_8a01280b_helper_func_cdecl

// @f4 0x140cf4db0
namespace ns_lambda_7ea7db85_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_7ea7db85_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_7ea7db85_operator_call

// @f4 0x140cf4dd0
namespace ns_lambda_7ea7db85_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_7ea7db85_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, apArg);
	return true;
}
}   // namespace ns_lambda_7ea7db85_helper_func_cdecl

// @f4 0x140cf4ed0
namespace ns_BSCRC32_CRC_BGSLocation_BGSLocation_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSLocation_BGSLocation_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSLocation_BGSLocation_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSLocation_BGSLocation_u_int

// @f4 0x140cf4ef0
namespace ns_BSCRC32_CRC_BGSLocation_BGSLocation_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BGSLocation_BGSLocation_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BGSLocation_BGSLocation_u_int_BSIntToType_8

// @f4 0x140cf4f10
namespace ns_ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BGSSaveLoadFileEntry_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            BGSSaveLoadFileEntry_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator

// @f4 0x140cf4fe0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadManager {
extern void* BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
extern void BSFixedString_dtor(void* str);

struct FixedStr {
    uint64_t data;
    __forceinline FixedStr& operator=(const FixedStr& o) {
        BSFixedString_operator_assign_BSFixedString(this, &o);
        return *this;
    }
    __forceinline ~FixedStr() {
        BSFixedString_dtor(this);
    }
};

struct ScatterEntry {
    uint64_t key;
    FixedStr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    FixedStr* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x140cf4fe0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, ExtractFunctor* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadManager

// @f4 0x140cfa1a0
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadManager_4 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BGSSaveLoadManager_4(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BGSSaveLoadManager_4(Entry* entries, uint32_t hash, const uint32_t& key)
{
    Entry* result = NULL;
    if (entries != NULL)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadManager_4

// @f4 0x140cfa200
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadManager_5 {
// One 24-byte slot of a scatter table: key, value, then the chain link.
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;      // 0x08
    ScatterEntry* next;  // 0x10, null while the slot is free
};

// Scatter table bookkeeping (BSTScatterTable layout, public modding-community facts).
struct ScatterTable
{
    uint32_t pad;
    uint32_t capacity;       // 0x04
    uint32_t freeCount;      // 0x08
    uint32_t freeIndex;      // 0x0c
    ScatterEntry* sentinel;  // 0x10, marks the end of a chain
};

// Walks the chain for hash looking for key; returns the entry or null.
ScatterEntry* BSTScatterTableKernel_GetAt_BGSSaveLoadManager_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry* result = 0;
    if (entries)
    {
        ScatterEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadManager_5

// @f4 0x140cfa260
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSFixedString {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSFixedString_operator_assign_BSFixedString(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_u_int_BSFixedString(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSFixedString_operator_assign_BSFixedString(destination, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSFixedString

// @f4 0x140cfa300
namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_BSFixedString {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_operator_assign_BSFixedString(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_u_int64_BSFixedString(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedString_operator_assign_BSFixedString(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_BSFixedString

// @f4 0x140cfa400
namespace ns_BGSSaveLoadFileEntry_GetLocation {
extern "C" void BGSSaveLoadFileEntry_LoadData_void(void* self);

struct BGSSaveLoadFileEntry_GetLocation_Struct {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" void* BGSSaveLoadFileEntry_GetLocation(BGSSaveLoadFileEntry_GetLocation_Struct* self)
{
    if (self->unk18 == nullptr) {
        BGSSaveLoadFileEntry_LoadData_void(self);
    }
    return self->unk18;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetLocation

// @f4 0x140cfa430
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadManager {
// BSTScatterTableEntry<uint, BSFixedString>: one slot of the hash table.
struct UintBSFixedStringEntry {
    uint32_t key;
    void* value;
    UintBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSFixedString: the counts of a hash table.
struct UintBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSFixedStringEntry* GetNewEntry(UintBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSFixedStringEntry* UintBSFixedStringEntryKernel::GetNewEntry(UintBSFixedStringEntry* entries)
{
    UintBSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadManager

// @f4 0x140cfa490
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadManager_2 {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSaveLoadManager_2(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadManager_2

// @f4 0x140cfa4e0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadManager_3 {
// BSTScatterTableEntry<unsigned___int64, BSFixedString>: one slot of the hash table.
struct UInt64BSFixedStringEntry {
    uint64_t key;
    void* value;
    UInt64BSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSFixedString: the counts of a hash table.
struct UInt64BSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSFixedStringEntry* GetNewEntry(UInt64BSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSFixedStringEntry* UInt64BSFixedStringEntryKernel::GetNewEntry(UInt64BSFixedStringEntry* entries)
{
    UInt64BSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadManager_3

// @f4 0x140cfa560
namespace ns_SavefileMetadata_GetPlayerID {
extern const char string_780[];

struct PathHolder
{
    unsigned char unk00[0x120];
    char* cachedPath;
};

void* TranslateFileIDToPlayerID_char(uint64_t length);

void* SavefileMetadata_GetPlayerID(PathHolder* holder)
{
    char* cached = holder->cachedPath;
    if (cached != 0)
        return cached;

    void* result = 0;
    if (holder->unk00[0] != 0)
    {
        char* separator = strpbrk((char*)holder->unk00, string_780);
        if (separator != 0)
            result = TranslateFileIDToPlayerID_char((uint64_t)(separator + 1));
    }
    return result;
}
}   // namespace ns_SavefileMetadata_GetPlayerID

// @f4 0x140cfa5b0
namespace ns_BGSSaveLoadFileEntry_GetPlayerLevelProgress {
void BGSSaveLoadFileEntry_LoadData_void(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_GetPlayerLevelProgress(char* arg0, char* arg1, char* arg2)
{
    BGSSaveLoadFileEntry_LoadData_void(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x3C));
    *reinterpret_cast<uint32_t*>(arg1) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x40));
    *reinterpret_cast<uint32_t*>(arg2) = value3;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetPlayerLevelProgress

// @f4 0x140cfa5f0
namespace ns_BGSSaveLoadFileEntry_GetPlayerTitle {
// src: reasoned name
struct Object {
    char unknown000[0x10];
    void* result;

    void* BGSSaveLoadFileEntry_GetPlayerTitle();
};

void BGSSaveLoadFileEntry_LoadData_void(Object* object);

// Updates the object, then returns its result.
void* Object::BGSSaveLoadFileEntry_GetPlayerTitle()
{
    BGSSaveLoadFileEntry_LoadData_void(this);
    return result;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetPlayerTitle

// @f4 0x140cfa620
namespace ns_BGSSaveLoadFileEntry_GetSaveGameNumber {
struct LazyIndex {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    int index;
};

void BGSSaveLoadFileEntry_LoadData_void(LazyIndex* self);

// BGSSaveLoadFileEntry_GetSaveGameNumber: returns the index, computing it on first use (-1 means not computed).  src: reasoned name (placeholder kept)
int BGSSaveLoadFileEntry_GetSaveGameNumber(LazyIndex* self)
{
    if (self->index == -1)
        BGSSaveLoadFileEntry_LoadData_void(self);
    return self->index;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetSaveGameNumber

// @f4 0x140cfa650
namespace ns_SavefileMetadata_GetSaveNumber {
struct SaveNameInfo
{
    char name[0x11c];
    uint32_t cachedIndex;
    uint8_t unk120[0x39];
    uint8_t hasCachedIndex;
};

int SavefileMetadata_GetSaveNumber(SaveNameInfo* info)
{
    if (info->hasCachedIndex)
        return info->cachedIndex;

    int index = 1;
    if (_strnicmp(info->name, "Autosave", 8) == 0)
        index = atoi(info->name + 8);
    else if (_strnicmp(info->name, "Save", 4) == 0)
        index = atoi(info->name + 4);

    return index;
}
}   // namespace ns_SavefileMetadata_GetSaveNumber

// @f4 0x140cfa6e0
namespace ns_BSTScatterTableDefaultHashPolicy_BGSLocation_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BGSLocation_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSLocation_Hash

// @f4 0x140cfa8b0
namespace ns_BSTArray_InitialReserve_BGSSaveLoadManager {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BGSSaveLoadManager(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BGSSaveLoadManager(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace ns_BSTArray_InitialReserve_BGSSaveLoadManager

// @f4 0x140cfa950
namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Insert

// @f4 0x140cfaa60
namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x140cfaaa0
namespace ns_BSTArray_InsertUninitialized_BGSSaveLoadManager {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_BGSSaveLoadManager(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace ns_BSTArray_InsertUninitialized_BGSSaveLoadManager

// @f4 0x140cfaae0
namespace ns_BSTSingletonSDM_KillSDM_BGSSaveLoadManager {
extern uint64_t BSTSingletonSDMBase_pinstanceS_269;
extern __declspec(thread) uint64_t CombatObjectSaveLoadManager_pInstance;
void BSTScatterTableBase_dtor_BGSSaveLoadManager_2(uint64_t);

void BSTSingletonSDM_KillSDM_BGSSaveLoadManager(void)

{
  int64_t value1;
  value1 = BSTSingletonSDMBase_pinstanceS_269;
  if (BSTSingletonSDMBase_pinstanceS_269 != 0) {
    CombatObjectSaveLoadManager_pInstance = 0
    ;
    BSTScatterTableBase_dtor_BGSSaveLoadManager_2((uint64_t)(value1 + 0x10));
    BSTSingletonSDMBase_pinstanceS_269 = 0;
  }
  return;
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSSaveLoadManager

// @f4 0x140cfab30
namespace ns_BSTSingletonSDMBase_KillSDM_BGSSaveLoadManager {
extern uint64_t BSTSingletonSDMBase_pinstanceS_269;
extern __declspec(thread) uint64_t CombatObjectSaveLoadManager_pInstance;
void BSTScatterTableBase_dtor_BGSSaveLoadManager_2(uint64_t);

void BSTSingletonSDMBase_KillSDM_BGSSaveLoadManager(void)

{
  int64_t value1;
  value1 = BSTSingletonSDMBase_pinstanceS_269;
  if (BSTSingletonSDMBase_pinstanceS_269 != 0) {
    CombatObjectSaveLoadManager_pInstance = 0
    ;
    BSTScatterTableBase_dtor_BGSSaveLoadManager_2((uint64_t)(value1 + 0x10));
    BSTSingletonSDMBase_pinstanceS_269 = 0;
  }
  return;
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSSaveLoadManager

// @f4 0x140cfab80
namespace ns_LoadGameJob_Data_LoadGame {
uint8_t BGSSaveLoadManager_DoLoadGame(void* source, void* destination, uint32_t count, uint32_t mode, uint8_t primary, uint8_t secondary);

struct Object {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019;
    uint8_t unknown01a;
};

uint8_t LoadGameJob_Data_LoadGame(Object* object)
{
    uint8_t result = BGSSaveLoadManager_DoLoadGame(object->unknown000, object->unknown008, object->unknown010, object->unknown014, object->unknown018, object->unknown019);
    object->unknown01a = result;
    return result;
}
}   // namespace ns_LoadGameJob_Data_LoadGame

// @f4 0x140cfabc0
namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_MoveItems {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSSaveLoadFileEntryPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSSaveLoadFileEntry*));
}
}   // namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_MoveItems

// @f4 0x140cfabf0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSSaveLoadManager {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing {
    void* slots[16];
    volatile long head;
    char pad1[0x7C];
    volatile long reclaim;
    char pad2[0x7C];
    volatile long tail;
};

void* RingQueuePop(DshRing* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0xf);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0xf] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSSaveLoadManager

// @f4 0x140cfaca0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSLocation_BGSLocation {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSLocation_BGSLocation()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSLocation_BGSLocation

// @f4 0x140cfacb0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadManager {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadManager()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadManager

// @f4 0x140cfacc0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_NiPointer_CombatObjectBase {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int64_NiPointer_CombatObjectBase()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_NiPointer_CombatObjectBase

// @f4 0x140cfacd0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_BSFixedString {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int64_BSFixedString()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int64_BSFixedString

// @f4 0x140cface0
namespace ns_BSTEventSource_EndLoadGameEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_EndLoadGameEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_EndLoadGameEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_EndLoadGameEvent_Notify

// @f4 0x140cfafe0
namespace ns_BSTEventSource_SaveLoadMessageTypeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_SaveLoadMessageTypeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_SaveLoadMessageTypeEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_SaveLoadMessageTypeEvent_Notify
