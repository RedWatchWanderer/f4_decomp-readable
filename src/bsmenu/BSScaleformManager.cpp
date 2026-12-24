// Functions of bsmenu/BSScaleformManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x142110970
namespace ns_BSScaleformManager_dtor {
extern "C" const unsigned char BSTEventSink_SFRendererInitializedEvent_vftable[];
extern "C" const unsigned char BSScaleformManager_vftable[];
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_52;
extern "C" unsigned char BSGraphics_gRenderer[];
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_356;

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
struct BSScaleformManager {
    void* vftable;             // 0x00
    char pad08[0x8];           // 0x08
    void* pLoader;             // 0x10
    void* pRenderer;           // 0x18
    void* spTextManager;       // 0x20
    void* spImageLoader;       // 0x28
    char* pValidNameChars;     // 0x30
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

    void* pAllocator = (void*)BSTSingletonSDMBase_pinstanceS_356;
    if (pAllocator != nullptr) {
        void** vtable = *(void***)pAllocator;
        ((void (*)(void*, int))vtable[0])(pAllocator, 0);
        BSTSingletonSDMBase_pinstanceS_356 = 0;
    }

    char* pString = self->pValidNameChars;
    if (pString != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pString, false);
        self->pValidNameChars = nullptr;
    }

    void* pImageLoader2 = self->spImageLoader;
    if (pImageLoader2 != nullptr)
        Scaleform_RefCountImpl_Release(pImageLoader2);
    void* pTextManager2 = self->spTextManager;
    if (pTextManager2 != nullptr)
        Scaleform_RefCountNTSImpl_Release(pTextManager2);
    self->vftable = (void*)BSTEventSink_SFRendererInitializedEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_52 = 0;
}
}   // namespace ns_BSScaleformManager_dtor

// @f4 0x142110df0
namespace ns_BSScaleformManager_GetTextManager {
// src: reasoned (a counted object: count at 0x08, not atomic)
struct Counted
{
    uint64_t unk00;
    int32_t  refCount; // 0x08
};

void Scaleform_RefCountNTSImpl_Release(Counted* object); // releases a reference

// src: reasoned
struct Owner
{
    void BSScaleformManager_GetTextManager(Counted** out) const;

    uint8_t            unk00[0x20];
    Counted* object; // 0x20
};

// Hands out a counted reference to the object, releasing what out held.
void Owner::BSScaleformManager_GetTextManager(Counted** out) const
{
    if (object)
        ++object->refCount;
    if (*out)
        Scaleform_RefCountNTSImpl_Release(*out);
    *out = object;
}
}   // namespace ns_BSScaleformManager_GetTextManager

// @f4 0x142110f30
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
    bool bInvalid = false;
    bool bAnsi = false;
    const char* ptext = apName;
    if (ptext)
    {
        int ch = *ptext;
        unsigned long c = DecodeNextChar(&ptext);
        bool done = false;
        if (c == 0 && ch != 0)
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
                        bInvalid = true;
                    ch = ptext ? *ptext : 0;
                    c = DecodeNextChar(&ptext);
                    if ((c == 0 && ch != 0) || bInvalid)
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

// @f4 0x1421110a0
namespace ns_BSScaleformManager_GetMovieFilename {
uint64_t BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(uint64_t, uint64_t, uint64_t);
uint64_t BSScaleformFileOpener_ExistsIn(uint64_t);

extern unsigned char string_2442[];
extern unsigned char string_2[];
extern unsigned char string_2443[];
extern unsigned char string_2444[];
extern unsigned char string_2445[];

uint64_t BSScaleformManager_GetMovieFilename(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(arg3, reinterpret_cast<uintptr_t>(string_2442), arg2);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
    const uint64_t callResult631 = BSScaleformFileOpener_ExistsIn((value391 != 0) ? value391 : reinterpret_cast<uintptr_t>(string_2));
    if (static_cast<uint8_t>(callResult631) != 0) {
        return callResult631;
    } else {
        BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(arg3, reinterpret_cast<uintptr_t>(string_2443), arg2);
        const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
        const uint64_t callResult1111 = BSScaleformFileOpener_ExistsIn((value941 != 0) ? value941 : reinterpret_cast<uintptr_t>(string_2));
        if (static_cast<uint8_t>(callResult1111) != 0) {
            return callResult1111;
        } else {
            BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(arg3, reinterpret_cast<uintptr_t>(string_2444), arg2);
            const uint64_t value1381 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
            const uint64_t callResult1551 = BSScaleformFileOpener_ExistsIn((value1381 != 0) ? value1381 : reinterpret_cast<uintptr_t>(string_2));
            if (static_cast<uint8_t>(callResult1551) != 0) {
                return callResult1551;
            } else {
                BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(arg3, reinterpret_cast<uintptr_t>(string_2445), arg2);
                const uint64_t value1821 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
                const uint64_t callResult1991 = BSScaleformFileOpener_ExistsIn((value1821 != 0) ? value1821 : reinterpret_cast<uintptr_t>(string_2));
                return callResult1991;
            }
        }
    }
}
}   // namespace ns_BSScaleformManager_GetMovieFilename

// @f4 0x142111190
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

struct MovieLoader {
    char pad[0x10];
    Scaleform::GFx::Loader* loader;     // 0x10

    bool BSScaleformManager_LoadMovieDef(Scaleform::GFx::MovieDef** out, const char* path);
};

bool MovieLoader::BSScaleformManager_LoadMovieDef(Scaleform::GFx::MovieDef** out, const char* path)
{
    if (path && *path) {
        Scaleform::GFx::MovieDef* movie = loader->CreateMovie(path, 0x82, 0);
        if (movie) {
            Scaleform_GFx_Resource_AddRef(movie);
            if (*out)
                Scaleform_GFx_Resource_Release(*out);
            *out = movie;
            Scaleform_GFx_Resource_Release(movie);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_BSScaleformManager_LoadMovieDef

// @f4 0x142111a90
namespace ns_BSScaleformManager_IsNameValidANSI {
extern const char string_2[];

struct NamedObject {
    bool BSScaleformManager_IsNameValidANSI(const char* characters);


    uint8_t unk00[0x30];
    char* data;
    uint16_t length;
    uint16_t capacity;
};

// Whether every one of the characters occurs in the name.
bool NamedObject::BSScaleformManager_IsNameValidANSI(const char* characters) {
    size_t count = strlen(characters);
    bool found = count != 0;
    const char* text = data ? data : string_2;
    if (found) {
        do {
            char c = *characters;
            if (!c) {
                break;
            }
            found = false;
            uint32_t i = 0;
            do {
                if (i >= (length == 0xffff ? static_cast<uint32_t>(strlen(data)) : length)) {
                    break;
                }
                if (c == text[i]) {
                    found = true;
                }
                ++i;
            } while (!found);
            ++characters;
        } while (found);
    }
    return found;
}
}   // namespace ns_BSScaleformManager_IsNameValidANSI

// @f4 0x142111b60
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

extern const char string_2[];  // ""

class BSScaleformManager
{
public:
	bool IsNameValidUTF8(const char* astrName);
	uint8_t unk00[0x30];
	const char* pValidNameChars;  // 30
};

// src: PC_PDB_2019 0x142111b60
bool BSScaleformManager::IsNameValidUTF8(const char* astrName)
{
	bool bValid = strlen(astrName) != 0;
	const char* pchar = astrName;
	unsigned long c = Scaleform::UTF8Util::DecodeNextChar(&pchar);
	while (bValid) {
		if (!c)
			break;
		bValid = false;
		const char* pvalidChar = pValidNameChars ? pValidNameChars : "";
		unsigned long v = Scaleform::UTF8Util::DecodeNextChar(&pvalidChar);
		while (!bValid && v) {
			if (c == v)
				bValid = true;
			v = Scaleform::UTF8Util::DecodeNextChar(&pvalidChar);
		}
		c = Scaleform::UTF8Util::DecodeNextChar(&pchar);
	}
	return bValid;
}
}   // namespace ns_BSScaleformManager_IsNameValidUTF8

// @f4 0x142111d30
namespace ns_BSStreamParser_char_ctor {
// src: reasoned
struct StreamInfo {
    unsigned long long a;
    unsigned long long size;
    unsigned long long c, d, e, f;
};

// src: reasoned
class IStream {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void GetInfo(StreamInfo* info);  // slot 4, 0x20
};

// src: reasoned
class BSStreamParserData {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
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
        StreamInfo info = {0, 0, 0, 0, 0, 0};
        s->GetInfo(&info);
        StreamSizeInBytes = info.size;
    }
}

template BSStreamParser<char>::BSStreamParser(BSStreamParserData*);
}   // namespace ns_BSStreamParser_char_ctor

// @f4 0x142111db0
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

	NiBinaryStream* stream = pData->GetStream();
	if (stream)
	{
		NiBinaryStream::BufferInfo info;
		info.pvBuffer = 0;
		info.uiTotalSize = 0;
		info.uiBufferAllocSize = 0;
		info.uiBufferReadSize = 0;
		info.uiBufferPos = 0;
		info.uiStreamPos = 0;
		stream->GetBufferInfo(info);
		StreamSizeInBytes = info.uiTotalSize;
	}
	return this;
}
}   // namespace ns_BSStreamParser_wchar_t_ctor

// @f4 0x142112080
namespace ns_BSResourceStreamParser_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	void** pVtable30;
};

extern void* BSResourceStreamParser_vftable[];
extern void* BSResourceStreamParser_vftable_2[];
void BSResourceNiBinaryStream_ctor_char_bool_BSResource_Location_bool(Object*, unsigned __int64, unsigned int, unsigned int, unsigned char);

Object* BSResourceStreamParser_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	BSResourceNiBinaryStream_ctor_char_bool_BSResource_Location_bool(apThis, auiArg1, 0, 0, 0);
	apThis->pVtable = BSResourceStreamParser_vftable;
	apThis->pVtable30 = BSResourceStreamParser_vftable_2;
	return apThis;
}
}   // namespace ns_BSResourceStreamParser_ctor

// @f4 0x1421120c0
namespace ns_BSScaleformAllocatorPaged_ctor {
extern const void* const Scaleform_SysAllocPaged_vftable;
extern const void* const BSScaleformAllocatorPaged_vftable;
extern const void* const BSScaleformSysMemMapper_vftable;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_356;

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
    void* mapper;

    BSScaleformAllocatorPaged();
};

// src: PC_PDB_2019 0x1421120c0
BSScaleformAllocatorPaged::BSScaleformAllocatorPaged()
{
    ScaleformSysAllocPaged* base = (ScaleformSysAllocPaged*)this;
    base->vtable = &Scaleform_SysAllocPaged_vftable;

    ScaleformSysAllocPaged* afterBase = (ScaleformSysAllocPaged*)((uint8_t*)this + 8);
    if (afterBase) {
        BSTSingletonSDMBase_pinstanceS_356 = (uint8_t*)afterBase - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_356 = nullptr;
    }

    vtable = &BSScaleformAllocatorPaged_vftable;
    sysMemMapperVtable = &BSScaleformSysMemMapper_vftable;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* block = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x358u, 0u, false);
    if (block) {
        mapper = Scaleform_SysAllocMapper_ctor(block, (uint8_t*)this + 0x10, 0x8000000u, 0x10000u, true);
    } else {
        mapper = nullptr;
    }
}
}   // namespace ns_BSScaleformAllocatorPaged_ctor

// @f4 0x142112360
namespace ns_BSStreamParser_char_dtor {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSStreamParser_char_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x108));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
    }
    *reinterpret_cast<char**>((arg0 + 0x108)) = 0;
}
}   // namespace ns_BSStreamParser_char_dtor

// @f4 0x142112390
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

// @f4 0x142112470
namespace ns_BSTScatterTableEntry_dtor_BSScaleformManager {
struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned __int64 u10;
};
void BSFixedStringWCS_dtor(void* apThis);

void BSTScatterTableEntry_dtor_BSScaleformManager(Object* apThis)
{
	apThis->u10 = 0;
	BSFixedStringWCS_dtor(&apThis->k8);
	BSFixedStringWCS_dtor(apThis);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScaleformManager

// @f4 0x142112570
namespace ns_BSScaleformAllocatorPaged_dtor {
extern "C" void* BSScaleformAllocatorPaged_vftable;
extern "C" void* Scaleform_SysMemMapper_vftable;
extern "C" void* Scaleform_SysAllocBase_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_356;

struct Cls {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
    void* ptr18;
};

extern "C" void BSScaleformAllocatorPaged_dtor(Cls* self)
{
    self->vtable = &BSScaleformAllocatorPaged_vftable;
    void* p = self->ptr18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vt[0])(p, 1);
        self->ptr18 = nullptr;
    }
    self->vtable10 = &Scaleform_SysMemMapper_vftable;
    BSTSingletonSDMBase_pinstanceS_356 = nullptr;
    self->vtable = &Scaleform_SysAllocBase_vftable;
}
}   // namespace ns_BSScaleformAllocatorPaged_dtor

// @f4 0x142112690
namespace ns_Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager

// @f4 0x1421126d0
namespace ns_Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager_2(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_BSScaleformImageLoader_operator_assign_BSScaleformManager_2

// @f4 0x142112710
namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager(Object* other)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager

// @f4 0x142112750
namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_Scaleform_Ptr_Scaleform_GFx_DrawTextManager {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

extern "C" RefCounted* Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_Scaleform_Ptr_Scaleform_GFx_DrawTextManager(RefCounted** self, RefCounted** other)
{
    RefCounted* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = *self;
    if (current != nullptr) {
        Scaleform_RefCountNTSImpl_Release(current);
    }
    *self = *other;
    return reinterpret_cast<RefCounted*>(self);
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_Scaleform_Ptr_Scaleform_GFx_DrawTextManager

// @f4 0x142112790
namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager_2 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager_2(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawTextManager_operator_assign_BSScaleformManager_2

// @f4 0x1421127e0
namespace ns_Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_BSScaleformManager {
struct Object;
void Scaleform_GFx_Movie_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_BSScaleformManager(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_BSScaleformManager(Object* other)
{
    if (object)
        Scaleform_GFx_Movie_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_BSScaleformManager

// @f4 0x142112820
namespace ns_Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_Scaleform_Ptr_Scaleform_GFx_Movie {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_GFx_Movie_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_Scaleform_Ptr_Scaleform_GFx_Movie(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_GFx_Movie_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_Scaleform_Ptr_Scaleform_GFx_Movie

// @f4 0x142112860
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager {
struct Object;
void Scaleform_GFx_Resource_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager(Object* other)
{
    if (object)
        Scaleform_GFx_Resource_Release(object);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_BSScaleformManager

// @f4 0x1421128a0
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_Scaleform_Ptr_Scaleform_GFx_MovieDef {
void Scaleform_GFx_Resource_AddRef(void* object);
void Scaleform_GFx_Resource_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_Scaleform_Ptr_Scaleform_GFx_MovieDef(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_GFx_Resource_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_GFx_Resource_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDef_operator_assign_Scaleform_Ptr_Scaleform_GFx_MovieDef

// @f4 0x142112980
namespace ns_BSTEventSink_SFRendererInitializedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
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
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScaleformManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned __int64 u10;
};
void BSFixedStringWCS_dtor(void* apThis);

Object* BSTScatterTableEntry_scalar_deleting_dtor_BSScaleformManager(Object* apThis, unsigned int auiFlags)
{
	apThis->u10 = 0;
	BSFixedStringWCS_dtor(&apThis->k8);
	BSFixedStringWCS_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScaleformManager

// @f4 0x142112a40
namespace ns_Scaleform_RefCountBase_Scaleform_Log_2_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_Log_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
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
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char Scaleform_SysAllocBase_vftable[];
extern unsigned char Scaleform_SysMemMapper_vftable[];
extern unsigned char BSScaleformAllocatorPaged_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_356;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScaleformAllocatorPaged_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSScaleformAllocatorPaged_vftable;
    if (apArg1->m18 != 0)
    {
        apArg1->m18->vf0(1);
        apArg1->m18 = 0;
    }
    apArg1->m10 = Scaleform_SysMemMapper_vftable;
    BSTSingletonSDMBase_pinstanceS_356 = 0;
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
namespace ns_BSScaleformRenderer_scalar_deleting_dtor {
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
}   // namespace ns_BSScaleformRenderer_scalar_deleting_dtor

// @f4 0x142112c40
namespace ns_BSScaleformSysMemMapper_scalar_deleting_dtor {
// The event sink's virtual table.
extern const void* const Scaleform_SysMemMapper_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* BSScaleformSysMemMapper_scalar_deleting_dtor(TriggerEnterEventSink* sink, uint32_t flags)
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
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void BSScaleformTranslator_dtor(void*, int);

void* BSScaleformTranslator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScaleformTranslator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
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
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_Log_dtor(void*, int);

void* Scaleform_Log_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Log_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Log_scalar_deleting_dtor

// @f4 0x142112d70
namespace ns_LoggingDisabler_scalar_deleting_dtor {
extern "C" void Scaleform_Log_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *LoggingDisabler_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::LoggingDisabler_scalar_deleting_dtor(unsigned int flag)
{
    Scaleform_Log_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_LoggingDisabler_scalar_deleting_dtor

// @f4 0x142112db0
namespace ns_Scaleform_SysMemMapper_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char Scaleform_SysMemMapper_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Scaleform_SysMemMapper_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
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
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* Scaleform_GFx_Translator_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Translator_scalar_deleting_dtor

// @f4 0x142112e50
namespace ns_Scaleform_GFx_ZlibSupport_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* Scaleform_GFx_ZlibSupport_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ZlibSupport_scalar_deleting_dtor

// @f4 0x142112ea0
namespace ns_Scaleform_GFx_ZlibSupportBase_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* Scaleform_GFx_ZlibSupportBase_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ZlibSupportBase_scalar_deleting_dtor

// @f4 0x142112ef0
namespace ns_BSScaleformAllocatorPaged_Alloc {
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
};


void BSScaleformAllocatorPaged_Alloc(Object* apArg1)
{
    apArg1->m18->vf4();
}
}   // namespace ns_BSScaleformAllocatorPaged_Alloc

// @f4 0x142112f00
namespace ns_BSStreamParser_char_BeginParse {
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
};


void BSStreamParser_char_BeginParse(Object* apArg1)
{
    apArg1->m100 = apArg1;
    apArg1->m108->vf1();
}
}   // namespace ns_BSStreamParser_char_BeginParse

// @f4 0x142112f20
namespace ns_BSStreamParser_char_BufferStream {
struct Source {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18();
};

struct Sink {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18();
    virtual void unk20();
    virtual void* unk28(void* owner, uint64_t count);
    uint64_t offset;
};

struct Owner {
    uint8_t unk00[0x100];
    Owner* self;
    Source* source;
    uint64_t limit;
};

bool BSStreamParser_char_BufferStream(Owner* owner)
{
    Source* source = owner->source;
    void* result = 0;

    void* data = source->unk18();
    Sink* sink = (Sink*)data;
    if (sink != 0)
    {
        uint64_t base = (uint64_t)sink->unk18();
        uint64_t remaining = owner->limit - base;
        if (remaining > 0xff)
            remaining = 0xff;

        result = sink->unk28(owner, remaining);
        sink->offset += (uint64_t)result;
        ((uint8_t*)result)[(uint64_t)owner] = 0;
        owner->self = owner;
    }

    return result != 0;
}
}   // namespace ns_BSStreamParser_char_BufferStream

// @f4 0x142c012a0
namespace ns_atexit_fSafeZoneX {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneX_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneX:Interface" (the key of the setting at fSafeZoneX_2)
void DestroyINISetting_fSafeZoneX_Interface()
{
	fSafeZoneX_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneX_2));
	Setting_dtor(&fSafeZoneX_2);
}
}   // namespace ns_atexit_fSafeZoneX

// @f4 0x142c012e0
namespace ns_atexit_fSafeZoneXWide16x10 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneXWide16x10_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneXWide16x10:Interface" (the key of the setting at fSafeZoneXWide16x10_2)
void DestroyINISetting_fSafeZoneXWide16x10_Interface()
{
	fSafeZoneXWide16x10_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneXWide16x10_2));
	Setting_dtor(&fSafeZoneXWide16x10_2);
}
}   // namespace ns_atexit_fSafeZoneXWide16x10

// @f4 0x142c01320
namespace ns_atexit_fSafeZoneXWide {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneXWide_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneXWide:Interface" (the key of the setting at fSafeZoneXWide_2)
void DestroyINISetting_fSafeZoneXWide_Interface()
{
	fSafeZoneXWide_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneXWide_2));
	Setting_dtor(&fSafeZoneXWide_2);
}
}   // namespace ns_atexit_fSafeZoneXWide

// @f4 0x142c01360
namespace ns_atexit_fSafeZoneY {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneY_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneY:Interface" (the key of the setting at fSafeZoneY_2)
void DestroyINISetting_fSafeZoneY_Interface()
{
	fSafeZoneY_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneY_2));
	Setting_dtor(&fSafeZoneY_2);
}
}   // namespace ns_atexit_fSafeZoneY

// @f4 0x142c013a0
namespace ns_atexit_fSafeZoneYWide16x10 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneYWide16x10_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneYWide16x10:Interface" (the key of the setting at fSafeZoneYWide16x10_2)
void DestroyINISetting_fSafeZoneYWide16x10_Interface()
{
	fSafeZoneYWide16x10_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneYWide16x10_2));
	Setting_dtor(&fSafeZoneYWide16x10_2);
}
}   // namespace ns_atexit_fSafeZoneYWide16x10

// @f4 0x142c013e0
namespace ns_atexit_fSafeZoneYWide {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSafeZoneYWide_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneYWide:Interface" (the key of the setting at fSafeZoneYWide_2)
void DestroyINISetting_fSafeZoneYWide_Interface()
{
	fSafeZoneYWide_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSafeZoneYWide_2));
	Setting_dtor(&fSafeZoneYWide_2);
}
}   // namespace ns_atexit_fSafeZoneYWide
