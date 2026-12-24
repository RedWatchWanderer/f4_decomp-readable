// Functions of game/script/BGSGameScriptStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <memory>

// @f4 0x1413580b0
namespace ns_GameScript_Store_dtor {
extern "C" void GameScript_Store_Close(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSStorage_dtor(void* self);
extern "C" void* GameScript_Store_vftable;
extern "C" void* BSScript_IStore_vftable;

struct Cls {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
};

struct RefCounted {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" void GameScript_Store_dtor(Cls* self)
{
    self->vtable = &GameScript_Store_vftable;
    GameScript_Store_Close(self);
    BSFixedString_dtor(&self->unk30);
    RefCounted* rc = static_cast<RefCounted*>(self->unk28);
    if (rc != nullptr) {
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            long prev = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
            eax = prev;
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    self->vtable = &BSScript_IStore_vftable;
    BSStorage_dtor(self);
}
}   // namespace ns_GameScript_Store_dtor

// @f4 0x1413583f0
namespace ns_GameScript_Store_GetIsEOS {
struct Info
{
    uint8_t  unk00[8];
    uint32_t count; // 0x08
};

struct Object
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual bool IsLoaded(); // slot 9
    virtual bool IsReady();  // slot 10

    bool GameScript_Store_GetIsEOS();

    uint8_t         pad08[0x18];
    uint64_t        count; // 0x20
    Info* info;  // 0x28
};

bool Object::GameScript_Store_GetIsEOS()
{
    return !IsLoaded() || !IsReady() || count == info->count;
}
}   // namespace ns_GameScript_Store_GetIsEOS

// @f4 0x141358440
namespace ns_GameScript_Store_GetSize {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_Store_GetSize(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[9](arg0);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[10](arg0);
        if (result4 != 0) {
            char* value5 = *reinterpret_cast<char**>((arg0 + 0x28));
            uint32_t value6 = *reinterpret_cast<uint32_t*>((value5 + 0x8));
            return value6;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_GameScript_Store_GetSize

// @f4 0x141358480
namespace ns_GameScript_Store_GetPosition {
class DispatchInterface_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t GameScript_Store_GetPosition(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_c*>(arg1)->Invoke();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface_19*>(arg1)->Invoke();
        if (!(static_cast<uint8_t>(callResult2) == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
            return value5;
        }
        return (callResult2 | 0xffffffffffffffffULL);
    }
    return (callResult1 | 0xffffffffffffffffULL);
}
}   // namespace ns_GameScript_Store_GetPosition

// @f4 0x1413584c0
namespace ns_GameScript_Store_Seek {
namespace BSStorageDefs {
    enum ErrorCode {
        kErrorCode_None = 0,
        kErrorCode_InvalidState = 1
    };

    enum SeekMode {
        kSeekMode_Set = 0,
        kSeekMode_Cur = 1,
        kSeekMode_End = 2
    };
}

namespace BSResource {
    enum ErrorCode {
        kNone = 0
    };

    enum SeekMode {
        kSeekSet = 0,
        kSeekCur = 1,
        kSeekEnd = 2
    };

    class Stream {
    public:
        virtual ~Stream();
        virtual void vfunc1();
        virtual void vfunc2();
        virtual void vfunc3();
        virtual void vfunc4();
        virtual void vfunc5();
        virtual void vfunc6();
        virtual void vfunc7();
        virtual void vfunc8();
        virtual ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& arNewPos) const;
    };
}

namespace BSScript {
    class IStore {
    public:
        virtual ~IStore();
        virtual void vfunc1();
        virtual void vfunc2();
        virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const = 0;
        virtual void vfunc4();
        virtual void vfunc5();
        virtual void vfunc6();
        virtual void vfunc7();
        virtual void vfunc8();
        virtual bool IsOpen() const;
        virtual bool IsGood() const;
        virtual bool HasError() const;

        uint8_t pad08[0x18];
    };
}

namespace GameScript {
    class Store : public BSScript::IStore {
    public:
        virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;

        mutable unsigned __int64 ulCurPos;
        BSResource::Stream* spStream;
        const char* sResourceName;
        bool bOpen;
        bool bGood;
    };
}

// src: PC_PDB_2019 0x1413584c0
BSStorageDefs::ErrorCode GameScript::Store::Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const {
    BSStorageDefs::ErrorCode eResult = BSStorageDefs::kErrorCode_InvalidState;
    if (IsOpen() && IsGood() && !HasError()) {
        BSResource::SeekMode eMode = BSResource::kSeekCur;
        switch (aeSeekMode) {
        case BSStorageDefs::kSeekMode_Set:
            eMode = BSResource::kSeekSet;
            break;
        case BSStorageDefs::kSeekMode_End:
            eMode = BSResource::kSeekEnd;
            break;
        default:
            break;
        }
        if (spStream->DoSeek(aiOffset, eMode, ulCurPos) == BSResource::kNone) {
            eResult = BSStorageDefs::kErrorCode_None;
        }
    }
    return eResult;
}
}   // namespace ns_GameScript_Store_Seek

// @f4 0x141358560
namespace ns_GameScript_Store_Read {
// src: PDB 1.10.155 GameScript::Store::Read
// Read: GameScript::Store::Read (virtual function slot 4)

void memset_2(void* dst, int val, size_t count);

namespace BSStorageDefs {
    enum ErrorCode : int {
        NONE = 0,
        PARAM_ERROR = 1,
        NOTSUPPORTED = 2
    };
    enum SeekMode : int {
        BEGIN = 0,
        CUR = 1,
        END = 2
    };
}

namespace BSResource {
    struct Stream {
        virtual ~Stream() = 0;
        virtual int DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual uint64_t DoGetKey() = 0;
        virtual int DoGetInfo(void*) = 0;
        virtual void DoClone(void*) = 0;
        virtual int DoRead(void* pBuffer, uint64_t uiNumBytes, uint64_t* puiBytesRead) = 0;

        uint32_t uiTotalSize; // +0x08
        uint32_t uiFlags;     // +0x0C
    };
}

namespace GameScript {
    struct Store {
        virtual ~Store() = 0;                                                               // slot 0
        virtual size_t GetSize() = 0;                                                       // slot 1
        virtual size_t GetPosition() = 0;                                                   // slot 2
        virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) = 0;        // slot 3
        virtual BSStorageDefs::ErrorCode Read(size_t auiNumBytes, uint8_t *aucBytes); // slot 4 // src: PDB 1.10.155
        virtual BSStorageDefs::ErrorCode Write(size_t, const uint8_t *) = 0;                // slot 5
        virtual bool Open(const char *) = 0;                                                // slot 6
        virtual void Close() = 0;                                                           // slot 7
        virtual const void* StoreName() = 0;                                                // slot 8
        virtual bool GetIsOpen() = 0;                                                       // slot 9
        virtual bool GetIsGood() = 0;                                                       // slot 10
        virtual bool GetIsEOS() = 0;                                                        // slot 11

        char pad08[0x18];                  // +0x08 (BSStorage)
        uint64_t ulCurPos;                 // +0x20
        BSResource::Stream* spStream;      // +0x28
        void* sResourceName;               // +0x30
        bool bOpen;                        // +0x38
        bool bGood;                        // +0x39
    };
}

BSStorageDefs::ErrorCode GameScript::Store::Read(size_t auiNumBytes, uint8_t *aucBytes) {
    if (auiNumBytes != 0) {
        memset_2(aucBytes, 0, auiNumBytes);
        BSStorageDefs::ErrorCode error = (BSStorageDefs::ErrorCode)(this->GetIsEOS() != 0);
        if (error == BSStorageDefs::NONE) {
            size_t bytesReadTotal = 0;
            do {
                BSResource::Stream* stream = this->spStream;
                uint64_t bytesRead = 0;
                if ((stream->uiFlags & 1) != 0 || stream->DoRead(&aucBytes[bytesReadTotal], auiNumBytes, &bytesRead) != 0) {
                    this->bGood = false;
                }
                this->ulCurPos += bytesRead;
                bytesReadTotal += bytesRead;
                auiNumBytes -= bytesRead;
            } while (auiNumBytes != 0 && !this->GetIsEOS());

            if (!this->GetIsGood() || auiNumBytes != 0) {
                return (BSStorageDefs::ErrorCode)1;
            }
            return BSStorageDefs::NONE;
        }
        return error;
    }
    return BSStorageDefs::NONE;
}
}   // namespace ns_GameScript_Store_Read

// @f4 0x141358650
namespace ns_GameScript_ConvertObjNameToPath {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class ScrapHeap {
public:
    void* Allocate(size_t a_size, size_t a_alignment);
    void Deallocate(void* a_mem);
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    ScrapHeap* GetThreadScrapHeap();
};

class BSFixedString {
public:
    BSFixedString& operator=(const char* apString);
    void* pData;
};

namespace BSResource {
    unsigned int QPathSeparator();
}

namespace GameScript {
    namespace {
        // src: PC_PDB_2019 0x141358650
        void ConvertObjNameToPath(const char* asObjName, BSFixedString& arsObjPath) {
            const char* colon = strchr(asObjName, ':');
            if (colon) {
                const uint32_t len = static_cast<uint32_t>(strlen(asObjName));
                char* buf = static_cast<char*>(MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(len + 1, 8));
                strcpy_s(buf, len + 1, asObjName);
                for (char* p = buf + (colon - asObjName); p; p = strchr(p, ':')) {
                    *p = static_cast<char>(BSResource::QPathSeparator());
                }
                arsObjPath = buf;
                MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(buf);
            } else {
                arsObjPath = asObjName;
            }
        }
    }
}
}   // namespace ns_GameScript_ConvertObjNameToPath

// @f4 0x141358990
namespace ns_GameScript_LoadScriptFromFullFilename {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

void BSFixedString_ctor(void*);
void GameScript_ConvertObjPathToName(void*, void*);
const char* BSFixedString_QString(void*);
void BSFixedString_dtor(void*);

struct RefObject {
    void** vtbl;
    uint32_t pad;
};

void GameScript_LoadScriptFromFullFilename(void* self, void* other)
{
    uint64_t name;
    RefObject* out;
    BSFixedString_ctor(&name);
    GameScript_ConvertObjPathToName(self, &name);
    if (_stricmp(BSFixedString_QString(&name), "ScriptArchiveOrder") != 0)
    {
        out = 0;
        (*(void(***)(void*, void*, RefObject**))other)[8](other, &name, &out);
        RefObject* obj = out;
        if (obj)
        {
            if (_InterlockedDecrement((long*)((uint8_t*)obj + 8)) == 0)
            {
                ((void(*)(RefObject*, int))obj->vtbl[0])(obj, 1);
            }
        }
    }
    BSFixedString_dtor(&name);
}
}   // namespace ns_GameScript_LoadScriptFromFullFilename

// @f4 0x141358a20
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_65_BGSGameScriptStore {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_65_BGSGameScriptStore(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_65_BGSGameScriptStore

// @f4 0x141358ab0
namespace ns_BSScript_IStore_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSStorage_dtor(void* object);

namespace BSScript
{
// src: RTTI (BSScript::IStore, vtable slot 0 is its scalar deleting destructor)
	class IStore
	{
	public:
		virtual ~IStore() { BSStorage_dtor(this); }

		void* BSScript_IStore_scalar_deleting_dtor(unsigned int flags);
	};

	void* IStore::BSScript_IStore_scalar_deleting_dtor(unsigned int flags)
	{
		this->IStore::~IStore();
		if (flags & 1) {
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
		}
		return this;
	}
}
}   // namespace ns_BSScript_IStore_scalar_deleting_dtor

// @f4 0x141358b10
namespace ns_GameScript_Store_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_Store_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_Store_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_Store_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_Store_scalar_deleting_dtor

// @f4 0x141358b70
namespace ns_GameScript_Store_GetIsGood {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
    uint8_t unk39;
};

unsigned int GameScript_Store_GetIsGood(UnkObject* self) {
    return self->unk39;
}
}   // namespace ns_GameScript_Store_GetIsGood

// @f4 0x141358b80
namespace ns_GameScript_Store_GetIsOpen {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

unsigned int GameScript_Store_GetIsOpen(UnkObject* self) {
    return self->unk38;
}
}   // namespace ns_GameScript_Store_GetIsOpen

// @f4 0x141358b90
namespace ns_GameScript_Store_StoreName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* GameScript_Store_StoreName(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_GameScript_Store_StoreName

// @f4 0x141358ba0
namespace ns_BSScript_IStore_Write {
// Returns the fixed value 0x2; what the value means is not known yet.
int BSScript_IStore_Write()
{
    return 0x2;
}
}   // namespace ns_BSScript_IStore_Write

// @f4 0x142ad47e0
namespace ns_init_GameScript_kScriptID {
extern unsigned char GameScript_kScriptID[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_GameScript_kScriptID()
{
    BSResource_ID_ctor_char_BSResourceID(GameScript_kScriptID, ".pex");
}
}   // namespace ns_init_GameScript_kScriptID

// @f4 0x142ad4800
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptStore;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptStore, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore

// @f4 0x142ad4830
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptStore[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptStore, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore

// @f4 0x142ad4860
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptStore;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptStore, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore

// @f4 0x142ad4890
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptStore {
struct FixedString
{
    const char* entry;
};

extern FixedString sStateVarNameC_BGSGameScriptStore;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore();
void atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptStore()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptStore, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptStore

// @f4 0x142ad48c0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptStore[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptStore, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore

// @f4 0x142bf7ae0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptStore;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptStore);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore

// @f4 0x142bf7af0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptStore;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptStore);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore

// @f4 0x142bf7b00
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptStore;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptStore);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore

// @f4 0x142bf7b10
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptStore;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptStore);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore

// @f4 0x142bf7b20
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptStore;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptStore);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore
