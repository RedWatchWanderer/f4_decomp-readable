// Functions of bnet/Fingerprint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <wbemcli.h>
#include <intrin.h>

// @f4 0x142649010
namespace ns_bnet_Fingerprint_handleWMIQueryResult {
namespace bnet {
enum LoggerSeverity {};    // enumerator names unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};
}

extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char string_2710[];
extern const wchar_t string_2898[];
extern const wchar_t string_2899[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* pMemory);

uint64_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* pText);

// Wide bnet FixedString with N characters of inline storage; the heap vector is used once it has content.
struct VectorW {
    wchar_t* pFirst;
    wchar_t* pLast;
    wchar_t* pEnd;

    VectorW() : pFirst(0), pLast(0), pEnd(0) {}
    ~VectorW() { if (pFirst) bnet_impl_detail_ToValue_ctor_helper(pFirst); }
    uint64_t capacity() const { return pEnd - pFirst; }
};

template <uint32_t N>
struct FixedStringW {
    VectorW kVector;
    uint64_t uiSize;
    wchar_t aStorage[N];        // real inline buffer (Append caps at N - 1)

    FixedStringW(const wchar_t* pText);
    const wchar_t* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }
};

void bnet_impl_detail_FixedString_Append_31(FixedStringW<256>* pString, const wchar_t* pText, uint64_t uiLength);

template <uint32_t N>
FixedStringW<N>::FixedStringW(const wchar_t* pText) : uiSize(0)
{
    aStorage[0] = 0;
    kVector.pLast = kVector.pFirst;
    if (!pText) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)4, string_2710, "Appending FixedString with nullptr");
    } else {
        bnet_impl_detail_FixedString_Append_31(this, pText, bnet_impl_StringUtil_CodePointLength_wchar_t(pText));
    }
}

class Fingerprint;
bool bnet_Fingerprint_queryWMI(Fingerprint* pFingerprint, const wchar_t* pQuery, IEnumWbemClassObject** ppEnumerator);
void CryptLibrary_Hasher_160_AddData(Fingerprint* pFingerprint, const void* pData, uint32_t uiSize);

class Fingerprint {
public:
    bool AddWmiProperty(const wchar_t* pClass, const wchar_t* pProperty);
};

// src: reasoned: runs a WMI query for one property of a class and feeds the value into the fingerprint
bool Fingerprint::AddWmiProperty(const wchar_t* pClass, const wchar_t* pProperty)
{
    FixedStringW<256> kQuery(string_2898);
    if (!pProperty) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)4, string_2710, "Appending FixedString with nullptr");
    } else {
        bnet_impl_detail_FixedString_Append_31(&kQuery, pProperty, bnet_impl_StringUtil_CodePointLength_wchar_t(pProperty));
    }
    bnet_impl_detail_FixedString_Append_31(&kQuery, string_2899, bnet_impl_StringUtil_CodePointLength_wchar_t(string_2899));
    if (!pClass) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)4, string_2710, "Appending FixedString with nullptr");
    } else {
        bnet_impl_detail_FixedString_Append_31(&kQuery, pClass, bnet_impl_StringUtil_CodePointLength_wchar_t(pClass));
    }

    IEnumWbemClassObject* pEnumerator = 0;
    if (bnet_Fingerprint_queryWMI(this, kQuery.c_str(), &pEnumerator)) {
        IWbemClassObject* pObject = 0;
        ULONG uiReturned = 0;
        if (pEnumerator) {
            if (SUCCEEDED(pEnumerator->Next(WBEM_INFINITE, 1, &pObject, &uiReturned)) && pObject && uiReturned) {
                VARIANT kValue;
                if (SUCCEEDED(pObject->Get(pProperty, 0, &kValue, 0, 0))) {
                    const void* pData;
                    uint32_t uiSize = 0;
                    switch (kValue.vt) {
                    case VT_EMPTY:
                    case VT_NULL:
                        pData = 0;
                        break;
                    case VT_I4:
                        pData = &kValue.lVal;
                        uiSize = 4;
                        break;
                    case VT_BSTR:
                        pData = kValue.bstrVal;
                        uiSize = lstrlenW(kValue.bstrVal) * 2;
                        break;
                    default:
                        pData = 0;
                        break;
                    }
                    if (pData)
                        CryptLibrary_Hasher_160_AddData(this, pData, uiSize);
                    VariantClear(&kValue);
                }
                pObject->Release();
            }
        }
        pEnumerator->Release();
        pEnumerator = 0;
        return true;
    }
    pEnumerator->Release();
    pEnumerator = 0;
    return false;
}
}   // namespace ns_bnet_Fingerprint_handleWMIQueryResult

// @f4 0x142649780
namespace ns_bnet_Fingerprint_retrieveDeviceInformationFallback {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned __int64);
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern "C" void CryptLibrary_Hasher_160_AddData(void* a, void* b, unsigned int c);
extern "C" unsigned int (*bnet_Fingerprint_retrieveMacAddress_data)(char* dir, unsigned int nSize);

extern "C" bool bnet_Fingerprint_retrieveDeviceInformationFallback(void* pThis)
{
    int info[4];
    __cpuid(info, 0);
    int maxLeaf = info[0];
    unsigned int* buf = (unsigned int*)bnet_impl_Memory_s_allocator((unsigned __int64)(maxLeaf * 4 + 4) << 2);
    for (int i = 0; i <= maxLeaf; i++) {
        __cpuid((int*)&buf[i * 4], i);
    }
    buf[4] &= 0xffff0fffu;
    buf[5] &= 0x9ce20fu;
    buf[7] &= 0x9feffbffu;
    CryptLibrary_Hasher_160_AddData(pThis, buf, (unsigned int)(maxLeaf * 4 + 4));
    bnet_impl_detail_ToValue_ctor_helper(buf);
    char dir[0x100];
    if (GetSystemDirectoryA(dir, 0x100) <= 0x100) {
        dir[3] = 0;
        DWORD serial;
        GetVolumeInformationA(dir, 0, 0, &serial, 0, 0, 0, 0);
        CryptLibrary_Hasher_160_AddData(pThis, &serial, 4);
    }
    return true;
}
}   // namespace ns_bnet_Fingerprint_retrieveDeviceInformationFallback

// @f4 0x142649970
#pragma push_macro("ERROR_SUCCESS")
#pragma push_macro("HKEY_LOCAL_MACHINE")
#pragma push_macro("KEY_READ")
#pragma push_macro("KEY_WOW64_64KEY")
#pragma push_macro("REG_SZ")
namespace ns_bnet_Fingerprint_retrieveMachineGuid {
// Win32 registry API (advapi32), declared here since the build has no Windows SDK headers.
struct HKEY__;
typedef HKEY__* HKEY;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
#define HKEY_LOCAL_MACHINE ((HKEY)(__int64)(long)0x80000002)
#define KEY_READ           0x20019
#define KEY_WOW64_64KEY    0x0100
#define ERROR_SUCCESS      0L
#define REG_SZ             1
extern "C" __declspec(dllimport) long __stdcall RegOpenKeyExA(HKEY hKey, const char* lpSubKey, DWORD ulOptions, DWORD samDesired, HKEY* phkResult);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA(HKEY hKey, const char* lpValueName, DWORD* lpReserved, DWORD* lpType, BYTE* lpData, DWORD* lpcbData);

class MachineIdHasher;

// Adds bytes to the hash (forwards to the hasher implementation).
void CryptLibrary_Hasher_160_AddData(MachineIdHasher* hasher, const void* data, unsigned int size);

// Feeds the Windows machine GUID (HKLM\SOFTWARE\Microsoft\Cryptography\MachineGuid, 64-bit registry view
// first) into a machine id hash.
// src: reasoned name (STRING "MachineGuid"; called from the machine id hash constructor) 0x142649970
void HashMachineGuid(MachineIdHasher* hasher)
{
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Cryptography", 0, KEY_READ | KEY_WOW64_64KEY, &hKey) == ERROR_SUCCESS
        || RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Cryptography", 0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        DWORD size = 50;
        DWORD type = REG_SZ;
        char guid[50];
        if (RegQueryValueExA(hKey, "MachineGuid", 0, &type, reinterpret_cast<BYTE*>(guid), &size) == ERROR_SUCCESS)
            CryptLibrary_Hasher_160_AddData(hasher, guid, size);
    }
}
}   // namespace ns_bnet_Fingerprint_retrieveMachineGuid
#pragma pop_macro("ERROR_SUCCESS")
#pragma pop_macro("HKEY_LOCAL_MACHINE")
#pragma pop_macro("KEY_READ")
#pragma pop_macro("KEY_WOW64_64KEY")
#pragma pop_macro("REG_SZ")
