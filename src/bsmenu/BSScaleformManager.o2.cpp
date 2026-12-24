// Functions of bsmenu/BSScaleformManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142113000
namespace ns_Scaleform_GFx_MovieDef_CreateInstance {
extern float real_3e800000;

struct Object2 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
    float unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

struct Object {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0(Object2& config, uint8_t flag, void* arg4, void* arg5) = 0;
};

void Scaleform_GFx_MovieDef_CreateInstance(Object* __restrict self, uint8_t flag, void* ptr, void* arg4, void* arg5)
{
    Object2 config;
    config.unk00 = 0;
    config.unk28 = 0;
    config.unk30 = 0;
    config.unk08 = 0x10;
    config.unk10 = 0x2000;
    config.unk18 = 0x2000;
    config.unk20 = (uint64_t)-1;
    config.unk40 = real_3e800000;
    config.unk38 = ptr;
    config.unk44 = 0xffffffff;
    config.unk48 = 0xffffffff;
    config.unk4c = 0xffffffff;
    config.unk50 = 0xffffffff;
    config.unk54 = 0xffffffff;
    config.unk58 = 0xffffffff;
    self->unkc0(config, flag, arg4, arg5);
}
}   // namespace ns_Scaleform_GFx_MovieDef_CreateInstance

// @f4 0x142113090
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScaleformManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_BSScaleformManager(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScaleformManager

// @f4 0x1421130e0
namespace ns_BSTScatterTableKernel_DestructEntry_BSScaleformManager {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

void BSFixedStringWCS_dtor(void*);

void BSTScatterTableKernel_DestructEntry_BSScaleformManager(Object* apArg1)
{
    apArg1->m10 = 0;
    BSFixedStringWCS_dtor(&apArg1->m8);
    BSFixedStringWCS_dtor(apArg1);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSScaleformManager

// @f4 0x142113110
namespace ns_BSStreamParser_char_EndParse {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
    Object2* m108; // +0x108
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void BSStreamParser_char_EndParse(Object* apArg1)
{
    apArg1->m108->vf2();
    apArg1->m100 = 0;
}
}   // namespace ns_BSStreamParser_char_EndParse

// @f4 0x142113140
namespace ns_BSScaleformAllocatorPaged_Free {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void BSScaleformAllocatorPaged_Free(Object* apArg1)
{
    apArg1->m18->vf5();
}
}   // namespace ns_BSScaleformAllocatorPaged_Free

// @f4 0x142113150
namespace ns_Scaleform_GFx_Translator_GetCaps {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_Translator_GetCaps();
};

int BGSActionData::Scaleform_GFx_Translator_GetCaps() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_Translator_GetCaps

// @f4 0x142113160
namespace ns_BSStreamParser_char_GetDelimiterBit {
extern __declspec(thread) uint32_t uiMatchTableG_2[8];

class BSStreamParserData;

template <typename T>
class BSStreamParser
{
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    uint64_t StreamSizeInBytes;

    unsigned int GetDelimiterBit(unsigned int auiCharValue);
};

// src: PC_PDB_2019 0x142113160
template <>
unsigned int BSStreamParser<char>::GetDelimiterBit(unsigned int auiCharValue)
{
    return uiMatchTableG_2[(auiCharValue >> 5) & 7] & (1u << (auiCharValue & 31));
}
}   // namespace ns_BSStreamParser_char_GetDelimiterBit

// @f4 0x1421131a0
namespace ns_Scaleform_GFx_StateBag_GetFontLib {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetFontLib(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x14);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetFontLib

// @f4 0x1421131c0
namespace ns_Scaleform_GFx_StateBag_GetFontMap {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetFontMap(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x17);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetFontMap

// @f4 0x1421131e0
namespace ns_BSScaleformAllocatorPaged_GetFootprint {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
};


void BSScaleformAllocatorPaged_GetFootprint(Object* apArg1)
{
    apArg1->m18->vf11();
}
}   // namespace ns_BSScaleformAllocatorPaged_GetFootprint

// @f4 0x1421131f0
namespace ns_BSScaleformAllocatorPaged_GetInfo {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void BSScaleformAllocatorPaged_GetInfo(Object* apArg1)
{
    apArg1->m18->vf3();
}
}   // namespace ns_BSScaleformAllocatorPaged_GetInfo

// @f4 0x142113200
namespace ns_BSScaleformSysMemMapper_GetPageSize {
// src: PC_PDB_2019 0x142113200
// `anonymous namespace'::BSScaleformSysMemMapper::GetPageSize() const
unsigned __int64 BSScaleformSysMemMapper_GetPageSize()
{
    return 0x10000;
}
}   // namespace ns_BSScaleformSysMemMapper_GetPageSize

// @f4 0x142113210
namespace ns_BSStreamParser_char_GetToken {
// src: PC_PDB_2019 0x142113210 (function name, the parameters arToken and apDelimiters)
// src: PDB 1.10.155 (class, member, method and template names, layouts and template arguments of the stand-in types;
// the parameter name auiCharValue)

// The parsers' thread-local delimiter bit table (the PDB's uiMatchTableG, src: PDB 1.10.155): one bit per character
// value, at offset 0x1570 of the thread's TLS block. The shared map does not name it, so it is bound by its address.
extern __declspec(thread) unsigned int uiMatchTableG_2[2048];

class BSStreamParserData;

// src: PDB 1.10.155 (class template)
template <class T, int MAXLEN>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (class template, its base, members, Set, QLength and operator+=)
template <class T, int MAXLEN, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<T, MAXLEN>
{
public:
    bool Set(const T* apString, unsigned __int64 auiMaxLen);
    unsigned __int64 QLength() const;
    BSStringT& operator+=(const T* apString);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (class template, its constants, members and methods)
template <class T>
class BSStreamParser
{
public:
    static const T NullValueC;
    // the table's size in words for this character type (one bit per character value; our own expression)
    static const unsigned int uiDelimiterTableSizeC = (1 << (sizeof(T) * 8)) / 32;

    bool GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters);

private:
    static const unsigned int uiMatchIndexMaskC;

    bool BufferStream();

    unsigned int GetDelimiterBit(unsigned int auiCharValue)
    {
        return uiMatchTableG_2[(auiCharValue >> 5) & uiMatchIndexMaskC] & (1 << (auiCharValue & 31));
    }
    void ClearDelimiterBit(unsigned int auiCharValue)
    {
        uiMatchTableG_2[(auiCharValue >> 5) & uiMatchIndexMaskC] &= ~(1 << (auiCharValue & 31));
    }
    void SetDelimiterBit(unsigned int auiCharValue)
    {
        uiMatchTableG_2[(auiCharValue >> 5) & uiMatchIndexMaskC] |= 1 << (auiCharValue & 31);
    }

public:
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned __int64 StreamSizeInBytes;
};

template <class T>
const T BSStreamParser<T>::NullValueC = 0;

template <class T>
const unsigned int BSStreamParser<T>::uiMatchIndexMaskC = BSStreamParser<T>::uiDelimiterTableSizeC - 1;

template <class T>
bool BSStreamParser<T>::GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters)
{
    bool bFound = false;
    T cChar;

    if (pReadPosition)
    {
        // mark the delimiters in the thread's table
        const T* pMark = apDelimiters;
        if (apDelimiters)
        {
            while ((cChar = *pMark) != NullValueC)
            {
                SetDelimiterBit(cChar);
                ++pMark;
            }
        }

        while (*pReadPosition != NullValueC || BufferStream())
        {
            // skip the delimiters before a token (not inside a token carried over from the last buffer)
            while ((cChar = *pReadPosition) != NullValueC && !bFound && GetDelimiterBit(cChar))
                ++pReadPosition;

            if (cChar != NullValueC)
            {
                T* pStart = pReadPosition;
                while ((cChar = *pReadPosition) != NullValueC && !GetDelimiterBit(cChar))
                    ++pReadPosition;

                if (cChar != NullValueC)
                {
                    // the token ends at a delimiter in this buffer
                    *pReadPosition = NullValueC;
                    ++pReadPosition;
                    if (!bFound)
                        arToken.Set(pStart, 0);
                    else
                        arToken += pStart;
                    bFound = true;
                    break;
                }

                // the buffer ends inside the token: keep what was read and buffer the rest
                if (!bFound)
                    arToken.Set(pStart, 0);
                else
                    arToken += pStart;
                bFound = arToken.QLength() != 0;
            }
        }

        // clear the marks again
        if (apDelimiters)
        {
            pMark = apDelimiters;
            while ((cChar = *pMark) != NullValueC)
            {
                ClearDelimiterBit(cChar);
                ++pMark;
            }
        }
    }
    return bFound;
}

// the narrow parser's instance
template bool BSStreamParser<char>::GetToken(BSStringT<char, -1, DynamicMemoryManagementPol>& arToken,
                                             const char* apDelimiters);
}   // namespace ns_BSStreamParser_char_GetToken

// @f4 0x142113470
namespace ns_BSScaleformAllocatorPaged_GetUsedSpace {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
};


void BSScaleformAllocatorPaged_GetUsedSpace(Object* apArg1)
{
    apArg1->m18->vf12();
}
}   // namespace ns_BSScaleformAllocatorPaged_GetUsedSpace

// @f4 0x1421134c0
namespace ns_BSTSingletonSDM_InitSDM_BSScaleformManager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSScaleformAllocatorPaged_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_356;
void* BSScaleformAllocatorPaged_ctor(void*);

void BSTSingletonSDM_InitSDM_BSScaleformManager()
{
    if (BSTSingletonSDMBase_pinstanceS_356 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_356 = BSScaleformAllocatorPaged_ctor(BSTSingletonSDMOpStaticBuffer_BSScaleformAllocatorPaged_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSScaleformManager

// @f4 0x1421134f0
namespace ns_BSTSingletonSDMBase_InitSDM_BSScaleformManager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSScaleformAllocatorPaged_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_356;
void* BSScaleformAllocatorPaged_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSScaleformManager()
{
    if (BSTSingletonSDMBase_pinstanceS_356 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_356 = BSScaleformAllocatorPaged_ctor(BSTSingletonSDMOpStaticBuffer_BSScaleformAllocatorPaged_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSScaleformManager

// @f4 0x142113520
namespace ns_BSTSingletonSDM_KillSDM_BSScaleformManager {
// `anonymous_namespace'::BSScaleformAllocatorPaged: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSScaleformAllocatorPaged {
public:
    virtual ~Anonymous_namespace_BSScaleformAllocatorPaged();
};

extern Anonymous_namespace_BSScaleformAllocatorPaged* BSTSingletonSDMBase_pinstanceS_356_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BSScaleformAllocatorPagedSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSScaleformAllocatorPagedSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_356_global) {
        BSTSingletonSDMBase_pinstanceS_356_global->~Anonymous_namespace_BSScaleformAllocatorPaged();
        BSTSingletonSDMBase_pinstanceS_356_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSScaleformManager

// @f4 0x142113550
namespace ns_BSTSingletonSDMBase_KillSDM_BSScaleformManager {
// `anonymous_namespace'::BSScaleformAllocatorPaged: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSScaleformAllocatorPaged {
public:
    virtual ~Anonymous_namespace_BSScaleformAllocatorPaged();
};

extern Anonymous_namespace_BSScaleformAllocatorPaged* BSTSingletonSDMBase_pinstanceS_356_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BSScaleformAllocatorPaged>>>
struct Anonymous_namespace_BSScaleformAllocatorPagedSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSScaleformAllocatorPagedSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_356_global) {
        BSTSingletonSDMBase_pinstanceS_356_global->~Anonymous_namespace_BSScaleformAllocatorPaged();
        BSTSingletonSDMBase_pinstanceS_356_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSScaleformManager

// @f4 0x142113580
namespace ns_LoggingDisabler_LogMessageVarg {
// Does nothing (an empty override or callback).
void LoggingDisabler_LogMessageVarg()
{
}
}   // namespace ns_LoggingDisabler_LogMessageVarg

// @f4 0x142113590
namespace ns_BSScaleformSysMemMapper_MapPages {
extern void* imp_VirtualAlloc;

void* BSScaleformSysMemMapper_MapPages(void* unused, void* address, SIZE_T size)
{
    void* result = ((void* (*)(void*, SIZE_T, DWORD, DWORD))imp_VirtualAlloc)(address, size, 0x1000, 4);
    return (result != 0) ? address : 0;
}
}   // namespace ns_BSScaleformSysMemMapper_MapPages

// @f4 0x1421135d0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedStringWCS_BSFixedStringWCS {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_BSFixedStringWCS_BSFixedStringWCS()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedStringWCS_BSFixedStringWCS

// @f4 0x142113670
namespace ns_BSScaleformAllocatorPaged_ReallocInPlace {
struct Impl
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual bool ReallocInPlace(void*, unsigned __int64, unsigned __int64, unsigned __int64) = 0;
};

struct Owner
{
    void* m_vtable;
    __int64 m_f1;
    __int64 m_f2;
    Impl* m_impl;
};

// src: PC_PDB_2019 0x142113670
bool BSScaleformAllocatorPaged_ReallocInPlace(Owner* self, void* p, unsigned __int64 a, unsigned __int64 b, unsigned __int64 c)
{
    return self->m_impl->ReallocInPlace(p, a, b, c);
}
}   // namespace ns_BSScaleformAllocatorPaged_ReallocInPlace

// @f4 0x142113680
namespace ns_BSTEventSource_SFRendererInitializedEvent_RegisterSink {
template <typename T>
class BSTEventSink;

template <typename T, typename Alloc>
class BSTArray {
public:
    Alloc alloc;
    BSTArrayBase base;

    uint32_t Find(const T& item) const {
        uint32_t count = base.size;
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < count; ++i) {
            if (found != 0xFFFFFFFFu) {
                break;
            }
            if (((const T*)alloc.data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<Alloc> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            T* slot = (T*)alloc.data + idx;
            if (slot) {
                *slot = item;
            }
        }
        return idx;
    }

    void Remove(uint32_t idx, uint32_t count) {
        uint32_t avail = base.size - idx - 1;
        uint32_t moveCount = (avail < count) ? avail : count;
        base.MoveItems(alloc.data, idx, base.size - moveCount, moveCount, sizeof(T));
        base.size -= 1;
    }
};

struct SFRendererInitializedEvent;

template <typename T>
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> sinks;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingAdd;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingRemove;
    uint8_t notifying;

    void RegisterSink(BSTEventSink<T>* sink);
};

template <>
void BSTEventSource<SFRendererInitializedEvent>::RegisterSink(BSTEventSink<SFRendererInitializedEvent>* sink) {
    if (!sink) {
        return;
    }
    lock.Lock();
    if (notifying > 0) {
        if (pendingAdd.Find(sink) == 0xFFFFFFFFu) {
            pendingAdd.Add(sink);
        }
    } else {
        if (sinks.Find(sink) == 0xFFFFFFFFu) {
            sinks.Add(sink);
        }
    }
    uint32_t remIdx = pendingRemove.Find(sink);
    if (remIdx != 0xFFFFFFFFu) {
        pendingRemove.Remove(remIdx, 1);
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_SFRendererInitializedEvent_RegisterSink

// @f4 0x142113830
namespace ns_BSScaleformSysMemMapper_ReleaseAddrSpace {
bool BSScaleformSysMemMapper_ReleaseAddrSpace(void* unused, void* address)
{
    VirtualFree(address, 0, MEM_RELEASE);
    return true;
}
}   // namespace ns_BSScaleformSysMemMapper_ReleaseAddrSpace

// @f4 0x142113850
namespace ns_BSScaleformSysMemMapper_ReserveAddrSpace {
void* BSScaleformSysMemMapper_ReserveAddrSpace(void* object, uint64_t size)
{
    return VirtualAlloc(nullptr, size, MEM_RESERVE, PAGE_READWRITE);
}
}   // namespace ns_BSScaleformSysMemMapper_ReserveAddrSpace

// @f4 0x142113870
namespace ns_Scaleform_GFx_StateBag_SetAS3Support {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void Scaleform_GFx_StateBag_SetAS3Support(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0x27, apArg2);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetAS3Support

// @f4 0x142113880
namespace ns_Scaleform_Render_Color_SetColorRGB {
// src: PC_PDB_2019 0x142113880

namespace Scaleform
{
namespace Render
{
class Color
{
public:
    struct Rgb32
    {
        unsigned char Red;
        unsigned char Green;
        unsigned char Blue;
        unsigned char Alpha;
    };

    void SetColorRGB(const Color& c);

    union
    {
        Rgb32 Channels;
        unsigned long Raw;
    };
};

void Color::SetColorRGB(const Color& c)
{
    Raw = (Raw & 0xFF000000) | (c.Raw & 0x00FFFFFF);
}
}
}
}   // namespace ns_Scaleform_Render_Color_SetColorRGB

// @f4 0x142113890
namespace ns_BSStreamParser_char_SetDelimiterBit {
extern __declspec(thread) unsigned uiMatchTableG_2[8];

template <class Char>
class BSStreamParser {
    void SetDelimiterBit(unsigned character);
};

// src: PC_PDB_2019 0x142113890
template <>
void BSStreamParser<char>::SetDelimiterBit(unsigned character)
{
    uiMatchTableG_2[(character >> 5) & 7] |= 1u << (character & 31);
}
}   // namespace ns_BSStreamParser_char_SetDelimiterBit

// @f4 0x1421138d0
namespace ns_Scaleform_GFx_StateBag_SetFontLib {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void Scaleform_GFx_StateBag_SetFontLib(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0x14, apArg2);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetFontLib

// @f4 0x1421138e0
namespace ns_Scaleform_GFx_StateBag_SetFontMap {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void Scaleform_GFx_StateBag_SetFontMap(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0x17, apArg2);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetFontMap

// @f4 0x1421138f0
namespace ns_Scaleform_GFx_StateBag_SetImageCreator {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void Scaleform_GFx_StateBag_SetImageCreator(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0xe, apArg2);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetImageCreator

// @f4 0x142113900
namespace ns_Scaleform_GFx_StateBag_SetTranslator {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void Scaleform_GFx_StateBag_SetTranslator(Object* apArg1, void* apArg2)
{
    apArg1->vf2(1, apArg2);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetTranslator

// @f4 0x142113910
namespace ns_Scaleform_GFx_Translator_Translate {
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_Translator_Translate() {
}
}   // namespace ns_Scaleform_GFx_Translator_Translate

// @f4 0x142113920
namespace ns_BSScaleformSysMemMapper_UnmapPages {
bool BSScaleformSysMemMapper_UnmapPages(void* object, void* address, SIZE_T size)
{
    return VirtualFree(address, size, MEM_DECOMMIT) == 1;
}
}   // namespace ns_BSScaleformSysMemMapper_UnmapPages

// @f4 0x142113950
namespace ns_BSTEventSource_SFRendererInitializedEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_BSScaleformRenderer_Win32(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_SFRendererInitializedEvent_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSScaleformRenderer_Win32(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_SFRendererInitializedEvent_UnregisterSink
