// Functions of bsmenu/BSScaleformManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include "Setting.h"
#include <stdlib.h>
#include "shared/AllocatorStub.h"
#include "shared/ObjectSlot.h"
#include "shared/RefCounted.h"
#include "BSTEventSink.h"
#include "types/BSStreamParserData.h"
#include "types/BSFixedStringWCS.h"

// @f4 0x142110970  bsmenu/BSScaleformManager.cpp:278
namespace ns_BSScaleformManager_dtor {
extern "C" const unsigned char BSTEventSink_SFRendererInitializedEvent_vftable[];
extern "C" const unsigned char BSScaleformManager_vftable[];
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern "C" unsigned char BSGraphics_gRenderer[];
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged;

extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool isStack);
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* pFence);
extern "C" void BSGraphics_Renderer_Lock(void* renderer);
extern "C" void BSGraphics_Renderer_Unlock(void* renderer);
extern "C" void Scaleform_GFx_System_Destroy();
extern "C" void BSScaleformRenderer_dtor(void* pRenderer);
extern "C" void Scaleform_RefCountImpl_Release(void* pObject);
extern "C" void Scaleform_RefCountNTSImpl_Release(void* pObject);
extern "C" void BSTEventSource_SFRendererInitializedEvent_UnregisterSink(void* pRenderer, void* pThis);

// BSScaleformManager layout from the PDB, offsets taken from the disassembly.
class BSScaleformRenderer;
class BSScaleformImageLoader;
struct BSScaleformManager {
    void* vftable;             // 0x00
    char pad08[0x8];           // 0x08
    void* pLoader;             // 0x10
    BSScaleformRenderer* pRenderer;           // 0x18
    void* spTextManager;       // 0x20
    void* spImageLoader;       // 0x28
    char* ValidNameChars_pString;     // 0x30
};

// BSScaleformManager::~BSScaleformManager  // src: PDB 1.10.155
void BSScaleformManager_dtor(BSScaleformManager* self)
{
    self->vftable = (void*)BSScaleformManager_vftable;
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    BSTEventSource_SFRendererInitializedEvent_UnregisterSink(self->pRenderer, self);

    void** pSlot = &self->spImageLoader;
    void* pObject = *pSlot;
    if (pObject != nullptr)
        Scaleform_RefCountImpl_Release(pObject);
    *pSlot = nullptr;

    pSlot = &self->spTextManager;
    pObject = *pSlot;
    if (pObject != nullptr)
        Scaleform_RefCountNTSImpl_Release(pObject);
    *pSlot = nullptr;

    pSlot = &self->pLoader;
    pObject = *pSlot;
    if (pObject != nullptr) {
        void** vtable = *(void***)pObject;
        ((void (*)(void*, int))vtable[1])(pObject, 1);
    }

    void* pRenderer = self->pRenderer;
    self->pLoader = nullptr;
    if (pRenderer != nullptr) {
        BSScaleformRenderer_dtor(pRenderer);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pRenderer, false);
    }
    self->pRenderer = nullptr;
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    Scaleform_GFx_System_Destroy();

    void* pAllocator = (void*)BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged;
    if (pAllocator != nullptr) {
        void** vtable = *(void***)pAllocator;
        ((void (*)(void*, int))vtable[0])(pAllocator, 0);
        BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged = 0;
    }

    char* pString = self->ValidNameChars_pString;
    if (pString != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pString, false);
        self->ValidNameChars_pString = nullptr;
    }

    void* pImageLoader2 = self->spImageLoader;
    if (pImageLoader2 != nullptr)
        Scaleform_RefCountImpl_Release(pImageLoader2);
    void* pTextManager2 = self->spTextManager;
    if (pTextManager2 != nullptr)
        Scaleform_RefCountNTSImpl_Release(pTextManager2);
    self->vftable = (void*)BSTEventSink_SFRendererInitializedEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager = 0;
}
}   // namespace ns_BSScaleformManager_dtor

// @f4 0x142110df0  bsmenu/BSScaleformManager.cpp:310
namespace ns_BSScaleformManager_GetTextManager {
// src: reasoned (a counted object: count at 0x08, not atomic)
struct DrawTextManager
{
    uint64_t unk00;
    int32_t  RefCount; // 0x08
};

void Scaleform_RefCountNTSImpl_Release(DrawTextManager* object); // releases a reference

// src: reasoned
struct BSScaleformManager
{
    void BSScaleformManager_GetTextManager(DrawTextManager** out) const;

    uint8_t            unk00[0x20];
    DrawTextManager* spTextManager; // 0x20
};

// Hands out a counted reference to the object, releasing what out held.
void BSScaleformManager::BSScaleformManager_GetTextManager(DrawTextManager** aspTextManager) const
{
    if (spTextManager)
        ++spTextManager->RefCount;
    if (*aspTextManager)
        Scaleform_RefCountNTSImpl_Release(*aspTextManager);
    *aspTextManager = spTextManager;
}
}   // namespace ns_BSScaleformManager_GetTextManager

// @f4 0x142110f30  bsmenu/BSScaleformManager.cpp:640
namespace ns_BSScaleformManager_IsNameValid {
namespace Scaleform {
namespace UTF8Util {
    unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
}
}

static inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long c = Scaleform::UTF8Util::DecodeNextChar_Advance0(putf8Buffer);
    if (c == 0)
        (*putf8Buffer)--;
    return c;
}

class BSScaleformManager
{
public:
    bool IsNameValid(const char* apName);

protected:
    bool IsNameValidANSI(const char* apName);
    bool IsNameValidUTF8(const char* apName);
};

// src: PC_PDB_2019 0x142110f30
bool BSScaleformManager::IsNameValid(const char* apName)
{
    bool bnotUTF8 = false;
    bool bAnsi = false;
    const char* ptext = apName;
    if (ptext)
    {
        unsigned long uinextChar = *ptext;
        unsigned long c = DecodeNextChar(&ptext);
        bool done = false;
        if (c == 0 && uinextChar != 0)
            bAnsi = true;
        else
        {
            while (!done)
            {
                if (c == 0)
                    done = true;
                else
                {
                    if (c == 0xfffd)
                        bnotUTF8 = true;
                    uinextChar = ptext ? *ptext : 0;
                    c = DecodeNextChar(&ptext);
                    if ((c == 0 && uinextChar != 0) || bnotUTF8)
                    {
                        bAnsi = true;
                        done = true;
                    }
                }
            }
        }
    }
    if (bAnsi)
        return IsNameValidANSI(apName);
    return IsNameValidUTF8(apName);
}
}   // namespace ns_BSScaleformManager_IsNameValid

// @f4 0x1421110a0  bsmenu/BSScaleformManager.cpp:484
namespace ns_BSScaleformManager_GetMovieFilename {
uint64_t BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(uint64_t, uint64_t, uint64_t);
uint64_t BSScaleformFileOpener_ExistsIn(uint64_t);


uint64_t BSScaleformManager_GetMovieFilename(uint64_t self, uint64_t apMenuName, uint64_t arFilepath)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(arFilepath, reinterpret_cast<uintptr_t>("Interface/%s.swf"), apMenuName);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arFilepath + 0x108);
    const uint64_t callResult631 = BSScaleformFileOpener_ExistsIn((value391 != 0) ? value391 : reinterpret_cast<uintptr_t>(""));
    if (static_cast<uint8_t>(callResult631) != 0) {
        return callResult631;
    } else {
        BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(arFilepath, reinterpret_cast<uintptr_t>("/Programs/%s"), apMenuName);
        const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arFilepath + 0x108);
        const uint64_t callResult1111 = BSScaleformFileOpener_ExistsIn((value941 != 0) ? value941 : reinterpret_cast<uintptr_t>(""));
        if (static_cast<uint8_t>(callResult1111) != 0) {
            return callResult1111;
        } else {
            BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(arFilepath, reinterpret_cast<uintptr_t>("Programs/%s"), apMenuName);
            const uint64_t value1381 = *reinterpret_cast<const uint64_t*>(arFilepath + 0x108);
            const uint64_t callResult1551 = BSScaleformFileOpener_ExistsIn((value1381 != 0) ? value1381 : reinterpret_cast<uintptr_t>(""));
            if (static_cast<uint8_t>(callResult1551) != 0) {
                return callResult1551;
            } else {
                BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(arFilepath, reinterpret_cast<uintptr_t>("Interface/Exported/%s.gfx"), apMenuName);
                const uint64_t value1821 = *reinterpret_cast<const uint64_t*>(arFilepath + 0x108);
                const uint64_t callResult1991 = BSScaleformFileOpener_ExistsIn((value1821 != 0) ? value1821 : reinterpret_cast<uintptr_t>(""));
                return callResult1991;
            }
        }
    }
}
}   // namespace ns_BSScaleformManager_GetMovieFilename

// @f4 0x142111190  bsmenu/BSScaleformManager.cpp:535
namespace ns_BSScaleformManager_LoadMovieDef {
namespace Scaleform { namespace GFx {

class MovieDef;

class Loader {
public:
    MovieDef* CreateMovie(const char* path, unsigned int flags, unsigned long long arena);
};

} }

void Scaleform_GFx_Loader_CreateMovie();
void Scaleform_GFx_Resource_AddRef(Scaleform::GFx::MovieDef* movie);
void Scaleform_GFx_Resource_Release(Scaleform::GFx::MovieDef* movie);

struct BSScaleformManager {
    char pad[0x10];
    Scaleform::GFx::Loader* pLoader;     // 0x10

    bool BSScaleformManager_LoadMovieDef(Scaleform::GFx::MovieDef** out, const char* path);
};

bool BSScaleformManager::BSScaleformManager_LoadMovieDef(Scaleform::GFx::MovieDef** aspMovieDef, const char* apMovieName)
{
    if (apMovieName && *apMovieName) {
        Scaleform::GFx::MovieDef* movie = pLoader->CreateMovie(apMovieName, 0x82, 0);
        if (movie) {
            Scaleform_GFx_Resource_AddRef(movie);
            if (*aspMovieDef)
                Scaleform_GFx_Resource_Release(*aspMovieDef);
            *aspMovieDef = movie;
            Scaleform_GFx_Resource_Release(movie);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_BSScaleformManager_LoadMovieDef

// @f4 0x142111a90  bsmenu/BSScaleformManager.cpp:672
namespace ns_BSScaleformManager_IsNameValidANSI {

struct BSScaleformManager {
    bool BSScaleformManager_IsNameValidANSI(const char* characters);


    uint8_t unk00[0x30];
    char* ValidNameChars_pString;
    uint16_t ValidNameChars_sLen;
    uint16_t ValidNameChars_sMaxLen;
};

// Whether every one of the characters occurs in the name.
bool BSScaleformManager::BSScaleformManager_IsNameValidANSI(const char* astrName) {
    size_t count = strlen(astrName);
    bool binString = count != 0;
    const char* pcheck = ValidNameChars_pString ? ValidNameChars_pString : "";
    if (binString) {
        do {
            char c = *astrName;
            if (!c) {
                break;
            }
            binString = false;
            uint32_t uiindex = 0;
            do {
                if (uiindex >= (ValidNameChars_sLen == 0xffff ? static_cast<uint32_t>(strlen(ValidNameChars_pString)) : ValidNameChars_sLen)) {
                    break;
                }
                if (c == pcheck[uiindex]) {
                    binString = true;
                }
                ++uiindex;
            } while (!binString);
            ++astrName;
        } while (binString);
    }
    return binString;
}
}   // namespace ns_BSScaleformManager_IsNameValidANSI

// @f4 0x142111b60  bsmenu/BSScaleformManager.cpp:693
namespace ns_BSScaleformManager_IsNameValidUTF8 {
namespace Scaleform
{
	namespace UTF8Util
	{
		unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
		inline unsigned long DecodeNextChar(const char** putf8Buffer)
		{
			unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
			if (ch == 0)
				(*putf8Buffer)--;
			return ch;
		}
	}
}


class BSScaleformManager
{
public:
	bool IsNameValidUTF8(const char* astrName);
	uint8_t unk00[0x30];
	const char* ValidNameChars_pString;  // 30
};

// src: PC_PDB_2019 0x142111b60
bool BSScaleformManager::IsNameValidUTF8(const char* astrName)
{
	bool binString = strlen(astrName) != 0;
	const char* pchar = astrName;
	unsigned long c = Scaleform::UTF8Util::DecodeNextChar(&pchar);
	while (binString) {
		if (!c)
			break;
		binString = false;
		const char* pvalidChar = ValidNameChars_pString ? ValidNameChars_pString : "";
		unsigned long v = Scaleform::UTF8Util::DecodeNextChar(&pvalidChar);
		while (!binString && v) {
			if (c == v)
				binString = true;
			v = Scaleform::UTF8Util::DecodeNextChar(&pvalidChar);
		}
		c = Scaleform::UTF8Util::DecodeNextChar(&pchar);
	}
	return binString;
}
}   // namespace ns_BSScaleformManager_IsNameValidUTF8

// @f4 0x142111d30  bssystem/BSStreamParser.inl:22
namespace ns_BSStreamParser_char_ctor {
// src: reasoned
struct NiBinaryStream_BufferInfo {
    unsigned long long pvBuffer;
    unsigned long long uiTotalSize;
    unsigned long long uiBufferAllocSize, uiBufferReadSize, uiBufferPos, uiStreamPos;
};

// src: reasoned
class IStream {
public:
    virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); virtual void Read();
    virtual void GetBufferInfo(NiBinaryStream_BufferInfo* info);  // slot 4, 0x20
};

// src: reasoned
class BSStreamParserData {
public:
    virtual void v0(); virtual void Begin(); virtual void End();
    virtual IStream* GetStream();  // slot 3, 0x18
};

// src: PC_PDB_2019 0x142111d30
template <class T>
class BSStreamParser {
public:
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned long long StreamSizeInBytes;
    BSStreamParser(BSStreamParserData* apParserData);
};

template <class T>
BSStreamParser<T>::BSStreamParser(BSStreamParserData* apParserData)
    : pReadPosition(0), pData(apParserData), StreamSizeInBytes(0) {
    pReadBufferA[0] = 0;
    IStream* s = pData->GetStream();
    if (s) {
        NiBinaryStream_BufferInfo info = {0, 0, 0, 0, 0, 0};
        s->GetBufferInfo(&info);
        StreamSizeInBytes = info.uiTotalSize;
    }
}

template BSStreamParser<char>::BSStreamParser(BSStreamParserData*);
}   // namespace ns_BSStreamParser_char_ctor

// @f4 0x142111db0  bssystem/BSStreamParser.inl:22
namespace ns_BSStreamParser_wchar_t_ctor {
// Types below follow the 1.10.155 PDB layouts.  // src: PDB 1.10.155

class NiBinaryStream
{
public:
	class BufferInfo
	{
	public:
		void* pvBuffer;                     // 00
		unsigned __int64 uiTotalSize;       // 08
		unsigned __int64 uiBufferAllocSize; // 10
		unsigned __int64 uiBufferReadSize;  // 18
		unsigned __int64 uiBufferPos;       // 20
		unsigned __int64 uiStreamPos;       // 28
	};

	virtual ~NiBinaryStream();
	virtual bool operatorBool() const;
	virtual void Seek(__int64 a_offset);
	virtual unsigned __int64 GetPosition() const;
	virtual void GetBufferInfo(BufferInfo& a_info);
};

class BSStreamParserData
{
public:
	virtual ~BSStreamParserData();
	virtual bool Begin();
	virtual void End();
	virtual NiBinaryStream* GetStream();
};

// Streaming text parser over a BSStreamParserData source.  // src: PDB 1.10.155
// BSStreamParser_wchar_t_ctor is BSStreamParser<wchar_t>::BSStreamParser<wchar_t>, the wide-character
// constructor (the char twin sits at 0x142111d30).  // src: PDB 1.10.155
template <class T>
struct BSStreamParser
{
	T pReadBufferA[256];                // 000
	T* pReadPosition;                   // 200 for wchar_t, 100 for char
	BSStreamParserData* pData;          // 208 / 108
	unsigned __int64 StreamSizeInBytes; // 210 / 110

	BSStreamParser<T>* BSStreamParser_wchar_t_ctor(BSStreamParserData* apParserData);
};

template <>
BSStreamParser<wchar_t>* BSStreamParser<wchar_t>::BSStreamParser_wchar_t_ctor(BSStreamParserData* apParserData)
{
	pData = apParserData;
	pReadPosition = 0;
	StreamSizeInBytes = 0;
	pReadBufferA[0] = 0;

	NiBinaryStream* pstream = pData->GetStream();
	if (pstream)
	{
		NiBinaryStream::BufferInfo info;
		info.pvBuffer = 0;
		info.uiTotalSize = 0;
		info.uiBufferAllocSize = 0;
		info.uiBufferReadSize = 0;
		info.uiBufferPos = 0;
		info.uiStreamPos = 0;
		pstream->GetBufferInfo(info);
		StreamSizeInBytes = info.uiTotalSize;
	}
	return this;
}
}   // namespace ns_BSStreamParser_wchar_t_ctor

// @f4 0x142112080  bsmain/BSResourceStreamParser.h:29
namespace ns_BSResourceStreamParser_ctor {
struct BSResourceStreamParser;

struct BSResourceStreamParser
{
	void** pVtable;
	char pad08[0x28];
	void** pVtable30;
};

extern void* BSResourceStreamParser_vftable_BSResourceNiBinaryStream[];
extern void* BSResourceStreamParser_vftable_BSStreamParserData[];
void BSResourceNiBinaryStream_ctor_char(BSResourceStreamParser*, unsigned __int64, unsigned int, unsigned int, unsigned char);

BSResourceStreamParser* BSResourceStreamParser_ctor(BSResourceStreamParser* apThis, unsigned __int64 apFileName)
{
	BSResourceNiBinaryStream_ctor_char(apThis, apFileName, 0, 0, 0);
	apThis->pVtable = BSResourceStreamParser_vftable_BSResourceNiBinaryStream;
	apThis->pVtable30 = BSResourceStreamParser_vftable_BSStreamParserData;
	return apThis;
}
}   // namespace ns_BSResourceStreamParser_ctor

// @f4 0x1421120c0  bsmenu/BSScaleformManager.cpp:158
namespace ns_BSScaleformAllocatorPaged_ctor {
extern const void* const Scaleform_SysAllocPaged_vftable;
extern const void* const BSScaleformAllocatorPaged_vftable;
extern const void* const BSScaleformSysMemMapper_vftable;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged;

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t flags, bool zero);
void* Scaleform_SysAllocMapper_ctor(void* mapper, void* sysMemMapper, size_t granularity, size_t heapSize, bool autoAlign);

struct ScaleformSysAllocPaged {
    const void* vtable;
};

struct BSScaleformAllocatorPaged {
    const void* vtable;
    uint8_t pad08[8];
    const void* sysMemMapperVtable;
    void* pAllocator;

    BSScaleformAllocatorPaged();
};

// src: PC_PDB_2019 0x1421120c0
BSScaleformAllocatorPaged::BSScaleformAllocatorPaged()
{
    ScaleformSysAllocPaged* base = (ScaleformSysAllocPaged*)this;
    base->vtable = &Scaleform_SysAllocPaged_vftable;

    ScaleformSysAllocPaged* afterBase = (ScaleformSysAllocPaged*)((uint8_t*)this + 8);
    if (afterBase) {
        BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged = (uint8_t*)afterBase - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged = nullptr;
    }

    vtable = &BSScaleformAllocatorPaged_vftable;
    sysMemMapperVtable = &BSScaleformSysMemMapper_vftable;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* block = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x358u, 0u, false);
    if (block) {
        pAllocator = Scaleform_SysAllocMapper_ctor(block, (uint8_t*)this + 0x10, 0x8000000u, 0x10000u, true);
    } else {
        pAllocator = nullptr;
    }
}
}   // namespace ns_BSScaleformAllocatorPaged_ctor

// @f4 0x142112360  bssystem/BSStreamParser.inl:37
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSStreamParser_char_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x108));
    if (value1 != 0) {
        delete reinterpret_cast<BSStreamParserData*>(value1);
    }
    *reinterpret_cast<char**>((self + 0x108)) = 0;
}

// @f4 0x142112390  bssystem/BSStreamParser.inl:37
namespace ns_BSStreamParser_wchar_t_dtor {
struct BSStreamParserData;

// Virtual function table of BSStreamParserData.  src: PDB 1.10.155
struct BSStreamParserData_vtbl
{
    void (__fastcall *dtr_BSStreamParserData)(BSStreamParserData *pData, __int64 flag);
    bool (__fastcall *Begin)(BSStreamParserData *pData);
    void (__fastcall *End)(BSStreamParserData *pData);
    void *(__fastcall *GetStream)(BSStreamParserData *pData);
};

// Parses characters out of a byte stream source.  src: PDB 1.10.155
struct BSStreamParserData
{
    BSStreamParserData_vtbl *__vftable;
};

// Reads characters from a BSStreamParserData.  src: PDB 1.10.155
template <typename T>
struct BSStreamParser
{
    T pReadBufferA[256];
    T *pReadPosition;
    BSStreamParserData *pData;
    unsigned __int64 StreamSizeInBytes;
};

// BSStreamParser<wchar_t>::~BSStreamParser<wchar_t> - releases the parser's backing data.
// src: PDB 1.10.155
void __fastcall BSStreamParser_wchar_t_dtor(BSStreamParser<wchar_t> *pParser)
{
    BSStreamParserData *pData = pParser->pData;
    if (pData != nullptr)
    {
        pData->__vftable->dtr_BSStreamParserData(pData, 1);
    }
    pParser->pData = nullptr;
}
}   // namespace ns_BSStreamParser_wchar_t_dtor

// @f4 0x142112450
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedStringWCS_BSFixedStringWCS_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedStringWCS_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_BSFixedStringWCS_BSFixedStringWCS_dtor(Object* obj)
{
    BSFixedStringWCS_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedStringWCS_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedStringWCS_BSFixedStringWCS_dtor

// @f4 0x142112470  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BSFixedStringWCS {

struct BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS
{
	char pad00[0x8];
	BSFixedStringWCS Value;
	unsigned __int64 pNext;
};
void BSFixedStringWCS_dtor(void* apThis);

void BSTScatterTableEntry_dtor_BSFixedStringWCS(BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* apThis)
{
	apThis->pNext = 0;
	BSFixedStringWCS_dtor(&apThis->Value);
	BSFixedStringWCS_dtor(apThis);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSFixedStringWCS

// @f4 0x142112570  bsmenu/BSScaleformManager.cpp:163
namespace ns_BSScaleformAllocatorPaged_dtor {
extern "C" void* BSScaleformAllocatorPaged_vftable;
extern "C" void* Scaleform_SysMemMapper_vftable;
extern "C" void* Scaleform_SysAllocBase_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged;

struct BSScaleformAllocatorPaged {
    void* vtable;
    uint64_t unk08;
    void* Mapper;
    void* pAllocator;
};

extern "C" void BSScaleformAllocatorPaged_dtor(BSScaleformAllocatorPaged* self)
{
    self->vtable = &BSScaleformAllocatorPaged_vftable;
    void* p = self->pAllocator;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vt[0])(p, 1);
        self->pAllocator = nullptr;
    }
    self->Mapper = &Scaleform_SysMemMapper_vftable;
    BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged = nullptr;
    self->vtable = &Scaleform_SysAllocBase_vftable;
}
}   // namespace ns_BSScaleformAllocatorPaged_dtor

// @f4 0x142112690  Scaleform/src/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_BSScaleformImageLoader {
    Object* pObject;

    Scaleform_Ptr_BSScaleformImageLoader* Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_BSScaleformImageLoader* Scaleform_Ptr_BSScaleformImageLoader::Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager(Object* src)
{
    if (pObject)
        Scaleform_RefCountImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager

// @f4 0x1421126d0  Scaleform/src/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_BSScaleformImageLoader {
    Object* pObject;

    Scaleform_Ptr_BSScaleformImageLoader* Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
Scaleform_Ptr_BSScaleformImageLoader* Scaleform_Ptr_BSScaleformImageLoader::Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (pObject)
        Scaleform_RefCountImpl_Release(pObject);
    pObject = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager_2

// @f4 0x142112710  Scaleform/src/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_DrawTextManager {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_DrawTextManager* Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_GFx_DrawTextManager* Scaleform_Ptr_Scaleform_GFx_DrawTextManager::Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager(Object* src)
{
    if (pObject)
        Scaleform_RefCountNTSImpl_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager

// @f4 0x142112750  Scaleform/src/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager_2 {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);


extern "C" RefCounted* Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager_2(RefCounted** self, RefCounted** src)
{
    RefCounted* incoming = *src;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = *self;
    if (current != nullptr) {
        Scaleform_RefCountNTSImpl_Release(current);
    }
    *self = *src;
    return reinterpret_cast<RefCounted*>(self);
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager_2

// @f4 0x142112790  Scaleform/src/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager_3 {

struct Scaleform_Ptr_Scaleform_GFx_DrawTextManager
{
    RefCounted* pObject;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Scaleform_Ptr_Scaleform_GFx_DrawTextManager* Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager_3(Scaleform_Ptr_Scaleform_GFx_DrawTextManager* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->pObject;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->pObject = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager_3

// @f4 0x1421127e0  Scaleform/src/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_BSScaleformManager {
struct Object;
void Scaleform_GFx_Movie_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_Movie {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_Movie* Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_BSScaleformManager(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_GFx_Movie* Scaleform_Ptr_Scaleform_GFx_Movie::Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_BSScaleformManager(Object* src)
{
    if (pObject)
        Scaleform_GFx_Movie_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_BSScaleformManager

// @f4 0x142112820  Scaleform/src/kernel/SF_RefCount.h:447
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_GFx_Movie_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_BSScaleformManager_2(ObjectSlot* destination, ObjectSlot* src)
{
    void* sourceObject = src->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_GFx_Movie_Release(destinationObject);
    destination->object = src->object;
    return destination;
}

// @f4 0x142112860  Scaleform/src/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager {
struct Object;
void Scaleform_GFx_Resource_Release(Object* object);

// An owning pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_MovieDef {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_MovieDef* Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager(Object* other);
};

// Releases the current object and takes the new one.
Scaleform_Ptr_Scaleform_GFx_MovieDef* Scaleform_Ptr_Scaleform_GFx_MovieDef::Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager(Object* src)
{
    if (pObject)
        Scaleform_GFx_Resource_Release(pObject);
    pObject = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager

// @f4 0x1421128a0  Scaleform/src/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager_2 {
void Scaleform_GFx_Resource_AddRef(void* object);
void Scaleform_GFx_Resource_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager_2(ObjectSlot* destination, ObjectSlot* src)
{
    void* sourceObject = src->object;
    if (sourceObject)
        Scaleform_GFx_Resource_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_GFx_Resource_Release(destinationObject);
    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager_2

// @f4 0x142112980
namespace ns_BSTEventSink_SFRendererInitializedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct SFRendererInitializedEvent;

// src: RTTI (BSTEventSink<SFRendererInitializedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_SFRendererInitializedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<SFRendererInitializedEvent>::BSTEventSink_SFRendererInitializedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_SFRendererInitializedEvent_scalar_deleting_dtor

// @f4 0x1421129d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringWCS {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);


struct BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS
{
	char pad00[0x8];
	BSFixedStringWCS Value;
	unsigned __int64 pNext;
};
void BSFixedStringWCS_dtor(void* apThis);

BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringWCS(BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* apThis, unsigned int auiFlags)
{
	apThis->pNext = 0;
	BSFixedStringWCS_dtor(&apThis->Value);
	BSFixedStringWCS_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedStringWCS

// @f4 0x142112a40
namespace ns_Scaleform_RefCountBase_Scaleform_Log_2_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_Log_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_Log_2_scalar_deleting_dtor

// @f4 0x142112a80
namespace ns_BSResourceStreamParser_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSResourceStreamParser;

void BSResourceStreamParser_dtor(BSResourceStreamParser* object);  // BSResourceStreamParser's destructor

// src: RTTI (slot 0 of BSResourceStreamParser's vtable, .?AVBSResourceStreamParser@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResourceStreamParser* object, unsigned int flags)
{
    BSResourceStreamParser_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResourceStreamParser_scalar_deleting_dtor

// @f4 0x142112ae0
namespace ns_BSScaleformAllocatorPaged_scalar_deleting_dtor {
struct BSScaleformAllocatorPaged;
struct SysAllocMapper;

struct BSScaleformAllocatorPaged
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* Mapper; // +0x10
    SysAllocMapper* pAllocator; // +0x18
};

struct SysAllocMapper
{
    virtual void vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char Scaleform_SysAllocBase_vftable[];
extern unsigned char Scaleform_SysMemMapper_vftable[];
extern unsigned char BSScaleformAllocatorPaged_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScaleformAllocatorPaged_scalar_deleting_dtor(BSScaleformAllocatorPaged* apArg1, int apArg2)
{
    apArg1->m0 = BSScaleformAllocatorPaged_vftable;
    if (apArg1->pAllocator != 0)
    {
        apArg1->pAllocator->vf0(1);
        apArg1->pAllocator = 0;
    }
    apArg1->Mapper = Scaleform_SysMemMapper_vftable;
    BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged = 0;
    apArg1->m0 = Scaleform_SysAllocBase_vftable;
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
}   // namespace ns_BSScaleformAllocatorPaged_scalar_deleting_dtor

// @f4 0x142112b80
namespace ns_BSScaleformManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScaleformManager_dtor(void*, int);

void* BSScaleformManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScaleformManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScaleformManager_scalar_deleting_dtor

// @f4 0x142112be0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScaleformRenderer_dtor(void*, int);

void* BSScaleformRenderer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScaleformRenderer_dtor(apArg1, apArg2);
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

// @f4 0x142112c40
namespace ns_BSScaleformSysMemMapper_scalar_deleting_dtor {
// The event sink's virtual table.
extern const void* const Scaleform_SysMemMapper_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct BSScaleformSysMemMapper
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, BSScaleformSysMemMapper* object, int mode);

void* BSScaleformSysMemMapper_scalar_deleting_dtor(BSScaleformSysMemMapper* sink, uint32_t flags)
{
    sink->vtable = Scaleform_SysMemMapper_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_BSScaleformSysMemMapper_scalar_deleting_dtor

// @f4 0x142112c90
namespace ns_BSScaleformTranslator_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void BSScaleformTranslator_dtor(void*, int);

void* BSScaleformTranslator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScaleformTranslator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSScaleformTranslator_scalar_deleting_dtor

// @f4 0x142112cd0
namespace ns_BSStreamParserData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSStreamParserData;

void BSStreamParserData_dtor(BSStreamParserData* object);  // BSStreamParserData's destructor

// src: RTTI (slot 0 of BSStreamParserData's vtable, .?AVBSStreamParserData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSStreamParserData* object, unsigned int flags)
{
    BSStreamParserData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSStreamParserData_scalar_deleting_dtor

// @f4 0x142112d30
namespace ns_Scaleform_Log_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Log_dtor(void*, int);

void* Scaleform_Log_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Log_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Log_scalar_deleting_dtor

// @f4 0x142112d70
namespace ns_LoggingDisabler_scalar_deleting_dtor {
extern "C" void Scaleform_Log_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct LoggingDisabler
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *LoggingDisabler_scalar_deleting_dtor(unsigned int flag);
};

void *LoggingDisabler::LoggingDisabler_scalar_deleting_dtor(unsigned int flag)
{
    Scaleform_Log_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_LoggingDisabler_scalar_deleting_dtor

// @f4 0x142112db0
namespace ns_Scaleform_SysMemMapper_scalar_deleting_dtor {
struct SysMemMapper;

struct SysMemMapper
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char Scaleform_SysMemMapper_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Scaleform_SysMemMapper_scalar_deleting_dtor(SysMemMapper* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_SysMemMapper_vftable;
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
}   // namespace ns_Scaleform_SysMemMapper_scalar_deleting_dtor

// @f4 0x142112e00
namespace ns_Scaleform_GFx_Translator_scalar_deleting_dtor {
struct Translator;
struct MemoryHeap;

struct Translator
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(Translator*, int);

void* Scaleform_GFx_Translator_scalar_deleting_dtor(Translator* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Translator_scalar_deleting_dtor

// @f4 0x142112e50
namespace ns_Scaleform_GFx_ZlibSupport_scalar_deleting_dtor {
struct ZlibSupport;
struct MemoryHeap;

struct ZlibSupport
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(ZlibSupport*, int);

void* Scaleform_GFx_ZlibSupport_scalar_deleting_dtor(ZlibSupport* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ZlibSupport_scalar_deleting_dtor

// @f4 0x142112ea0
namespace ns_Scaleform_GFx_ZlibSupportBase_scalar_deleting_dtor {
struct ZlibSupportBase;
struct MemoryHeap;

struct ZlibSupportBase
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(ZlibSupportBase*, int);

void* Scaleform_GFx_ZlibSupportBase_scalar_deleting_dtor(ZlibSupportBase* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ZlibSupportBase_scalar_deleting_dtor

// @f4 0x142112ef0  bsmenu/BSScaleformManager.cpp:184
namespace ns_BSScaleformAllocatorPaged_Alloc {
struct BSScaleformAllocatorPaged;
struct SysAllocMapper;

struct BSScaleformAllocatorPaged
{
    uint8_t pad0[0x18];
    SysAllocMapper* pAllocator; // +0x18
    void Alloc();
};

struct SysAllocMapper
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
    virtual void Alloc();
};


void BSScaleformAllocatorPaged::Alloc()
{
    pAllocator->Alloc();
}
}   // namespace ns_BSScaleformAllocatorPaged_Alloc

// @f4 0x142112f00  bssystem/BSStreamParser.h:53
namespace ns_BSStreamParser_char_BeginParse {
struct BSStreamParser_char;

struct BSStreamParser_char
{
    uint8_t pad0[0x100];
    void* pReadPosition; // +0x100
    BSStreamParserData* pData; // +0x108
};



bool BSStreamParser_char_BeginParse(BSStreamParser_char* apArg1)
{
    apArg1->pReadPosition = apArg1;
    return apArg1->pData->Begin();
}
}   // namespace ns_BSStreamParser_char_BeginParse

// @f4 0x142112f20  bssystem/BSStreamParser.inl:47
namespace ns_BSStreamParser_char_BufferStream {
struct BSStreamParserData {
    virtual void unk00();
    virtual void Begin();
    virtual void End();
    virtual void* GetStream();
};

struct NiBinaryStream {
    virtual void unk00();
    virtual void unk08();
    virtual void Seek();
    virtual void* GetPosition();
    virtual void GetBufferInfo();
    virtual void* DoRead(void* owner, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct Owner {
    uint8_t unk00[0x100];
    Owner* self;
    BSStreamParserData* source;
    uint64_t limit;
};

bool BSStreamParser_char_BufferStream(Owner* owner)
{
    BSStreamParserData* source = owner->source;
    void* result = 0;

    void* pstream = source->GetStream();
    NiBinaryStream* sink = (NiBinaryStream*)pstream;
    if (sink != 0)
    {
        uint64_t base = (uint64_t)sink->GetPosition();
        uint64_t remaining = owner->limit - base;
        if (remaining > 0xff)
            remaining = 0xff;

        result = sink->DoRead(owner, remaining);
        sink->m_uiAbsoluteCurrentPos += (uint64_t)result;
        ((uint8_t*)result)[(uint64_t)owner] = 0;
        owner->self = owner;
    }

    return result != 0;
}
}   // namespace ns_BSStreamParser_char_BufferStream

// @f4 0x142113000  Scaleform/src/gfx/gfx_player.h:292
namespace ns_Scaleform_GFx_MovieDef_CreateInstance {

struct Scaleform_GFx_MemoryParams {
    uint32_t Desc_Flags;
    uint32_t unk04;
    uint64_t Desc_MinAlign;
    uint64_t Desc_Granularity;
    uint64_t Desc_Reserve;
    uint64_t Desc_Threshold;
    uint64_t Desc_Limit;
    uint64_t Desc_HeapId;
    void* Desc_Arena;
    float HeapLimitMultiplier;
    uint32_t MaxCollectionRoots;
    uint32_t FramesBetweenCollections;
    uint32_t InitialDynamicLimit;
    uint32_t RunsToUpgradeGen;
    uint32_t RunsToCollectYoung;
    uint32_t RunsToCollectOld;
};

struct MovieDef {
    virtual void unk00() = 0;
    virtual void GetKey() = 0;
    virtual void GetResourceTypeCode() = 0;
    virtual void GetResourceReport() = 0;
    virtual void GetVersion() = 0;
    virtual void GetLoadingFrame() = 0;
    virtual void GetWidth() = 0;
    virtual void GetHeight() = 0;
    virtual void GetFrameCount() = 0;
    virtual void GetFrameRate() = 0;
    virtual void GetFrameRect() = 0;
    virtual void GetSWFFlags() = 0;
    virtual void GetFileURL() = 0;
    virtual void WaitForLoadFinish() = 0;
    virtual void WaitForFrame() = 0;
    virtual void GetFileAttributesA() = 0;
    virtual void GetMetadata() = 0;
    virtual void GetLoadDataHeap() = 0;
    virtual void GetBindDataHeap() = 0;
    virtual void GetImageHeap() = 0;
    virtual void GetMovieDataResource() = 0;
    virtual void GetExporterInfo() = 0;
    virtual void CreateMemoryContext() = 0;
    virtual void unkb8() = 0;
    virtual void CreateInstance(Scaleform_GFx_MemoryParams& config, uint8_t flag, void* arg4, void* arg5) = 0;
};

void Scaleform_GFx_MovieDef_CreateInstance(MovieDef* __restrict self, bool initFirstFrame, void* memoryArena, void* actionControl, void* queue)
{
    Scaleform_GFx_MemoryParams memParams;
    memParams.Desc_Flags = 0;
    memParams.Desc_Limit = 0;
    memParams.Desc_HeapId = 0;
    memParams.Desc_MinAlign = 0x10;
    memParams.Desc_Granularity = 0x2000;
    memParams.Desc_Reserve = 0x2000;
    memParams.Desc_Threshold = (uint64_t)-1;
    memParams.HeapLimitMultiplier = 0.25f;
    memParams.Desc_Arena = memoryArena;
    memParams.MaxCollectionRoots = 0xffffffff;
    memParams.FramesBetweenCollections = 0xffffffff;
    memParams.InitialDynamicLimit = 0xffffffff;
    memParams.RunsToUpgradeGen = 0xffffffff;
    memParams.RunsToCollectYoung = 0xffffffff;
    memParams.RunsToCollectOld = 0xffffffff;
    self->CreateInstance(memParams, initFirstFrame, actionControl, queue);
}
}   // namespace ns_Scaleform_GFx_MovieDef_CreateInstance

// @f4 0x142113090  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedStringWCS {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedStringWCS(void* apArg1, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apBlock, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedStringWCS

// @f4 0x1421130e0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BSFixedStringWCS {
struct BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS;

struct BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* pNext; // +0x10
};

void BSFixedStringWCS_dtor(void*);

void BSTScatterTableKernel_DestructEntry_BSFixedStringWCS(BSTScatterTableEntry_BSFixedStringWCS_BSFixedStringWCS* apEntry)
{
    apEntry->pNext = 0;
    BSFixedStringWCS_dtor(&apEntry->m8);
    BSFixedStringWCS_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSFixedStringWCS

// @f4 0x142113110  bssystem/BSStreamParser.h:54
namespace ns_BSStreamParser_char_EndParse {
struct BSStreamParser_char;

struct BSStreamParser_char
{
    uint8_t pad0[0x100];
    void* pReadPosition; // +0x100
    BSStreamParserData* pData; // +0x108
};



void BSStreamParser_char_EndParse(BSStreamParser_char* apArg1)
{
    apArg1->pData->End();
    apArg1->pReadPosition = 0;
}
}   // namespace ns_BSStreamParser_char_EndParse

// @f4 0x142113140  bsmenu/BSScaleformManager.cpp:205
namespace ns_BSScaleformAllocatorPaged_Free {
struct BSScaleformAllocatorPaged;
struct SysAllocMapper;

struct BSScaleformAllocatorPaged
{
    uint8_t pad0[0x18];
    SysAllocMapper* pAllocator; // +0x18
    void Free();
};

struct SysAllocMapper
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
    virtual void Alloc();
    virtual void Free();
};


void BSScaleformAllocatorPaged::Free()
{
    pAllocator->Free();
}
}   // namespace ns_BSScaleformAllocatorPaged_Free

// @f4 0x142113150  Scaleform/src/gfx/GFx_Loader.h:285
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_Translator_GetCaps();
};

int BGSActionData::Scaleform_GFx_Translator_GetCaps() {
    return 0;
}

// @f4 0x142113160  bssystem/BSStreamParser.inl:72
namespace ns_BSStreamParser_char_GetDelimiterBit {
extern __declspec(thread) uint32_t uiMatchTableG[8];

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
    return uiMatchTableG[(auiCharValue >> 5) & 7] & (1u << (auiCharValue & 31));
}
}   // namespace ns_BSStreamParser_char_GetDelimiterBit

// @f4 0x1421131a0  Scaleform/src/gfx/GFx_FontLib.h:114
namespace ns_Scaleform_GFx_StateBag_GetFontLib {
struct StateBag;
struct Scaleform_Ptr_Scaleform_GFx_FontLib;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState();
    virtual void* GetStateAddRef(int);
};

struct Scaleform_Ptr_Scaleform_GFx_FontLib
{
    void* pObject; // +0x0
};


void* Scaleform_GFx_StateBag_GetFontLib(StateBag* apArg1, Scaleform_Ptr_Scaleform_GFx_FontLib* apArg2)
{
    apArg2->pObject = apArg1->GetStateAddRef(0x14);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetFontLib

// @f4 0x1421131c0  Scaleform/src/gfx/GFx_Loader.h:1393
namespace ns_Scaleform_GFx_StateBag_GetFontMap {
struct StateBag;
struct Scaleform_Ptr_Scaleform_GFx_FontMap;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState();
    virtual void* GetStateAddRef(int);
};

struct Scaleform_Ptr_Scaleform_GFx_FontMap
{
    void* pObject; // +0x0
};


void* Scaleform_GFx_StateBag_GetFontMap(StateBag* apArg1, Scaleform_Ptr_Scaleform_GFx_FontMap* apArg2)
{
    apArg2->pObject = apArg1->GetStateAddRef(0x17);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetFontMap

// @f4 0x1421131e0  bsmenu/BSScaleformManager.cpp:212
namespace ns_BSScaleformAllocatorPaged_GetFootprint {
struct BSScaleformAllocatorPaged;
struct SysAllocMapper;

struct BSScaleformAllocatorPaged
{
    uint8_t pad0[0x18];
    SysAllocMapper* pAllocator; // +0x18
    void GetFootprint();
};

struct SysAllocMapper
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
    virtual void Alloc();
    virtual void Free();
    virtual void ReallocInPlace();
    virtual void AllocSysDirect();
    virtual void FreeSysDirect();
    virtual void GetBase();
    virtual void GetSize();
    virtual void GetFootprint();
};


void BSScaleformAllocatorPaged::GetFootprint()
{
    pAllocator->GetFootprint();
}
}   // namespace ns_BSScaleformAllocatorPaged_GetFootprint

// @f4 0x1421131f0  bsmenu/BSScaleformManager.cpp:175
namespace ns_BSScaleformAllocatorPaged_GetInfo {
struct BSScaleformAllocatorPaged;
struct SysAllocMapper;

struct BSScaleformAllocatorPaged
{
    uint8_t pad0[0x18];
    SysAllocMapper* pAllocator; // +0x18
    void GetInfo();
};

struct SysAllocMapper
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
};


void BSScaleformAllocatorPaged::GetInfo()
{
    pAllocator->GetInfo();
}
}   // namespace ns_BSScaleformAllocatorPaged_GetInfo

// @f4 0x142113200  bsmenu/BSScaleformManager.cpp:100
// src: PC_PDB_2019 0x142113200
// `anonymous namespace'::BSScaleformSysMemMapper::GetPageSize() const
unsigned __int64 BSScaleformSysMemMapper_GetPageSize()
{
    return 0x10000;
}

// @f4 0x142113210  bssystem/BSStreamParser.inl:100
namespace ns_BSStreamParser_char_GetToken {
// src: PC_PDB_2019 0x142113210 (function name, the parameters arToken and apDelimiters)
// src: PDB 1.10.155 (class, member, method and template names, layouts and template arguments of the stand-in types;
// the parameter name auiCharValue)

// The parsers' thread-local delimiter bit table (the PDB's uiMatchTableG, src: PDB 1.10.155): one bit per character
// value, at offset 0x1570 of the thread's TLS block. The shared map does not name it, so it is bound by its address.
extern __declspec(thread) unsigned int uiMatchTableG[2048];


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
        return uiMatchTableG[(auiCharValue >> 5) & uiMatchIndexMaskC] & (1 << (auiCharValue & 31));
    }
    void ClearDelimiterBit(unsigned int auiCharValue)
    {
        uiMatchTableG[(auiCharValue >> 5) & uiMatchIndexMaskC] &= ~(1 << (auiCharValue & 31));
    }
    void SetDelimiterBit(unsigned int auiCharValue)
    {
        uiMatchTableG[(auiCharValue >> 5) & uiMatchIndexMaskC] |= 1 << (auiCharValue & 31);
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
    bool btokenParsed = false;
    T c;

    if (pReadPosition)
    {
        // mark the delimiters in the thread's table
        const T* pdelim = apDelimiters;
        if (apDelimiters)
        {
            while ((c = *pdelim) != NullValueC)
            {
                SetDelimiterBit(c);
                ++pdelim;
            }
        }

        while (*pReadPosition != NullValueC || BufferStream())
        {
            // skip the delimiters before a token (not inside a token carried over from the last buffer)
            while ((c = *pReadPosition) != NullValueC && !btokenParsed && GetDelimiterBit(c))
                ++pReadPosition;

            if (c != NullValueC)
            {
                T* pstart = pReadPosition;
                while ((c = *pReadPosition) != NullValueC && !GetDelimiterBit(c))
                    ++pReadPosition;

                if (c != NullValueC)
                {
                    // the token ends at a delimiter in this buffer
                    *pReadPosition = NullValueC;
                    ++pReadPosition;
                    if (!btokenParsed)
                        arToken.Set(pstart, 0);
                    else
                        arToken += pstart;
                    btokenParsed = true;
                    break;
                }

                // the buffer ends inside the token: keep what was read and buffer the rest
                if (!btokenParsed)
                    arToken.Set(pstart, 0);
                else
                    arToken += pstart;
                btokenParsed = arToken.QLength() != 0;
            }
        }

        // clear the marks again
        if (apDelimiters)
        {
            pdelim = apDelimiters;
            while ((c = *pdelim) != NullValueC)
            {
                ClearDelimiterBit(c);
                ++pdelim;
            }
        }
    }
    return btokenParsed;
}

// the narrow parser's instance
template bool BSStreamParser<char>::GetToken(BSStringT<char, -1, DynamicMemoryManagementPol>& arToken,
                                             const char* apDelimiters);
}   // namespace ns_BSStreamParser_char_GetToken

// @f4 0x142113470  bsmenu/BSScaleformManager.cpp:219
namespace ns_BSScaleformAllocatorPaged_GetUsedSpace {
struct BSScaleformAllocatorPaged;
struct SysAllocMapper;

struct BSScaleformAllocatorPaged
{
    uint8_t pad0[0x18];
    SysAllocMapper* pAllocator; // +0x18
    void GetUsedSpace();
};

struct SysAllocMapper
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
    virtual void Alloc();
    virtual void Free();
    virtual void ReallocInPlace();
    virtual void AllocSysDirect();
    virtual void FreeSysDirect();
    virtual void GetBase();
    virtual void GetSize();
    virtual void GetFootprint();
    virtual void GetUsedSpace();
};


void BSScaleformAllocatorPaged::GetUsedSpace()
{
    pAllocator->GetUsedSpace();
}
}   // namespace ns_BSScaleformAllocatorPaged_GetUsedSpace

// @f4 0x1421134c0  bscore/bstsingleton.h:184
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSScaleformAllocatorPaged_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged;
void* BSScaleformAllocatorPaged_ctor(void*);

void BSTSingletonSDM_InitSDM_BSScaleformAllocatorPaged()
{
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged = BSScaleformAllocatorPaged_ctor(BSTSingletonSDMOpStaticBuffer_BSScaleformAllocatorPaged_QBuffer_cBuffer);
    }
}

// @f4 0x1421134f0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSScaleformAllocatorPaged {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSScaleformAllocatorPaged_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged;
void* BSScaleformAllocatorPaged_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSScaleformAllocatorPaged()
{
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged = BSScaleformAllocatorPaged_ctor(BSTSingletonSDMOpStaticBuffer_BSScaleformAllocatorPaged_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSScaleformAllocatorPaged

// @f4 0x142113520  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSScaleformAllocatorPaged {
// `anonymous_namespace'::BSScaleformAllocatorPaged: the singleton object (destroyed through its virtual destructor).
class BSScaleformAllocatorPaged {
public:
    virtual ~BSScaleformAllocatorPaged();
};

extern BSScaleformAllocatorPaged* BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BSScaleformAllocatorPagedSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSScaleformAllocatorPagedSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged_global) {
        BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged_global->~BSScaleformAllocatorPaged();
        BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSScaleformAllocatorPaged

// @f4 0x142113550  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSScaleformAllocatorPaged {
// `anonymous_namespace'::BSScaleformAllocatorPaged: the singleton object (destroyed through its virtual destructor).
class BSScaleformAllocatorPaged {
public:
    virtual ~BSScaleformAllocatorPaged();
};

extern BSScaleformAllocatorPaged* BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BSScaleformAllocatorPaged>>>
struct Anonymous_namespace_BSScaleformAllocatorPagedSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSScaleformAllocatorPagedSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged_global) {
        BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged_global->~BSScaleformAllocatorPaged();
        BSTSingletonSDMBase_pinstanceS_BSScaleformAllocatorPaged_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSScaleformAllocatorPaged

// @f4 0x142113580  bsmenu/BSScaleformManager.cpp:230
// Does nothing (an empty override or callback).
void LoggingDisabler_LogMessageVarg()
{
}

// @f4 0x142113590  bsmenu/BSScaleformManager.cpp:126
extern void* imp_VirtualAlloc;

void* BSScaleformSysMemMapper_MapPages(void* unused, void* address, SIZE_T size)
{
    void* result = ((void* (*)(void*, SIZE_T, DWORD, DWORD))imp_VirtualAlloc)(address, size, 0x1000, 4);
    return (result != 0) ? address : 0;
}

// @f4 0x1421135d0  bscore/BSTScatterTable.h:148
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_BSFixedStringWCS()
{
}

// @f4 0x142113670  bsmenu/BSScaleformManager.cpp:195
namespace ns_BSScaleformAllocatorPaged_ReallocInPlace {
struct SysAllocMapper
{
    virtual void vf0() = 0;
    virtual void initHeapEngine() = 0;
    virtual void shutdownHeapEngine() = 0;
    virtual void GetInfo() = 0;
    virtual void Alloc() = 0;
    virtual void Free() = 0;
    virtual bool ReallocInPlace(void*, unsigned __int64, unsigned __int64, unsigned __int64) = 0;
};

struct BSScaleformAllocatorPaged
{
    void* m_vtable;
    __int64 m_f1;
    __int64 Mapper;
    SysAllocMapper* pAllocator;
    bool ReallocInPlace(void* p, unsigned __int64 a, unsigned __int64 b, unsigned __int64 c);
};

// src: PC_PDB_2019 0x142113670
bool BSScaleformAllocatorPaged::ReallocInPlace(void* apOldPtr, unsigned __int64 auiOldSize, unsigned __int64 auiNewSize, unsigned __int64 auiAlign)
{
    return pAllocator->ReallocInPlace(apOldPtr, auiOldSize, auiNewSize, auiAlign);
}
}   // namespace ns_BSScaleformAllocatorPaged_ReallocInPlace

// @f4 0x142113680  bscore/bstevent.h:131
namespace ns_BSTEventSource_SFRendererInitializedEvent_RegisterSink {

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
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    uint8_t cNotifying;

    void RegisterSink(BSTEventSink<T>* sink);
};

template <>
void BSTEventSource<SFRendererInitializedEvent>::RegisterSink(BSTEventSink<SFRendererInitializedEvent>* pSink) {
    if (!pSink) {
        return;
    }
    mLock.Lock();
    if (cNotifying > 0) {
        if (pPendingRegistersA.Find(pSink) == 0xFFFFFFFFu) {
            pPendingRegistersA.Add(pSink);
        }
    } else {
        if (pSinksA.Find(pSink) == 0xFFFFFFFFu) {
            pSinksA.Add(pSink);
        }
    }
    uint32_t remIdx = pPendingUnregistersA.Find(pSink);
    if (remIdx != 0xFFFFFFFFu) {
        pPendingUnregistersA.Remove(remIdx, 1);
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_SFRendererInitializedEvent_RegisterSink

// @f4 0x142113830  bsmenu/BSScaleformManager.cpp:116
bool BSScaleformSysMemMapper_ReleaseAddrSpace(void* unused, void* address)
{
    VirtualFree(address, 0, MEM_RELEASE);
    return true;
}

// @f4 0x142113850  bsmenu/BSScaleformManager.cpp:108
void* BSScaleformSysMemMapper_ReserveAddrSpace(void* object, uint64_t size)
{
    return VirtualAlloc(nullptr, size, MEM_RESERVE, PAGE_READWRITE);
}

// @f4 0x142113870  Scaleform/src/gfx/GFx_Loader.h:1440
namespace ns_Scaleform_GFx_StateBag_SetAS3Support {
struct StateBag;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState(int, void*);
    void SetAS3Support(void* apArg2);
};


void StateBag::SetAS3Support(void* ptr)
{
    SetState(0x27, ptr);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetAS3Support

// @f4 0x142113880  Scaleform/src/render/Render_Color.h:209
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

// @f4 0x142113890  bssystem/BSStreamParser.inl:90
namespace ns_BSStreamParser_char_SetDelimiterBit {
extern __declspec(thread) unsigned uiMatchTableG[8];

template <class Char>
class BSStreamParser {
    void SetDelimiterBit(unsigned character);
};

// src: PC_PDB_2019 0x142113890
template <>
void BSStreamParser<char>::SetDelimiterBit(unsigned auiCharValue)
{
    uiMatchTableG[(auiCharValue >> 5) & 7] |= 1u << (auiCharValue & 31);
}
}   // namespace ns_BSStreamParser_char_SetDelimiterBit

// @f4 0x1421138d0  Scaleform/src/gfx/GFx_FontLib.h:110
namespace ns_Scaleform_GFx_StateBag_SetFontLib {
struct StateBag;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState(int, void*);
    void SetFontLib(void* apArg2);
};


void StateBag::SetFontLib(void* pri)
{
    SetState(0x14, pri);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetFontLib

// @f4 0x1421138e0  Scaleform/src/gfx/GFx_Loader.h:1392
namespace ns_Scaleform_GFx_StateBag_SetFontMap {
struct StateBag;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState(int, void*);
    void SetFontMap(void* apArg2);
};


void StateBag::SetFontMap(void* ptr)
{
    SetState(0x17, ptr);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetFontMap

// @f4 0x1421138f0  Scaleform/src/gfx/GFx_ImageCreator.h:192
namespace ns_Scaleform_GFx_StateBag_SetImageCreator {
struct StateBag;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState(int, void*);
    void SetImageCreator(void* apArg2);
};


void StateBag::SetImageCreator(void* ptr)
{
    SetState(0xe, ptr);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetImageCreator

// @f4 0x142113900  Scaleform/src/gfx/GFx_Loader.h:1299
namespace ns_Scaleform_GFx_StateBag_SetTranslator {
struct StateBag;

struct StateBag
{
    virtual void GetStateBagImpl();
    virtual void vf1();
    virtual void SetState(int, void*);
    void SetTranslator(void* apArg2);
};


void StateBag::SetTranslator(void* ptr)
{
    SetState(1, ptr);
}
}   // namespace ns_Scaleform_GFx_StateBag_SetTranslator

// @f4 0x142113910  Scaleform/src/gfx/GFx_Loader.h:354
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_Translator_Translate() {
}

// @f4 0x142113920  bsmenu/BSScaleformManager.cpp:143
bool BSScaleformSysMemMapper_UnmapPages(void* object, void* apPtr, SIZE_T auiSize)
{
    return VirtualFree(apPtr, auiSize, MEM_DECOMMIT) == 1;
}

// @f4 0x142113950  bscore/bstevent.h:166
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
struct BSTEventSource_SFRendererInitializedEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_SFRendererInitializedEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_SFRendererInitializedEvent_UnregisterSink(BSTEventSource_SFRendererInitializedEvent* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_SFRendererInitializedEvent(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_SFRendererInitializedEvent_UnregisterSink

// @f4 0x142c012a0
namespace ns_atexit_fSafeZoneX {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneX;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneX:Interface" (the key of the setting at fSafeZoneX)
void DestroyINISetting_fSafeZoneX_Interface()
{
	fSafeZoneX = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneX));
	Setting_dtor(&fSafeZoneX);
}
}   // namespace ns_atexit_fSafeZoneX

// @f4 0x142c012e0
namespace ns_atexit_fSafeZoneXWide16x10 {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneXWide16x10;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneXWide16x10:Interface" (the key of the setting at fSafeZoneXWide16x10)
void DestroyINISetting_fSafeZoneXWide16x10_Interface()
{
	fSafeZoneXWide16x10 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneXWide16x10));
	Setting_dtor(&fSafeZoneXWide16x10);
}
}   // namespace ns_atexit_fSafeZoneXWide16x10

// @f4 0x142c01320
namespace ns_atexit_fSafeZoneXWide {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneXWide;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneXWide:Interface" (the key of the setting at fSafeZoneXWide)
void DestroyINISetting_fSafeZoneXWide_Interface()
{
	fSafeZoneXWide = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneXWide));
	Setting_dtor(&fSafeZoneXWide);
}
}   // namespace ns_atexit_fSafeZoneXWide

// @f4 0x142c01360


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneY;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneY:Interface" (the key of the setting at fSafeZoneY)
void DestroyINISetting_fSafeZoneY_Interface()
{
	fSafeZoneY = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneY));
	Setting_dtor(&fSafeZoneY);
}

// @f4 0x142c013a0
namespace ns_atexit_fSafeZoneYWide16x10 {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneYWide16x10;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneYWide16x10:Interface" (the key of the setting at fSafeZoneYWide16x10)
void DestroyINISetting_fSafeZoneYWide16x10_Interface()
{
	fSafeZoneYWide16x10 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneYWide16x10));
	Setting_dtor(&fSafeZoneYWide16x10);
}
}   // namespace ns_atexit_fSafeZoneYWide16x10

// @f4 0x142c013e0
namespace ns_atexit_fSafeZoneYWide {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneYWide;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneYWide:Interface" (the key of the setting at fSafeZoneYWide)
void DestroyINISetting_fSafeZoneYWide_Interface()
{
	fSafeZoneYWide = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneYWide));
	Setting_dtor(&fSafeZoneYWide);
}
}   // namespace ns_atexit_fSafeZoneYWide
