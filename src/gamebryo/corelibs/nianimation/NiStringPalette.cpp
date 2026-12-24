// Functions of gamebryo/corelibs/nianimation/NiStringPalette in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c463f0
namespace ns_NiStringPalette_LoadBinary {
struct NiStream;
struct Entry;
struct NiStringPalette;

struct NiStream
{
    uint8_t unknown000[0x398];
    Entry* unknown398;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int64_t unknown028(void*, int);

    int64_t unknown008;
};

struct NiStringPalette
{
    void LoadBinary(NiStream*);

    uint8_t unknown000[0x10];
    void* unknown010;
    uint32_t m_uiAllocatedSize;
    uint8_t unknown01c[0x8];
};

void* NiMalloc_uint64(uint64_t);  // _NiMalloc (src: PDB 1.10.155)
void NiObject_LoadBinary(NiStringPalette*, NiStream*);  // NiObject::LoadBinary (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void NiStringPalette::LoadBinary(NiStream* stream)
{
    Entry* entry;
    int64_t value;
    void* object;

    NiObject_LoadBinary(this, stream);
    entry = stream->unknown398;
    value = entry->unknown028(&this->m_uiAllocatedSize, 4);
    entry->unknown008 = entry->unknown008 + value;
    if (this->m_uiAllocatedSize != 0)
    {
        object = NiMalloc_uint64((uint64_t)this->m_uiAllocatedSize);
        this->unknown010 = object;
        entry = stream->unknown398;
        value = entry->unknown028(object, this->m_uiAllocatedSize);
        entry->unknown008 = entry->unknown008 + value;
    }
    entry = stream->unknown398;
    value = entry->unknown028(this->unknown01c, 4);
    entry->unknown008 = entry->unknown008 + value;
}
}   // namespace ns_NiStringPalette_LoadBinary

// @f4 0x141c464a0
namespace ns_NiStringPalette_LinkObject {
void NiObject_LinkObject();

void NiStringPalette_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiStringPalette_LinkObject

// @f4 0x141c464b0
namespace ns_NiStringPalette_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiStringPalette_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiStringPalette_RegisterStreamables

// @f4 0x141c464c0
namespace ns_NiStringPalette_SaveBinary {
// src: PC_PDB_2019 0x141c464c0

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
class NiStringPalette : public NiObject
{
public:
    virtual void SaveBinary(NiStream& kStream);
    char* m_pcBuffer;
    unsigned int m_uiAllocatedSize, m_uiEndOfBuffer;
};
static_assert(sizeof(NiStringPalette) == 32, "packet layout");

void NiStringPalette::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    unsigned int uiStreamedSize = m_uiEndOfBuffer;
    kStream.m_pkOstr->Write(uiStreamedSize);
    if (uiStreamedSize)
        kStream.m_pkOstr->WriteArray(m_pcBuffer, uiStreamedSize);
    kStream.m_pkOstr->Write(m_uiEndOfBuffer);
}
}   // namespace ns_NiStringPalette_SaveBinary

// @f4 0x141c46570
namespace ns_NiStringPalette_IsEqual {
// src: PC_PDB_2019 0x141c46570
// NiStringPalette equality: the palette data matches when the object base state,
// the buffer capacity and the used length are the same and the buffers hold the
// same bytes.


// Base class of every game object: a vtable pointer plus the reference count.
// Declared here in the shape the shared headers give it (16 bytes).
class NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    unsigned int m_uiRefCount;   // 0x08
    unsigned int m_uiUnknown;    // 0x0c
};

// A string palette owns a character buffer of a fixed capacity and records how
// much of it is used.
class NiStringPalette : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    char* m_pcBuffer;                  // 0x10: buffer holding the palette text
    unsigned int m_uiAllocatedSize;    // 0x18: capacity of the buffer
    unsigned int m_uiEndOfBuffer;      // 0x1c: length of the text in the buffer
};

bool NiStringPalette::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiStringPalette* pkOther = (NiStringPalette*)pkObject;
    unsigned int uiSize = m_uiAllocatedSize;
    if (pkOther->m_uiAllocatedSize == uiSize
        && pkOther->m_uiEndOfBuffer == m_uiEndOfBuffer
        && (uiSize == 0 ||
            memcmp(pkOther->m_pcBuffer, m_pcBuffer, uiSize) == 0))
        return true;
    return false;
}
}   // namespace ns_NiStringPalette_IsEqual

// @f4 0x141c465e0
namespace ns_NiStringPalette_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct PalettePair {
    void* a;
    void* b;
    PalettePair() { memset(this, 0, sizeof(*this)); }
};

class NiObject_ctor_ {
public:
    NiObject_ctor_() throw();
    virtual void Unk00();
    void* unk08;
};

class NiStringPalette : public NiObject_ctor_ {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    NiStringPalette() {}
    virtual ~NiStringPalette() {}
    PalettePair pair;
};

NiStringPalette* NiStringPalette_CreateObject()
{
    ContextSave context(0x74);
    NiStringPalette* result = new NiStringPalette();
    context.Restore();
    return result;
}
}   // namespace ns_NiStringPalette_CreateObject

// @f4 0x141c466a0
namespace ns_CreateNS_NiStringPalette_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiStringPalette_CreateObject();

void CreateNS_NiStringPalette_Create(void)
{
    NiStringPalette_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiStringPalette_Create

// @f4 0x141c466b0
namespace ns_NiStringPalette_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
};
extern void* NiStringPalette_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiStringPalette_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiStringPalette_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_NiStringPalette_ctor

// @f4 0x141c466e0
namespace ns_NiStringPalette_dtor {
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiStringPalette_vftable[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t NiStringPalette_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiStringPalette_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    NiFree_NiMemoryDefines(value2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
}
}   // namespace ns_NiStringPalette_dtor

// @f4 0x141c46720
namespace ns_NiStringPalette_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char NiStringPalette_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*, int);

void* NiStringPalette_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiStringPalette_vftable;
    NiFree_NiMemoryDefines(apArg1->m10, apArg2);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_NiStringPalette_scalar_deleting_dtor

// @f4 0x141c467a0
namespace ns_NiStringPalette_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiStringPalette_ms_RTTI;

class NiStringPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiStringPalette::GetRTTI() const
{
    return &NiStringPalette_ms_RTTI;
}
}   // namespace ns_NiStringPalette_GetRTTI

// @f4 0x142af1cf0
namespace ns_init_NiStringPalette_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiStringPalette_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringPalette type by name.  src: STRING "NiStringPalette"
void init_NiStringPalette_ms_RTTI()
{
    NiRTTI_ctor(&NiStringPalette_ms_RTTI, "NiStringPalette", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiStringPalette_ms_RTTI
