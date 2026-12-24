// Functions of bsplatform/BSBethesdaPlatform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <map>
#include <windows.h>
#include <intrin.h>
#include <new>
#include <stdarg.h>
#include "MemoryManager.h"
#include <vector>

// @f4 0x142577070
namespace ns_BSPlatform_BSBethesdaPlatform_GetRequest {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct CriticalSectionGuard
{
    explicit CriticalSectionGuard(void* s) throw() : section(s) { EnterCriticalSection(section); }
    ~CriticalSectionGuard() throw() { if (section) LeaveCriticalSection(section); }

    void* section;
};

struct Entry;

struct Registry
{
    char pad00[0x148];
    std::map<uint64_t, Entry*> entries;   // 0x148
    char lock[0x28];                                 // 0x158

    Entry* BSPlatform_BSBethesdaPlatform_GetRequest(uint64_t key);
};

Entry* Registry::BSPlatform_BSBethesdaPlatform_GetRequest(uint64_t key)
{
    CriticalSectionGuard guard(lock);
    Entry* result = 0;
    std::map<uint64_t, Entry*>::iterator it = entries.find(key);
    if (it != entries.end())
        result = it->second;
    return result;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetRequest

// @f4 0x142577120
namespace ns_BSPlatform_BSBethesdaPlatform_FlushRequest {
// The spin-then-sleep wait (as in the verified 0x1427af460 and 0x1424ac560).
// Q14: the sleep counter in this object, not a plain local: with a plain local the counter and the request ID swap
// their callee-saved registers (rdi/rbx) and save slots.
struct SpinWait
{
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 (BSCriticalSection, 40 bytes: the Win32 critical section); member names reasoned
class BSCriticalSection
{
public:
    void Enter() { EnterCriticalSection(&CriticalSection); }
    void Leave() { LeaveCriticalSection(&CriticalSection); }

    CRITICAL_SECTION CriticalSection;
};

// src: reasoned name (the status of a request's bnet state, 0x1000000000006 while it is still pending)
unsigned __int64 bnet_AsyncOperationProxy_GetTerminationState(void* apRequestState);
// src: reasoned name (runs the bnet service's pending work when the service exists)
void bnet_BNet_Pump();

namespace BSPlatform
{
    // src: PC_PDB_2019 (BNetResult); the names of the values used here are reasoned
    enum BNetResult
    {
        BNET_SUCCESS = 0,
        BNET_INVALID_REQUEST = 2,
        BNET_REQUEST_NOT_FOUND = 4
    };

    // src: RTTI (BSPlatform::BSAsyncRequestBase has a vtable); the request state at +8 is reasoned: only its address is
    // used here, and the status call reads +0x0 and +0x10 of it
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        unsigned char RequestState[0x18];
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform: AsyncRequests +0x148, AsyncRequestsCS +0x158); the members
    // before them are left as one gap
    class BSBethesdaPlatform
    {
    public:
        unsigned char pad000[0x148];
        std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
        BSCriticalSection AsyncRequestsCS;

    private:
        BNetResult FlushRequest(unsigned __int64 auiRequestId);
    };

    const unsigned __int64 BNET_STATUS_PENDING = 0x1000000000006ULL;  // src: reasoned name (see bnet_AsyncOperationProxy_GetTerminationState)

    // src: PC_PDB_2019 0x142577120
    BNetResult BSBethesdaPlatform::FlushRequest(unsigned __int64 auiRequestId)
    {
        if (auiRequestId != static_cast<unsigned __int64>(-1))
        {
            AsyncRequestsCS.Enter();
            std::map<unsigned __int64, BSAsyncRequestBase*>::iterator it = AsyncRequests.find(auiRequestId);
            if (it != AsyncRequests.end())
            {
                SpinWait spinWait;
                for (; it != AsyncRequests.end(); it = AsyncRequests.find(auiRequestId))
                {
                    if (it->second == NULL)
                        break;
                    // Q14: the state's address in a local before the call: written in the call itself, the map's
                    // head pointer moves from r8 to rdx in the first find (12 rows)
                    void* pRequestState = it->second->RequestState;
                    if (bnet_AsyncOperationProxy_GetTerminationState(pRequestState) != BNET_STATUS_PENDING)
                        break;
                    AsyncRequestsCS.Leave();
                    spinWait.Wait();
                    bnet_BNet_Pump();
                    AsyncRequestsCS.Enter();
                }

                AsyncRequestsCS.Leave();
                return BNET_SUCCESS;
            }

            AsyncRequestsCS.Leave();
            return BNET_REQUEST_NOT_FOUND;
        }

        return BNET_INVALID_REQUEST;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_FlushRequest

// @f4 0x1425772d0
namespace ns_OnBDKError {
// Same code as 0x141085560 (matched). Original name unknown.

void BSPlatform_BSBNetLogger_SubmitResponseForLogging_u_int64_bnet_BNetError_bnet_BNetErrorResult(void*, void*, void*);

void OnBDKError(void* apArg1, void* apArg2, void* apArg3)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_u_int64_bnet_BNetError_bnet_BNetErrorResult(apArg1, apArg3, apArg2);
}
}   // namespace ns_OnBDKError

// @f4 0x142577420
namespace ns_bnet_impl_UniquePtrFactory_Create_BSBethesdaPlatform {
extern "C" {
    void bnet_impl_Memory_Deleter_BSBethesdaPlatform(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char string_2711[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", string_2711, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_BSBethesdaPlatform(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_BSBethesdaPlatform);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_BSBethesdaPlatform

// @f4 0x142577480
namespace ns_bnet_CallbackFactory_Create_BSBethesdaPlatform {
// The Bethesda.net SDK's allocation hook (no symbol yet).
extern "C" void* (*bnet_impl_Memory_s_allocator_global)(size_t aSize);

namespace bnet
{
	class BNetErrorResult;
	struct EmptyStatus;

	enum BNetError
	{
	};

	template <class Result, class Status>
	class Callback
	{
	public:
		Callback(const Callback& arCallback);
		virtual ~Callback();

		unsigned char pad08[0x140 - 8];
	};

	template <class CallbackT, class Function>
	class CallbackWrapper : public CallbackT
	{
	public:
		virtual ~CallbackWrapper() {}

		Function pfnCallback;
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr();

		T* pObject;
	};

	namespace _impl
	{
		struct UniquePtrFactory
		{
			template <class T>
			static UniquePtr<T> Create(T* apObject);
		};
	}

	struct CallbackFactory
	{
		template <class T, class A1>
		static UniquePtr<T> Create(A1&& a1)
		{
			return _impl::UniquePtrFactory::Create<T>(new (bnet_impl_Memory_s_allocator_global(sizeof(T))) T(a1));
		}
	};

	typedef CallbackWrapper<Callback<BNetErrorResult, EmptyStatus>, void (*)(unsigned __int64, BNetErrorResult&&, BNetError, const EmptyStatus&)> ErrorResultCallbackWrapper;
}

// src: PC_PDB_2019 0x142577480
template bnet::UniquePtr<bnet::ErrorResultCallbackWrapper> bnet::CallbackFactory::Create<bnet::ErrorResultCallbackWrapper, const bnet::ErrorResultCallbackWrapper&>(const bnet::ErrorResultCallbackWrapper& a1);
}   // namespace ns_bnet_CallbackFactory_Create_BSBethesdaPlatform

// @f4 0x142577510
namespace ns_bnet_CallbackFactory_Create_BSBethesdaPlatform_2 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class BNetErrorResult
{
public:
    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

struct EmptyStatus
{
};

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other);
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

typedef void (__cdecl* CallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, EmptyStatus const&);

template <class Base, class F>
class CallbackWrapper : public Base
{
public:
    CallbackWrapper(CallbackWrapper&& other)
        : Base(static_cast<Base&&>(other)), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackWrapper();

private:
    F m_fct;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef CallbackWrapper<ErrorCallback, CallbackFn> Wrapper;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x142577510
template <>
UniquePtr<Wrapper> CallbackFactory::Create<Wrapper, Wrapper>(Wrapper&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(Wrapper));
    Wrapper* callback = ::new (ptr) Wrapper(static_cast<Wrapper&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace ns_bnet_CallbackFactory_Create_BSBethesdaPlatform_2

// @f4 0x1425775a0
namespace ns_bnet_impl_UniquePtrFactory_Create_BSPlatform_BSTerminatedCallback {
extern "C" {
    void bnet_impl_Memory_Deleter_BSPlatform_BSTerminatedCallback(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char string_2711[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", string_2711, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_BSPlatform_BSTerminatedCallback(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_BSPlatform_BSTerminatedCallback);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_BSPlatform_BSTerminatedCallback

// @f4 0x142577600
namespace ns_bnet_CallbackFactory_Create_BSPlatform_BSBethesdaPlatform {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    uint8_t m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    __int64 m28; // +0x28
    uint8_t pad30[0x8];
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0x207u];
    void* m248; // +0x248
    unsigned char m250; // +0x250
    int8_t pad251[0x1ff];
    void* m450; // +0x450
};

extern uint8_t BSPlatform_BSTerminatedCallback_vftable[];
extern Object2* (*bnet_impl_Memory_s_allocator)(int, void*, void*, void*, int32_t);
void* bnet_impl_UniquePtrFactory_Create_BSPlatform_BSTerminatedCallback(void*, Object2*);

void* bnet_CallbackFactory_Create_BSPlatform_BSBethesdaPlatform(void* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    Object2* result;
    result = (Object2*)(bnet_impl_Memory_s_allocator(0x458, apArg2, apArg3, apArg4, 0));
    Object2* value4;
    if (0 != result) {
        void* value2 = (&apArg2->m0)[0];
        result->m8 = -1;
        (&result->m10)[0] = 0;
        result->m20 = 0;
        (&result->m28)[0] = -1;
        result->m38 = 0;
        result->m40 = 0;
        result->m248 = 0;
        result->m250 = 0;
        (&result->m0)[0] = BSPlatform_BSTerminatedCallback_vftable;
        (&result->m450)[0] = value2;
        value4 = result;
    } else {
        value4 = 0;
    }
    bnet_impl_UniquePtrFactory_Create_BSPlatform_BSTerminatedCallback(apArg1, value4);
    return apArg1;
}
}   // namespace ns_bnet_CallbackFactory_Create_BSPlatform_BSBethesdaPlatform

// @f4 0x1425776c0
namespace ns_bnet_Callback_DefaultData_BSBethesdaPlatform {
namespace bnet {
struct FixedString;
}
void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(bnet::FixedString* apThis, const char* apText, uint64_t auiLength);
namespace bnet {

struct FixedString {
    FixedString& operator=(const FixedString& arOther) { uiLength = 0; acBuffer[0] = 0; bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(this, arOther.acBuffer, arOther.uiLength); return *this; }
    uint64_t unk00;
    uint64_t uiLength;
    char acBuffer[256];
};

struct BNetErrorResult {
    uint64_t uiCode;
    FixedString kMessage;
    BNetErrorResult() : uiCode(0)
    {
        kMessage.uiLength = 0;
        kMessage.acBuffer[0] = 0;
    }
    BNetErrorResult& operator=(const BNetErrorResult& arOther)
    {
        uiCode = arOther.uiCode;
        kMessage = arOther.kMessage;
        return *this;
    }
};

struct BNetError { uint64_t unk; };
struct EmptyStatus { uint64_t unk; };

template <class R, class S>
class Callback {
public:
    void* vtable;
    uint64_t m_operationId;
    bool m_dataSet;
    R m_data;
    BNetError m_error;
    S m_status;
    template <class T> void DefaultData();
};

// src: PC_PDB_2019 0x1425776c0
template <> template <>
void Callback<BNetErrorResult, EmptyStatus>::DefaultData<BNetErrorResult>()
{
    m_data = BNetErrorResult();
}

}
}   // namespace ns_bnet_Callback_DefaultData_BSBethesdaPlatform

// @f4 0x142577700
namespace ns_bnet_impl_Memory_Delete_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus {
struct GameHeapObject
{
    virtual void unknown000(int deletionFlag) = 0;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(GameHeapObject* object);

void bnet_impl_Memory_Delete_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus(GameHeapObject* object)
{
    if (object == NULL)
        return;
    object->unknown000(0);
    bnet_impl_detail_ToValue_ctor_helper(object);
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus

// @f4 0x142577730
namespace ns_bnet_impl_Memory_Delete_BSBethesdaPlatform {
extern void *bnet_impl_detail_ToValue_ctor_helper;

struct PolymorphicObject
{
    virtual ~PolymorphicObject();
};

void bnet_impl_Memory_Delete_BSBethesdaPlatform(PolymorphicObject *object)
{
    if (object)
    {
        object->~PolymorphicObject();
        ((void (*)(void *))bnet_impl_detail_ToValue_ctor_helper)(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_BSBethesdaPlatform

// @f4 0x142577760
namespace ns_bnet_impl_Memory_Delete_BSPlatform_BSTerminatedCallback {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_BSPlatform_BSTerminatedCallback(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_BSPlatform_BSTerminatedCallback

// @f4 0x142577790
namespace ns_bnet_impl_Memory_Deleter_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus

// @f4 0x1425777c0
namespace ns_bnet_impl_Memory_Deleter_BSBethesdaPlatform {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_BSBethesdaPlatform(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_BSBethesdaPlatform

// @f4 0x1425777f0
namespace ns_bnet_impl_Memory_Deleter_BSPlatform_BSTerminatedCallback {
// bnet::_impl::Memory::Deleter<BSPlatform::BSTerminatedCallback>  // src: PDB 1.10.155

struct BSTerminatedCallback;  // src: PDB 1.10.155

// The callback object starts with a pointer to its dispatch table; slot 0 is
// the vector deleting destructor, which takes the object and a flags word.
struct BSTerminatedCallbackVtbl  // src: PDB 1.10.155
{
    void (*dtr_BaseCallback)(BSTerminatedCallback*, int);
};

struct BSTerminatedCallback  // src: PDB 1.10.155
{
    BSTerminatedCallbackVtbl* vtable;
};

typedef void (*DeallocateFn)(BSTerminatedCallback*);

// The allocator's deallocate routine is stored as a function pointer here.
extern DeallocateFn bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_Memory_Deleter_BSPlatform_BSTerminatedCallback(BSTerminatedCallback* ptr)
{
    if (ptr != nullptr)
    {
        ptr->vtable->dtr_BaseCallback(ptr, 0);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_BSPlatform_BSTerminatedCallback

// @f4 0x142577820
namespace ns_bnet_Logger_Log_bnet_BdkMemoryLogT {
extern bool bnet_BdkMemoryLogT_s_isEnabled;
extern int bnet_BdkMemoryLogT_s_channel;

// Writes one formatted line to the log for the given channel name.
void bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(int level, int category, const char* channel, const char* format, va_list args);

// Logs a formatted message on the "BDK Memory" channel when that channel is enabled.
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* format, ...)
{
    if (bnet_BdkMemoryLogT_s_isEnabled)
    {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(level, bnet_BdkMemoryLogT_s_channel, "BDK Memory", format, args);
        va_end(args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_BdkMemoryLogT

// @f4 0x142577860
namespace ns_bnet_MakeCallback_BSBethesdaPlatform {
namespace bnet {

enum BNetError { BNET_OK = 0 };
struct EmptyStatus { uint64_t unk; };

struct FixedString {
    uint64_t unk00;
    uint64_t uiLength;
    char acBuffer[256];
};

class BNetErrorResult {
public:
    uint64_t uiCode;
    FixedString kMessage;
    BNetErrorResult() : uiCode(0)
    {
        kMessage.uiLength = 0;
        kMessage.acBuffer[0] = 0;
    }
};

class BaseCallback {
public:
    virtual ~BaseCallback();
    virtual void Invoke();
};

template <class R, class S>
class Callback : public BaseCallback {
public:
    uint64_t m_operationId;
    bool m_dataSet;
    R m_data;
    uint64_t m_error;
    S m_status;
    Callback() : m_operationId(~0ULL), m_dataSet(false), m_error(BNET_OK) {}
};

template <class C, class F>
class CallbackWrapper : public C {
public:
    F m_function;
    CallbackWrapper(F afFunction) : m_function(afFunction) {}
    virtual void Invoke();
};

typedef void (*CallbackFn)(uint64_t, BNetErrorResult&&, BNetError, const EmptyStatus&);

template <class C, class F>
CallbackWrapper<C, F*> MakeCallback(F& afFunction)
{
    return CallbackWrapper<C, F*>(&afFunction);
}

}

// src: PC_PDB_2019 0x142577860
bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, bnet::CallbackFn> bnet_MakeCallback_BSBethesdaPlatform(void (&afFunction)(uint64_t, bnet::BNetErrorResult&&, bnet::BNetError, const bnet::EmptyStatus&))
{
    return bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, bnet::CallbackFn>(&afFunction);
}
}   // namespace ns_bnet_MakeCallback_BSBethesdaPlatform

// @f4 0x1425778a0
namespace ns_bnet_impl_Memory_New_BSBethesdaPlatform {
// src: PC_PDB_2019 0x1425778a0

extern "C" {
    extern void* (*bnet_impl_Memory_s_allocator)(size_t);
}

namespace bnet {

class BNetErrorResult;
struct EmptyStatus;
enum BNetError {};

template <class Res, class Stat>
class Callback {
public:
    virtual ~Callback();
    char m_pad[0x138];
    Callback(const Callback&);
};

template <class Base, class Fn>
class CallbackWrapper : public Base {
public:
    Fn m_fn;
    virtual ~CallbackWrapper();
};

namespace _impl {

class Memory {
public:
    template <class T, class Arg>
    static T* New(const Arg& arg1) {
        void* ptr = bnet_impl_Memory_s_allocator(sizeof(T));
        return new (ptr) T(arg1);
    }
};

} // namespace _impl
} // namespace bnet

typedef bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> CB;
typedef void (*Fn)(unsigned __int64, bnet::BNetErrorResult&&, bnet::BNetError, bnet::EmptyStatus const&);
typedef bnet::CallbackWrapper<CB, Fn> CW;

template CW* bnet::_impl::Memory::New<CW, CW const&>(CW const& arg1);
}   // namespace ns_bnet_impl_Memory_New_BSBethesdaPlatform

// @f4 0x142577910
namespace ns_bnet_impl_Memory_New_BSBethesdaPlatform_2 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class BNetErrorResult
{
public:
    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

struct EmptyStatus
{
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other);
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

typedef void (__cdecl* CallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, EmptyStatus const&);

template <class Base, class F>
class CallbackWrapper : public Base
{
public:
    CallbackWrapper(CallbackWrapper&& other)
        : Base(static_cast<Base&&>(other)), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackWrapper();

private:
    F m_fct;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef CallbackWrapper<ErrorCallback, CallbackFn> Wrapper;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x142577910
template <>
Wrapper* Memory::New<Wrapper, Wrapper>(Wrapper&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(Wrapper));
    return ::new (ptr) Wrapper(static_cast<Wrapper&&>(arg1));
}
}
}
}   // namespace ns_bnet_impl_Memory_New_BSBethesdaPlatform_2

// @f4 0x142577980
namespace ns_bnet_impl_Memory_New_BSPlatform_BSBethesdaPlatform {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
    Object2* bnet_impl_Memory_New_BSPlatform_BSBethesdaPlatform() throw();
};

struct Object2
{
    void* volatile m0; // +0x0
    volatile __int64 m8; // +0x8
    uint8_t m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    volatile __int64 m28; // +0x28
    bool pad30[0x8];
    void* m38; // +0x38
    volatile uint8_t m40; // +0x40
    bool pad41[0x207];
    void* volatile m248; // +0x248
    volatile unsigned char m250; // +0x250
    uint8_t pad251[0x1ff];
    void* m450; // +0x450
    ~Object2() throw() {}
    __forceinline Object2& operator=(const Object2& rhs_) { m8 = rhs_.m8; m10 = (&rhs_.m10)[0]; m20 = (&rhs_.m20)[0]; m28 = (&rhs_.m28)[0]; m38 = (&rhs_.m38)[0]; m40 = rhs_.m40; m250 = (&rhs_.m250)[0]; m450 = (&rhs_.m450)[0]; memcpy(pad11, (&rhs_.pad11)[0], sizeof(pad11)); memcpy(pad30, (&rhs_.pad30)[0], sizeof(pad30)); memcpy(pad41, rhs_.pad41, sizeof(pad41)); memcpy(pad251, (&rhs_.pad251)[0], sizeof(pad251)); return *this; }
};

extern unsigned char BSPlatform_BSTerminatedCallback_vftable[];
extern Object2* (*bnet_impl_Memory_s_allocator)(uint32_t);

Object2* Object::bnet_impl_Memory_New_BSPlatform_BSBethesdaPlatform()
{
    union { Object2* result; unsigned char pad_1[12]; };
    Object& self = *this;


    result = bnet_impl_Memory_s_allocator(0x458);
    Object2* ret_p2;

    if (0 != result)
      {
          void* value2 = (&self.m0)[0];
          (&result->m10)[0] = 0;
          (&result->m20)[0] = 0;
          (&result->m8)[0] = -1;
          (&result->m28)[0] = -1;
          (&result->m40)[0] = 0;
          (&result->m38)[0] = 0;
          (&result->m248)[0] = 0;
          (&result->m250)[0] = 0;
          (&result->m0)[0] = BSPlatform_BSTerminatedCallback_vftable;
          (&result->m450)[0] = value2;
          { ret_p2 = result; goto exit_p2; }
      }
      ret_p2 = (Object2*)(0);
    exit_p2:
    return ret_p2;
}
}   // namespace ns_bnet_impl_Memory_New_BSPlatform_BSBethesdaPlatform

// @f4 0x1425779f0
namespace ns_bnet_UniquePtr_StaticCast_BSBethesdaPlatform {
// src: PC_PDB_2019 0x1425779f0
namespace bnet {

enum BNetError {};

class BNetErrorResult {
public:
    virtual ~BNetErrorResult();
};

struct EmptyStatus {};

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class FuncType>
class CallbackWrapper : public CallbackType {
public:
    virtual ~CallbackWrapper();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef void (*ErrorCallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, const EmptyStatus&);
typedef CallbackWrapper<ErrorCallback, ErrorCallbackFn> ErrorCallbackWrapper;

template UniquePtr<ErrorCallback> UniquePtr<ErrorCallbackWrapper>::StaticCast<ErrorCallback, ErrorCallbackWrapper>(
    UniquePtr<ErrorCallbackWrapper>&& ptr,
    void (*newDeleter)(ErrorCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_BSBethesdaPlatform

// @f4 0x142577a20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BSBethesdaPlatform {
struct Object;

void bnet_impl_Memory_Deleter_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus();
void bnet_UniquePtr_StaticCast_BSBethesdaPlatform(Object* object, void* key, void (*callback)(), void* context, int flags);

Object* bnet_impl_UniquePtrFactory_StaticCast_BSBethesdaPlatform(Object* object, void* key, void* descriptor, void* context)
{
    bnet_UniquePtr_StaticCast_BSBethesdaPlatform(object, key, bnet_impl_Memory_Deleter_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus, context, 0);
    return object;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BSBethesdaPlatform

// @f4 0x142577a50
namespace ns_std_Allocate_BSBethesdaPlatform {
// std_Allocate_BSBethesdaPlatform: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_BSBethesdaPlatform(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_BSBethesdaPlatform
