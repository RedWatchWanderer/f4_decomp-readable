// Functions of gamebryo/corelibs/nimain/NiAlphaProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/NiBinaryStream.h"
#include "shared/NiTFlags.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiStream.h"
#include "types/NiProperty.h"

// @f4 0x141baaf90  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:29
namespace ns_NiAlphaProperty_CreateClone {
struct MemoryManager;
struct CloneContext;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;


void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint32_t size, uint32_t alignment, bool aligned);

class SceneProperty;
void NiObjectNET_ctor(SceneProperty* property) throw();

class __declspec(novtable) SceneProperty
{
public:
    SceneProperty() throw() { NiObjectNET_ctor(this); }
    virtual ~SceneProperty() throw() {}
    uint32_t m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* pExtra;
};

struct NiAlphaProperty : SceneProperty
{
    struct BlendFlags
    {
        uint16_t Flags;
        BlendFlags() : Flags(0xec) {}
    } m_uFlags;
    uint8_t m_ucAlphaTestRef;

    NiAlphaProperty() throw()
    {
        m_ucAlphaTestRef = 0;
    }

    NiAlphaProperty* CreateClone(CloneContext* context) const;
};

void NiProperty_CopyMembers(const SceneProperty* property, SceneProperty* copy, CloneContext* context);

inline void* AllocateProperty(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

NiAlphaProperty* NiAlphaProperty::CreateClone(CloneContext* kCloning) const
{
    NiAlphaProperty* copy = new (AllocateProperty(sizeof(NiAlphaProperty))) NiAlphaProperty;
    NiProperty_CopyMembers(this, copy, kCloning);
    copy->m_uFlags.Flags = m_uFlags.Flags;
    copy->m_ucAlphaTestRef = m_ucAlphaTestRef;
    return copy;
}
}   // namespace ns_NiAlphaProperty_CreateClone

// @f4 0x141bab040  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:40
namespace ns_NiAlphaProperty_CopyMembers {
struct NiAlphaProperty;
struct Arg1;

struct NiAlphaProperty
{
	char pad00[0x28];
	unsigned short m_uFlags;
	unsigned char m_ucAlphaTestRef;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x28];
	unsigned short m_uFlags;
	unsigned char m_ucAlphaTestRef;
};

void NiProperty_CopyMembers();

void NiAlphaProperty::CopyMembers(Arg1* pkDest)
{
	NiProperty_CopyMembers();
	pkDest->m_uFlags = (unsigned short)m_uFlags;
	unsigned char u2a2 = m_ucAlphaTestRef;
	pkDest->m_ucAlphaTestRef = (unsigned char)u2a2;
}
}   // namespace ns_NiAlphaProperty_CopyMembers

// @f4 0x141bab080  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:53
namespace ns_NiAlphaProperty_LoadBinary {
// src: RTTI (.?AVNiAlphaProperty@@); fields from this function, flag layout from the modding community (Gamebryo)
class NiAlphaProperty {
public:
    virtual ~NiAlphaProperty();

    bool GetAlphaBlending() const { return (m_uFlags & 0x0001) != 0; }
    uint16_t GetSrcBlendMode() const { return (m_uFlags & 0x001e) >> 1; }
    uint16_t GetDestBlendMode() const { return (m_uFlags & 0x01e0) >> 5; }
    bool GetAlphaTesting() const { return (m_uFlags & 0x0200) != 0; }
    uint16_t GetTestMode() const { return (m_uFlags & 0x1c00) >> 10; }
    bool GetNoSorter() const { return (m_uFlags & 0x2000) != 0; }

    void* unk08;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    uint16_t m_uFlags;       // 28
    uint8_t m_ucAlphaTestRef;      // 2A
};

// src: modding community (NiBinaryStream: DoRead is slot 5 and returns the bytes read; the count read so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t DoRead(void* buffer, size_t bytes);  // slot 5

    uint64_t m_uiAbsoluteCurrentPos;  // 08
    size_t Read(void* apBuffer, size_t auiBytes)
    {
        const size_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// src: modding community (NiStream: its input stream at +0x398)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;  // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void LoadBinaryValue(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->Read(&value, sizeof(T));
}

void NiProperty_LoadBinary(NiAlphaProperty* property, NiStream& stream);  // NiProperty::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiAlphaProperty) and RTTI. Loads the base
// property, then the flags and the alpha test reference.
void LoadBinary(NiAlphaProperty* property, NiStream& kStream)
{
    NiProperty_LoadBinary(property, kStream);
    LoadBinaryValue(kStream, property->m_uFlags);
    LoadBinaryValue(kStream, property->m_ucAlphaTestRef);
}
}   // namespace ns_NiAlphaProperty_LoadBinary

// @f4 0x141bab0f0  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:60
void NiProperty_LinkObject();

void NiAlphaProperty_LinkObject(void)
{
    NiProperty_LinkObject();
    return;
}

// @f4 0x141bab100  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:65
void NiProperty_RegisterStreamables();

void NiAlphaProperty_RegisterStreamables(void)
{
    NiProperty_RegisterStreamables();
    return;
}

// @f4 0x141bab110  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:70
class SaveStream
{
public:
    virtual void Open();
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void GetPosition();
    virtual void Read();
    virtual size_t Write(const void* source, size_t size);

    size_t m_uiAbsoluteCurrentPos;

    void WriteField(const void* source, size_t size)
    {
        m_uiAbsoluteCurrentPos += Write(source, size);
    }
};

struct SaveContext
{
    uint8_t serializationState[0x3a0];
    SaveStream* m_pkOstr;
};

struct Record
{
    uint8_t baseRecord[0x28];
    uint16_t m_uFlags;
    uint8_t m_ucAlphaTestRef;
};

void NiProperty_SaveBinary(Record* record, SaveContext* context);

void NiAlphaProperty_SaveBinary(Record* record, SaveContext* context)
{
    NiProperty_SaveBinary(record, context);
    context->m_pkOstr->WriteField(&record->m_uFlags, sizeof(record->m_uFlags));
    context->m_pkOstr->WriteField(&record->m_ucAlphaTestRef, sizeof(record->m_ucAlphaTestRef));
}

// @f4 0x141bab180  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:79
namespace ns_NiAlphaProperty_IsEqual {
// src: RTTI (.?AVNiAlphaProperty@@); fields from this function, flag layout from the modding community (Gamebryo)
class NiTimeController;
class NiExtraDataContainer;
class NiAlphaProperty {
public:
    virtual ~NiAlphaProperty();

    bool GetAlphaBlending() const { return (m_uFlags & 0x0001) != 0; }
    uint16_t GetSrcBlendMode() const { return (m_uFlags & 0x001e) >> 1; }
    uint16_t GetDestBlendMode() const { return (m_uFlags & 0x01e0) >> 5; }
    bool GetAlphaTesting() const { return (m_uFlags & 0x0200) != 0; }
    uint16_t GetTestMode() const { return (m_uFlags & 0x1c00) >> 10; }
    bool GetNoSorter() const { return (m_uFlags & 0x2000) != 0; }

    void* unk08;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    uint16_t m_uFlags;       // 28
    uint8_t m_ucAlphaTestRef;      // 2A
};

bool NiProperty_IsEqual(NiAlphaProperty* property, NiAlphaProperty* other);  // NiProperty::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiAlphaProperty) and RTTI. Equal when the property
// base is equal and every alpha setting matches.
bool IsEqual(NiAlphaProperty* property, NiAlphaProperty* pkObject)
{
    if (!NiProperty_IsEqual(property, pkObject)) {
        return false;
    }
    if (property->GetAlphaBlending() != pkObject->GetAlphaBlending() ||
        property->GetSrcBlendMode() != pkObject->GetSrcBlendMode() ||
        property->GetDestBlendMode() != pkObject->GetDestBlendMode() ||
        property->GetAlphaTesting() != pkObject->GetAlphaTesting() ||
        property->GetTestMode() != pkObject->GetTestMode() ||
        property->m_ucAlphaTestRef != pkObject->m_ucAlphaTestRef ||
        property->GetNoSorter() != pkObject->GetNoSorter()) {
        return false;
    }
    return true;
}
}   // namespace ns_NiAlphaProperty_IsEqual

// @f4 0x141bab230  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:50
namespace ns_NiAlphaProperty_CreateObject {
// The per-thread flag that is briefly changed; it lives at offset 0x9c0 of the
// module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// Memory-manager state and the block it hands out.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool flags);
extern "C" void NiObjectNET_ctor(void* object);

// The vtable of the object that is created.  src: RTTI (NiAlphaProperty)
extern "C" char NiAlphaProperty_vftable[];

// A NiObjectNET-derived render property.  src: RTTI (NiAlphaProperty)
struct NiAlphaProperty
{
    void* m_pVtable;        // +0x00
    uint8_t m_unknown08[0x20];
    uint16_t m_usField28;   // +0x28
    uint8_t m_ucField2a;    // +0x2a
};

// Saves the thread flag for the duration of the call.  src: reasoned name
struct ThreadFlagGuard
{
    int32_t m_saved;
};

// Creates an alpha-blending property with the thread marked busy.  src: reasoned name
NiAlphaProperty* NiAlphaProperty_CreateObject()
{
    ThreadFlagGuard guard;
    guard.m_saved = etMemContextS;
    etMemContextS = 0x3b;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    NiAlphaProperty* property = (NiAlphaProperty*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, 0);
    if (property)
    {
        NiObjectNET_ctor(property);
        property->m_pVtable = NiAlphaProperty_vftable;
        uint8_t* fields = (uint8_t*)property + 0x28;
        *(uint16_t*)fields = 0xec;
        fields[2] = 0;

        etMemContextS = guard.m_saved;
        return property;
    }

    etMemContextS = guard.m_saved;
    return NULL;
}
}   // namespace ns_NiAlphaProperty_CreateObject

// @f4 0x141bab2f0  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:210
// src: PC_PDB_2019 0x141bab2f0 (declaration types; members are read and written at byte offsets)

struct NiAlphaProperty
{
    char pad0[0x8];
    unsigned int m_uiRefCount; // +0x8
};

extern uint64_t NiAlphaProperty_ms_spDefault;
extern uint8_t NiAlphaProperty_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void NiObjectNET_ctor(uint8_t*);

void NiAlphaProperty_SDMInit()
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* allocate;
    uint64_t t1;
    int32_t interlockedDecrement;
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)(0 + 0x30), 0, false);
    if (((uint64_t)allocate != (uint64_t)0)) {
        NiObjectNET_ctor(allocate);
        *(uint64_t*)(allocate) = (uint64_t)NiAlphaProperty_vftable;
        *(uint16_t*)(allocate + 0x28) = (uint16_t)0xec;
        ((uint8_t*)(allocate + 0x2a))[0] = (uint8_t)0x0;
        v0 = allocate;
        v1 = (uint8_t*)0xec;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t1 = NiAlphaProperty_ms_spDefault;
    if ((t1 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v2 = v0;
        } else {
            v2 = 0;
        }
        NiAlphaProperty_ms_spDefault = (uint64_t)v2;
        if ((t1 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement(&((NiAlphaProperty*)t1)->m_uiRefCount);
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}

// @f4 0x141bab3a0  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:216
namespace ns_NiAlphaProperty_SDMShutdown {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

extern NiRefObject* NiAlphaProperty_ms_spDefault;

void NiAlphaProperty_SDMShutdown()
{
	NiRefObject* pObject = NiAlphaProperty_ms_spDefault;
	if (pObject)
	{
		NiAlphaProperty_ms_spDefault = 0;
		if (_InterlockedDecrement(&pObject->m_uiRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace ns_NiAlphaProperty_SDMShutdown

// @f4 0x141bab3d0  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:50
void NiAlphaProperty_CreateObject();

void CreateNS_NiAlphaProperty_Create(void)
{
    NiAlphaProperty_CreateObject();
    return;
}

// @f4 0x141bab3e0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiProperty {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 DoRead(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
    __int64 Read(void* apBuffer, unsigned __int64 auiBytes)
    {
        const __int64 uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiProperty(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->Read(apValue, static_cast<unsigned __int64>(auiNumEls) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiProperty

// @f4 0x141bab400  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92

// src: RTTI (class key)


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, NiProperty>>(NiBinaryStream& os, NiTFlags<uint16_t, NiProperty>* pValue, uint32_t uiNumEls)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiProperty>);
    os.Write(pValue, uiNumEls * elementSize);
}

// @f4 0x141bab420  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_unsigned_char_NiStream {
// A byte stream.  src: PDB 1.10.155 (name)
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Read(void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// The reader's stream sits at +0x398.  src: PDB 1.10.155 (name)
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;

    void NiStreamLoadBinary_unsigned_char_NiStream(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void NiStream::NiStreamLoadBinary_unsigned_char_NiStream(void* value)
{
    NiBinaryStream* s = m_pkIstr;
    s->Read(value, 1);
}
}   // namespace ns_NiStreamLoadBinary_unsigned_char_NiStream

// @f4 0x141bab450  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiProperty {
// A byte stream.  src: PDB 1.10.155 (name)
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t DoRead(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Read(void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// The reader's stream sits at +0x398.  src: PDB 1.10.155 (name)
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;

    void NiStreamLoadBinary_NiTFlags_unsigned_short_NiProperty(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void NiStream::NiStreamLoadBinary_NiTFlags_unsigned_short_NiProperty(void* value)
{
    NiBinaryStream* s = m_pkIstr;
    s->Read(value, 2);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiProperty

// @f4 0x141bab480  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_unsigned_char_NiStream {
// A byte stream.  src: PDB 1.10.155 (name)
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Write(void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoWrite(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// The reader's stream sits at +0x3a0.  src: PDB 1.10.155 (name)
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;

    void NiStreamSaveBinary_unsigned_char_NiStream(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void NiStream::NiStreamSaveBinary_unsigned_char_NiStream(void* value)
{
    NiBinaryStream* s = m_pkOstr;
    s->Write(value, 1);
}
}   // namespace ns_NiStreamSaveBinary_unsigned_char_NiStream

// @f4 0x141bab4b0  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiProperty {
// A byte stream.  src: PDB 1.10.155 (name)
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Write(void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoWrite(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// The reader's stream sits at +0x3a0.  src: PDB 1.10.155 (name)
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;

    void NiStreamSaveBinary_NiTFlags_unsigned_short_NiProperty(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void NiStream::NiStreamSaveBinary_NiTFlags_unsigned_short_NiProperty(void* value)
{
    NiBinaryStream* s = m_pkOstr;
    s->Write(value, 2);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiProperty

// @f4 0x142aeefc0  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:20
// Run-time type information of a Gamebryo class: its name and the information of its base class.
struct NiRTTI;

NiRTTI* NiRTTI_ctor(NiRTTI* rtti, const char* name, const NiRTTI* baseRTTI);

// NiAlphaProperty's type information (the object NiAlphaProperty::GetRTTI returns), and its base class's.
extern NiRTTI NiAlphaProperty_ms_RTTI;
extern NiRTTI NiProperty_ms_RTTI;

// Static initializer of the NiAlphaProperty type information.
void init_NiAlphaProperty_ms_RTTI()
{
    NiRTTI_ctor(&NiAlphaProperty_ms_RTTI, "NiAlphaProperty", &NiProperty_ms_RTTI);
}

// @f4 0x142aeefe0  gamebryo/corelibs/nimain/NiAlphaProperty.cpp:22
void atexit_NiAlphaProperty_ms_spDefault();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NiAlphaProperty_ms_spDefault()
{
    atexit_atonexit(atexit_NiAlphaProperty_ms_spDefault);
}

// @f4 0x142bfe060
namespace ns_atexit_NiAlphaProperty_ms_spDefault {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* NiAlphaProperty_ms_spDefault;

void atexit_NiAlphaProperty_ms_spDefault()
{
    NiRefObject* object = NiAlphaProperty_ms_spDefault;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiAlphaProperty_ms_spDefault
