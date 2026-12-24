// Functions of bnet/CallbackFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x142649be0
namespace ns_bnet_CallbackFactory_Create_39 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper
{
	void* m_vtable;
};

typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator_address;

typedef std::unique_ptr<CallbackWrapper, void (*)(CallbackWrapper*)> CallbackPtr;

CallbackWrapper* bnet_CallbackWrapper_ctor_3(void* a_memory, const CallbackWrapper& a_other);
CallbackPtr bnet_impl_UniquePtrFactory_Create_27(CallbackWrapper* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr bnet_CallbackFactory_Create_39(const CallbackWrapper& a_other)
{
	void* memory = bnet_impl_Memory_s_allocator_address(0xe88);
	return bnet_impl_UniquePtrFactory_Create_27(memory ? bnet_CallbackWrapper_ctor_3(memory, a_other) : 0);
}
}   // namespace ns_bnet_CallbackFactory_Create_39

// @f4 0x142649c40
namespace ns_bnet_CallbackFactory_Create_40 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>,
// const CallbackWrapper&>: copies the wrapper into memory from the bnet allocator and hands it to a UniquePtr.
// The lambda's type cannot be named in C++, so the copy is spelled out and the wrapper's vtable is data.

namespace bnet
{
	extern void* (*bnet_impl_Memory_s_allocator_address)(unsigned __int64 size);   // bnet allocator
	extern const void* const bnet_CallbackWrapper_vftable_14;                  // vtable of CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>

	// src: RTTI (bnet::SessionAuthResult)
	class SessionAuthResult
	{
	public:
		char m_data[0xa28];
	};

	// src: RTTI (bnet::HttpResponseInfo)
	class HttpResponseInfo
	{
	public:
		__int64 m_statusCode;
		__int64 m_contentLength;
		__int64 m_bytesReceived;
		unsigned __int64 m_headersLength;
		char m_headers[0x208];
		unsigned __int64 m_bodyLength;
		char m_body[0x200];
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr()
		{
			if (m_ptr)
				m_deleter(m_ptr);
		}

		T* m_ptr;
		void (*m_deleter)(T*);
	};

	// src: RTTI (bnet::Callback<SessionAuthResult, HttpResponseInfo>)
	class SessionAuthCallback
	{
	public:
		const void* m_vftable;        // 000
		void* m_context;              // 008
		bool m_dataSet;               // 010
		SessionAuthResult m_result;   // 018
		HttpResponseInfo m_info;      // A40
	};

	class SessionAuthCallbackWrapper;
	void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(SessionAuthCallbackWrapper* self, const SessionAuthCallbackWrapper* other);   // Callback copy constructor
	UniquePtr<SessionAuthCallbackWrapper> bnet_impl_UniquePtrFactory_Create_27(SessionAuthCallbackWrapper* ptr);           // _impl::UniquePtrFactory::Create

	// src: RTTI (bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>)
	class SessionAuthCallbackWrapper : public SessionAuthCallback
	{
	public:
		SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
		{
			bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &other);
			m_vftable = &bnet_CallbackWrapper_vftable_14;
			m_owner = other.m_owner;
			m_listener = other.m_listener;
			m_function = other.m_function;
		}

		// the lambda's captures
		void* m_owner;      // E70
		void* m_listener;   // E78
		void* m_function;   // E80
	};

	UniquePtr<SessionAuthCallbackWrapper> bnet_CallbackFactory_Create_40(const SessionAuthCallbackWrapper& arg1)
	{
		return bnet_impl_UniquePtrFactory_Create_27(new (bnet_impl_Memory_s_allocator_address(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arg1));
	}
}
}   // namespace ns_bnet_CallbackFactory_Create_40
