// Functions of gamebryo/corelibs/nianimation/NiSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include <stdint.h>

// @f4 0x141c44c90
namespace ns_NiSequence_LoadBinary {
// Layouts from the 1.10.155 PDB (src: PDB 1.10.155).
struct NiStream;

struct NiBinaryStream
{
    virtual ~NiBinaryStream();
    virtual bool GetIsLittleEndian() const;
    virtual void SetIsLittleEndian(bool bLittleEndian);
    virtual void Seek(__int64 iOffset);
    virtual __int64 GetPosition();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiAbsoluteCurrentPos; // 0x08
};

struct NiTPrimitiveArrayCharPtr
{
    virtual ~NiTPrimitiveArrayCharPtr();
    char** m_pBase;             // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

struct NiStream
{
    char _padStream[0x398];
    NiBinaryStream* m_pkIstr; // 0x398
};

struct NiSequence
{
    char _padNiObject[0x10];                // NiObject base
    char* m_pcName;                         // 0x10
    NiTPrimitiveArrayCharPtr m_kObjectName; // 0x18
    char _padCtrl[0x18];                    // m_kCtrl
    void* m_spTextKeys;                     // 0x48
    unsigned int m_uiTextKeyReference;      // 0x50

    void LoadBinary(NiStream* kStream);
};

void NiObject_LoadBinary(NiSequence* pThis, NiStream* kStream);                   // NiObject::LoadBinary
void NiStream_LoadCString(NiStream* kStream, char** ppcString);                    // NiStream::LoadCString
void NiStream_ReadLinkID(NiStream* kStream);                                      // NiStream::ReadLinkID
void NiTArray_char_NiTMallocInterface_char_SetSize(NiTPrimitiveArrayCharPtr* pArray, unsigned int uiCount); // NiTArray::SetSize

// NiSequence::LoadBinary (src: PDB 1.10.155)
void NiSequence::LoadBinary(NiStream* kStream)
{
    NiObject_LoadBinary(this, kStream);

    m_pcName = nullptr;
    NiStream_LoadCString(kStream, &m_pcName);

    NiBinaryStream* pIstr = kStream->m_pkIstr;
    pIstr->m_uiAbsoluteCurrentPos += pIstr->DoRead(&m_uiTextKeyReference, 4);

    NiStream_ReadLinkID(kStream);

    unsigned int uiNumKeys;
    pIstr = kStream->m_pkIstr;
    pIstr->m_uiAbsoluteCurrentPos += pIstr->DoRead(&uiNumKeys, 4);

    NiTPrimitiveArrayCharPtr* pArray = &m_kObjectName;
    NiTArray_char_NiTMallocInterface_char_SetSize(pArray, uiNumKeys);

    for (unsigned int i = 0; i < uiNumKeys; ++i)
    {
        char* pcKeyName = nullptr;
        NiStream_LoadCString(kStream, &pcKeyName);

        if (i >= pArray->m_usSize)
        {
            pArray->m_usSize = (unsigned short)(i + 1);
            if (pcKeyName != nullptr)
                ++pArray->m_usESize;
        }
        else if (pcKeyName != nullptr)
        {
            if (pArray->m_pBase[i] == nullptr)
                ++pArray->m_usESize;
        }
        else if (pArray->m_pBase[i] != nullptr)
        {
            --pArray->m_usESize;
        }
        pArray->m_pBase[i] = pcKeyName;

        NiStream_ReadLinkID(kStream);
    }
}
}   // namespace ns_NiSequence_LoadBinary

// @f4 0x141c44db0
namespace ns_NiSequence_LinkObject {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual __int64 s1();
};

extern unsigned char atexit_NiTArray_tcmp_NiSequence[];
extern unsigned char NiTArray_tcmp_3[];
extern unsigned char NiTArray_local_static_guard_3[];
void NiObject_LinkObject();
__int64 NiStream_GetObjectFromLinkID(__int64);
__int64 NiTArray_SetSize_NiSequence(__int64, int);
void atexit_atonexit(__int64);

void NiSequence_LinkObject(__int64 a0, __int64 a1)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1024;
    __int64 v1029;
    __int64 v1038;
    __int64 v1039;
    unsigned int v1053;
    __int64 v1054;
    unsigned int v1055;
    __int64 v1060;
    __int64 v1069;
    unsigned int v1070;
    __int64 v1071;
    unsigned int v1072;
    __int64 v1073;
    __int64 v1078;
    __int64 v1087;
    unsigned int v1088;
    unsigned int v1089;
    __int64 v1090;
    unsigned int v1104;
    unsigned int v1105;
    __int64 v1106;
    __int64 v1108;
    __int64 v1109;
    __int64 v1122;
    __int64 v1123;
    __int64 t4;
    int t6;
    __int64 t8;
    int t10;
    __int64 t18;
    int t20;
    unsigned char t21;
    __int64 t31;
    int t33;
    __int64 t35;
    int t37;
    __int64 t41;
    int t43;
    v1009 = (__int64)((__int64)(a1));
    v1010 = (__int64)((__int64)(a0));
    NiObject_LinkObject();
    v1024 = (__int64)(v1009);
    v1029 = (__int64)NiStream_GetObjectFromLinkID((__int64)(v1024));
    v1038 = (__int64)(*(__int64*)((char*)(v1010) + 72));
    if (v1038 != v1029) {
        if (v1029 != (__int64)0) {
            t4 = (__int64)((__int64)&*(int*)((char*)(v1029) + 8));
            t6 = (int)_InterlockedIncrement((long*)(t4));
        }
        *(__int64*)((char*)(v1010) + 72) = (__int64)(v1029);
        if (v1038 != (__int64)0) {
            t8 = (__int64)((__int64)&*(int*)((char*)(v1038) + 8));
            t10 = (int)_InterlockedDecrement((long*)(t8));
            if (t10 == (int)0) {
                v1039 = (__int64)(*(__int64*)((char*)(v1038)));
                ((vc0*)(v1038))->s1();
            }
        }
    }
    v1053 = (unsigned int)(*(unsigned short*)((char*)(v1010) + 42));
    v1054 = (__int64)(v1010 + (__int64)48);
    v1055 = (unsigned int)(v1053);
    v1060 = (__int64)NiTArray_SetSize_NiSequence((__int64)(v1054), (int)((int)(v1055)));
    v1069 = (unsigned int)((unsigned int)0);
    v1070 = (unsigned int)((unsigned int)(v1069));
    if (v1053 != (unsigned int)0) {
        v1071 = (unsigned int)((unsigned int)(v1069));
        v1072 = (unsigned int)((int)65535);
        do {
            v1073 = (__int64)(v1009);
            v1078 = (__int64)NiStream_GetObjectFromLinkID((__int64)(v1073));
            v1087 = (__int64)(v1078);
            if (v1078 != (__int64)0) {
                t18 = (__int64)((__int64)&*(int*)((char*)(v1078) + 8));
                t20 = (int)_InterlockedIncrement((long*)(t18));
            }
            v1088 = (unsigned int)((int)(*(int*)NiTArray_local_static_guard_3));
            t21 = (unsigned char)((unsigned char)(v1088) & (unsigned char)1);
            if (t21 == (unsigned char)0) {
                v1089 = (unsigned int)(v1088 | (unsigned int)1);
                v1090 = (__int64)((__int64)atexit_NiTArray_tcmp_NiSequence);
                *(__int64*)NiTArray_tcmp_3 = (__int64)(v1069);
                *(int*)NiTArray_local_static_guard_3 = (int)(v1089);
                atexit_atonexit((__int64)(v1090));
            }
            v1104 = (unsigned int)(*(unsigned short*)((char*)(v1010) + 66));
            if (v1070 >= v1104) {
                v1105 = (unsigned int)(v1070 + (unsigned int)1);
                *(unsigned short*)((char*)(v1010) + 66) = (unsigned short)((unsigned short)(v1105));
                if (v1087 == (__int64)(*(__int64*)NiTArray_tcmp_3)) goto L141c44eaf;
                *(unsigned short*)((char*)(v1010) + 68) += (unsigned short)1;
                goto L141c44eaf;
            }
            v1106 = (__int64)((__int64)(*(__int64*)NiTArray_tcmp_3));
            v1060 = (__int64)(*(__int64*)((char*)(v1010) + 56));
            if (v1087 != v1106) {
                if ((__int64)*(__int64*)((char*)(v1071) + v1060) != v1106) goto L141c44eaf;
                *(unsigned short*)((char*)(v1010) + 68) += (unsigned short)1;
                goto L141c44eaf;
            }
            if ((__int64)*(__int64*)((char*)(v1071) + v1060) != v1106) {
                *(unsigned short*)((char*)(v1010) + 68) += (unsigned short)(v1072);
            }
            L141c44eaf:;
            v1060 = (__int64)(*(__int64*)((char*)(v1010) + 56));
            v1108 = (__int64)(*(__int64*)((char*)(v1071) + v1060));
            if (v1108 != v1087) {
                if (v1087 != (__int64)0) {
                    t31 = (__int64)((__int64)&*(int*)((char*)(v1087) + 8));
                    t33 = (int)_InterlockedIncrement((long*)(t31));
                }
                *(__int64*)((char*)(v1071) + v1060) = (__int64)(v1087);
                if (v1108 != (__int64)0) {
                    t35 = (__int64)((__int64)&*(int*)((char*)(v1108) + 8));
                    t37 = (int)_InterlockedDecrement((long*)(t35));
                    if (t37 == (int)0) {
                        v1109 = (__int64)(*(__int64*)((char*)(v1108)));
                        v1060 = (__int64)((vc1*)(v1108))->s1();
                    }
                }
            }
            if (v1087 != (__int64)0) {
                t41 = (__int64)((__int64)&*(int*)((char*)(v1087) + 8));
                t43 = (int)_InterlockedDecrement((long*)(t41));
                if (t43 == (int)0) {
                    v1122 = (__int64)(*(__int64*)((char*)(v1087)));
                    v1123 = (__int64)(v1087);
                    v1060 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1122) + 8)))((__int64)(v1123));
                }
            }
            v1070 = (unsigned int)(v1070 + (unsigned int)1);
            v1071 = (__int64)(v1071 + (__int64)8);
        } while (v1070 < v1053);
    }
    (__int64)(v1060);
}
}   // namespace ns_NiSequence_LinkObject

// @f4 0x141c44f20
namespace ns_NiSequence_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiSequence_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiSequence_RegisterStreamables

// @f4 0x141c44f30
namespace ns_NiSequence_SaveBinary {
void NiObject_SaveBinary();

void NiSequence_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}
}   // namespace ns_NiSequence_SaveBinary

// @f4 0x141c44f40
namespace ns_NiSequence_IsEqual {
void NiObject_IsEqual();

void NiSequence_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_NiSequence_IsEqual

// @f4 0x141c44f50
namespace ns_NiSequence_CreateObject {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiSequence_ctor(void*, int, int, int);

void NiSequence_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 88, 0, 0);
    if (result != 0) {
        NiSequence_ctor(result, 0, 12, 12);
    }
}
}   // namespace ns_NiSequence_CreateObject
