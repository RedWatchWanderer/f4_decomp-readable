// Functions of bnet/Fingerprint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x1426492a0
namespace ns_bnet_Fingerprint_initCOM {
extern "C" __declspec(dllimport) long __stdcall CoInitializeEx(void* reserved, uint32_t coinit);
extern "C" __declspec(dllimport) long __stdcall CoInitializeSecurity(void* secDesc, long cAuthSvc, void* asAuthSvc, void* reserved1, uint32_t authnLevel, uint32_t impLevel, void* authList, uint32_t capabilities, void* reserved3);

struct Cls {
    uint8_t unk00[0x18];
    uint8_t unk18;
};

extern "C" bool bnet_Fingerprint_initCOM(Cls* self)
{
    long hr = CoInitializeEx(nullptr, 0);
    if (hr == static_cast<long>(0x80010106)) {
        hr = CoInitializeEx(nullptr, 2);
    }
    if (static_cast<uint32_t>(hr) > 1) {
        return false;
    }
    self->unk18 = 1;
    long hr2 = CoInitializeSecurity(nullptr, -1, nullptr, nullptr, 0, 3, nullptr, 0, nullptr);
    unsigned int test = static_cast<unsigned int>(hr2) + 0x80000000U;
    if ((test & 0x80000000U) == 0 && hr2 != static_cast<long>(0x80010119)) {
        return false;
    }
    return true;
}
}   // namespace ns_bnet_Fingerprint_initCOM

// @f4 0x142649340
namespace ns_bnet_Fingerprint_queryWMI {
struct IEnumWbemClassObject;
struct IWbemContext;

// Local view of the Windows WMI interface: ExecQuery is vtable slot 20.
struct IWbemServices
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual long __stdcall ExecQuery(wchar_t* language, wchar_t* query, long flags, IWbemContext* context, IEnumWbemClassObject** result);
};

extern void* (*bnet_impl_Memory_s_allocator_address)(size_t bytes);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

namespace bnet
{
    class Fingerprint
    {
    private:
        void* unk00;
        void* unk08;
        IWbemServices* services;

        wchar_t* allocateBSTR(const wchar_t* source);

        static wchar_t* AllocString(const wchar_t* source)
        {
            size_t length = wcslen(source);
            unsigned short bytes = static_cast<unsigned short>(length) * 2;
            wchar_t* block = static_cast<wchar_t*>(bnet_impl_Memory_s_allocator_address(length * 2 + 6));
            block[0] = bytes;
            block[1] = bytes >> 8;
            for (size_t i = 0; i < length; ++i)
                block[i + 2] = source[i];
            block[length + 2] = 0;
            return block + 2;
        }

        static void FreeString(wchar_t* text)
        {
            bnet_impl_detail_ToValue_ctor_helper(text - 2);
        }

        bool queryWMI(const wchar_t* query, IEnumWbemClassObject** results);
    };

    // src: symbol bnet::Fingerprint::queryWMI
    bool Fingerprint::queryWMI(const wchar_t* query, IEnumWbemClassObject** results)
    {
        wchar_t* language = AllocString(L"WQL");
        wchar_t* text = allocateBSTR(query);
        long status = services->ExecQuery(language, text, 0x30, 0, results);
        FreeString(language);
        FreeString(text);
        if (status < 0)
            return false;
        return true;
    }
}
}   // namespace ns_bnet_Fingerprint_queryWMI

// @f4 0x142649420
namespace ns_bnet_Fingerprint_queryWMIValues {
extern uint8_t string_2875;
extern uint8_t string_2876;
extern uint8_t string_2877;
extern uint8_t string_2878;
extern uint8_t string_2879;
extern uint8_t string_2880;
extern uint8_t string_2881;
extern uint8_t string_2882;
extern uint8_t string_2883;
extern uint8_t string_2884;
extern uint8_t string_2885;
extern uint8_t string_2886;
extern uint8_t string_2887;
extern uint8_t string_2888;
extern uint8_t string_2889;
extern uint8_t string_2890;
extern uint8_t string_2891;
extern uint8_t string_2892;
extern uint8_t string_2893;
extern uint8_t string_2894;
extern uint8_t string_2895;
extern uint8_t string_2896;
extern uint8_t string_2897;

bool bnet_Fingerprint_handleWMIQueryResult(void* object, void* first, void* second);

struct Object
{
    void* first;
    void* second;
};

bool bnet_Fingerprint_queryWMIValues(void* object)
{
    Object entries[25] = {
        { &string_2875, &string_2876 },
        { &string_2875, &string_2877 },
        { &string_2875, &string_2878 },
        { &string_2875, &string_2879 },
        { &string_2875, &string_2880 },
        { &string_2881, &string_2879 },
        { &string_2881, &string_2882 },
        { &string_2881, &string_2883 },
        { &string_2881, &string_2884 },
        { &string_2881, &string_2885 },
        { &string_2881, &string_2886 },
        { &string_2887, &string_2888 },
        { &string_2887, &string_2879 },
        { &string_2887, &string_2889 },
        { &string_2887, &string_2890 },
        { &string_2891, &string_2888 },
        { &string_2891, &string_2879 },
        { &string_2891, &string_2878 },
        { &string_2891, &string_2884 },
        { &string_2892, &string_2893 },
        { &string_2892, &string_2878 },
        { &string_2892, &string_2894 },
        { &string_2892, &string_2895 },
        { &string_2892, &string_2896 },
        { &string_2892, &string_2897 },
    };

    for (uint32_t i = 0; i < 25; ++i)
    {
        if (!bnet_Fingerprint_handleWMIQueryResult(object, entries[i].first, entries[i].second))
            return false;
    }
    return true;
}
}   // namespace ns_bnet_Fingerprint_queryWMIValues

// @f4 0x1426496c0
namespace ns_bnet_Fingerprint_retrieveDeviceInformation {
struct Interface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct Context
{
    uint64_t unk00;
    Interface* unk08;
    Interface* unk10;
    uint8_t unk18;
};

bool bnet_Fingerprint_initCOM(Context* context);
bool bnet_Fingerprint_connectWMI(Context* context);
bool bnet_Fingerprint_queryWMIValues(void*);
bool bnet_Fingerprint_retrieveDeviceInformationFallback(Context* context);

bool bnet_Fingerprint_retrieveDeviceInformation(Context* context)
{
    if (!bnet_Fingerprint_initCOM(context))
        return bnet_Fingerprint_retrieveDeviceInformationFallback(context);

    if (!bnet_Fingerprint_connectWMI(context)) {
        if (context->unk08) {
            context->unk08->unk10();
            context->unk08 = 0;
        }
        if (context->unk10) {
            context->unk10->unk10();
            context->unk10 = 0;
        }
        if (context->unk18)
            CoUninitialize();
        return bnet_Fingerprint_retrieveDeviceInformationFallback(context);
    }

    bool result = bnet_Fingerprint_queryWMIValues((void*)context);
    if (context->unk08) {
        context->unk08->unk10();
        context->unk08 = 0;
    }
    if (context->unk10) {
        context->unk10->unk10();
        context->unk10 = 0;
    }
    if (context->unk18)
        CoUninitialize();
    return result;
}
}   // namespace ns_bnet_Fingerprint_retrieveDeviceInformation

// @f4 0x1426498d0
namespace ns_bnet_Fingerprint_retrieveMacAddress {
// Forward declaration for the adapter structure; only the AdapterName field is used in this function.
// The original accesses AdapterName at offset 0x10, so we pad accordingly.
struct IP_ADAPTER_ADDRESSES_LH {
    char pad[0x10];
    char *AdapterName;
};

// The original code uses these as function pointers (global .data variables holding code addresses).
extern unsigned __int64 (__fastcall *bnet_impl_Memory_s_allocator_address)(unsigned __int64 size);
extern unsigned __int64 (__fastcall *bnet_impl_detail_ToValue_ctor_helper)(struct IP_ADAPTER_ADDRESSES_LH *adapter);

// External functions as called from the disassembly.
extern int GetAdaptersAddresses(int a, int b, int c, unsigned __int64 d, unsigned __int64 e);
extern int bnet_impl_StringUtil_CodePointLength_char(char *a1);
extern int CryptLibrary_Hasher_160_AddData(unsigned __int64 *rcx, unsigned __int64 *rdx, int r8d);

int __fastcall bnet_Fingerprint_retrieveMacAddress(unsigned __int64 *a1)
{
    unsigned long result;
    unsigned long SizePointer = 0;

    // First call to GetAdaptersAddresses (get adapter list size?)
    result = GetAdaptersAddresses(0, 0x20u, 0, 0, (unsigned __int64)&SizePointer);

    if (result == 111) // 0x6f – the original treats this as “need to allocate”
    {
        // Obtain a pointer from the executable’s static data at address DAT_1465A34B8,
        // offset by 448 * SizePointer bytes (the game stores an array of IP_ADAPTER_ADDRESSES_LH there).
        struct IP_ADAPTER_ADDRESSES_LH *v3 = (struct IP_ADAPTER_ADDRESSES_LH *)bnet_impl_Memory_s_allocator_address(448LL * SizePointer);

        // Second call: actually query the adapter list into the allocated buffer.
        if (GetAdaptersAddresses(0, 0x20u, 0, (unsigned __int64)v3, (unsigned __int64)&SizePointer) == 0)
        {
            // Process the adapter name extracted from the returned structure.
            int ret = bnet_impl_StringUtil_CodePointLength_char(v3->AdapterName);
            // Pass the original argument a1, the adapter name, and the return value of the previous call.
            CryptLibrary_Hasher_160_AddData(a1, (unsigned __int64 *)v3->AdapterName, ret);
        }
        // Return the value stored at DAT_1465A34C0, indexed/translated through v3.
        return (int)bnet_impl_detail_ToValue_ctor_helper(v3);
    }
    // If the first call did not return 0x6f, just propagate the result.
    return (int)result;
}
}   // namespace ns_bnet_Fingerprint_retrieveMacAddress

// @f4 0x142649a70
namespace ns_bnet_Fingerprint_uninitCOM {
extern "C" void* imp_CoUninitialize;

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    uint8_t flag18;
};

extern "C" bool bnet_Fingerprint_uninitCOM(Cls* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        (*(void(**)(void*))(*(uint64_t*)p + 0x10))(p);
        self->ptr08 = nullptr;
    }
    void* q = self->ptr10;
    if (q != nullptr) {
        (*(void(**)(void*))(*(uint64_t*)q + 0x10))(q);
        self->ptr10 = nullptr;
    }
    if (self->flag18 != 0) {
        reinterpret_cast<void(*)()>(imp_CoUninitialize)();
    }
    return true;
}
}   // namespace ns_bnet_Fingerprint_uninitCOM
