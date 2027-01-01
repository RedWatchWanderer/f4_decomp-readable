// Functions of gamebryo/corelibs/nimain/NiFogProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstddef>
#include <cstdint>
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "shared/NiBinaryStream.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"
#include "types/NiStream.h"
#include "layout/NiBinaryStream.h"

// @f4 0x141bd1ca0  gamebryo/corelibs/nimain/NiFogProperty.cpp:29
namespace ns_NiFogProperty_CreateClone {
struct MemoryManager;
struct CloningProcess;
struct NiFogProperty;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
NiFogProperty* NiFogProperty_ctor(void* storage);
void NiProperty_CopyMembers(NiFogProperty* source, NiFogProperty* copy, CloningProcess* process);
void NiObject_CopyMembers(NiFogProperty* source, NiFogProperty* copy, CloningProcess* process);

class NiTimeController;
class NiExtraDataContainer;
struct NiFogProperty
{
    void* dispatch;
    uint64_t referenceState;
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    uint16_t m_uFlags;
    float m_fDepth;
    float m_kNearColor_r;
    float m_kNearColor_g;
    float m_kNearColor_b;
    float m_kFarColor_r;
    float m_kFarColor_g;
    float m_kFarColor_b;

    NiFogProperty* NiFogProperty_CreateClone(CloningProcess* process);
};

inline void* AllocateFogProperty()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiFogProperty), 0, false);
}

NiFogProperty* NiFogProperty::NiFogProperty_CreateClone(CloningProcess* kCloning)
{
    if (m_spControllers)
    {
        void* storage = AllocateFogProperty();
        NiFogProperty* pkObject = storage ? NiFogProperty_ctor(storage) : 0;
        NiProperty_CopyMembers(this, pkObject, kCloning);
        pkObject->m_uFlags = m_uFlags;
        pkObject->m_fDepth = m_fDepth;
        pkObject->m_kNearColor_r = m_kNearColor_r;
        pkObject->m_kNearColor_g = m_kNearColor_g;
        pkObject->m_kNearColor_b = m_kNearColor_b;
        pkObject->m_kFarColor_r = m_kFarColor_r;
        pkObject->m_kFarColor_g = m_kFarColor_g;
        pkObject->m_kFarColor_b = m_kFarColor_b;
        return pkObject;
    }
    NiObject_CopyMembers(this, this, kCloning);
    return this;
}
}   // namespace ns_NiFogProperty_CreateClone

// @f4 0x141bd1d80  gamebryo/corelibs/nimain/NiFogProperty.cpp:50
namespace ns_NiFogProperty_CopyMembers {
struct NiFogProperty;
struct Arg1;

struct NiFogProperty
{
	char pad00[0x28];
	unsigned short u28;
	char pad2a[0x2];
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int m_kFarColor_b;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x28];
	unsigned short m_uFlags;
	char pad2a[0x2];
	unsigned int m_fDepth;
	unsigned int m_kNearColor_r;
	unsigned int m_kNearColor_g;
	unsigned int m_kNearColor_b;
	unsigned int m_kFarColor_r;
	unsigned int m_kFarColor_g;
	unsigned int m_kFarColor_b;
};

void NiProperty_CopyMembers();

void NiFogProperty::CopyMembers(Arg1* pkDest)
{
	NiProperty_CopyMembers();
	pkDest->m_uFlags = (unsigned short)u28;
	pkDest->m_fDepth = u2c;
	pkDest->m_kNearColor_r = u30;
	pkDest->m_kNearColor_g = u34;
	pkDest->m_kNearColor_b = u38;
	pkDest->m_kFarColor_r = u3c;
	pkDest->m_kFarColor_g = u40;
	unsigned int u442 = m_kFarColor_b;
	pkDest->m_kFarColor_b = u442;
}
}   // namespace ns_NiFogProperty_CopyMembers

// @f4 0x141bd1de0  gamebryo/corelibs/nimain/NiFogProperty.cpp:68
namespace ns_NiFogProperty_LoadBinary {
// A binary read stream: the virtual read() at vtable slot 5 copies size bytes into dst
// and returns the number of bytes consumed, which is added to the stream position.
class NiBinaryStream {
public:
    virtual uint64_t unused0() = 0;
    virtual uint64_t unused1() = 0;
    virtual uint64_t unused2() = 0;
    virtual uint64_t unused3() = 0;
    virtual uint64_t unused4() = 0;
    virtual uint64_t read(void* dst, uint32_t size) = 0;  // src: vtable slot 5

    uint64_t m_uiAbsoluteCurrentPos;
};

// An object that owns the stream used while loading a fog property.
struct NiStream {
    unsigned char inherited[0x398];
    NiBinaryStream* m_pkIstr;
};

// NiFogProperty layout: the fields the loader touches.
struct NiFogProperty {
    unsigned char inherited[0x28];
    uint16_t m_uFlags;
    uint32_t m_fDepth;
    float m_kNearColor[3];
};

// src: NiFogProperty_LoadBinary (name unknown; owner NiFogProperty virtual slot 27).
void NiProperty_LoadBinary(NiFogProperty* self, NiStream* source);
void NiColor_LoadBinary(void* dst, NiStream* source);

void NiFogProperty_LoadBinary(NiFogProperty* self, NiStream& kStream)
{
    NiProperty_LoadBinary(self, &kStream);
    NiBinaryStream* stream = kStream.m_pkIstr;
    stream->m_uiAbsoluteCurrentPos += stream->read(&self->m_uFlags, 2);
    stream = kStream.m_pkIstr;
    stream->m_uiAbsoluteCurrentPos += stream->read(&self->m_fDepth, 4);
    NiColor_LoadBinary(&self->m_kNearColor, &kStream);
}
}   // namespace ns_NiFogProperty_LoadBinary

// @f4 0x141bd1e60  gamebryo/corelibs/nimain/NiFogProperty.cpp:78
void NiProperty_LinkObject();

void NiFogProperty_LinkObject(void)
{
    NiProperty_LinkObject();
    return;
}

// @f4 0x141bd1e70  gamebryo/corelibs/nimain/NiFogProperty.cpp:83
void NiProperty_RegisterStreamables();

void NiFogProperty_RegisterStreamables(void)
{
    NiProperty_RegisterStreamables();
    return;
}

// @f4 0x141bd1e80  gamebryo/corelibs/nimain/NiFogProperty.cpp:88
uint64_t NiProperty_SaveBinary();
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiColor_SaveBinary(uint64_t, NiStream*);

uint64_t NiFogProperty_SaveBinary(uint64_t self, NiStream* kStream)
{
    NiProperty_SaveBinary();
    layout::NiBinaryStream* value2 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkOstr);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_31*>(value2)->Invoke(self + 0x28, 2);
    value2->m_uiAbsoluteCurrentPos = (value2->m_uiAbsoluteCurrentPos + callResult2);
    layout::NiBinaryStream* value6 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkOstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4f*>(value6)->Invoke(self + 0x2c, 4);
    value6->m_uiAbsoluteCurrentPos = (value6->m_uiAbsoluteCurrentPos + callResult3);
    return NiColor_SaveBinary(self + 0x30, kStream);
}

// @f4 0x141bd2030  gamebryo/corelibs/nimain/NiFogProperty.cpp:155
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}



NiRefObject* NiFogProperty_ctor(void* memory);
extern NiPointer<NiRefObject> NiFogProperty_ms_spDefault;

// Creates the singleton and stores it.
void NiFogProperty_SDMInit() {
    void* memory = GetMemoryManager()->Allocate(0x48, 0, false);
    NiRefObject* object = memory ? NiFogProperty_ctor(memory) : 0;
    NiFogProperty_ms_spDefault = object;
}

// @f4 0x141bd20b0  gamebryo/corelibs/nimain/NiFogProperty.cpp:161
namespace ns_NiFogProperty_SDMShutdown {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

extern NiRefObject* NiFogProperty_ms_spDefault;

void NiFogProperty_SDMShutdown()
{
	NiRefObject* pObject = NiFogProperty_ms_spDefault;
	if (pObject)
	{
		NiFogProperty_ms_spDefault = 0;
		if (_InterlockedDecrement(&pObject->m_uiRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace ns_NiFogProperty_SDMShutdown

// @f4 0x141bd20e0  gamebryo/corelibs/nimain/NiFogProperty.cpp:64
void NiFogProperty_CreateObject();

void CreateNS_NiFogProperty_Create(void)
{
    NiFogProperty_CreateObject();
    return;
}

// @f4 0x141bd20f0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiFogProperty {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 DoRead(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiFogProperty(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->DoRead(apValue, static_cast<unsigned __int64>(auiNumEls) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiFogProperty

// @f4 0x141bd2110  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiFogProperty {

// src: RTTI (class key)
class NiFogProperty;


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& os, T* pValue, uint32_t uiNumEls)
{
    uint32_t elementSize = sizeof(T);
    os.Write(pValue, uiNumEls * elementSize);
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
void NiBinaryStreamSave<NiTFlags<uint16_t, NiFogProperty>>(NiBinaryStream& os, NiTFlags<uint16_t, NiFogProperty>* pValue, uint32_t uiNumEls)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiFogProperty>);
    os.Write(pValue, uiNumEls * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiFogProperty

// @f4 0x141bd2130  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiFogProperty {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;

    void NiStreamLoadBinary_NiTFlags_unsigned_short_NiFogProperty(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void NiStream::NiStreamLoadBinary_NiTFlags_unsigned_short_NiFogProperty(void* value)
{
    NiBinaryStream* s = m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 2);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiFogProperty

// @f4 0x141bd2160  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiFogProperty {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;

    void NiStreamSaveBinary_NiTFlags_unsigned_short_NiFogProperty(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void NiStream::NiStreamSaveBinary_NiTFlags_unsigned_short_NiFogProperty(void* value)
{
    NiBinaryStream* s = m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 2);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiFogProperty

// @f4 0x141bd21b0  gamebryo/corelibs/nimain/NiFogProperty.inl:19
namespace ns_NiFogProperty_ctor {
extern uint32_t NiColor_BLACK;
extern uint32_t NiColor_BLACK_g;
extern uint32_t NiColor_BLACK_b;

// Stand-in for the NiProperty base; its constructor is NiObjectNET_ctor.
class NiProperty_NiObjectNET_ctor
{
public:
    NiProperty_NiObjectNET_ctor() throw();
    virtual void Dummy0();

    char pad08[0x20];
};

union Colors
{
    uint64_t q[3];
    struct { uint32_t c1[3]; uint32_t c2[3]; };
};

// src: RTTI (class name)
class NiFogProperty : public NiProperty_NiObjectNET_ctor
{
public:
    NiFogProperty() throw();
    virtual void DeleteThis();

    uint16_t m_uFlags;             // 0x28
    float m_fDepth;                // 0x2c
    Colors colors;    // 0x30
};

NiFogProperty::NiFogProperty() throw()
{
    colors.q[0] = 0;
    colors.q[1] = 0;
    colors.q[2] = 0;
    m_uFlags = 0;
    m_fDepth = 1.0f;
    uint16_t* w = &m_uFlags;
    *w &= 0xfff9;
    colors.c1[0] = NiColor_BLACK;
    colors.c1[1] = NiColor_BLACK_g;
    colors.c1[2] = NiColor_BLACK_b;
    colors.c2[0] = NiColor_BLACK;
    colors.c2[1] = NiColor_BLACK_g;
    colors.c2[2] = NiColor_BLACK_b;
}
}   // namespace ns_NiFogProperty_ctor

// @f4 0x141bd2260  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiFogProperty_operator_assign(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x141bd22b0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiFogProperty;

void NiObjectNET_dtor(NiFogProperty* object);  // NiFogProperty's destructor

// src: RTTI (slot 0 of NiFogProperty's vtable, .?AVNiFogProperty@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiFogProperty* object, unsigned int flags)
{
    NiObjectNET_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x141bd2380  gamebryo/corelibs/nimain/NiFogProperty.h:37
namespace ns_NiFogProperty_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiFogProperty_ms_RTTI;

class NiFogProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFogProperty::GetRTTI() const
{
    return &NiFogProperty_ms_RTTI;
}
}   // namespace ns_NiFogProperty_GetRTTI

// @f4 0x141bd2390  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NiFogProperty_Release {
// NiPointer_NiFogProperty_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiFogProperty {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long m_uiRefCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiFogProperty_Release(NiFogProperty* a_object);
};

void Object::NiPointer_NiFogProperty_Release(NiFogProperty* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->m_uiRefCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NiFogProperty_Release

// @f4 0x141bd23b0  gamebryo/corelibs/nimain/niflags.h:33
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: reasoned name

class BitFieldMerge
{
public:
    BitFieldMerge* Merge(unsigned short aVal, unsigned short aMask, unsigned char aPos);

    unsigned short Flags;   // +0x00
};

BitFieldMerge* BitFieldMerge::Merge(unsigned short aVal, unsigned short aMask, unsigned char aPos)
{
    Flags = (unsigned short)((Flags & ~aMask) | (aVal << aPos));
    return this;
}

// @f4 0x141bd23d0  gamebryo/corelibs/nimain/NiFogProperty.h:41
namespace ns_NiFogProperty_SetField {
struct NiFogProperty {
    char unk00[0x28];
    unsigned short m_uFlags;  // 28
    NiFogProperty* SetField(unsigned short value, unsigned short mask, unsigned char shift);
};

// src: reasoned; replaces the masked bits of the +0x28 flags with value << shift, returning the object. Name unknown.
NiFogProperty* NiFogProperty::SetField(unsigned short uVal, unsigned short uMask, unsigned char uPos)
{
    m_uFlags = (uVal << uPos) | (m_uFlags & ~uMask);
    return this;
}
}   // namespace ns_NiFogProperty_SetField

// @f4 0x141bd23f0  gamebryo/corelibs/nimain/NiFogProperty.inl:39
namespace ns_NiFogProperty_SetFogFunction {
// src: reasoned layout: 16-bit flags at +0x28
struct NiFogProperty {
    char unk00[0x28];
    unsigned short m_uFlags;  // 28
    void SetFogFunction(unsigned short value);
};

// src: reasoned; stores the two-bit value in bits 1-2 of the flags. Name unknown.
void NiFogProperty::SetFogFunction(unsigned short eFunc)
{
    m_uFlags &= 0xfff9;
    m_uFlags |= eFunc << 1;
}
}   // namespace ns_NiFogProperty_SetFogFunction

// @f4 0x141bd2410  gamebryo/corelibs/nimain/NiFogProperty.inl:86
class NiFogProperty;

unsigned int NiFogProperty_Type(const NiFogProperty*)
{
    return 0x4u;
}

// @f4 0x142aeff40  gamebryo/corelibs/nimain/NiFogProperty.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFogProperty_ms_RTTI;
extern TypeInfo NiProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFogProperty type by name.  src: STRING "NiFogProperty"
void init_NiFogProperty_ms_RTTI()
{
    NiRTTI_ctor(&NiFogProperty_ms_RTTI, "NiFogProperty", &NiProperty_ms_RTTI);
}

// @f4 0x142aeff60  gamebryo/corelibs/nimain/NiFogProperty.cpp:22
void atexit_NiFogProperty_ms_spDefault();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NiFogProperty_ms_spDefault()
{
    atexit_atonexit(atexit_NiFogProperty_ms_spDefault);
}

// @f4 0x142bfe100
namespace ns_atexit_NiFogProperty_ms_spDefault {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* NiFogProperty_ms_spDefault;

void atexit_NiFogProperty_ms_spDefault()
{
    NiRefObject* object = NiFogProperty_ms_spDefault;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiFogProperty_ms_spDefault
