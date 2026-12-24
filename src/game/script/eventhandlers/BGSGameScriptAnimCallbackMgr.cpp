// Functions of game/script/eventhandlers/BGSGameScriptAnimCallbackMgr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <memory>
#include "BSFixedString.h"
#include <string.h>
#include <stddef.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"

// @f4 0x1412c8d80
namespace ns_GameScript_Internal_LatentAnimationCallback_Load {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
	{
		T* newPtr = a_rhs.ptr;
		T* old = ptr;
		if (newPtr != old) {
			if (newPtr)
				newPtr->IncRef();
			ptr = newPtr;
			if (old)
				old->DecRef();
		}
		return *this;
	}

	T* ptr;
};

class IStorage
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int32_t Read(uint32_t a_size, void* a_buffer);  // 20
};

struct GlobalData
{
	uint8_t                         unk00;
	uint8_t                         unk01[0xAF];
	BSTSmartPointer<RefCountedBase> unkB0;  // B0
};

extern GlobalData* BSTSingletonSDMBase_pinstanceS_45;

class Loader
{
public:
	bool GameScript_Internal_LatentAnimationCallback_Load(IStorage* a_storage);

	uint32_t                        unk00;  // 00
	uint32_t                        unk04;  // 04
	uint32_t                        unk08;  // 08
	BSTSmartPointer<RefCountedBase> unk10;  // 10
};

bool Loader::GameScript_Internal_LatentAnimationCallback_Load(IStorage* a_storage)
{
	bool result;
	uint32_t first;
	if (a_storage->Read(4, &first) == 0) {
		unk04 = first;
		uint32_t second;
		if (a_storage->Read(4, &second) == 0) {
			unk08 = second;
			result = true;
		} else {
			result = false;
		}
	} else {
		result = false;
	}
	unk10 = BSTSingletonSDMBase_pinstanceS_45->unkB0;
	return result;
}
}   // namespace ns_GameScript_Internal_LatentAnimationCallback_Load

// @f4 0x1412c9100
namespace ns_GameScript_Internal_AnimationEventCallback_Save {
struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
        void* data;
    };
};

namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    enum SeekMode { kBegin, kCurrent, kEnd };

    class StreamBuffer
    {
    public:
        template <class T>
        void Write(const T& value)
        {
            memcpy(current, &value, sizeof(T));
            current += sizeof(T);
        }

    private:
        size_t capacity;
        MemoryManager::AutoScrapBuffer buffer;
        unsigned char* current;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result;
        if (useStreamBuffer && streamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess)
                streamBuffer->Write(value);
        } else {
            result = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> streamBuffer;
    bool useStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return ptr; }
private:
    T* ptr;
};

namespace BSScript
{
    class Object;
    struct IHandleReaderWriter;

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual bool SaveGame(BSStorage&, const IHandleReaderWriter&, bool) = 0;
        virtual bool LoadGame(const BSStorage&, const IHandleReaderWriter&, bool&, bool&) = 0;
        virtual void SaveVersionMismatch(BSStorage&) = 0;
        virtual unsigned short GetLoadVersion() const = 0;
        virtual void CleanupSave() = 0;
        virtual void CleanupLoad() = 0;
        virtual void DropAllRunningData() = 0;
        virtual uint64_t GetSaveHandleForObject(const Object*) const = 0;
    };
}

namespace GameScript
{
    namespace Internal
    {
        class AnimationEventCallback : public BSIntrusiveRefCounted
        {
        public:
            bool Save(const BSScript::IVMSaveLoadInterface& vm, BSStorage& storage) const;
        private:
            BSTSmartPointer<BSScript::Object> object;
        };

        // src: PC_PDB_2019 0x1412c9100
        bool AnimationEventCallback::Save(const BSScript::IVMSaveLoadInterface& vm, BSStorage& storage) const
        {
            return storage.Write(vm.GetSaveHandleForObject(object.get())) == BSStorageDefs::kSuccess;
        }
    }
}
}   // namespace ns_GameScript_Internal_AnimationEventCallback_Save

// @f4 0x1412c92d0
namespace ns_GameScript_Internal_AnimationEventCallback_DumpEventInformationToLog {
// The object that owns the cached script error.  src: reasoned name
struct ScriptOwner {
    char pad00[8];   // 0x00
    void* state;     // 0x08
};

// The two values captured by the cached error's message callback.  src: reasoned name
struct ErrorCapture {
    void* request;       // 0x00
    ScriptOwner* owner;  // 0x08
};

// The cached error message object: a vtable, the captured values and the text.  src: RTTI
struct CachedErrorMessage {
    void* vtable;           // 0x00
    ErrorCapture* capture;  // 0x08
    void* text;             // 0x10
};

extern "C" void* BSScript_Object_GetHandle(void* state);
extern "C" int BSFixedString_QLength(void* value);
extern "C" bool BSScript_IsTypeOrParentType(void* left, void* right);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* message);
extern "C" void BSFixedString_ctor_void(void* text);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* sink, void* message, uint32_t flags);
extern "C" void BSFixedString_dtor(void* object);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* message);
extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_vftable[];

// Emits a cached script error for the request when the owner's state belongs to
// the expected object.  src: reasoned name
void GameScript_Internal_AnimationEventCallback_DumpEventInformationToLog(ScriptOwner* self, void* request, void* expected, void* value, void* sink)
{
    if (self->state == NULL)
        return;

    if (BSScript_Object_GetHandle(self->state) != expected)
        return;

    if (BSFixedString_QLength(value) != 0) {
        if (!BSScript_IsTypeOrParentType(value, self->state))
            return;
    }

    ErrorCapture capture;
    capture.request = request;
    capture.owner = self;

    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_vftable;
    message.capture = &capture;
    BSFixedString_ctor_void(&message.text);

    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(sink, &message, 0);

    BSFixedString_dtor(&message.text);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameScript_Internal_AnimationEventCallback_DumpEventInformationToLog

// @f4 0x1412c9770
namespace ns_GameScript_Internal_CallbackList_Save {
// src: PC_PDB_2019 0x141b41fe0 (BSFixedString::QString)
const char* BSFixedString_QString(const BSFixedString* string);

// src: PC_PDB_2019 (base of BSStorage and CallbackList)
class BSIntrusiveRefCounted {
    unsigned int refCount; // src: reasoned from the intrusive reference count
};

namespace BSStorageDefs {
    // src: PC_PDB_2019 (BSStorage::PrepareStreamBuffer)
    enum ErrorCode {
        kSuccess = 0 // src: reasoned from the success checks
    };

    enum SeekMode : int; // src: PC_PDB_2019 (BSMemStorage::Seek)

    // src: PC_PDB_2019 (BSStorage::upStreamBuffer)
    class StreamBuffer {
    public:
        // src: reasoned from the stream buffer's byte copy
        void WriteBytes(const char* bytes, unsigned int length)
        {
            if (length != 0) {
                memcpy_s(cursor, capacity - (cursor - buffer), bytes, length);
                cursor += length;
            }
        }

        // src: reasoned from the buffer's typed writes
        template <class T>
        void Write(T value)
        {
            *reinterpret_cast<T*>(cursor) = value;
            cursor += sizeof(T);
        }

    private:
        // src: reasoned from the buffer bounds and write position
        unsigned char* buffer;
        size_t capacity;
        unsigned char* cursor;
    };
}

// src: PC_PDB_2019 (CallbackList::Save storage parameter)
class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const; // src: PC_PDB_2019 (BSSystemFileStorage::GetSize)
    virtual size_t GetPosition() const; // src: reasoned from the storage interface
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode mode) const; // src: PC_PDB_2019 (BSMemStorage::Seek)
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* destination) const; // src: PC_PDB_2019 (BSMemStorage::Read)
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* source); // src: PC_PDB_2019 (BSMemStorage::Write)

    template <class T>
    BSStorageDefs::ErrorCode Write(T value); // src: PC_PDB_2019 0x1404447e0

    // src: reasoned from the storage's optional stream buffer
    bool HasStreamBuffer() const { return UseStreamBuffer && upStreamBuffer.get(); }
    BSStorageDefs::StreamBuffer& GetStreamBuffer() { return *upStreamBuffer; }

    BSStorageDefs::ErrorCode ReserveStreamBuffer(size_t size) { return PrepareStreamBuffer(size); }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size); // src: PC_PDB_2019 0x140466520

private:
    // src: PC_PDB_2019 (BSStorage layout)
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript {
    class IVMSaveLoadInterface; // src: PC_PDB_2019 (CallbackList::Save interface parameter)
}

namespace GameScript {
namespace Internal {
    // src: PC_PDB_2019 0x1412c8c60
    class LatentAnimationCallback {
    public:
        bool Save(BSStorage& arkStorage) const;
    };
}
}

// src: PC_PDB_2019 (CallbackList::kLatentCallbacks element type)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    bool operator!() const { return pointer == 0; }
    T* operator->() const { return pointer; }

private:
    T* pointer; // src: reasoned from the stored callback pointer
};

// src: PC_PDB_2019 (CallbackList::kLatentCallbacks)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; } // src: reasoned from the element count
    const T* GetData() const { return static_cast<const T*>(data); }
};

namespace GameScript {
    // src: PC_PDB_2019 (event-map traversal at 0x1412ce090)
    struct SaveMapFunctor {
        bool succeeded;
        BSStorage& storage;
        const BSScript::IVMSaveLoadInterface& saveLoadInterface;
    };

    // src: reasoned from the event callback table's count and traversal
    struct EventCallbackTable {
        unsigned int GetSize() const { return capacity - freeCount; }

        unsigned int lastFree;
        unsigned int capacity;
        unsigned int freeCount;
        unsigned int availableIndex;
        const void* sentinel;
        void* allocatorData;
        void* entries;
    };

    // src: PC_PDB_2019 0x1412ce090 (BSTScatterTableBase::ForEachImpl)
    void BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_3(const EventCallbackTable* table, SaveMapFunctor& callback);

namespace Internal {
    // src: PC_PDB_2019 (CallbackList layout)
    class CallbackList : public BSIntrusiveRefCounted {
    public:
        bool Save(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const;

    private:
        unsigned int uiSenderFormID;
        BSFixedString sEventName;
        typedef BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> LatentCallbackPtr;
        BSTArray<LatentCallbackPtr, BSTArrayHeapAllocator> kLatentCallbacks;

        // src: reasoned from the offset of the scatter table within kEventCallbacks
        struct EventCallbackMap {
            void* entryStorage;
            EventCallbackTable table;
        } kEventCallbacks;
    };
}
}

// src: PC_PDB_2019 0x1412c9770
bool GameScript::Internal::CallbackList::Save(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const
{
    {
        const char* eventName = BSFixedString_QString(&sEventName);
        const unsigned int eventNameLength = eventName ? static_cast<unsigned int>(strlen(eventName)) : 0;
        if (arkStorage.HasStreamBuffer()) {
            if (arkStorage.ReserveStreamBuffer(sizeof(eventNameLength) + eventNameLength) != BSStorageDefs::kSuccess) {
                goto writeFailed;
            }
            BSStorageDefs::StreamBuffer& streamBuffer = arkStorage.GetStreamBuffer();
            const unsigned int length = eventName ? static_cast<unsigned int>(strlen(eventName)) : 0;
            streamBuffer.Write(length);
            streamBuffer.WriteBytes(eventName, length);
        } else {
            if (arkStorage.Write(eventNameLength) != BSStorageDefs::kSuccess) {
                goto writeFailed;
            }
            if (eventNameLength != 0 &&
                arkStorage.Write(eventNameLength, reinterpret_cast<const unsigned char*>(eventName)) != BSStorageDefs::kSuccess) {
                goto writeFailed;
            }
        }

        const unsigned int latentCount = kLatentCallbacks.GetSize();
        if (arkStorage.HasStreamBuffer()) {
            if (arkStorage.ReserveStreamBuffer(sizeof(latentCount)) != BSStorageDefs::kSuccess) {
                goto writeFailed;
            }
            arkStorage.GetStreamBuffer().Write(latentCount);
        } else if (arkStorage.Write(sizeof(latentCount), reinterpret_cast<const unsigned char*>(&latentCount)) != BSStorageDefs::kSuccess) {
            goto writeFailed;
        }

        const unsigned int callbackCount = kLatentCallbacks.GetSize();
        const LatentCallbackPtr* first = nullptr;
        if (callbackCount != 0) {
            first = kLatentCallbacks.GetData();
        }

        const LatentCallbackPtr* end = nullptr;
        if (callbackCount != 0) {
            end = kLatentCallbacks.GetData() + callbackCount;
        }
        for (const LatentCallbackPtr* callback = first; callback != end; ++callback) {
            if (!*callback || !(*callback)->Save(arkStorage)) {
                goto writeFailed;
            }
        }

        if (arkStorage.Write(kEventCallbacks.table.GetSize()) != BSStorageDefs::kSuccess) {
            goto writeFailed;
        }

        SaveMapFunctor callbackSaveFunctor = {true, arkStorage, akSaveLoadInterface};
        BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_3(&kEventCallbacks.table, callbackSaveFunctor);
        return callbackSaveFunctor.succeeded;
    }

// Q14: Keep a shared failure exit for buffered writes, direct writes, and callback saves.
writeFailed:
    return false;
}
}   // namespace ns_GameScript_Internal_CallbackList_Save

// @f4 0x1412c9ed0
namespace ns_GameScript_Internal_CallbackList_DumpEventInformationToLog {
uint64_t BSTScatterTableBase_ForEachImpl_lambda_ef3d62ce(uint64_t, uint64_t);

uint64_t GameScript_Internal_CallbackList_DumpEventInformationToLog(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    localState1.value2 = arg3;
    localState1.value3 = arg4;
    localState1.value4 = arg5;
    const uint64_t callResult1 = BSTScatterTableBase_ForEachImpl_lambda_ef3d62ce((arg1 + 0x30), reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace ns_GameScript_Internal_CallbackList_DumpEventInformationToLog

// @f4 0x1412ca100
namespace ns_GameScript_Internal_AnimationCallbacks_ProcessEvent {
struct AnimationCallback {
    virtual ~AnimationCallback() throw();
    volatile long references;
};

struct CallbackName {
    char reserved[8];
    const void* name;
};

struct AnimationCallbackManager;
extern AnimationCallbackManager* BSTSingletonSDMBase_pinstanceS_310;

void GameScript_AnimCallbackMgr_ProcessAnimationEvent(AnimationCallbackManager* manager, AnimationCallback* const* callback, const void* const* name) throw();

int GameScript_Internal_AnimationCallbacks_ProcessEvent(AnimationCallback* callback, const CallbackName* registration) {
    AnimationCallback* const retained = callback;
    if (callback)
        _InterlockedIncrement(&callback->references);
    GameScript_AnimCallbackMgr_ProcessAnimationEvent(BSTSingletonSDMBase_pinstanceS_310, &retained, &registration->name);
    if (callback) {
        if (_InterlockedDecrement(&callback->references) == 0)
            delete callback;
    }
    return 0;
}
}   // namespace ns_GameScript_Internal_AnimationCallbacks_ProcessEvent

// @f4 0x1412ca670
namespace ns_GameScript_Internal_AnimationCallbacks_RemoveAllEvents {
// A script object smart pointer; the intrusive pointer is its first field.  // src: PDB 1.10.155
struct ObjectSmartPointer {
    void* pPtr;
};

// The callback scatter table begins at offset 0x18.  // src: PDB 1.10.155
struct AnimationCallbacks {
    char pad0[0x18];
    char kCallbackList;
};

void BSScript_Object_IncRef(void* pObject);                       // BSScript::Object::IncRef  // src: PDB 1.10.155
unsigned int BSScript_Object_DecRef(void* pObject);               // BSScript::Object::DecRef  // src: PDB 1.10.155
void BSScript_Object_dtor(void* pObject);                       // BSScript::Object::~Object  // src: PDB 1.10.155
void BSTScatterTableBase_ConditionalRemoveImpl_GameScript_CleanupListFunctor(void* table, const void* functor);     // ConditionalRemoveImpl  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool release); // MemoryManager::Deallocate  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// GameScript::Internal::AnimationCallbacks::RemoveAllEvents  // src: PDB 1.10.155
void GameScript_Internal_AnimationCallbacks_RemoveAllEvents(AnimationCallbacks* thisPtr, const ObjectSmartPointer* aspTargetObj)
{
    void* pPtr = aspTargetObj->pPtr;
    void* cleanupFunctor = pPtr;

    if (pPtr != nullptr)
        BSScript_Object_IncRef(pPtr);

    BSTScatterTableBase_ConditionalRemoveImpl_GameScript_CleanupListFunctor(&thisPtr->kCallbackList, &cleanupFunctor);

    if (pPtr != nullptr && BSScript_Object_DecRef(pPtr) == 0)
    {
        BSScript_Object_dtor(pPtr);

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
    }
}
}   // namespace ns_GameScript_Internal_AnimationCallbacks_RemoveAllEvents

// @f4 0x1412caa50
namespace ns_GameScript_Internal_AnimationCallbacks_Save {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

struct StreamBuffer
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint32_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const void* data);   // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue)
    {
        BSStorageDefs::ErrorCode error;
        if (UseStreamBuffer && upStreamBuffer)
        {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == BSStorageDefs::kNone)
            {
                StreamBuffer* b = upStreamBuffer;
                *b->cursor = akValue;
                b->cursor += 1;
            }
        }
        else
        {
            error = Write(sizeof(T), &akValue);
        }
        return error;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    char pad08[8];
    StreamBuffer* upStreamBuffer;     // 0x10
    bool UseStreamBuffer;                       // 0x18
};

namespace BSScript { class IVMSaveLoadInterface; }

namespace GameScript {
bool WriteFormIDToSave(BSStorage& arkStorage, unsigned int auiFormID);

namespace Internal {

struct SaveMapFunctor_1412caa50
{
    bool bSuccess;                                  // 0x00
    BSStorage* pStorage;                            // 0x08
    const BSScript::IVMSaveLoadInterface* pInterface;   // 0x10
};

// BSTScatterTableBase<...BSFixedString, BSTSmartPointer<CallbackList>...>
struct CallbackTableBase
{
    uint32_t pad00;
    uint32_t uiCapacity;                            // 0x04
    uint32_t uiFreeCount;                           // 0x08
    uint32_t pad0c;
    void* pSentinel;                                // 0x10
    uint64_t pad18;
    void* pEntries;                                 // 0x20

    uint32_t size() const { return uiCapacity - uiFreeCount; }
    void ForEach(SaveMapFunctor_1412caa50& arFunctor) const { BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_4(arFunctor); }
    // ForEachImpl<GameScript::`anonymous namespace'::SaveMapFunctor<...> >
    void BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_4(SaveMapFunctor_1412caa50& arFunctor) const;
};

struct CallbackMapHead { uint64_t pad; };

// BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList>, BSTDefaultScatterTable>
struct CallbackMap : CallbackMapHead, CallbackTableBase
{
};

class AnimationCallbacks
{
public:
    bool Save(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const;

    char pad00[0xc];
    unsigned int uiFormID;                          // 0x0c
    CallbackMap kCallbackList;            // 0x10
};

// src: PC_PDB_2019 0x1412caa50
bool AnimationCallbacks::Save(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const
{
    if (WriteFormIDToSave(arkStorage, uiFormID))
    {
        uint32_t count = kCallbackList.size();
        if (arkStorage.Write(count) == BSStorageDefs::kNone)
        {
            SaveMapFunctor_1412caa50 kfunctor;
            kfunctor.bSuccess = true;
            kfunctor.pStorage = &arkStorage;
            kfunctor.pInterface = &akSaveLoadInterface;
            kCallbackList.ForEach(kfunctor);
            return kfunctor.bSuccess;
        }
    }
    return false;
}

}
}
}   // namespace ns_GameScript_Internal_AnimationCallbacks_Save

// @f4 0x1412caef0
namespace ns_GameScript_Internal_AnimationCallbacks_DumpEventInformationToLog {
uint64_t BSTScatterTableBase_ForEachImpl_lambda_29f1d852(uint64_t, uint64_t);

uint64_t GameScript_Internal_AnimationCallbacks_DumpEventInformationToLog(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    localState1.value2 = arg3;
    localState1.value3 = arg4;
    localState1.value4 = arg5;
    const uint64_t callResult1 = BSTScatterTableBase_ForEachImpl_lambda_29f1d852((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace ns_GameScript_Internal_AnimationCallbacks_DumpEventInformationToLog

// @f4 0x1412cbbf0
namespace ns_GameScript_AnimCallbackMgr_DumpEventInformationToLog {
struct BSString {
    char buf[0x40];
    char* data;
    uint32_t size;
    uint32_t cap;
};

struct Functor {
    void* vft;
    void** pArg;
    uint64_t f10;
};

struct Args {
    BSString* str;
    uint64_t a3;
    uint64_t a4;
    void* a5;
};

extern "C" {
extern void* string_1048;
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_vftable;
void __fastcall BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(BSString* s, void* fmt, void* a2);
void __fastcall BSScript_ICachedErrorMessage_ctor(Functor* fn);
void __fastcall BSFixedString_ctor_void(uint64_t* s);
void __fastcall BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* a5, Functor* fn, uint32_t z);
void __fastcall BSFixedString_dtor(uint64_t* s);
void __fastcall BSScript_ICachedErrorMessage_dtor(Functor* fn);
void __fastcall BSTScatterTableBase_ForEachImpl_lambda_c20c7763(void* map, Args* args);
}

class AnimCallbackMgr {
public:
    uint32_t f00;
    BSSpinLock lock;
    uint32_t f0c;
    uint64_t f10;
    uint64_t map[4];

    void __fastcall DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5);
};

// src: PC_PDB_2019 0x1412cbbf0
void __fastcall AnimCallbackMgr::DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5) {
    BSString str;
    str.data = 0;
    str.size = 0;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(&str, &string_1048, a2);
    {
        void* argCopy = a2;
        Functor fn;
        BSScript_ICachedErrorMessage_ctor(&fn);
        fn.vft = &BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_vftable;
        fn.pArg = &argCopy;
        BSFixedString_ctor_void(&fn.f10);
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(a5, &fn, 0);
        BSFixedString_dtor(&fn.f10);
        BSScript_ICachedErrorMessage_dtor(&fn);
    }
    BSAutoLock<BSSpinLock> guard(lock);
    Args args;
    args.str = &str;
    args.a3 = a3;
    args.a4 = a4;
    args.a5 = a5;
    BSTScatterTableBase_ForEachImpl_lambda_c20c7763(map, &args);
}
}   // namespace ns_GameScript_AnimCallbackMgr_DumpEventInformationToLog

// @f4 0x1412cc130
namespace ns_GameScript_GetEventSources {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void AnimationSystemUtils_GetEventSourcePointersFromGraph_BGSGameScriptAnimCallbackMgr(void* self, void* arg);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[8];
    uint32_t unk18;
};

extern "C" void GameScript_GetEventSources(uint32_t id, Cls* self)
{
    if (self->unk08 != nullptr) {
        BSScrapArrayAllocator_Deallocate(self);
        self->unk18 = 0;
    }
    void* obj = TESForm_GetFormByNumericID(id);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x198 / 8])(obj);
        if (r != nullptr) {
            AnimationSystemUtils_GetEventSourcePointersFromGraph_BGSGameScriptAnimCallbackMgr(obj, self);
        }
    }
}
}   // namespace ns_GameScript_GetEventSources

// @f4 0x1412cc1a0
namespace ns_GameScript_SendEventFunctor {
void GameScript_Internal_AnimationEventCallback_Send(void* ptr);

int32_t GameScript_SendEventFunctor(void* unused, const void** value)
{
    if (*value != nullptr)
        GameScript_Internal_AnimationEventCallback_Send(const_cast<void*>(*value));
    return 1;
}
}   // namespace ns_GameScript_SendEventFunctor

// @f4 0x1412cc1d0
namespace ns_GameScript_GraphDeadFunctor {
void GameScript_Internal_AnimationEventCallback_SendGraphDead(void* ptr);

int32_t GameScript_GraphDeadFunctor(void* unused, const void** value)
{
    if (*value != nullptr)
        GameScript_Internal_AnimationEventCallback_SendGraphDead(const_cast<void*>(*value));
    return 1;
}
}   // namespace ns_GameScript_GraphDeadFunctor

// @f4 0x1412cc220
namespace ns_lambda_3dbd811f_operator_call {
// src: PC_PDB_2019 0x1412cc220
// <lambda>::operator()(BSFixedString& arMessage) from Game/Script/EventHandlers/BGSGameScriptAnimCallbackMgr.cpp:
// builds the "is registered for animation event" debug line for one script registration.

extern const char string_2[];   // ""
extern const char string_1047[];   // "%s%s is registered for animation event %s coming from %s (%08X)"

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    const char* pData;
};

namespace BSScript
{
class Object
{
public:
    void CastToString(char* apBuffer, unsigned int auiBufferSize, bool abQuoteStrings) const;
};
}

// src: PC_PDB_2019 (TESForm vtable slot 58 is GetFormEditorID). Only the slot this function calls is named;
// the earlier slots keep the layout.
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;
};

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol, the in-place buffer allocation policy)
class FixedLengthMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>): fixed buffer, then the string fields
template <class T, int N, class Pol>
class BSStringT : public Pol
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    int SPrintF(const T* apFormat, ...);
    const T* c_str() const { return pString ? pString : string_2; }

    T Buffer[N];        // 000
    T* pString;         // 400
    uint16_t sLen;      // 408
    uint16_t sMaxLen;   // 40a
};

// The script object registered for an animation event of a form.
struct AnimEventRegistration
{
    void* pOwner;                       // 00
    BSScript::Object* pObject;          // 08
    unsigned int uiFormID;              // 10
    BSFixedString strEventName;         // 18
};

// The lambda's captures: the line prefix by value, the registration by reference.
struct AnimEventRegistrationPrinter
{
    const char* pPrefix;                        // 00
    const AnimEventRegistration* pRegistration; // 08

    void operator()(BSFixedString& arMessage) const;
};

// src: PC_PDB_2019 0x1412cc220
void AnimEventRegistrationPrinter::operator()(BSFixedString& arMessage) const
{
    char buffer[1024];
    pRegistration->pObject->CastToString(buffer, 1024, false);
    TESForm* pForm = TESForm::GetFormByNumericID(pRegistration->uiFormID);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> message;
    const char* pobjName = pForm ? pForm->GetFormEditorID() : "<null form>";
    const char* pEventName = pRegistration->strEventName.QString();
    message.SPrintF(string_1047, pPrefix, buffer, pEventName,
                    pobjName, pRegistration->uiFormID);
    arMessage = message.c_str();
}
}   // namespace ns_lambda_3dbd811f_operator_call

// @f4 0x1412cc340
namespace ns_lambda_ef3d62ce_operator_call {
void GameScript_Internal_AnimationEventCallback_DumpEventInformationToLog(char*, char*, char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_ef3d62ce_operator_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value5 = *reinterpret_cast<char**>(arg0);
        GameScript_Internal_AnimationEventCallback_DumpEventInformationToLog(value1, value5, value4, value3, value2);
    }
    return 1;
}
}   // namespace ns_lambda_ef3d62ce_operator_call

// @f4 0x1412cc390
namespace ns_lambda_8a637895_operator_call {
void BSTEventSource_BSAnimationGraphEvent_RegisterSink(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_8a637895_operator_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        BSTEventSource_BSAnimationGraphEvent_RegisterSink(arg1, value1);
    }
    return 1;
}
}   // namespace ns_lambda_8a637895_operator_call

// @f4 0x1412cc3d0
namespace ns_lambda_b2911cc2_operator_call {
void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_b2911cc2_operator_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        BSTEventSource_BSAnimationGraphEvent_UnregisterSink(arg1, value1);
    }
    return 1;
}
}   // namespace ns_lambda_b2911cc2_operator_call

// @f4 0x1412cc420
namespace ns_lambda_5a78c154_operator_call {
// Applies the operation to the argument.  src: reasoned name
extern "C" void BSTEventSource_BSAnimationGraphEvent_RegisterSink(void* a1, void* a2);

// The operation's arguments.  src: reasoned name
struct Args
{
    unsigned char* m_p0;  // 0x00
    void* m_p8;           // 0x08
};

// Runs the operation when an argument is present.
// src: reasoned name
int lambda_5a78c154_operator_call(Args* a1, void* a2)
{
    if (a2 != NULL)
    {
        *a1->m_p0 = 1;
        BSTEventSource_BSAnimationGraphEvent_RegisterSink(a2, a1->m_p8);
    }
    return 1;
}
}   // namespace ns_lambda_5a78c154_operator_call

// @f4 0x1412cc480
namespace ns_lambda_29f1d852_operator_call {
void BSTScatterTableBase_ForEachImpl_lambda_ef3d62ce(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_29f1d852_operator_call(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        out1.f0 = value2;
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f8 = value3;
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f10 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f18 = value5;
        BSTScatterTableBase_ForEachImpl_lambda_ef3d62ce((value1 + 0x30), &out1);
    }
    return 1;
}
}   // namespace ns_lambda_29f1d852_operator_call

// @f4 0x1412cc4e0
namespace ns_lambda_ebcbc740_operator_call {
char* BSTObjectArena_Reserve_BGSGameScriptAnimCallbackMgr(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_ebcbc740_operator_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = BSTObjectArena_Reserve_BGSGameScriptAnimCallbackMgr(value1);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(result2) = value3;
        char* value4 = *reinterpret_cast<char**>(arg2);
        if (value4 != 0) {
            long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value4 + 0x8)));
        }
    }
    return 1;
}
}   // namespace ns_lambda_ebcbc740_operator_call

// @f4 0x1412cc530
namespace ns_lambda_845510b3_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_845510b3_operator_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sAnimation Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace ns_lambda_845510b3_operator_call

// @f4 0x1412cc5c0
namespace ns_lambda_c20c7763_operator_call {
void BSTScatterTableBase_ForEachImpl_lambda_29f1d852(char*, void*, char*, char*);
extern char string_2[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_c20c7763_operator_call(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* value3 = *reinterpret_cast<char**>((value2 + 0x40));
        char* value4 = value3 != 0 ? value3 : string_2;
        out1.f0 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f8 = value5;
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f10 = value6;
        char* value7 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f18 = value7;
        BSTScatterTableBase_ForEachImpl_lambda_29f1d852((value1 + 0x18), &out1, arg2, value1);
    }
    return 1;
}
}   // namespace ns_lambda_c20c7763_operator_call

// @f4 0x1412cc660
namespace ns_lambda_af847409_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_af847409_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_af847409_operator_call

// @f4 0x1412cc6e0
namespace ns_lambda_16493802_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_16493802_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_16493802_operator_call

// @f4 0x1412cc9a0
namespace ns_lambda_cdb2ef70_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cdb2ef70_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_cdb2ef70_operator_call

// @f4 0x1412cc9f0
namespace ns_lambda_cdb2ef70_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cdb2ef70_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_cdb2ef70_helper_func_cdecl

// @f4 0x1412cca70
namespace ns_lambda_7188bea6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_7188bea6_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_7188bea6_operator_call

// @f4 0x1412cca90
namespace ns_lambda_7188bea6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_7188bea6_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_7188bea6_helper_func_cdecl

// @f4 0x1412ccac0
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptAnimCallbackMgr {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptAnimCallbackMgr(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptAnimCallbackMgr

// @f4 0x1412ccb90
namespace ns_std_Func_impl_ctor_BGSGameScriptAnimCallbackMgr {
void BSFixedString_ctor_BSFixedString(char*, char*);
extern char std_Func_impl_vftable_59[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* std_Func_impl_ctor_BGSGameScriptAnimCallbackMgr(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = std_Func_impl_vftable_59;
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x8)) = v1;
    BSFixedString_ctor_BSFixedString((p0 + 0x10), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x18)) = v3;
    return p0;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412ccbe0
namespace ns_std_Callable_base_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor_BSFixedString(uint64_t* destination, uint64_t* source);

Object* std_Callable_base_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSFixedString_ctor_BSFixedString(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace ns_std_Callable_base_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412ccc20
namespace ns_std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_GameScript_AnimationEventArguments {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_GameScript_AnimationEventArguments
{
	void* pA;
	BSFixedString kName;
	void* pC;
	std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_GameScript_AnimationEventArguments(const std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_GameScript_AnimationEventArguments& aOther);
};

std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_GameScript_AnimationEventArguments::std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_GameScript_AnimationEventArguments(const std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_GameScript_AnimationEventArguments& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace ns_std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_GameScript_AnimationEventArguments

// @f4 0x1412ccc60
namespace ns_std_Func_impl_ctor_BGSGameScriptAnimCallbackMgr_2 {
void BSFixedString_ctor_BSFixedString(char*, char*);
extern char std_Func_impl_vftable_59[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* std_Func_impl_ctor_BGSGameScriptAnimCallbackMgr_2(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = std_Func_impl_vftable_59;
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x8)) = v1;
    BSFixedString_ctor_BSFixedString((p0 + 0x10), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x18)) = v3;
    return p0;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412cccb0
namespace ns_std_Func_impl_ctor_BGSGameScriptAnimCallbackMgr_3 {
void BSFixedString_ctor_BSFixedString(char*, char*);
extern char std_Func_impl_vftable_59[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* std_Func_impl_ctor_BGSGameScriptAnimCallbackMgr_3(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = std_Func_impl_vftable_59;
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x8)) = v1;
    BSFixedString_ctor_BSFixedString((p0 + 0x10), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x18)) = v3;
    return p0;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412ccd00
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_GameScript_AnimationEventArguments {
void BSCore_CreateThreadScrapFunction_GameScript_AnimationEventArguments(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_GameScript_AnimationEventArguments(void* apThis)
{
	BSCore_CreateThreadScrapFunction_GameScript_AnimationEventArguments(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_GameScript_AnimationEventArguments

// @f4 0x1412ccd20
namespace ns_std_Callable_base_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2 {
// Copy constructor of a 24-byte record: a pointer, a fixed string and a second pointer.
// src: reasoned name unknown; kept as the placeholder.

struct FixedString {
    const char* data;
};

struct Record {
    void* unk00;
    FixedString name;
    void* unk10;
};

void BSFixedString_ctor_BSFixedString(FixedString* string, const FixedString* other);   // fixed-string copy

Record* std_Callable_base_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2(Record* record, const Record* other)
{
    record->unk00 = other->unk00;
    BSFixedString_ctor_BSFixedString(&record->name, &other->name);
    record->unk10 = other->unk10;
    return record;
}
}   // namespace ns_std_Callable_base_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412ccd60
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptAnimCallbackMgr {
void std_Func_class_Do_alloc_BGSGameScriptAnimCallbackMgr(char*, char*, uint64_t*);
void BSFixedString_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptAnimCallbackMgr(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint64_t out1;
    std_Func_class_Do_alloc_BGSGameScriptAnimCallbackMgr(arg0, arg3, &out1);
    BSFixedString_dtor((arg3 + 0x8));
    return arg0;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412ccdc0
namespace ns_BSCRC32_CRC_BSScript_Object_BSScript_Object_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSScript_Object_BSScript_Object_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSScript_Object_BSScript_Object_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BSScript_Object_BSScript_Object_u_int

// @f4 0x1412ccde0
namespace ns_BSCRC32_CRC_BSScript_Object_BSScript_Object_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSScript_Object_BSScript_Object_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BSScript_Object_BSScript_Object_u_int_BSIntToType_8

// @f4 0x1412cce20
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr {
struct RefObj {
    virtual ~RefObj();
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;
    __forceinline ~ScatterEntry() { next = 0; }
};

struct AlwaysMatch {};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x1412cce20
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, AlwaysMatch* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr

// @f4 0x1412ccf40
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_2 {
extern "C" {
void* __fastcall BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_2(void*, uint32_t);
}

struct RmEntry {
    uint64_t key;
    uint8_t val[8];
    RmEntry* next;
    __forceinline void DestroyEntry() {
        BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_2(this, 0);
    }
};

struct RmScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    RmEntry* sentinel;

    // src: PC_PDB_2019 0x1412ccf40
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint64_t& key, void* matchFn);
};

bool RmScatterTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint64_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint64_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    RmEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412cd160
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_GameScript_CleanupCallbacksFunctor {

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct BSAnimationGraphEvent;
class ScrapHeap;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr) { if (apPtr) _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); return apPtr; }
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            RefManager<T>::Acquire(aOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* const& source = aRhs.pPtr;
        T* pNew = source;
        T* pOld = pPtr;
        if (source != pOld)
        {
            if (pNew) RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int auiSize) const;

    ScrapHeap* uiUnknown00;   // meaning unknown
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        char uiUnknown00[sizeof(T) * N];   // meaning unknown. Storage for N objects constructed by Add
        Page* uiUnknown100;   // meaning unknown
    };

    unsigned int Add(const T& aItem)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(aItem);
        return Size - 1;
    }

private:
    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == pCurr->uiUnknown00 + sizeof(pCurr->uiUnknown00))
        {
            Page* pPage = pAvail;
            if (pPage)
                pAvail = pPage->uiUnknown100;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (pPage)
            {
                pPage->uiUnknown100 = 0;
                *ppTail = pPage;
                ppTail = &pPage->uiUnknown100;
            }
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        ++Size;
        char* pSlot = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return pSlot;
    }

    Page* pHead;           // +08
    Page** ppTail;         // +10
    Page* pCurr;           // +18
    Page* pAvail;          // +20
    char* pCurrAddPos;     // +28
    char* pCurrHeadPos;    // +30
    unsigned int Size;     // +38
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    bool empty() const { return uiSize == uiFree; }
    unsigned int size() const { return uiSize - uiFree; }
    unsigned int QSize() const { return uiSize; }

    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    entry_type* pTerminator;                   // +10
};

namespace GameScript { namespace { class CleanupCallbacksFunctor; } }

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;
    struct Iterator
    {
        static bool IsEmptySlot(const entry_type* apEntry, const entry_type* apLast) { return apEntry < apLast && !apEntry->pNext; }
        Iterator() : uiUnknown00(0), uiUnknown08(0) {}
        Iterator(entry_type* apTable, unsigned int auiSize)
        {
            entry_type* pFirst = 0;
            entry_type* pLast = 0;
            if (apTable)
            {
                pLast = apTable + auiSize;
                pFirst = apTable;
                while (IsEmptySlot(pFirst, pLast))
                    ++pFirst;
            }
            uiUnknown00 = pFirst;
            uiUnknown08 = pLast;
        }
        Iterator& operator=(const Iterator& aRhs)
        {
            if (this != &aRhs)
            {
                uiUnknown00 = aRhs.uiUnknown00;
                uiUnknown08 = aRhs.uiUnknown08;
            }
            return *this;
        }
        Iterator& operator++()
        {
            while (++uiUnknown00 < uiUnknown08 && !uiUnknown00->pNext)
            {
            }
            return *this;
        }
        bool operator!=(const Iterator& aRhs) const { return uiUnknown00 != aRhs.uiUnknown00; }
        entry_type* operator->() const { return uiUnknown00; }

        entry_type* uiUnknown00;   // meaning unknown
        entry_type* uiUnknown08;   // meaning unknown
    };

protected:
    Iterator RemoveAtImpl(const Iterator& curr)
    {
        entry_type* pEntry = curr.uiUnknown00;
        entry_type* pNextPos = pEntry;
        if (pEntry)
        {
            entry_type* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pTerminator)
                {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pEntry->Key, 0);
                    entry_type* pPrev = &pTable[uiHash & (this->uiSize - 1)];
                    if (pPrev != pEntry)
                    {
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        pPrev->pNext = this->pTerminator;
                    }
                    pNext = pEntry;
                    ++pNextPos;
                }
                else
                {
                    *pEntry = *pNext;
                    if (pNext < pEntry)
                        ++pNextPos;
                }
                pNext->~entry_type();
                ++this->uiFree;
            }
            while (Iterator::IsEmptySlot(pNextPos, curr.uiUnknown08))
                ++pNextPos;
        }
        Iterator result;
        result.uiUnknown00 = pNextPos;
        result.uiUnknown08 = curr.uiUnknown08;
        return result;
    }

    friend class GameScript::CleanupCallbacksFunctor;
    template <class Functor> void ConditionalRemoveImpl(Functor& aFunctor);
    template <class Functor> void ConditionalRemoveImpl(const Functor& aFunctor);

    entry_type* pTable;                        // +20
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class K, class V>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > >
{
};

namespace BSScript
{
    class Object
    {
    public:
        ~Object();

        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

        void IncRef();
        unsigned int DecRef();
    };
}

namespace BSContainer { enum ForEachResult : int; }

namespace GameScript
{
    namespace Internal
    {
        class CallbackList;

        class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
        {
        public:
            virtual ~AnimationCallbacks();
            unsigned int uiFormID;

            BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList>, BSTDefaultScatterTable> kCallbackList;
        };
    }

    namespace
    {
        class CleanupListFunctor
        {
        public:
            BSScript::Object* uiUnknown00;   // meaning unknown
        };
    }
}

// Defined elsewhere in this unit.
template <>
template <>
void BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList> >::BSTScatterTableBase::ConditionalRemoveImpl<
    GameScript::CleanupListFunctor>(const GameScript::CleanupListFunctor& aFunctor);

namespace GameScript
{
    namespace
    {
        class CleanupCallbacksFunctor
        {
        public:
            BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Internal::AnimationCallbacks>& rValue, bool& bRemove)
            {
                const auto pCallbacks = rValue.pPtr;
                {
                    const auto pObject = uiUnknown40.pPtr;
                    const CleanupListFunctor kListFunctor = { pObject };
                    if (pObject)
                        pObject->IncRef();
                    pCallbacks->kCallbackList.ConditionalRemoveImpl(kListFunctor);
                    if (pObject && !pObject->DecRef())
                        delete pObject;
                }
                const auto& rTable = rValue.pPtr->kCallbackList;
                if (rTable.size() == 0)
                {
                    uiUnknown00.Add(rValue);
                    bRemove = true;
                }
                else
                {
                    bRemove = false;
                }
                return static_cast<BSContainer::ForEachResult>(1);
            }

            BSTObjectArena<BSTSmartPointer<Internal::AnimationCallbacks>, BSTObjectArenaScrapAlloc, 32> uiUnknown00;   // meaning unknown
            BSTSmartPointer<BSScript::Object> uiUnknown40;   // meaning unknown
        };
    }
}

typedef BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks>,
    BSTScatterTableDefaultKVStorage> CallbacksEntry;
typedef BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<CallbacksEntry>, 8> CallbacksTraits;

// src: PC_PDB_2019 0x1412cd160
template <>
template <>
void BSTScatterTableBase<CallbacksTraits>::ConditionalRemoveImpl(GameScript::CleanupCallbacksFunctor& aFunctor)
{
    Iterator curr(pTable, uiSize);
    Iterator last;
    last.uiUnknown00 = pTable ? pTable + uiSize : 0;
    last.uiUnknown08 = last.uiUnknown00;
    while (curr != last)
    {
        bool bRemove = false;
        aFunctor(curr->Key, curr->Value, bRemove);
        if (bRemove)
        {
            curr = RemoveAtImpl(curr);
        }
        else
        {
            ++curr;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_GameScript_CleanupCallbacksFunctor

// @f4 0x1412cd450
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_GameScript_CleanupListFunctor {
namespace GameScript {
namespace Internal {
struct CallbackList {
    volatile long uiRefCount;
    char pad04[0x1c];
    long kLatentCallbacks_iSize;
    char pad24[0x10];
    unsigned int kEventCallbacks_uiSize;
    unsigned int kEventCallbacks_uiFree;
};
}
}

using GameScript::Internal::CallbackList;

void GameScript_Internal_CallbackList_RemoveEvent(CallbackList* list, const void* targetObj);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int& hash, const void* data, unsigned int seed);
void* GameScript_Internal_CallbackList_scalar_deleting_dtor(CallbackList* list, unsigned int flags);
void BSFixedString_dtor(BSFixedString* str);
void BSFixedString_operator_assign_BSFixedString(BSFixedString* dest, const BSFixedString* src);

struct CallbackPtr {
    CallbackList* pObject;

    CallbackPtr& operator=(const CallbackPtr& rhs) {
        CallbackList* pNew = rhs.pObject;
        CallbackList* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pObject = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
                GameScript_Internal_CallbackList_scalar_deleting_dtor(pOld, 1);
        }
        return *this;
    }

    void Release() {
        CallbackList* pOld = pObject;
        if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
            GameScript_Internal_CallbackList_scalar_deleting_dtor(pOld, 1);
    }
};

struct CleanupListFunctor {
    void* spTargetObj;

    unsigned int operator()(const BSFixedString&, CallbackPtr& value, bool& bShouldDelete) const {
        GameScript_Internal_CallbackList_RemoveEvent(value.pObject, &spTargetObj);
        CallbackList* list = value.pObject;
        if (list->kLatentCallbacks_iSize == 0 && (list->kEventCallbacks_uiSize - list->kEventCallbacks_uiFree) == 0)
            bShouldDelete = true;
        return 1;
    }
};

struct CallbackEntry {
    BSFixedString key;
    CallbackPtr value;
    CallbackEntry* next;
};

struct ScatterCursor {
    CallbackEntry* p;
    CallbackEntry* limit;
    ScatterCursor() : p(0), limit(0) {}
};

static inline bool IsEmpty(CallbackEntry* p, CallbackEntry* end) {
    return p < end && !p->next;
}

static inline CallbackEntry* Seek(CallbackEntry* p, CallbackEntry* end) {
    while (IsEmpty(p, end))
        ++p;
    return p;
}

struct CallbackScatterTable {
    unsigned int policy;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    CallbackEntry* sentinel;
    void* allocator;
    CallbackEntry* pTable;

    void BSTScatterTableBase_ConditionalRemoveImpl_GameScript_CleanupListFunctor(const CleanupListFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412cd450
void CallbackScatterTable::BSTScatterTableBase_ConditionalRemoveImpl_GameScript_CleanupListFunctor(const CleanupListFunctor& aFunctor) {
    CallbackEntry* first = 0;
    CallbackEntry* bound = 0;
    if (pTable) {
        bound = pTable + capacity;
        first = Seek(pTable, bound);
    }
    ScatterCursor iter;
    iter.p = first;
    iter.limit = bound;
    CallbackEntry*& curr = iter.p;
    CallbackEntry* limit = iter.limit;
    CallbackEntry* end = pTable ? pTable + capacity : 0;

    while (curr != end) {
        bool bShouldDelete = false;
        aFunctor(curr->key, curr->value, bShouldDelete);
        if (bShouldDelete) {
            CallbackEntry* following = curr;
            if (curr) {
                CallbackEntry* next = curr->next;
                if (next) {
                    CallbackEntry* removed;
                    if (next == sentinel) {
                        unsigned int hash;
                        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, curr->key.pData, 0);
                        CallbackEntry* chain = pTable + (hash & (capacity - 1));
                        if (chain != curr) {
                            while (chain->next != curr)
                                chain = chain->next;
                            chain->next = sentinel;
                        }
                        removed = curr;
                    } else {
                        BSFixedString_operator_assign_BSFixedString(&curr->key, &next->key);
                        curr->value = next->value;
                        curr->next = next->next;
                        removed = next;
                        if (next >= curr)
                            goto clearEntry;
                    }
                    ++following;
                clearEntry:
                    removed->next = 0;
                    removed->value.Release();
                    BSFixedString_dtor(&removed->key);
                    ++freeCount;
                }
                following = Seek(following, limit);
            }
            curr = following;
        } else {
            do {
                ++curr;
            } while (IsEmpty(curr, limit));
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_GameScript_CleanupListFunctor

// @f4 0x1412cd650
namespace ns_BSTArray_ConstructItems_u_int_u_int_GameScript_AnimCallbackMgr_AnimEvent {
// A one-pointer string value whose copy constructor is out of line.  src: reasoned name
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    void* data;
};

// One array element: a 32-bit value and a string.  src: reasoned name
struct ArrayElement {
    ArrayElement(const ArrayElement& other) : value(other.value), text(other.text) {}

    uint32_t value;       // +0x00
    char pad04[4];        // +0x04
    BSFixedString text;   // +0x08
};

// The array that receives the elements.  src: reasoned name
struct ElementArray {
    ArrayElement* data;  // +0x00
};

// Fills count elements from the given value.  src: reasoned name
void FillElements(ElementArray* self, uint32_t index, uint32_t count, const ArrayElement* value)
{
    ArrayElement* dest = &self->data[index];
    if (count == 0)
        return;

    uint64_t remaining = count;
    do {
        if (dest != NULL)
            new (dest) ArrayElement(*value);
        ++dest;
    } while (--remaining != 0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_GameScript_AnimCallbackMgr_AnimEvent

// @f4 0x1412cd6f0
namespace ns_BSCore_CreateThreadScrapFunction_GameScript_AnimationEventArguments {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char std_Func_impl_vftable_59[];

void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void BSFixedString_ctor_BSFixedString(void*, void*);
void* ScrapHeap_Allocate_u_int64_u_int64(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct AnimationEventArguments {
    void* pSender;
    void* sEventName;
    void* rVM;
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

struct Object3 {
    virtual void vf0();
    virtual void* vf1(ReturnedFunction*);
    virtual void vf2();
    virtual void* vf3();
    virtual void vf4(void*);
};

static inline Object3* ConstructImpl(Object3* impl, AnimationEventArguments* tmp)
{
    ((void**)impl)[0] = (void*)std_Func_impl_vftable_59;
    ((void**)impl)[1] = tmp->pSender;
    BSFixedString_ctor_BSFixedString((uint8_t*)impl + 0x10, &tmp->sEventName);
    ((void**)impl)[3] = tmp->rVM;
    return impl;
}

ReturnedFunction BSCore_CreateThreadScrapFunction_GameScript_AnimationEventArguments(AnimationEventArguments&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    AnimationEventArguments tmp;
    FunctionStorage storage;

    zero.value = 0;

    tmp.pSender = arFunctor.pSender;
    BSFixedString_ctor_BSFixedString(&tmp.sEventName, &arFunctor.sEventName);
    tmp.rVM = arFunctor.rVM;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    Object3* mem = (Object3*)ScrapHeap_Allocate_u_int64_u_int64(heap, 0x28, 8);
    Object3* impl = mem ? ConstructImpl(mem, &tmp) : 0;

    BSFixedString_dtor(&tmp.sEventName);

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (Object3*)&storage) {
        void* moved = impl->vf1(&result);
        result.p18 = (__int64)moved;
        impl->vf4(0);
        return result;
    }

    result.p18 = (__int64)impl;
    return result;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_GameScript_AnimationEventArguments

// @f4 0x1412cd880
namespace ns_BSTArray_ForEach_lambda_5a78c154 {
// For every non-null element of the array: records that one was seen and calls BSTEventSource_BSAnimationGraphEvent_RegisterSink with the captured
// argument. Returns 1. Real name unknown.

struct Element;
void BSTEventSource_BSAnimationGraphEvent_RegisterSink(Element* element, void* argument);

struct ScrapArray
{
    Element** begin() { Element** p = 0; if (size) p = data; return p; }
    Element** end() { Element** p = 0; if (size) p = data + size; return p; }

    void* heap;                  // 00
    Element** data;     // 08
    uint32_t capacity;           // 10
    uint32_t unk14;              // 14
    uint32_t size;               // 18
};

struct Captures
{
    bool* found;
    void* argument;
};

int BSTArray_ForEach_lambda_5a78c154(ScrapArray& elements, const Captures& captures)
{
    for (Element** it = elements.begin(), **last = elements.end(); it != last; ++it) {
        Element* element = *it;
        if (element) {
            *captures.found = true;
            BSTEventSource_BSAnimationGraphEvent_RegisterSink(element, captures.argument);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_5a78c154

// @f4 0x1412cd8f0
namespace ns_BSTArray_ForEach_lambda_8a637895 {
class Visitor;

extern "C" void BSTEventSource_BSAnimationGraphEvent_RegisterSink(void* element, Visitor* visitor);

class ObjectArray
{
public:
    uint32_t BSTArray_ForEach_lambda_8a637895(Visitor* const& visitor);

    uint8_t unknown000[0x8];
    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_ForEach_lambda_8a637895(Visitor* const& visitor)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            BSTEventSource_BSAnimationGraphEvent_RegisterSink(item, visitor);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_8a637895

// @f4 0x1412cd950
namespace ns_BSTArray_ForEach_lambda_b2911cc2 {
class Visitor;

extern "C" void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(void* element, Visitor* visitor);

class ObjectArray
{
public:
    uint32_t BSTArray_ForEach_lambda_b2911cc2(Visitor* const& visitor);

    uint8_t unknown000[0x8];
    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_ForEach_lambda_b2911cc2(Visitor* const& visitor)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            BSTEventSource_BSAnimationGraphEvent_UnregisterSink(item, visitor);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_b2911cc2

// @f4 0x1412cd9e0
namespace ns_BSTArray_ForEach_BGSGameScriptAnimCallbackMgr {
// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback>,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::SaveArrayFunctor<...> >
// src: PC_PDB_2019 0x1412cd9e0
class BSStorage;
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

namespace GameScript {
namespace Internal {
class LatentAnimationCallback
{
public:
    bool Save(BSStorage& arStorage) const;
};
}

template <class T> class SaveArrayFunctor_1412cd9e0
{
public:
    bool bSuccess;
    BSStorage* pStorage;
    BSContainer::ForEachResult operator()(const T& akItem)
    {
        bSuccess = bSuccess && akItem && akItem->Save(*pStorage);
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

typedef BSTSmartPointer<GameScript::Internal::LatentAnimationCallback> CallbackPtr;

struct CallbackArray
{
    CallbackPtr* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;

    const CallbackPtr* begin() const { return uiSize == 0 ? NULL : pData; }
    const CallbackPtr* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult BSTArray_ForEach_BGSGameScriptAnimCallbackMgr(GameScript::SaveArrayFunctor_1412cd9e0<CallbackPtr>& functor) const;
};

BSContainer::ForEachResult CallbackArray::BSTArray_ForEach_BGSGameScriptAnimCallbackMgr(GameScript::SaveArrayFunctor_1412cd9e0<CallbackPtr>& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const CallbackPtr* it = begin(), *last = end(); it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cdab0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
// A script object.  src: RTTI
class Object;
}

namespace GameScript {
namespace Internal {
// A script's animation event callback.  src: RTTI
class AnimationEventCallback;
}
}

// A hash table: script objects to animation event callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class AnimEventTable {
public:
    struct Entry {
        BSScript::Object* key;
        BSTSmartPointer<GameScript::Internal::AnimationEventCallback> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachResult_  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void AnimEventTable::BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr<BSContainer::ForEachResult(BSScript::Object*, BSTSmartPointer<GameScript::Internal::AnimationEventCallback>&)>(BSContainer::ForEachResult (&functor)(BSScript::Object*, BSTSmartPointer<GameScript::Internal::AnimationEventCallback>&))
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cdb50
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_29f1d852 {
// One slot of a scatter table: key, value and the chain link (null when the slot is free).
template <class Value>
struct ScatterEntry {
    uint64_t key;
    Value* value;
    ScatterEntry* next;
};

// Walks the occupied slots of a scatter table.
template <class Value>
struct ScatterIterator {
    typedef ScatterEntry<Value> Entry;

    ScatterIterator(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    ScatterIterator& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }
    Entry* operator->() const { return current; }

    Entry* current;
    Entry* end;
};

template <class Value>
struct ScatterTable {
    typedef ScatterEntry<Value> Entry;
    typedef ScatterIterator<Value> Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

struct Item;

// The four values handed to every item.
struct Visitor {
    uint64_t arg0;
    uint64_t arg1;
    uint64_t arg2;
    uint64_t arg3;
};

void GameScript_Internal_AnimationEventCallback_DumpEventInformationToLog(Item* item, uint64_t arg0, uint64_t arg1, uint64_t arg2, uint64_t arg3);

struct Group {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ScatterTable<Item> items;
};

// Calls GameScript_Internal_AnimationEventCallback_DumpEventInformationToLog on every item of every group in the table.
void BSTScatterTableBase_ForEachImpl_lambda_29f1d852(ScatterTable<Group>* groups, Visitor visitor)
{
    ScatterTable<Group>::Iterator group = groups->begin();
    ScatterEntry<Group>* lastGroup = groups->end();
    for (; group != lastGroup; ++group) {
        if (group->value) {
            Visitor copy = visitor;
            ScatterTable<Item>& items = group->value->items;
            ScatterTable<Item>::Iterator item = items.begin();
            ScatterEntry<Item>* lastItem = items.end();
            for (; item != lastItem; ++item) {
                if (item->value) {
                    GameScript_Internal_AnimationEventCallback_DumpEventInformationToLog(item->value, copy.arg0, copy.arg1, copy.arg2, copy.arg3);
                }
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_29f1d852

// @f4 0x1412cdcf0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c20c7763 {
extern "C" {
void BSTScatterTableBase_ForEachImpl_lambda_29f1d852(void* aTable, void* aFunctor);
}

struct AnimCallbackEntry;

struct AnimationCallbacks {
    char pad[0x18];
    void* kCallbackList;
};

struct AnimCallbackEntry {
    unsigned int key;
    AnimationCallbacks* value;
    AnimCallbackEntry* next;
};

struct ScatterTable {
    char pad0[4];
    unsigned int uiSize;
    char pad8[0x18];
    AnimCallbackEntry* pTable;
};

struct IndentPrefix {
    char pad[0x40];
    const char* pString;
};

struct OuterFunctor {
    IndentPrefix* indentedPrefix;
    void* aObject;
    void* aScriptName;
    void* arLogger;
};

struct InnerFunctor {
    const char* apLinePrefix;
    void* aObject;
    void* aScriptName;
    void* arLogger;
};

static unsigned int GetSize(const volatile ScatterTable* table) {
    return table->uiSize;
}

static AnimCallbackEntry* TableEnd(const volatile ScatterTable* table, AnimCallbackEntry* pTable) {
    return &pTable[GetSize(table)];
}

__forceinline const char* DefaultPrefix() {
    return "";
}

static bool IsEmpty(const AnimCallbackEntry* entry, const AnimCallbackEntry* stop) {
    return entry < stop && entry->next == nullptr;
}

void BSTScatterTableBase_ForEachImpl_lambda_c20c7763(const ScatterTable* aTable, const OuterFunctor* aFunctor) // src: PC_PDB_2019 0x1412cdcf0
{
    AnimCallbackEntry* pTable = aTable->pTable;
    AnimCallbackEntry* end = nullptr;
    AnimCallbackEntry* entry = end;
    AnimCallbackEntry* stop = end;

    if (aTable->pTable != nullptr) {
        entry = pTable;
        unsigned int count = aTable->uiSize;
        stop = &pTable[count];
        while (IsEmpty(entry, stop))
            ++entry;
    }
    if (pTable != nullptr) {
        unsigned int count = aTable->uiSize;
        end = &pTable[count];
    }

    while (entry != end) {
        AnimationCallbacks* callbacks = entry->value;
        if (callbacks != nullptr) {
            const char* prefix = DefaultPrefix();
            const char* customPrefix = aFunctor->indentedPrefix->pString;
            if (customPrefix != nullptr)
                prefix = customPrefix;

            InnerFunctor inner;
            inner.apLinePrefix = prefix;
            inner.aObject = aFunctor->aObject;
            inner.aScriptName = aFunctor->aScriptName;
            inner.arLogger = aFunctor->arLogger;
            BSTScatterTableBase_ForEachImpl_lambda_29f1d852(&callbacks->kCallbackList, &inner);
        }
        do {
            ++entry;
        } while (entry < stop && entry->next == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c20c7763

// @f4 0x1412cddd0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ebcbc740 {
// BSTScatterTableBase<...>::ForEachImpl  // src: PC_PDB_2019 0x1412cddd0
// Walks the occupied slots of the table and appends every stored animation callback pointer to a scrap
// arena in the functor, bumping each callback's reference count. Nested in
// GameScript::AnimCallbackMgr::DropAllRunningData.

// src: PDB 1.10.155
struct AnimationCallbacks
{
    char cPad[8];
    long refCount;
};

// A counted pointer to an animation callbacks object.  src: PDB 1.10.155
struct BSTSmartPointer
{
    AnimationCallbacks* pPtr;
};

// One hash slot: the value is the callback pointer, pNext links the occupied slots.  src: PDB 1.10.155
struct BSTScatterTableEntry
{
    uint32_t uiPad0;
    BSTSmartPointer Value;
    BSTScatterTableEntry* pNext;
};

// A page of slot pointers handed out by the scrap allocator.  src: PDB 1.10.155
struct BSTArenaPage
{
    BSTSmartPointer Slots[32];
    BSTArenaPage* pNext;
};

// src: PDB 1.10.155
struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
};

// src: PDB 1.10.155
struct BSTObjectArena : public BSTObjectArenaScrapAlloc
{
    BSTArenaPage* pHead;
    BSTArenaPage** ppTail;
    BSTArenaPage* pCurr;
    BSTArenaPage* pAvail;
    BSTSmartPointer* pCurrAddPos;
    BSTSmartPointer* pCurrHeadPos;
    uint32_t Size;
};

// The lambda that receives each callback.  src: PDB 1.10.155
struct DropAllRunningDataFunctor
{
    BSTObjectArena* objsToDestruct;
};

// The counted, tagged base of the table.  src: PDB 1.10.155
struct BSTScatterTableKernel
{
    uint32_t uiPad0;
    uint32_t uiSize;
    char cPad[0x18];
};

// src: PDB 1.10.155
struct BSTScatterTableBase
{
    BSTScatterTableKernel kernel;
    BSTScatterTableEntry* pTable;

    void ForEachImpl(const DropAllRunningDataFunctor* aFunctor) const;
};

// Hands a fresh 0x108-byte page off the scrap heap.
void* BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc* allocator, unsigned int uiPageSize);

void BSTScatterTableBase::ForEachImpl(const DropAllRunningDataFunctor* aFunctor) const
{
    BSTScatterTableEntry* pEntry = nullptr;
    BSTScatterTableEntry* pScanEnd = nullptr;
    BSTScatterTableEntry* pEnd;
    BSTScatterTableEntry* pTable = this->pTable;

    if (pTable != nullptr)
    {
        pEntry = pTable;
        pScanEnd = &pTable[this->kernel.uiSize];
        while (pEntry < pScanEnd ? pEntry->pNext == nullptr : false)
            ++pEntry;
    }
    if (this->pTable != nullptr)
        pEnd = &this->pTable[this->kernel.uiSize];
    else
        pEnd = nullptr;

    while (pEntry != pEnd)
    {
        BSTObjectArena* objsToDestruct = aFunctor->objsToDestruct;
        BSTArenaPage* pCurr = objsToDestruct->pCurr;
        if (pCurr == nullptr || objsToDestruct->pCurrAddPos == (BSTSmartPointer*)&pCurr->pNext)
        {
            BSTArenaPage* pAvail = objsToDestruct->pAvail;
            if (pAvail != nullptr)
                objsToDestruct->pAvail = pAvail->pNext;
            else
                pAvail = (BSTArenaPage*)BSTObjectArenaScrapAlloc_Allocate(objsToDestruct, 0x108);
            if (pAvail != nullptr)
            {
                pAvail->pNext = nullptr;
                *objsToDestruct->ppTail = pAvail;
                objsToDestruct->ppTail = &pAvail->pNext;
            }
            else
            {
                pAvail = nullptr;
            }
            objsToDestruct->pCurr = pAvail;
            objsToDestruct->pCurrAddPos = (BSTSmartPointer*)pAvail;
            if (objsToDestruct->pCurrHeadPos == nullptr)
                objsToDestruct->pCurrHeadPos = (BSTSmartPointer*)pAvail;
        }

        BSTSmartPointer* pSlot = objsToDestruct->pCurrAddPos;
        ++objsToDestruct->Size;
        objsToDestruct->pCurrAddPos = pSlot + 1;
        if (pSlot != nullptr)
        {
            pSlot->pPtr = pEntry->Value.pPtr;
            if (pEntry->Value.pPtr != nullptr)
                _InterlockedIncrement(&pEntry->Value.pPtr->refCount);
        }

        do
            ++pEntry;
        while (pEntry < pScanEnd && pEntry->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ebcbc740

// @f4 0x1412cdf10
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ef3d62ce {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// A script object.  src: RTTI
class Object;
// Writes script errors to the log.  src: RTTI
class ErrorLogger;
}

namespace GameScript {
namespace Internal {
// A script callback that waits for an animation event.  src: RTTI
class AnimationEventCallback {
public:
    // GameScript::Internal::AnimationEventCallback::DumpEventInformationToLog  // src: modding community (Buffout 4 PDB)
    void GameScript_Internal_AnimationEventCallback_DumpEventInformationToLog(char* buffer, uint64_t bufferSize, BSFixedString& name, BSScript::ErrorLogger& logger);
};
}
}

// A hash table: script objects to their animation event callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CallbackTable {
public:
    struct Entry {
        BSScript::Object* key;
        BSTSmartPointer<GameScript::Internal::AnimationEventCallback> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ef3d62ce8aeebf55b75de341adafabcb_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_ef3d62ce(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ef3d62ce8aeebf55b75de341adafabcb_: writes each callback's event to the log (its type has no name in C++).
struct DumpCallbacks {
    BSContainer::ForEachResult operator()(BSScript::Object*& object, BSTSmartPointer<GameScript::Internal::AnimationEventCallback>& callback)
    {
        if (callback) {
            callback->GameScript_Internal_AnimationEventCallback_DumpEventInformationToLog(buffer, bufferSize, name, logger);
        }
        return BSContainer::kContinue;
    }

    char* buffer;
    uint64_t bufferSize;
    BSFixedString& name;
    BSScript::ErrorLogger& logger;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CallbackTable::BSTScatterTableBase_ForEachImpl_lambda_ef3d62ce<DumpCallbacks>(DumpCallbacks& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ef3d62ce

// @f4 0x1412cdfc0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_2 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
}

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB, name)
class AnimationCallbacks {
public:
    // GameScript::Internal::AnimationCallbacks::Save  // src: modding community (Buffout 4 PDB)
    bool Save(BSScript::IVMSaveLoadInterface& saveLoad, BSStorage& storage);
};
}
}

// A hash table: keys to script callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CallbackTable {
public:
    struct Entry {
        uint32_t key;
        BSTSmartPointer<GameScript::Internal::AnimationCallbacks> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SaveMapFunctor<uint,BSTSmartPointer<GameScr  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each value of a map until one fails.  src: modding community (Buffout 4 PDB, name)
template <class K, class V>
struct SaveMapFunctor {
    BSContainer::ForEachResult operator()(K& key, V& value)
    {
        ok = ok && value && value->Save(saveLoad, storage);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool ok;
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& saveLoad;
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void CallbackTable::BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_2<GameScript::SaveMapFunctor<uint32_t, BSTSmartPointer<GameScript::Internal::AnimationCallbacks> >>(GameScript::SaveMapFunctor<uint32_t, BSTSmartPointer<GameScript::Internal::AnimationCallbacks> >& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412ce090
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_3 {
extern "C" {
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, size_t size);
}

struct WriteBuf {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(size_t size, const void* data);
    uint64_t f08;
    WriteBuf* buf;
    bool buffered;

    bool WriteU64(uint64_t v) {
        if (buffered && buf) {
            if (BSStorage_PrepareStreamBuffer(this, 8) != 0) {
                return false;
            }
            WriteBuf* b = buf;
            *reinterpret_cast<uint64_t*>(b->cur) = v;
            b->cur += 8;
            return true;
        }
        return WriteRaw(8, &v) == 0;
    }
};

struct Mapper {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual uint64_t Map(uint64_t id);
};

struct ValObj {
    uint64_t f00;
    uint64_t id;
};

struct Ctx {
    bool ok;
    uint8_t pad[7];
    Stream* stream;
    Mapper* mapper;
};

struct Entry {
    uint64_t key;
    ValObj* val;
    Entry* next;
};

struct Table {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry* entries;

    void ForEachSave(Ctx* ctx);
};

static __forceinline bool WriteMapped(Stream* s, Mapper* m, ValObj* v) {
    uint64_t mapped = m->Map(v->id);
    return s->WriteU64(mapped);
}

// Iterates occupied hash-table entries and writes each mapped entry identifier to the output stream.
// src: PC_PDB_2019 0x1412ce090
void Table::ForEachSave(Ctx* ctx) {
    Entry* cur = 0;
    Entry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        ctx->ok = ctx->ok && cur->val != 0 && WriteMapped(ctx->stream, ctx->mapper, cur->val);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412ce1c0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_4 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A string from the global string pool.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    const char* data;
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
}

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB, name)
class CallbackList {
public:
    // GameScript::Internal::CallbackList::Save  // src: modding community (Buffout 4 PDB)
    bool Save(BSScript::IVMSaveLoadInterface& saveLoad, BSStorage& storage);
};
}
}

// A hash table: keys to script callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CallbackTable {
public:
    struct Entry {
        BSFixedString key;
        BSTSmartPointer<GameScript::Internal::CallbackList> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SaveMapFunctor<BSFixedString,BSTSmartPointe  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_4(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each value of a map until one fails.  src: modding community (Buffout 4 PDB, name)
template <class K, class V>
struct SaveMapFunctor {
    BSContainer::ForEachResult operator()(K& key, V& value)
    {
        ok = ok && value && value->Save(saveLoad, storage);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool ok;
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& saveLoad;
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void CallbackTable::BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_4<GameScript::SaveMapFunctor<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList> >>(GameScript::SaveMapFunctor<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList> >& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptAnimCallbackMgr_4

// @f4 0x1412ce290
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr {
struct Object
{
    virtual void unk00(int flags) = 0;

    long refCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct HashBucket
{
    uint32_t key;
    uint32_t unk04;
    Object* value;
    HashBucket* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t mask;
    HashBucket* buckets;
    HashBucket* end;
};

bool BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr(HashTable* table, HashBucket* buckets, uint32_t hash, uint32_t* key, Object** out)
{
    HashBucket* found = 0;

    if (buckets != 0)
    {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        HashBucket* bucket = &buckets[index];
        if (bucket != 0 && bucket->next != 0)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
                if (bucket == 0)
                    break;
            } while (bucket != table->end);
        }
    }

    bool result = found != 0;
    if (result)
    {
        Object* incoming = found->value;
        Object* previous = *out;
        if (incoming != previous)
        {
            if (incoming != 0)
                _InterlockedIncrement(&incoming->refCount);
            *out = incoming;
            if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
                previous->unk00(1);
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr

// @f4 0x1412ce330
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_2 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_2(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_2(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_2(context, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412ce3a0
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_3 {
struct RefCounted
{
    long refCount;
};

void GameScript_Internal_CallbackList_scalar_deleting_dtor(RefCounted* object, int flags);

struct HashEntry
{
    uint64_t key;
    RefCounted* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;

    bool BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_3(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result);
};

bool HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_3(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool ok = found != 0;
    if (ok) {
        RefCounted* newValue = found->value;
        RefCounted* oldValue = *result;
        if (newValue != oldValue) {
            if (newValue)
                _InterlockedIncrement(&newValue->refCount);
            *result = newValue;
            if (oldValue && _InterlockedDecrement(&oldValue->refCount) == 0)
                GameScript_Internal_CallbackList_scalar_deleting_dtor(oldValue, 1);
        }
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412ce4c0
namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr {
// Clears the hash table: for every occupied entry calls a_callback(entry, &entry->value), marks it free and releases
// its counted value; frees the entry storage when a_freeMemory is set; resets the free count and grow threshold.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

class RefCounted
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

struct HashEntry
{
	uint64_t key;          // 00
	RefCounted* value;     // 08
	HashEntry* next;  // 10
};

typedef void (*EntryCallback)(HashEntry* a_entry, RefCounted** a_value);

struct HashTable
{
	uint32_t BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr(EntryCallback a_callback, bool a_freeMemory);

	uint32_t unk00;              // 00
	uint32_t capacity;           // 04
	uint32_t freeCount;          // 08
	uint32_t growThreshold;      // 0C
	uint64_t unk10;              // 10
	uint64_t unk18;              // 18
	HashEntry* entries; // 20
};

uint32_t HashTable::BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr(EntryCallback a_callback, bool a_freeMemory)
{
	HashEntry* entry = entries;
	if (entry) {
		for (uint32_t remaining = capacity; remaining;) {
			--remaining;
			if (entry->next) {
				a_callback(entry, &entry->value);
				RefCounted* value = entry->value;
				entry->next = 0;
				if (value && _InterlockedDecrement(&value->refCount) == 0)
					value->DeleteThis(1);
			}
			++entry;
		}
		if (a_freeMemory) {
			HashEntry* storage = entries;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
			MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(storage, false);
			capacity = 0;
			entries = 0;
		}
	} else {
		capacity = 0;
	}
	freeCount = capacity;
	growThreshold = capacity;
	return capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr

// @f4 0x1412ce5b0
namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr_2 {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void GameScript_Internal_AnimationEventCallback_dtor(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr_2(EntryList* list, EntryCallback callback, bool freeStorage)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    callback(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        GameScript_Internal_AnimationEventCallback_dtor(holder);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage)
        {
            Entry* storage = list->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412ce6c0
namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr_3 {
struct ObjectPool;

struct RefTableEntry;
struct Object2;

typedef void (*EntryReleaseCallback)(RefTableEntry* entry, Object2** object);

void GameScript_Internal_CallbackList_scalar_deleting_dtor(Object2* object, int flags);
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void MemoryManager_Deallocate(ObjectPool*,void*,uint32_t);
void BSFixedString_dtor(void* str);

extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct RefTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    RefTableEntry* entries;
};

struct Object2 {
    long refCount;
};

struct RefTableEntry {
    void* slot;
    Object2* object;
    int64_t unk10;
};

int BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr_3(RefTable* self, EntryReleaseCallback release, bool freeAll)
{
    RefTableEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                release(entry, &entry->object);
                Object2* object = entry->object;
                entry->unk10 = 0;
                if (object != nullptr && _InterlockedDecrement(&object->refCount) == 0)
                    GameScript_Internal_CallbackList_scalar_deleting_dtor(object, 1);
                BSFixedString_dtor(&entry->slot);
            }
            ++entry;
        }
        if (freeAll)
        {
            RefTableEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState((ObjectPool*)&MemoryManager_Instance_cbuffer, (int32_t*)&MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate((ObjectPool*)&MemoryManager_Instance_cbuffer, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412ce7b0
namespace ns_BSScript_ErrorLogger_PostError_lambda_3dbd811f {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_3dbd811f(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3dbd811f

// @f4 0x1412ce830
namespace ns_BSScript_ErrorLogger_PostError_lambda_845510b3 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_845510b3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_845510b3

// @f4 0x1412ce8b0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_1024_char_1024_BSScript_ErrorLogger_Severity {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_1024_char_1024_BSScript_ErrorLogger_Severity(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_1024_char_1024_BSScript_ErrorLogger_Severity

// @f4 0x1412ce930
namespace ns_BSStorage_Read_unsigned_int64 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSStorage_Read_unsigned_int64(char* arg0, char* arg1)
{
    char* out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, char**)>(arg0))[4](arg0, 8, &out1);
    if (result2 == 0) {
        char* value3 = out1;
        *reinterpret_cast<char**>(arg1) = value3;
    }
    return result2;
}
}   // namespace ns_BSStorage_Read_unsigned_int64

// @f4 0x1412ce960
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr {
struct RefObj {
    virtual ~RefObj();
    volatile long refCount;
};

struct Ptr {
    RefObj* ptr;

    __forceinline Ptr& operator=(const Ptr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr(const Ptr& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry {
    uint32_t key;
    Ptr value;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, const Ptr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const Ptr* value);
};

// src: PC_PDB_2019 0x1412ce960
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const Ptr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr

// @f4 0x1412ceb20
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_2 {
struct RefObj {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void GameScript_Internal_AnimationEventCallback_dtor(RefObj* obj);
}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                GameScript_Internal_AnimationEventCallback_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1412ceb20
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412ced10
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_3 {
struct FixedStr;
extern "C" void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);

struct FixedStr {
    void* pData;
    __forceinline FixedStr(const FixedStr& o) { BSFixedString_ctor_BSFixedString(this, &o); }
};

struct RefObj {
    volatile long refCount;
};

extern "C" {
void GameScript_Internal_CallbackList_scalar_deleting_dtor(RefObj* obj, uint32_t flags);
}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                GameScript_Internal_CallbackList_scalar_deleting_dtor(old, 1);
            }
        }
        return *this;
    }

    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BGSGameScriptAnimCallbackMgr(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1412ced10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSGameScriptAnimCallbackMgr(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BGSGameScriptAnimCallbackMgr(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412ceec0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cef50
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412cefe0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_3(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412cf070
namespace ns_BSStorage_Write_unsigned_int64 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

struct StreamBuffer
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint64_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const void* data);   // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    char pad08[8];
    StreamBuffer* upStreamBuffer;     // 0x10
    bool UseStreamBuffer;                       // 0x18
};

// src: PC_PDB_2019 0x1412cf070
template <>
BSStorageDefs::ErrorCode BSStorage::Write<uint64_t>(uint64_t akValue)
{
    if (UseStreamBuffer && upStreamBuffer)
    {
        BSStorageDefs::ErrorCode error = PrepareStreamBuffer(8);
        if (error == BSStorageDefs::kNone)
        {
            StreamBuffer* b = upStreamBuffer;
            *b->cursor = akValue;
            b->cursor += 1;
        }
        return error;
    }
    return Write(8, &akValue);
}
}   // namespace ns_BSStorage_Write_unsigned_int64

// @f4 0x1412cf210
namespace ns_BSScrapArray_BSTEventSource_BSAnimationGraphEvent_ctor_void {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_BSTEventSource_BSAnimationGraphEvent_ctor_void(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSAnimationGraphEvent_ctor_void

// @f4 0x1412cf240
namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_ctor_void {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_ctor_void(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_ctor_void

// @f4 0x1412cf270
namespace ns_BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1412cf290
namespace ns_BSTArray_ctor_BGSGameScriptAnimCallbackMgr {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BGSGameScriptAnimCallbackMgr: construct the array allocator and base, then return it.
void* BSTArray_ctor_BGSGameScriptAnimCallbackMgr(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cf380
namespace ns_BSTObjectArena_ctor_BGSGameScriptAnimCallbackMgr {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BGSGameScriptAnimCallbackMgr(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cf490
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptAnimCallbackMgr {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptAnimCallbackMgr(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cf510
namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptAnimCallbackMgr {
void BSFixedString_ctor_BSFixedString(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_BGSGameScriptAnimCallbackMgr(char* arg0, char* arg1, char* arg2, char* arg3)
{
    BSFixedString_ctor_BSFixedString(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg3);
    if (value3 != 0) {
        long value4 = _InterlockedIncrement(reinterpret_cast<long*>(value3));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cf6e0
namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_ctor_BGSGameScriptAnimCallbackMgr {
void BSScript_Object_IncRef(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_ctor_BGSGameScriptAnimCallbackMgr(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        BSScript_Object_IncRef(rhs->pointee);
    return self;
}
}   // namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cf730
namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_ctor_BGSGameScriptAnimCallbackMgr {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_char_ctor_BGSGameScriptAnimCallbackMgr(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cf770
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_ctor

// @f4 0x1412cf7b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_ctor

// @f4 0x1412cf830
namespace ns_std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr
{
	void* pA;
	BSFixedString kName;
	void* pC;
	std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr(const std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr& aOther);
};

std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr::std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr(const std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace ns_std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cf870
namespace ns_std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2
{
	void* pA;
	BSFixedString kName;
	void* pC;
	std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2(const std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2& aOther);
};

std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2::std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2(const std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace ns_std_Callable_obj_GameScript_AnimationEventArguments_0_ctor_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412cf8b0
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_function_bool_BSScrapArray_BSScript_Variable {
void std_Func_class_Resetm_BGSGameScriptAnimCallbackMgr(void* apThis);

void* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_function_bool_BSScrapArray_BSScript_Variable(void* apThis)
{
	std_Func_class_Resetm_BGSGameScriptAnimCallbackMgr(apThis);
	return apThis;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_function_bool_BSScrapArray_BSScript_Variable

// @f4 0x1412cf8d0
namespace ns_GameScript_AnimCallbackMgr_AnimEvent_ctor_GameScript_AnimCallbackMgr_AnimEvent {
void BSFixedString_ctor_BSFixedString(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_AnimCallbackMgr_AnimEvent_ctor_GameScript_AnimCallbackMgr_AnimEvent(char* p0, char* p1)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p1);
    *reinterpret_cast<uint32_t*>(p0) = v1;
    BSFixedString_ctor_BSFixedString((p0 + 0x8), (p1 + 0x8));
    return p0;
}
}   // namespace ns_GameScript_AnimCallbackMgr_AnimEvent_ctor_GameScript_AnimCallbackMgr_AnimEvent

// @f4 0x1412cf930
namespace ns_GameScript_AnimationEventArguments_ctor_GameScript_AnimationEventArguments {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct GameScript_AnimationEventArguments_ctor_GameScript_AnimationEventArguments
{
	void* pA;
	BSFixedString kName;
	void* pC;
	GameScript_AnimationEventArguments_ctor_GameScript_AnimationEventArguments(const GameScript_AnimationEventArguments_ctor_GameScript_AnimationEventArguments& aOther);
};

GameScript_AnimationEventArguments_ctor_GameScript_AnimationEventArguments::GameScript_AnimationEventArguments_ctor_GameScript_AnimationEventArguments(const GameScript_AnimationEventArguments_ctor_GameScript_AnimationEventArguments& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace ns_GameScript_AnimationEventArguments_ctor_GameScript_AnimationEventArguments

// @f4 0x1412cf970
namespace ns_GameScript_AnimationEventArguments_ctor_TESObjectREFR_BSFixedString_BSScript_IVirtualMachine {
// Adds a reference to the object held by the source slot and stores it in the destination slot.
void BSFixedString_ctor_BSFixedString(void** destination, void** source);

struct FnStruct {
    void* field0;
    void* field8;
    void* field10;
};

FnStruct* GameScript_AnimationEventArguments_ctor_TESObjectREFR_BSFixedString_BSScript_IVirtualMachine(FnStruct* self, void* value, void** source, void* owner) {
    self->field0 = value;
    BSFixedString_ctor_BSFixedString(&self->field8, source);
    self->field10 = owner;
    return self;
}
}   // namespace ns_GameScript_AnimationEventArguments_ctor_TESObjectREFR_BSFixedString_BSScript_IVirtualMachine

// @f4 0x1412cf9b0
namespace ns_GameScript_Internal_AnimationEventCallback_ctor_BGSGameScriptAnimCallbackMgr {
void BSScript_Object_IncRef(char*);
void BSFixedString_ctor_BSFixedString(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_Internal_AnimationEventCallback_ctor_BGSGameScriptAnimCallbackMgr(char* arg0, char* arg1, uint32_t arg2, char* arg3)
{
    *reinterpret_cast<uint32_t*>(arg0) = 0;
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = arg2;
    BSFixedString_ctor_BSFixedString((arg0 + 0x18), arg3);
    return arg0;
}
}   // namespace ns_GameScript_Internal_AnimationEventCallback_ctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cfa10
namespace ns_GameScript_Internal_AnimationEventCallback_ctor_u_int_BSFixedString {
// The fixed-string copy constructor.  src: RTTI (BSFixedString)
extern "C" void BSFixedString_ctor_BSFixedString(void* pDest, const void* pSource);

// The record built by the constructor.  src: reasoned name
struct Record {
    uint32_t m_uField00;     // +0x00
    uint32_t m_pad04;
    void* m_pField08;        // +0x08
    uint32_t m_uField10;     // +0x10
    uint32_t m_pad14;
    uint8_t m_kName18[8];    // +0x18
};

// Constructs a record from an id and a name.  src: reasoned name
Record* GameScript_Internal_AnimationEventCallback_ctor_u_int_BSFixedString(Record* self, uint32_t uId, const void* pName)
{
    char* pDest = (char*)self + 0x18;
    uint32_t* pId = (uint32_t*)(pDest - 8);

    *(uint32_t*)(pDest - 0x18) = 0;
    *(void**)(pDest - 0x10) = NULL;
    *pId = uId;

    BSFixedString_ctor_BSFixedString(pDest, pName);

    return self;
}
}   // namespace ns_GameScript_Internal_AnimationEventCallback_ctor_u_int_BSFixedString

// @f4 0x1412cfa40
namespace ns_GameScript_Internal_CallbackList_ctor_u_int {
// src: PC_PDB_2019 0x1412cfa40
// GameScript::Internal::CallbackList::CallbackList: an empty callback list for the sender form.

class BSFixedString
{
public:
    BSFixedString();

    const char* pData;
};

// The constructors of the array bases are not declared in BSTArray.h yet; they are called by placeholder.
struct BSTArrayHeapAllocatorInit : BSTArrayHeapAllocator
{
    void BSTArrayHeapAllocator_ctor();  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
};

struct BSTArrayBaseInit : BSTArrayBase
{
    void BSTArrayBase_ctor();  // BSTArrayBase::BSTArrayBase
};

template <class T>
class BSTArray : public BSTArrayHeapAllocatorInit, public BSTArrayBaseInit
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocatorInit::BSTArrayHeapAllocator_ctor();
        BSTArrayBaseInit::BSTArrayBase_ctor();
    }
};

extern const uint32_t BSTScatterTableKernel_deadbeef_273;  // deadbeef sentinel

template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_273), pEntries(0) {}

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t pad20;
    void* pEntries;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

namespace GameScript
{
namespace Internal
{
class CallbackList : public BSIntrusiveRefCounted
{
public:
    CallbackList(unsigned int auiSenderFormID);

    unsigned int uiSenderFormID;
    BSFixedString sEventName;
    BSTArray<void*> kLatentCallbacks;
    BSTHashMap<void*, void*> kEventCallbacks;
};

CallbackList::CallbackList(unsigned int auiSenderFormID) : uiSenderFormID(auiSenderFormID)
{
}
}
}
}   // namespace ns_GameScript_Internal_CallbackList_ctor_u_int

// @f4 0x1412cfaa0
namespace ns_GameScript_Internal_CallbackList_ctor_u_int_BSFixedString {
extern unsigned char BSTScatterTableKernel_deadbeef_273[];

void BSFixedString_ctor_BSFixedString(void* dest, const void* src);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BSFixedString;  // src: PDB 1.10.155

struct LatentCallbacks {  // src: PDB 1.10.155
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    LatentCallbacks() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~LatentCallbacks();
};

#pragma pack(push, 4)
struct CallbackList {  // src: PDB 1.10.155
    uint32_t uiRefCount;
    uint32_t uiSenderFormID;
    BSFixedString* sEventName;
    LatentCallbacks callbacks;
    uint8_t pad24[0x0c];
    uint64_t uiLastFree;
    uint32_t uiFree;
    void* pTerminator;
    uint8_t pad48[8];
    void* pTable;
};
#pragma pack(pop)

// GameScript::Internal::CallbackList::CallbackList  // src: PDB 1.10.155
CallbackList* GameScript_Internal_CallbackList_ctor(CallbackList* self, uint32_t senderFormID, const BSFixedString* eventName) {
    self->uiSenderFormID = senderFormID;
    self->uiRefCount = 0;
    BSFixedString_ctor_BSFixedString(&self->sEventName, eventName);
    self->callbacks.LatentCallbacks::LatentCallbacks();
    self->uiLastFree = 0;
    self->uiFree = 0;
    self->pTerminator = &BSTScatterTableKernel_deadbeef_273[0];
    self->pTable = nullptr;
    return self;
}
}   // namespace ns_GameScript_Internal_CallbackList_ctor_u_int_BSFixedString

// @f4 0x1412cfb00
namespace ns_GameScript_CleanupCallbacksFunctor_ctor {
void BSTObjectArenaScrapAllocBase_ctor();
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_CleanupCallbacksFunctor_ctor(char* arg0, char* arg1)
{
    BSTObjectArenaScrapAllocBase_ctor();
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x10)) = (arg0 + 0x8);
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x20)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0;
    char* value2 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>((arg0 + 0x40)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg1);
    if (value3 != 0) {
        BSScript_Object_IncRef(value3);
    }
    return arg0;
}
}   // namespace ns_GameScript_CleanupCallbacksFunctor_ctor

// @f4 0x1412cfb60
namespace ns_GameScript_CleanupListFunctor_ctor {
void BSScript_Object_IncRef(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* GameScript_CleanupListFunctor_ctor(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        BSScript_Object_IncRef(rhs->pointee);
    return self;
}
}   // namespace ns_GameScript_CleanupListFunctor_ctor

// @f4 0x1412cfc70
namespace ns_BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_dtor {
// The engine's pooled string handle.  src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class GameScript
{
public:
    class AnimCallbackMgr
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct AnimEvent
        {
            uint64_t unk00;
            BSFixedString unk08;
        };
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1412cfc70
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<GameScript::AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1412cfce0
namespace ns_BSTArray_dtor_BGSGameScriptAnimCallbackMgr {
void BSTArray_Clear_BGSGameScriptAnimCallbackMgr(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_BGSGameScriptAnimCallbackMgr(void* apArg1)
{
    BSTArray_Clear_BGSGameScriptAnimCallbackMgr(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cfdc0
namespace ns_BSTObjectArena_dtor_BGSGameScriptAnimCallbackMgr {
class RefCountedItem
{
public:
    virtual void Destroy(uint32_t flags);

    long refCount;  // 08

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }
};

class ItemQueue;

// A block holds 32 item slots followed by the link to the next block.
void BSTObjectArenaScrapAlloc_Deallocate(ItemQueue* queue, void** block);
void BSTObjectArenaScrapAllocBase_dtor(ItemQueue* queue);

class ItemQueue
{
public:
    enum { kBlockItems = 32 };

    uint64_t unk00;     // 00
    void** head;        // 08
    void*** tailLink;   // 10
    void** tail;        // 18
    void** freeBlocks;  // 20
    uint64_t unk28;     // 28
    void** front;       // 30
    uint32_t count;     // 38

    void PopBlock()
    {
        void** next = static_cast<void**>(head[kBlockItems]);
        if (head == tail) {
            unk28 = 0;
            front = 0;
            tailLink = &head;
            tail = 0;
        } else {
            front = next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void BSTObjectArena_dtor_BGSGameScriptAnimCallbackMgr();
};

void ItemQueue::BSTObjectArena_dtor_BGSGameScriptAnimCallbackMgr()
{
    while (count != 0) {
        RefCountedItem* item = static_cast<RefCountedItem*>(*front);
        if (item) {
            item->DecRef();
        }
        ++front;
        if (front >= head + kBlockItems) {
            PopBlock();
        }
        --count;
    }
    while (head) {
        PopBlock();
    }
    tail = 0;
    unk28 = 0;
    front = 0;
    tailLink = &head;
    while (freeBlocks) {
        void** next = static_cast<void**>(freeBlocks[kBlockItems]);
        BSTObjectArenaScrapAlloc_Deallocate(this, freeBlocks);
        freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cff60
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptAnimCallbackMgr {
// Holds an object shared between owners: the count at +0 is the reference count.  src: reasoned name
struct SharedObjectHolder {
    volatile long refCount;  // 0x00
};

// Drops the last reference to the holder's shared object.  src: reasoned name
extern "C" void GameScript_Internal_AnimationEventCallback_dtor(SharedObjectHolder* holder);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// An owner whose shared object lives at +0x08.  src: reasoned name
struct SharedObjectOwner {
    uint8_t pad000[0x08];
    SharedObjectHolder* holder;  // 0x08
};

// Releases the owner's reference and frees the holder when it was the last one.  src: reasoned name
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptAnimCallbackMgr(SharedObjectOwner* self)
{
    SharedObjectHolder* holder = self->holder;
    if (holder != NULL && _InterlockedDecrement(&holder->refCount) == 0) {
        GameScript_Internal_AnimationEventCallback_dtor(holder);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cffc0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptAnimCallbackMgr_2 {
void GameScript_Internal_CallbackList_scalar_deleting_dtor(char*, uint32_t);
void BSFixedString_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptAnimCallbackMgr_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            GameScript_Internal_CallbackList_scalar_deleting_dtor(value1, 1);
        }
    }
    BSFixedString_dtor(arg0);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d0020
namespace ns_BSTScatterTableEntry_dtor_BGSGameScriptAnimCallbackMgr {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedDecrement(long* addend);

void GameScript_Internal_AnimationEventCallback_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor_BGSGameScriptAnimCallbackMgr(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            GameScript_Internal_AnimationEventCallback_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d0080
namespace ns_BSTScatterTableEntry_dtor_BGSGameScriptAnimCallbackMgr_2 {
void GameScript_Internal_CallbackList_scalar_deleting_dtor(char*, uint32_t);
void BSFixedString_dtor(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_BGSGameScriptAnimCallbackMgr_2(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            GameScript_Internal_CallbackList_scalar_deleting_dtor(value1, 1);
        }
    }
    BSFixedString_dtor(arg0);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d0120
namespace ns_BSTSmartPointer_dtor_BGSGameScriptAnimCallbackMgr {
// BSTSmartPointer_dtor_BGSGameScriptAnimCallbackMgr: releases a handle to a shared object holder. The last reference releases the
// holder's contents and returns the holder to the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedObjectHolder
{
    volatile long refCount;
};

void ReleaseSharedObjectHolder(SharedObjectHolder* a_holder);

struct SharedObjectHolderHandle
{
    void BSTSmartPointer_dtor_BGSGameScriptAnimCallbackMgr();

    SharedObjectHolder* holder;
};

void SharedObjectHolderHandle::BSTSmartPointer_dtor_BGSGameScriptAnimCallbackMgr()
{
    SharedObjectHolder* counted = holder;
    if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
        ReleaseSharedObjectHolder(counted);
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, counted, 0);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d01a0
namespace ns_BSTSmartPointer_dtor_BGSGameScriptAnimCallbackMgr_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_BGSGameScriptAnimCallbackMgr_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>((value1 + 0x10));
            if (value3 != 0) {
                long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value3 + 0x8)));
                if (value4 == 0) {
                    char* value5 = *reinterpret_cast<char**>(value3);
                    (*reinterpret_cast<void (***)(char*, uint32_t)>(value3))[0](value3, 1);
                }
            }
            int value7 = MemoryManager_Instance_uiinitFence;
            if (value7 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d0220
namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_dtor_BGSGameScriptAnimCallbackMgr {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_char_dtor_BGSGameScriptAnimCallbackMgr();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_char_dtor_BGSGameScriptAnimCallbackMgr()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d0240
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_dtor

// @f4 0x1412d0260
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_dtor

// @f4 0x1412d02a0
namespace ns_std_Func_impl_dtor_BGSGameScriptAnimCallbackMgr {
void BSFixedString_dtor(void* member);
extern char std_Func_impl_vftable_59[];
extern char std_Func_base_vftable_9[];

// src: reasoned name (a destructor body written out: stores its own vtable std_Func_impl_vftable_59, destroys the member at offset 0x10
// with BSFixedString_dtor, then restores the base vtable std_Func_base_vftable_9).
void std_Func_impl_dtor_BGSGameScriptAnimCallbackMgr(void** object)
{
    object[0] = std_Func_impl_vftable_59;
    BSFixedString_dtor(reinterpret_cast<char*>(object) + 0x10);
    object[0] = std_Func_base_vftable_9;
}
}   // namespace ns_std_Func_impl_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d02f0
namespace ns_GameScript_Internal_AnimationEventCallback_dtor {
struct PooledSharedObject;

struct SharedObjectHolder {
    uint8_t unknown00[8];
    PooledSharedObject* object;
    uint8_t unknown10[8];
    void* name;
};

extern uint32_t MemoryManager_Instance_uiinitFence; // pool init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // pool
void BSFixedString_dtor(void** name);
int BSScript_Object_DecRef(PooledSharedObject* object);
void BSScript_Object_dtor(PooledSharedObject* object);
void MemoryManager_UpdateInitState(void* pool, uint32_t* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// src: reasoned name (releases the name, then drops the shared object and returns it to the pool when unreferenced)
void ReleaseSharedObjectHolder(SharedObjectHolder* holder)
{
    BSFixedString_dtor(&holder->name);
    PooledSharedObject* object = holder->object;
    if (object && BSScript_Object_DecRef(object) == 0) {
        BSScript_Object_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
}
}   // namespace ns_GameScript_Internal_AnimationEventCallback_dtor

// @f4 0x1412d0360
namespace ns_GameScript_Internal_CallbackList_dtor {
uint64_t BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr_2(uint64_t, uint64_t, uint8_t);
uint64_t BSTArray_Clear_BGSGameScriptAnimCallbackMgr(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr_2[];

uint64_t GameScript_Internal_CallbackList_dtor(uint64_t arg1)
{
    BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr_2((arg1 + 0x30), reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr_2), 1);
    BSTArray_Clear_BGSGameScriptAnimCallbackMgr(arg1 + 0x10, 1);
    BSTArrayBase_dtor(arg1 + 0x20);
    BSTArrayHeapAllocator_dtor(arg1 + 0x10);
    return BSFixedString_dtor(arg1 + 0x8);
}
}   // namespace ns_GameScript_Internal_CallbackList_dtor

// @f4 0x1412d03b0
namespace ns_GameScript_CleanupCallbacksFunctor_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);
void BSTObjectArena_dtor_BGSGameScriptAnimCallbackMgr(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_CleanupCallbacksFunctor_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x40));
    if (value1 != 0) {
        uint32_t result2 = BSScript_Object_DecRef(value1);
        if (result2 == 0) {
            BSScript_Object_dtor(value1);
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
    }
    BSTObjectArena_dtor_BGSGameScriptAnimCallbackMgr(arg0);
}
}   // namespace ns_GameScript_CleanupCallbacksFunctor_dtor

// @f4 0x1412d0420
namespace ns_GameScript_CleanupListFunctor_dtor {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct GameScript_CleanupListFunctor_dtor_Struct
{
    void* unk00;
};

extern "C" void GameScript_CleanupListFunctor_dtor(GameScript_CleanupListFunctor_dtor_Struct* self)
{
    void* ptr = self->unk00;
    if (ptr == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(ptr) != 0) {
        return;
    }
    BSScript_Object_dtor(ptr);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_GameScript_CleanupListFunctor_dtor

// @f4 0x1412d04f0
namespace ns_BSTScatterTableEntry_operator_assign_BGSGameScriptAnimCallbackMgr {
struct SharedRefTarget {
    void* dispatch;
    long refCount;
};

struct SharedRefPayload {
    virtual void unk00(int flags) = 0;
};

struct SharedRefBlock {
    uint32_t key;
    uint32_t unk04;
    SharedRefTarget* target;
    uint64_t unk10;
};

struct SharedRefSource {
    uint32_t key;
    uint32_t unk04;
    SharedRefTarget* target;
    uint64_t unk10;
};

SharedRefBlock* BSTScatterTableEntry_operator_assign_BGSGameScriptAnimCallbackMgr(SharedRefBlock* dest, const SharedRefSource* source)
{
    dest->key = source->key;

    SharedRefTarget* incoming = source->target;
    SharedRefTarget* previous = dest->target;
    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        dest->target = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
        {
            SharedRefPayload* payload = (SharedRefPayload*)previous;
            payload->unk00(1);
        }
    }

    dest->unk10 = source->unk10;
    return dest;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d0550
namespace ns_BSTScatterTableEntry_operator_assign_BGSGameScriptAnimCallbackMgr_2 {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* self);
extern "C" void GameScript_Internal_CallbackList_scalar_deleting_dtor(void* self, int32_t flag);

struct RefCounted {
    volatile long refCount;
};

struct Obj {
    uint64_t unk00;
    RefCounted* ptr08;
    uint64_t unk10;
};

extern "C" Obj* BSTScatterTableEntry_operator_assign_BGSGameScriptAnimCallbackMgr_2(Obj* self, Obj* other)
{
    BSFixedString_operator_assign_BSFixedString(self);

    RefCounted* src = other->ptr08;
    RefCounted* old = self->ptr08;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                GameScript_Internal_CallbackList_scalar_deleting_dtor(old, 1);
            }
        }
    }

    self->unk10 = other->unk10;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d05b0
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d05f0
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_AnimationCallbacks {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_GameScript_Internal_AnimationCallbacks(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_GameScript_Internal_AnimationCallbacks(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_AnimationCallbacks

// @f4 0x1412d0630
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_2 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void GameScript_Internal_AnimationEventCallback_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_2(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            GameScript_Internal_AnimationEventCallback_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d06b0
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_AnimationEventCallback {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void GameScript_Internal_AnimationEventCallback_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_GameScript_Internal_AnimationEventCallback(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            GameScript_Internal_AnimationEventCallback_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_AnimationEventCallback

// @f4 0x1412d0720
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_3 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void GameScript_Internal_CallbackList_scalar_deleting_dtor(RefObject* object, int decrement);

RefPointer* BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_3(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                GameScript_Internal_CallbackList_scalar_deleting_dtor(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d0760
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_CallbackList {
void GameScript_Internal_CallbackList_scalar_deleting_dtor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_operator_assign_GameScript_Internal_CallbackList(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                GameScript_Internal_CallbackList_scalar_deleting_dtor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_CallbackList

// @f4 0x1412d07a0
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_LatentAnimationCallback {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_LatentAnimationCallback(RefObject* object);

RefPtr* BSTSmartPointer_operator_assign_GameScript_Internal_LatentAnimationCallback(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_LatentAnimationCallback(previous);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_LatentAnimationCallback

// @f4 0x1412d07d0
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSScript_Object_IncRef(char*);
uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value1 != value2) {
        if (value1 != 0) {
            BSScript_Object_IncRef(value1);
        }
        *reinterpret_cast<char**>(arg0) = value1;
        if (value2 != 0) {
            uint32_t result4 = BSScript_Object_DecRef(value2);
            if (result4 == 0) {
                BSScript_Object_dtor(value2);
                int value6 = MemoryManager_Instance_uiinitFence;
                if (value6 != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(value2, false);
            }
        }
    }
    return arg0;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4

// @f4 0x1412d0b70
namespace ns_GameScript_SaveArrayFunctor_operator_call {
struct BSStorage;

namespace GameScript
{
namespace Internal
{
struct LatentAnimationCallback
{
    bool Save(BSStorage& storage) const;
};
}
}

struct SmartPtr
{
    GameScript::Internal::LatentAnimationCallback* pPtr;
};

struct SaveFunctor
{
    bool bSuccess;
    char pad[7];
    BSStorage* rkStorage;
};

enum ForEachResult
{
    kContinue = 0,
    kStop = 1
};

bool GameScript_Internal_LatentAnimationCallback_Save(GameScript::Internal::LatentAnimationCallback const* self, BSStorage* storage);

// src: PC_PDB_2019 0x1412d0b70
ForEachResult GameScript_SaveArrayFunctor_operator_call(SaveFunctor* functor, const SmartPtr& akValue)
{
    functor->bSuccess = functor->bSuccess && akValue.pPtr != nullptr && GameScript_Internal_LatentAnimationCallback_Save(akValue.pPtr, functor->rkStorage);
    return functor->bSuccess ? kStop : kContinue;
}
}   // namespace ns_GameScript_SaveArrayFunctor_operator_call

// @f4 0x1412d0bc0
namespace ns_GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr {
class SaveEntry;
class SaveStream;

bool GameScript_Internal_AnimationCallbacks_Save(SaveEntry* entry, void* context, SaveStream* stream);

enum VisitResult {
    kStop = 0,
    kContinue = 1
};

struct SaveEntryVisitor {
    bool succeeded;
    SaveStream* stream;
    void* context;

    VisitResult GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr(const void* key, SaveEntry* const& entry);
};

// Writes each entry to the stream while every write so far has succeeded; stops at the first failure.
VisitResult SaveEntryVisitor::GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr(const void* key, SaveEntry* const& entry)
{
    succeeded = succeeded && entry && GameScript_Internal_AnimationCallbacks_Save(entry, context, stream);
    return succeeded ? kContinue : kStop;
}
}   // namespace ns_GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d0c10
namespace ns_GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr_2 {
// GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr_2: a visitor's step for one item: while all earlier steps succeeded, the item (when there is one) goes to
// GameScript_Internal_AnimationEventCallback_Save with the two values the visitor carries; the visitor keeps whether this step succeeded too and answers
// 1 (go on) while it has, else 0. The key argument is not used. The visitor and the item are private stand-ins in own
// words.

struct VisitedItem;
struct FirstValue;
struct SecondValue;

bool GameScript_Internal_AnimationEventCallback_Save(VisitedItem* item, SecondValue* second, FirstValue* first);

struct AllVisitor
{
    uint32_t GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr_2(void* key, VisitedItem* const& item);

    bool succeeded;
    FirstValue* first;
    SecondValue* second;
};

uint32_t AllVisitor::GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr_2(void* key, VisitedItem* const& item)
{
    succeeded = succeeded && item && GameScript_Internal_AnimationEventCallback_Save(item, second, first);
    return succeeded ? 1 : 0;
}
}   // namespace ns_GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d0c60
namespace ns_GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr_3 {
// GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr_3: a visitor's step for one item: while all earlier steps succeeded, the item (when there is one) goes to
// GameScript_Internal_CallbackList_Save with the two values the visitor carries; the visitor keeps whether this step succeeded too and answers
// 1 (go on) while it has, else 0. The key argument is not used. The visitor and the item are private stand-ins in own
// words.

struct VisitedItem;
struct FirstValue;
struct SecondValue;

bool GameScript_Internal_CallbackList_Save(VisitedItem* item, SecondValue* second, FirstValue* first);

struct AllVisitor
{
    uint32_t GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr_3(void* key, VisitedItem* const& item);

    bool succeeded;
    FirstValue* first;
    SecondValue* second;
};

uint32_t AllVisitor::GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr_3(void* key, VisitedItem* const& item)
{
    succeeded = succeeded && item && GameScript_Internal_CallbackList_Save(item, second, first);
    return succeeded ? 1 : 0;
}
}   // namespace ns_GameScript_SaveMapFunctor_operator_call_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d0ce0
namespace ns_GameScript_AnimationEventArguments_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptAnimCallbackMgr(void* var, const void* a1, const void* a2);
void __fastcall BSScript_Variable_FromString(void* var, const void* str);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS_2) { etMemContextS_2 = ctx; }
    ~MemCtx() { etMemContextS_2 = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Src {
    const void* p0;
    uint64_t str8;
    const void* p10;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1412d0ce0
bool PackStruct(const Src& src, VarArray& outArr) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&outArr, 2);
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptAnimCallbackMgr(&tmp, src.p0, src.p10);
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable tmp(TypeInfo(2));
        BSScript_Variable_FromString(&tmp, &src.str8);
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace ns_GameScript_AnimationEventArguments_operator_call

// @f4 0x1412d0df0
namespace ns_GameScript_CleanupCallbacksFunctor_operator_call {
// src: PC_PDB_2019 0x1412d0df0 GameScript::`anonymous namespace'::CleanupCallbacksFunctor::operator()
// (unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks> const& aspWaitingObjects, bool& arRemove).
// The class is in an anonymous namespace, so the placeholder name stays.

// src: PC_PDB_2019 GameScript::Internal::AnimationCallbacks::RemoveAllEvents
void GameScript_Internal_AnimationCallbacks_RemoveAllEvents(uint8_t*, uint8_t*);
// src: PC_PDB_2019 BSTObjectArena<BSTSmartPointer<AnimationCallbacks>, BSTObjectArenaScrapAlloc, 32>::Reserve
uint8_t* BSTObjectArena_Reserve_BGSGameScriptAnimCallbackMgr(uint8_t*);

// The two counts compared at +0x1c and +0x20 of AnimationCallbacks. The game loads the first into a register and
// compares it with the second in memory: the first is read as a volatile member.
struct Counts
{
    uint8_t pad0[0x1c];
    volatile uint32_t a;
    uint32_t b;
};

uint32_t GameScript_CleanupCallbacksFunctor_operator_call(uint8_t* self, uint64_t, uint8_t** aspWaitingObjects, uint8_t* arRemove)
{
    GameScript_Internal_AnimationCallbacks_RemoveAllEvents(*aspWaitingObjects, self + 0x40);
    Counts* s = (Counts*)*aspWaitingObjects;
    if (s->a == s->b) {
        uint8_t** p = (uint8_t**)BSTObjectArena_Reserve_BGSGameScriptAnimCallbackMgr(self);
        if (p) {
            *p = *aspWaitingObjects;
            uint8_t* o = *aspWaitingObjects;
            if (o) {
                _InterlockedIncrement((long*)(o + 0x8));
            }
        }
        *arRemove = 1;
    } else {
        *arRemove = 0;
    }
    return 1;
}
}   // namespace ns_GameScript_CleanupCallbacksFunctor_operator_call

// @f4 0x1412d0e60
namespace ns_GameScript_CleanupListFunctor_operator_call {
extern void GameScript_Internal_CallbackList_RemoveEvent(void* a, void* b, void** c, unsigned char* d);

int GameScript_CleanupListFunctor_operator_call(void* a, void* unused, void** b, unsigned char* out) {
    GameScript_Internal_CallbackList_RemoveEvent(*b, a, b, out);
    char* o = (char*)*b;
    if (*(int*)(o + 0x20) == 0 && *(int*)(o + 0x34) - *(int*)(o + 0x38) == 0) {
        *out = 1;
    } else {
        *out = 0;
    }
    return 1;
}
}   // namespace ns_GameScript_CleanupListFunctor_operator_call

// @f4 0x1412d0ec0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct BSTScatterTableEntry_scalar_deleting_dtor_Pathfind_Struct {
    uint64_t unk00;
    RefCounted* ptr08;
    uint64_t unk10;
};

extern "C" BSTScatterTableEntry_scalar_deleting_dtor_Pathfind_Struct* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr(BSTScatterTableEntry_scalar_deleting_dtor_Pathfind_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    RefCounted* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR dtor = reinterpret_cast<FUN_VTABLE_DTOR>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d0f40
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_2 {
class MemoryManager;

struct SharedScriptStorage {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner {
    void* unknown00;
    SharedScriptStorage* storage;
    void* value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void GameScript_Internal_AnimationEventCallback_dtor(SharedScriptStorage* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner* DestroySharedScriptStorageOwner(SharedScriptStorageOwner* owner, uint32_t flags)
{
    SharedScriptStorage* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        GameScript_Internal_AnimationEventCallback_dtor(storage);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d0ff0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_3 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* GameScript_Internal_CallbackList_scalar_deleting_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_3(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        void* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m0) == 0)
        {
            GameScript_Internal_CallbackList_scalar_deleting_dtor(value, 1);
        }
    }
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d1070
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d10e0
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTSmartPointer_dtor_BGSGameScriptAnimCallbackMgr_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_2(void* apArg1, int apArg2)
{
    BSTSmartPointer_dtor_BGSGameScriptAnimCallbackMgr_2(apArg1, apArg2);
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
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d1140
namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412d1140 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412d1140* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412d1140* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412d1140* CachedErrorMessageImpl1412d1140::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d11b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412d11b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412d11b0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412d11b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412d11b0* CachedErrorMessageImpl1412d11b0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d1220
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_2 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412d1220 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412d1220* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412d1220* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412d1220* CachedErrorMessageImpl1412d1220::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d1290
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char std_Func_base_vftable_9[];
extern unsigned char std_Func_impl_vftable_59[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr(Object* apArg1, int apArg2)
{
    apArg1->m0 = std_Func_impl_vftable_59;
    BSFixedString_dtor(&apArg1->m10, apArg2);
    apArg1->m0 = std_Func_base_vftable_9;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d1300
namespace ns_GameScript_AnimCallbackMgr_AnimEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* GameScript_AnimCallbackMgr_AnimEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_GameScript_AnimCallbackMgr_AnimEvent_scalar_deleting_dtor

// @f4 0x1412d1360
namespace ns_GameScript_Internal_AnimationCallbacks_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_Internal_AnimationCallbacks_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_Internal_AnimationCallbacks_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_Internal_AnimationCallbacks_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_Internal_AnimationCallbacks_scalar_deleting_dtor

// @f4 0x1412d13c0
namespace ns_GameScript_Internal_AnimationEventCallback_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void GameScript_Internal_AnimationEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* GameScript_Internal_AnimationEventCallback_scalar_deleting_dtor(void* object, uint32_t flags)
{
    GameScript_Internal_AnimationEventCallback_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_Internal_AnimationEventCallback_scalar_deleting_dtor

// @f4 0x1412d1420
namespace ns_GameScript_Internal_CallbackList_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr_2(void*, void (*)(), unsigned char);
void* BSTArray_Clear_BGSGameScriptAnimCallbackMgr(void*, unsigned char);
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr_2();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(void*);

void* GameScript_Internal_CallbackList_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_KillTable_BGSGameScriptAnimCallbackMgr_2(&apArg1->m30, BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr_2, 1);
    BSTArray_Clear_BGSGameScriptAnimCallbackMgr(&apArg1->m10, 1);
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace ns_GameScript_Internal_CallbackList_scalar_deleting_dtor

// @f4 0x1412d14c0
namespace ns_GameScript_Internal_LatentAnimationCallback_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x10];
    RefCounted* ref;
};

extern "C" Cls* GameScript_Internal_LatentAnimationCallback_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    RefCounted* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(RefCounted*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_GameScript_Internal_LatentAnimationCallback_scalar_deleting_dtor

// @f4 0x1412d1570
namespace ns_BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_Add_BGSGameScriptAnimCallbackMgr {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BSFixedString_ctor_BSFixedString(void*, void*);

struct Functor {
    void* vftable;
    void* allocator;
};

struct Elem {
    uint32_t m_o0;
    uint32_t m_o4;
    uint64_t m_o8;
};

struct Obj {
    Elem* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint8_t m_o10[1];
};

uint32_t BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_Add_BGSGameScriptAnimCallbackMgr(Obj* self, Elem* src) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o10, &functor, self->m_o8, 0x10);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        Elem* elem = self->m_o0 + idx;
        if (elem) {
            elem->m_o0 = src->m_o0;
            BSFixedString_ctor_BSFixedString(&elem->m_o8, &src->m_o8);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_GameScript_AnimCallbackMgr_AnimEvent_BSTArrayHeapAllocator_Add_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d1600
namespace ns_BSTArray_Add_BGSGameScriptAnimCallbackMgr {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class LatentAnimationCallback : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> GameScript_Internal_LatentAnimationCallbackPtr;

// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct GameScript_Internal_LatentAnimationCallbackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Internal_LatentAnimationCallbackPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Internal_LatentAnimationCallbackPtrArray::Add(const GameScript_Internal_LatentAnimationCallbackPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Internal_LatentAnimationCallbackPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Internal_LatentAnimationCallbackPtr*>(data)[index]) GameScript_Internal_LatentAnimationCallbackPtr(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d1670
namespace ns_BSTObjectArena_Add_BGSGameScriptAnimCallbackMgr {
char* BSTObjectArena_Reserve_BGSGameScriptAnimCallbackMgr();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_BGSGameScriptAnimCallbackMgr(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_BGSGameScriptAnimCallbackMgr();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace ns_BSTObjectArena_Add_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d19f0
namespace ns_BSTArray_AddUninitialized_BGSGameScriptAnimCallbackMgr {
struct GameScript_AnimCallbackMgr_AnimEvent;  // GameScript::AnimCallbackMgr::AnimEvent

// BSTArray<GameScript::AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator>
struct GameScript_AnimCallbackMgr_AnimEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_AnimCallbackMgr_AnimEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::AnimCallbackMgr::AnimEvent) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d1a30
namespace ns_BSTArray_AddUninitialized_BGSGameScriptAnimCallbackMgr_2 {
struct BSTSmartPointerGameScript_Internal_LatentAnimationCallbackBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LatentAnimationCallbackBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_LatentAnimationCallbackBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d1a70
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptAnimCallbackMgr {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptAnimCallbackMgr(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d1ac0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptAnimCallbackMgr_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptAnimCallbackMgr_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d1b10
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptAnimCallbackMgr_3 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptAnimCallbackMgr_3(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d1ce0
namespace ns_BSTArray_Clear_BGSGameScriptAnimCallbackMgr {
extern "C" void BSFixedString_dtor(void* member);

struct _1412d1ce0_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x8];
    ~_1412d1ce0_Elem() { BSFixedString_dtor(member); }
};

struct _ElementArray_1412d1ce0 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_1412d1ce0_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_1412d1ce0_Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via BSFixedString_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_1412d1ce0::ClearElements(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_1412d1ce0_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d1d50
namespace ns_BSTArray_Clear_BGSGameScriptAnimCallbackMgr_2 {
struct RefObj { virtual void Delete(unsigned int); long refs; };
struct Node { long refs; char pad[0xc]; RefObj* obj; };
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
struct NodeArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    void BSTArray_Clear_BGSGameScriptAnimCallbackMgr(bool freeMemory);
};
void NodeArray::BSTArray_Clear_BGSGameScriptAnimCallbackMgr(bool freeMemory) {
    Node** items = (Node**)alloc.data;
    if (items) {
        unsigned int n = base.size;
        if (n) {
            unsigned __int64 count = n;
            do {
                Node* node = *items;
                if (node && _InterlockedDecrement(&node->refs) == 0) {
                    RefObj* o = node->obj;
                    if (o && _InterlockedDecrement(&o->refs) == 0) o->Delete(1);
                    if (MemoryManager_Instance_uiinitFence.state != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Instance_cbuffer.Deallocate(node, false);
                }
                ++items;
            } while (--count);
        }
        if (freeMemory) alloc.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d1e60
namespace ns_BSTObjectArena_Clear_BGSGameScriptAnimCallbackMgr {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj {
    virtual ~RefObj();
    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d1fc0
namespace ns_BSTObjectArena_ClearFront_BGSGameScriptAnimCallbackMgr {
// src: reasoned name. A counted object (count at +8), deleted through its virtual destructor at zero.
class StackedCounted0 {
public:
    virtual ~StackedCounted0();
    long refCount;  // 08
};

// src: reasoned name. A stack of counted pointers kept in 0x100-byte blocks: the block at +8, the top at +0x30 and
// the count at +0x38.
struct CountedPointerStack0 {
    void* unk00;                  // 00
    char* block;                  // 08
    char unk10[0x20];
    StackedCounted0** top;  // 30
    uint32_t count;               // 38
};

void BSTObjectArena_RemoveHeadPage_BGSGameScriptAnimCallbackMgr(CountedPointerStack0* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Drops the top pointer's reference, steps past it (moving to
// the next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront_BGSGameScriptAnimCallbackMgr(CountedPointerStack0* stack, bool flag)
{
    StackedCounted0* object = *stack->top;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    ++stack->top;
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0x100) {
        BSTObjectArena_RemoveHeadPage_BGSGameScriptAnimCallbackMgr(stack, flag);
    }
    --stack->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d20a0
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptAnimCallbackMgr {
struct Base { char b[8]; };
void BSFixedString_ctor_BSFixedString(Base* self, void* name) throw();

struct Obj : Base {
    long* ref;
    void* extra;
};

void BSTScatterTableKernel_ConstructEntry_BGSGameScriptAnimCallbackMgr(Obj* self, void* extra, void* name, long** src) {
    if (self) {
        BSFixedString_ctor_BSFixedString(self, name);
        self->ref = *src;
        if (*src)
            _InterlockedIncrement(*src);
        self->extra = extra;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d20f0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptAnimCallbackMgr {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptAnimCallbackMgr(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2130
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptAnimCallbackMgr_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptAnimCallbackMgr_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2170
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptAnimCallbackMgr_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptAnimCallbackMgr_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d21f0
namespace ns_BSTScatterTableKernel_DestructEntry_BGSGameScriptAnimCallbackMgr {
void GameScript_Internal_CallbackList_scalar_deleting_dtor(char*, uint32_t);
void BSFixedString_dtor(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_DestructEntry_BGSGameScriptAnimCallbackMgr(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            GameScript_Internal_CallbackList_scalar_deleting_dtor(value1, 1);
        }
    }
    BSFixedString_dtor(arg0);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2230
namespace ns_BSTArray_DestructItems_BGSGameScriptAnimCallbackMgr {
struct BSFixedString { ~BSFixedString(); void* data; };
struct KeyedString { void* key; BSFixedString value; };
struct KeyedStringArray { KeyedString* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyedStringArray::DestroyRange(uint32_t index, uint32_t count) { KeyedString* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~KeyedString(); }
}   // namespace ns_BSTArray_DestructItems_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2270
namespace ns_BSTArray_DestructItems_BGSGameScriptAnimCallbackMgr_2 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void*, bool) throw();
    void MemoryManager_UpdateInitState(int*) throw();
};
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

struct BSIntrusiveRefCounted { long refCount; };
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() throw() {
        T* object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine() throw();
};
}
namespace GameScript { namespace Internal {
class LatentAnimationCallback : public BSIntrusiveRefCounted {
public:
    unsigned uiRemainingEvents;
    unsigned uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    static void operator delete(void* memory) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(memory, false);
    }
};
} }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> CallbackPtr;

template<>
// src: PC_PDB_2019 0x1412d2270
void BSTArray<CallbackPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    CallbackPtr* next = static_cast<CallbackPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~CallbackPtr();
}
}   // namespace ns_BSTArray_DestructItems_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2430
namespace ns_BSTHashMapBase_GetAt_BGSGameScriptAnimCallbackMgr {
struct Table
{
    char pad000[0x20];
    void* entries;                  // 0x20
};

struct Owner
{
    char pad000[8];
    Table table;          // 0x08
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);
extern void* BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr(Table* table, void* entries, uint32_t hash, const uint32_t* key, void* out);

void* BSTHashMapBase_GetAt_BGSGameScriptAnimCallbackMgr(Owner* self, const uint32_t* key, void* out)
{
    Table* table = &self->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr(table, table->entries, hash, key, out);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d24a0
namespace ns_BSTHashMapBase_GetAt_BGSGameScriptAnimCallbackMgr_2 {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BGSGameScriptAnimCallbackMgr_2(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2500
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_4 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_4

// @f4 0x1412d2560
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_5 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_5

// @f4 0x1412d25c0
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_6 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_6

// @f4 0x1412d2620
namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr {
// BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2670
namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr_2 {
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
void BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_2(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr_2(HashTable* table, uint64_t* key, void* destination)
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
        BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_2(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2710
namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr_3 {
struct Obj;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t key, uint32_t flag);

struct Table {
    void BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_3(void* bucket, uint32_t hash, void* key, void* extra);
};

struct Obj {
    char pad[0x20];
    void* bucket;
    void BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr_3(uint64_t* key, void* extra);
};

void BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_3(Obj* self, void* bucket, uint32_t hash, uint64_t* key, void* extra);

void Obj::BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr_3(uint64_t* key, void* extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_GetAt_BGSGameScriptAnimCallbackMgr_3(this, bucket, hash, key, extra);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d2770
namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_GetErrorMsg_BGSGameScriptAnimCallbackMgr {
void BSFixedString_ctor_char(char**, char*);
void atexit_atonexit(char*);
void BSFixedString_operator_shl(char*, char*);
void BSFixedString_operator_assign_BSFixedString(char*, char*);
extern char atexit_BSFixedString_QEmptyString_empty_address[];
extern char string_2[];
extern char* BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSScript_Internal_CachedErrorMessageImpl_char_GetErrorMsg_BGSGameScriptAnimCallbackMgr(char* arg0, char* arg1)
{
    uint32_t value1 = BSFixedString_QEmptyString_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        BSFixedString_QEmptyString_local_static_guard = value2;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    char* value6 = BSFixedString_QEmptyString_empty;
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value7 == value6) {
        char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
        BSFixedString_operator_shl((arg0 + 0x10), value8);
    }
    BSFixedString_operator_assign_BSFixedString(arg1, (arg0 + 0x10));
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_char_GetErrorMsg_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d27f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_3dbd811f_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_3dbd811f_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3dbd811f_GetErrorMsg

// @f4 0x1412d2870
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_GetErrorMsg {
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern const char string_2[];
    extern const char string_1049[];
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString* BSFixedString_operator_shl(BSFixedString* self, const char* s);
    BSFixedString* BSFixedString_operator_assign_BSFixedString(BSFixedString* self, const BSFixedString& rhs);
}

struct BSStringT {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : string_2; }
};

struct CachedErrorMessageImpl {
    void* vtbl;
    const char** pStr;
    BSFixedString cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x1412d2870
    void GetErrorMsg(BSFixedString* arMessage) const;
};

void CachedErrorMessageImpl::GetErrorMsg(BSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        const char* s = *pStr;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, string_1049, s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign_BSFixedString(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_845510b3_GetErrorMsg

// @f4 0x1412d2940
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d29a0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_2 {
// BSTScatterTableEntry<BSScript::Object*, BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSScript::Object* and values BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2a00
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_3 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d2b60
namespace ns_BSTScatterTableDefaultHashPolicy_BSScript_Object_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BSScript_Object_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSScript_Object_Hash

// @f4 0x1412d2cd0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2ce0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr_2 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr_2()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2cf0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr_3 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr_3()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d2d00
namespace ns_BSTObjectArena_PageEnd_BGSGameScriptAnimCallbackMgr {
void* BSTObjectArena_PageEnd_BGSGameScriptAnimCallbackMgr(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEnd_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2d10
namespace ns_BSTObjectArena_QEmpty_BGSGameScriptAnimCallbackMgr {
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30;
    unsigned int value;
};

// src: reasoned — true when the dword field at 0x38 is zero
bool BSTObjectArena_QEmpty_BGSGameScriptAnimCallbackMgr(Self* self)
{
    return !self->value;
}
}   // namespace ns_BSTObjectArena_QEmpty_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2d20
namespace ns_GameScript_Internal_AnimationCallbacks_QEmpty {
// An object with two 32-bit values at +0x1C and +0x20.
struct Counter
{
	void* unk00;   // 00
	void* unk08;   // 08
	void* unk10;   // 10
	int unk18;     // 18
	int m_used;    // 1C
	int m_total;   // 20

	bool GameScript_Internal_AnimationCallbacks_QEmpty() const;
};

// True when the two values are equal.
bool Counter::GameScript_Internal_AnimationCallbacks_QEmpty() const
{
	return m_used - m_total == 0;
}
}   // namespace ns_GameScript_Internal_AnimationCallbacks_QEmpty

// @f4 0x1412d2d30
namespace ns_GameScript_Internal_CallbackList_QEmpty {
// Reasoned: whether nothing is pending (0x20) and the two counters (0x34, 0x38) agree.
struct GameScript_Internal_CallbackList_QEmpty_Object
{
    bool GameScript_Internal_CallbackList_QEmpty() const;

    uint8_t  unk00[0x20];
    uint32_t pending; // 0x20
    uint8_t  unk24[0x10];
    int32_t  issued;  // 0x34
    int32_t  done;    // 0x38
};

bool GameScript_Internal_CallbackList_QEmpty_Object::GameScript_Internal_CallbackList_QEmpty() const
{
    if (pending == 0 && issued - done == 0)
        return true;
    return false;
}
}   // namespace ns_GameScript_Internal_CallbackList_QEmpty

// @f4 0x1412d2d50
namespace ns_GameScript_Internal_CallbackList_QEventName {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* GameScript_Internal_CallbackList_QEventName(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_GameScript_Internal_CallbackList_QEventName

// @f4 0x1412d2d60
namespace ns_GameScript_Internal_AnimationCallbacks_QFormID {
// The object whose state word at 0x0C this reads (src: reasoned name).
struct UnkObject
{
    uint8_t unknown00[0x0C];
    uint32_t state0C;
};

uint32_t GameScript_Internal_AnimationCallbacks_QFormID(UnkObject* object)
{
    return object->state0C;
}
}   // namespace ns_GameScript_Internal_AnimationCallbacks_QFormID

// @f4 0x1412d2d70
namespace ns_BSTSingletonSDM_QInstance_BGSGameScriptAnimCallbackMgr {
extern void* BSTSingletonSDMBase_pinstanceS_310;

void* BSTSingletonSDM_QInstance_BGSGameScriptAnimCallbackMgr()
{
    return BSTSingletonSDMBase_pinstanceS_310;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2d80
namespace ns_BSTSingletonSDMBase_QInstance_BGSGameScriptAnimCallbackMgr {
extern void* BSTSingletonSDMBase_pinstanceS_310;

void* BSTSingletonSDMBase_QInstance_BGSGameScriptAnimCallbackMgr()
{
    return BSTSingletonSDMBase_pinstanceS_310;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2d90
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSGameScriptAnimCallbackMgr {
extern char BSTSingletonSDMBase_pinstanceS_310;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_BGSGameScriptAnimCallbackMgr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_BGSGameScriptAnimCallbackMgr() const
{
    return &BSTSingletonSDMBase_pinstanceS_310;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2da0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptAnimCallbackMgr {
void* BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptAnimCallbackMgr(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2db0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptAnimCallbackMgr_2 {
void* BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptAnimCallbackMgr_2(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2dc0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptAnimCallbackMgr_3 {
void* BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptAnimCallbackMgr_3(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d2dd0
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptAnimCallbackMgr {
void* BSTScatterTableEntry_QKey_BGSGameScriptAnimCallbackMgr(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2de0
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptAnimCallbackMgr_2 {
void* BSTScatterTableEntry_QKey_BGSGameScriptAnimCallbackMgr_2(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2df0
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptAnimCallbackMgr_3 {
void* BSTScatterTableEntry_QKey_BGSGameScriptAnimCallbackMgr_3(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d2e00
namespace ns_BSTHashMapBase_QSize_BGSGameScriptAnimCallbackMgr {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSGameScriptAnimCallbackMgr(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2e10
namespace ns_BSTHashMapBase_QSize_BGSGameScriptAnimCallbackMgr_2 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSGameScriptAnimCallbackMgr_2(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2e20
namespace ns_BSTHashMapBase_QSize_BGSGameScriptAnimCallbackMgr_3 {
struct ObjectWithCounts {
  void *unk00;
  uint32_t unk08;
  uint32_t value0c;
  uint32_t value10;
};

int BSTHashMapBase_QSize_BGSGameScriptAnimCallbackMgr_3(const ObjectWithCounts *object) {
  return object->value0c - object->value10;
}
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d2e30
namespace ns_BSTObjectArena_QSize_BGSGameScriptAnimCallbackMgr {
// Stand-in view of the object whose dword at 0x38 this reads.
struct ObjectFields38
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int32_t value38;
};

// Reads the value at 0x38.
int32_t BSTObjectArena_QSize_BGSGameScriptAnimCallbackMgr(const ObjectFields38* holder)
{
    return holder->value38;
}
}   // namespace ns_BSTObjectArena_QSize_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2e40
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptAnimCallbackMgr {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptAnimCallbackMgr(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2e50
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptAnimCallbackMgr_2 {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptAnimCallbackMgr_2(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2e60
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptAnimCallbackMgr_3 {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptAnimCallbackMgr_3(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d2e70
namespace ns_GameScript_SaveArrayFunctor_QSuccess {
unsigned char GameScript_SaveArrayFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}
}   // namespace ns_GameScript_SaveArrayFunctor_QSuccess

// @f4 0x1412d2e80
namespace ns_GameScript_SaveMapFunctor_QSuccess_BGSGameScriptAnimCallbackMgr {
unsigned char GameScript_SaveMapFunctor_QSuccess_BGSGameScriptAnimCallbackMgr(const unsigned char* value)
{
    return *value;
}
}   // namespace ns_GameScript_SaveMapFunctor_QSuccess_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2e90
namespace ns_GameScript_SaveMapFunctor_QSuccess_BGSGameScriptAnimCallbackMgr_2 {
unsigned char GameScript_SaveMapFunctor_QSuccess_BGSGameScriptAnimCallbackMgr_2(const unsigned char* value)
{
    return *value;
}
}   // namespace ns_GameScript_SaveMapFunctor_QSuccess_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2ea0
namespace ns_GameScript_SaveMapFunctor_QSuccess_BGSGameScriptAnimCallbackMgr_3 {
unsigned char GameScript_SaveMapFunctor_QSuccess_BGSGameScriptAnimCallbackMgr_3(const unsigned char* value)
{
    return *value;
}
}   // namespace ns_GameScript_SaveMapFunctor_QSuccess_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d2eb0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptAnimCallbackMgr {
extern char BSTScatterTableKernel_deadbeef_273;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptAnimCallbackMgr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptAnimCallbackMgr() const
{
    return &BSTScatterTableKernel_deadbeef_273;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2ec0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptAnimCallbackMgr_2 {
extern char BSTScatterTableKernel_deadbeef_274;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptAnimCallbackMgr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptAnimCallbackMgr_2() const
{
    return &BSTScatterTableKernel_deadbeef_274;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2ed0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptAnimCallbackMgr {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptAnimCallbackMgr(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2ee0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptAnimCallbackMgr_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptAnimCallbackMgr_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2ef0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptAnimCallbackMgr_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptAnimCallbackMgr_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d2f00
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptAnimCallbackMgr {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptAnimCallbackMgr(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d2f10
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptAnimCallbackMgr_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptAnimCallbackMgr_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d2f20
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptAnimCallbackMgr_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptAnimCallbackMgr_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d2f30
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d3040
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_2 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_5(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d3150
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_3 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_3(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_6(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d3280
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_AnimationEventCallback {
class MemoryManager;

struct ReferencedResourceStorage {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void GameScript_Internal_AnimationEventCallback_dtor(ReferencedResourceStorage* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorage* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        GameScript_Internal_AnimationEventCallback_dtor(resource);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_AnimationEventCallback

// @f4 0x1412d32f0
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_LatentAnimationCallback {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_LatentAnimationCallback(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
            if (value2 != 0) {
                long value3 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
                if (value3 == 0) {
                    char* value4 = *reinterpret_cast<char**>(value2);
                    (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
                }
            }
            int value6 = MemoryManager_Instance_uiinitFence;
            if (value6 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_LatentAnimationCallback

// @f4 0x1412d3350
namespace ns_BSTHashMapBase_Remove_u_int_BGSGameScriptAnimCallbackMgr {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_u_int_BGSGameScriptAnimCallbackMgr(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_u_int_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d33a0
namespace ns_BSTHashMapBase_Remove_BSScript_Object {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_2(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSScript_Object(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_2(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSScript_Object

// @f4 0x1412d33f0
namespace ns_BSTHashMapBase_Remove_BSFixedString_BGSGameScriptAnimCallbackMgr {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_3(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSFixedString_BGSGameScriptAnimCallbackMgr(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_3(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSFixedString_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d3440
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptAnimCallbackMgr {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSGameScriptAnimCallbackMgr(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d3460
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptAnimCallbackMgr_2 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSGameScriptAnimCallbackMgr_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_2(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d3480
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptAnimCallbackMgr_3 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSGameScriptAnimCallbackMgr_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_3(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptAnimCallbackMgr_3

// @f4 0x1412d34a0
namespace ns_BSTHashMapBase_RemoveAt_BGSGameScriptAnimCallbackMgr {
void BSTScatterTableBase_RemoveAtImpl_BGSGameScriptAnimCallbackMgr(void*, void*);

void* BSTHashMapBase_RemoveAt_BGSGameScriptAnimCallbackMgr(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_BGSGameScriptAnimCallbackMgr(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d34c0
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptAnimCallbackMgr {
// src: PC_PDB_2019 0x1412d34c0
// BSTScatterTableBase<...>::RemoveAtImpl - erase the entry an iterator points at:
// unlink it from its hash chain (or move the following entry down into its slot),
// release the entry's value, then step the iterator forward over the free slots.

struct Entry
{
    unsigned int key;   // 0x00
    unsigned int pad;   // 0x04
    void* value;        // 0x08  BSTSmartPointer<AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>
    Entry* next;        // 0x10  next entry in the hash chain, null when the slot is free
};

struct AnimationCallbacks
{
    virtual ~AnimationCallbacks();  // vtable slot 0, the deleting destructor

    long refCount;                  // 0x08  intrusive reference count
};

struct Iterator
{
    Entry* first;   // 0x00  entry the iterator points at
    Entry* second;  // 0x08  one past the end of the table
};

// A cursor over the slot array that knows whether the slot it sits on is free.
struct Cursor
{
    Entry* cur;
    Entry* end;

    bool AtFree() const { return cur < end && cur->next == 0; }
};

struct Table
{
    unsigned int unk00;     // 0x00
    unsigned int capacity;  // 0x04  slot count, a power of two
    unsigned int freeCount; // 0x08
    unsigned int unk0c;     // 0x0c
    Entry* chainEnd;        // 0x10  value a hash chain's last entry points at
    unsigned __int64 unk18; // 0x18
    Entry* table;           // 0x20  slot array

    Iterator RemoveAtImpl(const Iterator& where);
};

void BSTScatterTableEntry_operator_assign_BGSGameScriptAnimCallbackMgr(Entry* dst, const Entry* src);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int& crc, unsigned int value, unsigned int init);

Iterator Table::RemoveAtImpl(const Iterator& where)
{
    Entry* entry = where.first;
    if (entry)
    {
        Entry* next = entry->next;
        if (next)
        {
            Entry* removed;
            if (next == chainEnd)
            {
                unsigned int crc;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, entry->key, 0);
                Entry* slot = table + ((unsigned __int64)crc & (unsigned __int64)(capacity - 1));
                if (slot != entry)
                {
                    Entry* prev = slot;
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = chainEnd;
                }
                removed = entry;
                entry += 1;
            }
            else
            {
                BSTScatterTableEntry_operator_assign_BGSGameScriptAnimCallbackMgr(entry, next);
                if (next < entry)
                    entry += 1;
                removed = next;
            }

            AnimationCallbacks* value = (AnimationCallbacks*)removed->value;
            removed->next = 0;
            if (value && _InterlockedDecrement(&value->refCount) == 0)
                delete value;
            freeCount += 1;
        }

        Cursor cursor;
        cursor.cur = entry;
        cursor.end = where.second;
        while (cursor.AtFree())
            cursor.cur += 1;
        entry = cursor.cur;
    }

    Iterator result;
    result.first = entry;
    result.second = where.second;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d35c0
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptAnimCallbackMgr_2 {
// One slot of a chained scatter table: key, value and the chain link.
// The link is null for a free slot and points at a sentinel for a chain tail.
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

// Position in the table: the current slot and the one-past-end limit.
struct Iterator {
    Entry* entry;
    Entry* end;
    Iterator(Entry* e, Entry* l) : entry(e), end(l) {}
};

extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& out, uint64_t key, uint32_t init);
void BSTScatterTableEntry_operator_assign_BGSGameScriptAnimCallbackMgr_2(Entry* dst, const Entry* src);
void* GameScript_Internal_CallbackList_scalar_deleting_dtor(void* object, unsigned int flags);
void BSFixedString_dtor(Entry* object);
}

struct Table {
    uint32_t field0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t fieldC;
    void* sentinel;
    uint64_t field18;
    Entry* entries;

    // src: reasoned name; remove the slot at aWhere and return the next occupied slot.
    Iterator BSTScatterTableBase_RemoveAtImpl_BGSGameScriptAnimCallbackMgr(const Iterator& aWhere);
};

Iterator Table::BSTScatterTableBase_RemoveAtImpl_BGSGameScriptAnimCallbackMgr(const Iterator& aWhere)
{
    Entry* entry = aWhere.entry;
    if (entry)
    {
        Entry* freed = entry->next;
        if (freed)
        {
            if (freed == this->sentinel)
            {
                uint32_t crc;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, (uint64_t)entry->key, 0);
                Entry* slot = &this->entries[crc & (this->capacity - 1)];
                if (slot != entry)
                {
                    Entry* node = slot;
                    while (node->next != entry)
                        node = node->next;
                    node->next = (Entry*)this->sentinel;
                }
                freed = entry;
                ++entry;
            }
            else
            {
                BSTScatterTableEntry_operator_assign_BGSGameScriptAnimCallbackMgr_2(entry, freed);
                if (freed < entry)
                    ++entry;
            }

            void* value = freed->value;
            freed->next = 0;
            if (value)
            {
                if (_InterlockedDecrement((long*)value) == 0)
                    GameScript_Internal_CallbackList_scalar_deleting_dtor(value, 1);
            }
            BSFixedString_dtor(freed);
            ++this->freeCount;
        }

        while (true)
        {
            bool stop = entry >= aWhere.end || entry->next != 0;
            if (stop)
                break;
            ++entry;
        }
    }
    return Iterator(entry, aWhere.end);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d37e0
namespace ns_BSTObjectArena_RemoveHeadPage_BGSGameScriptAnimCallbackMgr {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BGSGameScriptAnimCallbackMgr(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d3860
namespace ns_BSTScatterTableBase_RemoveImpl_u_int_BGSGameScriptAnimCallbackMgr {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_u_int_BGSGameScriptAnimCallbackMgr(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_u_int_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d38b0
namespace ns_BSTScatterTableBase_RemoveImpl_BSScript_Object {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_2(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSScript_Object(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSScript_Object

// @f4 0x1412d3900
namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_BGSGameScriptAnimCallbackMgr {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_3(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSFixedString_BGSGameScriptAnimCallbackMgr(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptAnimCallbackMgr_3(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d3950
namespace ns_BSTObjectArena_Reserve_BGSGameScriptAnimCallbackMgr {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_Reserve_BGSGameScriptAnimCallbackMgr(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d3a60
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* self);
extern "C" void GameScript_Internal_CallbackList_scalar_deleting_dtor(void* self, int flags);

struct BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr(BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_Struct* self, BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_Struct* other)
{
    BSFixedString_operator_assign_BSFixedString(self);

    long* newRef = other->refCount;
    long* oldRef = self->refCount;

    if (newRef != oldRef)
    {
        if (newRef != nullptr)
        {
            _InterlockedIncrement(newRef);
        }
        self->refCount = newRef;
        if (oldRef != nullptr)
        {
            if (_InterlockedDecrement(oldRef) == 0)
            {
                GameScript_Internal_CallbackList_scalar_deleting_dtor(oldRef, 1);
            }
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d3ab0
namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_2 {
struct RefCounted
{
    long refCount;
};

struct SourceSlot
{
    RefCounted* pointer;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    RefCounted* pointer;
};

void BSFixedString_operator_assign_BSFixedString(TargetObject* object, uint32_t count, SourceSlot* source);
void GameScript_Internal_CallbackList_scalar_deleting_dtor(RefCounted* object, int flags);

void BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_2(TargetObject* object, uint32_t count, SourceSlot* source)
{
    BSFixedString_operator_assign_BSFixedString(object, count, source);
    RefCounted* next = source->pointer;
    RefCounted* previous = object->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        object->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                GameScript_Internal_CallbackList_scalar_deleting_dtor(previous, 1);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d3b30
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_4 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_4

// @f4 0x1412d3c80
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_5 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_5

// @f4 0x1412d3dd0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_6 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptAnimCallbackMgr_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_6

// @f4 0x1412d3f20
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_4 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_4(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_4

// @f4 0x1412d3fb0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_5 {
// BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_5: inserts a_value under a pointer key, growing the table until the insert
// succeeds.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(HashCode* a_out, void* a_key, int a_unk);

struct PointerKeyMap
{
    unsigned char pad00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_2(PointerKeyMap* a_map, void* a_entries, unsigned int a_hash, void** a_key,
                   void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_2(PointerKeyMap* a_map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_5(PointerKeyMap* a_map, void** a_key, void* a_value)
{
    HashCode hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
    unsigned int hashValue = hash.value;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_2(a_map, a_map->entries, hashValue, a_key, a_value, &inserted)) {
        BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_2(a_map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_5

// @f4 0x1412d4040
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_6 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_6(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptAnimCallbackMgr_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptAnimCallbackMgr_3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptAnimCallbackMgr_6

// @f4 0x1412d4220
namespace ns_std_Func_impl_Copy_BGSGameScriptAnimCallbackMgr {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);
void BSFixedString_ctor_BSFixedString(void* string, const void* source);

// The thread scrap-heap STL allocator the function object is built with.
struct AnimEventScrapAllocator {
    AnimEventScrapAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// vtable of std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_59;

// GameScript::AnimationEventArguments, the callable the function object holds.
struct AnimationEventArguments {
    void* handle;
    void* eventName;
    void* scriptObject;
};

struct AnimationEventFuncImpl {
    const void* vtable;
    AnimationEventArguments callable;
    AnimEventScrapAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, ...>::_Copy): clones the callable
// into the given storage or a new block from the thread's scrap heap
AnimationEventFuncImpl* std_Func_impl_Copy_BGSGameScriptAnimCallbackMgr(const AnimationEventFuncImpl* self, void* where)
{
    AnimEventScrapAllocator allocator;
    AnimationEventFuncImpl* copy = static_cast<AnimationEventFuncImpl*>(where);
    if (!copy) {
        copy = static_cast<AnimationEventFuncImpl*>(allocator.allocate(sizeof(AnimationEventFuncImpl)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_59;
        copy->callable.handle = self->callable.handle;
        BSFixedString_ctor_BSFixedString(&copy->callable.eventName, &self->callable.eventName);
        copy->callable.scriptObject = self->callable.scriptObject;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d42c0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptAnimCallbackMgr {
// src: RTTI. std::_Func_impl<std::_Callable_obj<AnimationEventArguments>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct AnimationEventArgumentsFuncImpl
{
    virtual AnimationEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual AnimationEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AnimationEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void AnimationEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d4320
namespace ns_std_Func_impl_Do_call_BGSGameScriptAnimCallbackMgr {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_AnimationEventArguments_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptAnimCallbackMgr(Object* apArg1)
{
    GameScript_AnimationEventArguments_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d4330
namespace ns_std_Callable_base_GameScript_AnimationEventArguments_0_Get_BGSGameScriptAnimCallbackMgr {
// Returns the object it was given (src: reasoned name).
void* std_Callable_base_GameScript_AnimationEventArguments_0_Get_BGSGameScriptAnimCallbackMgr(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_GameScript_AnimationEventArguments_0_Get_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d4340
namespace ns_std_Callable_base_GameScript_AnimationEventArguments_0_Get_BGSGameScriptAnimCallbackMgr_2 {
// Returns the object it was given (src: reasoned name).
void* std_Callable_base_GameScript_AnimationEventArguments_0_Get_BGSGameScriptAnimCallbackMgr_2(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_GameScript_AnimationEventArguments_0_Get_BGSGameScriptAnimCallbackMgr_2

// @f4 0x1412d4350
namespace ns_std_Func_impl_Get_BGSGameScriptAnimCallbackMgr {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptAnimCallbackMgr(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d4360
namespace ns_std_Func_impl_Move_BGSGameScriptAnimCallbackMgr {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);
void BSFixedString_ctor_BSFixedString(void* string, const void* source);

// The thread scrap-heap STL allocator the function object is built with.
struct AnimEventScrapAllocator {
    AnimEventScrapAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// vtable of std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_59;

// GameScript::AnimationEventArguments, the callable the function object holds.
struct AnimationEventArguments {
    void* handle;
    void* eventName;
    void* scriptObject;
};

struct AnimationEventFuncImpl {
    const void* vtable;
    AnimationEventArguments callable;
    AnimEventScrapAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, ...>::_Copy): clones the callable
// into the given storage or a new block from the thread's scrap heap
AnimationEventFuncImpl* std_Func_impl_Move_BGSGameScriptAnimCallbackMgr(const AnimationEventFuncImpl* self, void* where)
{
    AnimEventScrapAllocator allocator;
    AnimationEventFuncImpl* copy = static_cast<AnimationEventFuncImpl*>(where);
    if (!copy) {
        copy = static_cast<AnimationEventFuncImpl*>(allocator.allocate(sizeof(AnimationEventFuncImpl)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_59;
        copy->callable.handle = self->callable.handle;
        BSFixedString_ctor_BSFixedString(&copy->callable.eventName, &self->callable.eventName);
        copy->callable.scriptObject = self->callable.scriptObject;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d4400
namespace ns_std_Func_class_Resetm_BGSGameScriptAnimCallbackMgr {
struct Node
{
    virtual void unknown000() = 0;
    virtual Node* unknownVirtual008(Node* object) = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(bool flag) = 0;
    uint8_t unknown008[0x10];
    Node* pointer;
};

void std_Func_class_Resetm_BGSGameScriptAnimCallbackMgr(Node* object, Node* source)
{
    Node* ptr = source->pointer;
    if (ptr == NULL)
    {
        object->pointer = ptr;
        return;
    }
    if (ptr == source)
    {
        object->pointer = ptr->unknownVirtual008(object);
        ptr = source->pointer;
        if (ptr != NULL)
        {
            ptr->unknown020(ptr != source);
            source->pointer = NULL;
        }
        return;
    }
    object->pointer = ptr;
    source->pointer = NULL;
}
}   // namespace ns_std_Func_class_Resetm_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d4480
namespace ns_std_Func_impl_Target_type_BGSGameScriptAnimCallbackMgr {
// src: reasoned name

extern unsigned char GameScript_AnimationEventArguments_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptAnimCallbackMgr()
{
    return GameScript_AnimationEventArguments_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d4490
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptAnimCallbackMgr {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptAnimCallbackMgr(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptAnimCallbackMgr

// @f4 0x1412d4520
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptAnimCallbackMgr {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptAnimCallbackMgr(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptAnimCallbackMgr

// @f4 0x142ad2350
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptAnimCallbackMgr {
extern unsigned char EmptyIdentifierSC_BGSGameScriptAnimCallbackMgr[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptAnimCallbackMgr()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSGameScriptAnimCallbackMgr, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptAnimCallbackMgr

// @f4 0x142ad2360
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptAnimCallbackMgr {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptAnimCallbackMgr;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptAnimCallbackMgr();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptAnimCallbackMgr()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptAnimCallbackMgr, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptAnimCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptAnimCallbackMgr

// @f4 0x142ad2390
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptAnimCallbackMgr {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptAnimCallbackMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptAnimCallbackMgr();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptAnimCallbackMgr()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptAnimCallbackMgr, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptAnimCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptAnimCallbackMgr

// @f4 0x142ad23c0
namespace ns_init_GameScript_sOnAnimationEventC {
struct BSFixedString;
extern BSFixedString sOnAnimationEventC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_GameScript_sOnAnimationEventC();
int atexit_atonexit(void (*function)());

// Builds the global "OnAnimationEvent" string and schedules its release.  src: STRING "OnAnimationEvent"
int init_GameScript_sOnAnimationEventC()
{
    BSFixedString_ctor_char(&sOnAnimationEventC, "OnAnimationEvent");
    return atexit_atonexit(atexit_GameScript_sOnAnimationEventC);
}
}   // namespace ns_init_GameScript_sOnAnimationEventC

// @f4 0x142ad23f0
namespace ns_init_GameScript_sOnAnimationEventUnregisteredC {
struct BSFixedString;
extern BSFixedString sOnAnimationEventUnregisteredC_BGSGameScriptAnimCallbackMgr;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_GameScript_sOnAnimationEventUnregisteredC();
int atexit_atonexit(void (*function)());

// Builds the global "OnAnimationEventUnregistered" string and schedules its release.  src: STRING "OnAnimationEventUnregistered"
int init_GameScript_sOnAnimationEventUnregisteredC()
{
    BSFixedString_ctor_char(&sOnAnimationEventUnregisteredC_BGSGameScriptAnimCallbackMgr, "OnAnimationEventUnregistered");
    return atexit_atonexit(atexit_GameScript_sOnAnimationEventUnregisteredC);
}
}   // namespace ns_init_GameScript_sOnAnimationEventUnregisteredC

// @f4 0x142ad2420
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptAnimCallbackMgr {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptAnimCallbackMgr;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptAnimCallbackMgr();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSGameScriptAnimCallbackMgr()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptAnimCallbackMgr, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptAnimCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptAnimCallbackMgr

// @f4 0x142ad2450
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptAnimCallbackMgr {
struct BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptAnimCallbackMgr;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptAnimCallbackMgr();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_BGSGameScriptAnimCallbackMgr()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptAnimCallbackMgr, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptAnimCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptAnimCallbackMgr

// @f4 0x142ad2480
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr

// @f4 0x142ad24b0
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptAnimCallbackMgr {
struct BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptAnimCallbackMgr;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptAnimCallbackMgr();
int atexit_atonexit(void (*function)());

// Builds the global "conditional" string and schedules its release.  src: STRING "conditional"
int init_ScriptShared_sUserFlagConditional_BGSGameScriptAnimCallbackMgr()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptAnimCallbackMgr, "conditional");
    return atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptAnimCallbackMgr);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptAnimCallbackMgr

// @f4 0x142bf6e10
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptAnimCallbackMgr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptAnimCallbackMgr;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptAnimCallbackMgr() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptAnimCallbackMgr); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptAnimCallbackMgr

// @f4 0x142bf6e20
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptAnimCallbackMgr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptAnimCallbackMgr;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptAnimCallbackMgr() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptAnimCallbackMgr); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptAnimCallbackMgr

// @f4 0x142bf6e30
namespace ns_atexit_GameScript_sOnAnimationEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnAnimationEventC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnAnimationEventC() { BSFixedString_dtor(&sOnAnimationEventC); }
}   // namespace ns_atexit_GameScript_sOnAnimationEventC

// @f4 0x142bf6e40
namespace ns_atexit_GameScript_sOnAnimationEventUnregisteredC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnAnimationEventUnregisteredC_BGSGameScriptAnimCallbackMgr;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnAnimationEventUnregisteredC() { BSFixedString_dtor(&sOnAnimationEventUnregisteredC_BGSGameScriptAnimCallbackMgr); }
}   // namespace ns_atexit_GameScript_sOnAnimationEventUnregisteredC

// @f4 0x142bf6e50
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptAnimCallbackMgr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptAnimCallbackMgr;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptAnimCallbackMgr() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptAnimCallbackMgr); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptAnimCallbackMgr

// @f4 0x142bf6e60
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptAnimCallbackMgr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptAnimCallbackMgr;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptAnimCallbackMgr() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptAnimCallbackMgr); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptAnimCallbackMgr

// @f4 0x142bf6e70
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptAnimCallbackMgr

// @f4 0x142bf6e80
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptAnimCallbackMgr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameScriptAnimCallbackMgr;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptAnimCallbackMgr() { BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptAnimCallbackMgr); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptAnimCallbackMgr
