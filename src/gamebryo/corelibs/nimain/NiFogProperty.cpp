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

// @f4 0x141bd1ca0
namespace ns_NiFogProperty_CreateClone {
struct MemoryManager;
struct CloningProcess;
struct FogProperty;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
FogProperty* NiFogProperty_ctor(void* storage);
void NiProperty_CopyMembers(FogProperty* source, FogProperty* copy, CloningProcess* process);
void NiObject_CopyMembers(FogProperty* source, FogProperty* copy, CloningProcess* process);

struct FogProperty
{
    void* dispatch;
    uint64_t referenceState;
    const char* name;
    void* controller;
    void* extraData;
    uint16_t flags;
    float depth;
    float nearRed;
    float nearGreen;
    float nearBlue;
    float farRed;
    float farGreen;
    float farBlue;

    FogProperty* NiFogProperty_CreateClone(CloningProcess* process);
};

inline void* AllocateFogProperty()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(FogProperty), 0, false);
}

FogProperty* FogProperty::NiFogProperty_CreateClone(CloningProcess* process)
{
    if (controller)
    {
        void* storage = AllocateFogProperty();
        FogProperty* copy = storage ? NiFogProperty_ctor(storage) : 0;
        NiProperty_CopyMembers(this, copy, process);
        copy->flags = flags;
        copy->depth = depth;
        copy->nearRed = nearRed;
        copy->nearGreen = nearGreen;
        copy->nearBlue = nearBlue;
        copy->farRed = farRed;
        copy->farGreen = farGreen;
        copy->farBlue = farBlue;
        return copy;
    }
    NiObject_CopyMembers(this, this, process);
    return this;
}
}   // namespace ns_NiFogProperty_CreateClone

// @f4 0x141bd1d80
namespace ns_NiFogProperty_CopyMembers {
struct Object;
struct Arg1;

struct Object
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
	unsigned int u44;
};

struct Arg1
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
	unsigned int u44;
};

void NiProperty_CopyMembers();

void NiFogProperty_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiProperty_CopyMembers();
	apArg1->u28 = (unsigned short)apThis->u28;
	apArg1->u2c = apThis->u2c;
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	unsigned int v0 = apThis->u44;
	apArg1->u44 = v0;
}
}   // namespace ns_NiFogProperty_CopyMembers

// @f4 0x141bd1de0
namespace ns_NiFogProperty_LoadBinary {
// A binary read stream: the virtual read() at vtable slot 5 copies size bytes into dst
// and returns the number of bytes consumed, which is added to the stream position.
class FogStream {
public:
    virtual uint64_t unused0() = 0;
    virtual uint64_t unused1() = 0;
    virtual uint64_t unused2() = 0;
    virtual uint64_t unused3() = 0;
    virtual uint64_t unused4() = 0;
    virtual uint64_t read(void* dst, uint32_t size) = 0;  // src: vtable slot 5

    uint64_t position;
};

// An object that owns the stream used while loading a fog property.
struct FogLoadSource {
    unsigned char inherited[0x398];
    FogStream* stream;
};

// NiFogProperty layout: the fields the loader touches.
struct NiFogProperty {
    unsigned char inherited[0x28];
    uint16_t fogMode;
    uint32_t fogDensity;
    float color[3];
};

// src: NiFogProperty_LoadBinary (name unknown; owner NiFogProperty virtual slot 27).
void NiProperty_LoadBinary(NiFogProperty* self, FogLoadSource* source);
void NiColor_LoadBinary(void* dst, FogLoadSource* source);

void NiFogProperty_LoadBinary(NiFogProperty* self, FogLoadSource* source)
{
    NiProperty_LoadBinary(self, source);
    FogStream* stream = source->stream;
    stream->position += stream->read(&self->fogMode, 2);
    stream = source->stream;
    stream->position += stream->read(&self->fogDensity, 4);
    NiColor_LoadBinary(&self->color, source);
}
}   // namespace ns_NiFogProperty_LoadBinary

// @f4 0x141bd1e60
namespace ns_NiFogProperty_LinkObject {
void NiProperty_LinkObject();

void NiFogProperty_LinkObject(void)
{
    NiProperty_LinkObject();
    return;
}
}   // namespace ns_NiFogProperty_LinkObject

// @f4 0x141bd1e70
namespace ns_NiFogProperty_RegisterStreamables {
void NiProperty_RegisterStreamables();

void NiFogProperty_RegisterStreamables(void)
{
    NiProperty_RegisterStreamables();
    return;
}
}   // namespace ns_NiFogProperty_RegisterStreamables

// @f4 0x141bd1e80
namespace ns_NiFogProperty_SaveBinary {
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
uint64_t NiColor_SaveBinary(uint64_t, uint64_t);

uint64_t NiFogProperty_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiProperty_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_31*>(value2)->Invoke(arg1 + 0x28, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4f*>(value6)->Invoke(arg1 + 0x2c, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return NiColor_SaveBinary(arg1 + 0x30, arg2);
}
}   // namespace ns_NiFogProperty_SaveBinary

// @f4 0x141bd2030
namespace ns_NiFogProperty_SDMInit {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

template<class T> struct NiPointer {
    __forceinline NiPointer& operator=(T* rhs) {
        T* old = object;
        if (old != rhs) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    T* object;
};

NiRefObject* NiFogProperty_ctor(void* memory);
extern NiPointer<NiRefObject> NiFogProperty_ms_spDefault;

// Creates the singleton and stores it.
void NiFogProperty_SDMInit() {
    void* memory = GetMemoryManager()->Allocate(0x48, 0, false);
    NiRefObject* object = memory ? NiFogProperty_ctor(memory) : 0;
    NiFogProperty_ms_spDefault = object;
}
}   // namespace ns_NiFogProperty_SDMInit

// @f4 0x141bd20b0
namespace ns_NiFogProperty_SDMShutdown {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* NiFogProperty_ms_spDefault;

void NiFogProperty_SDMShutdown()
{
	RefCounted* pObject = NiFogProperty_ms_spDefault;
	if (pObject)
	{
		NiFogProperty_ms_spDefault = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace ns_NiFogProperty_SDMShutdown

// @f4 0x141bd20e0
namespace ns_CreateNS_NiFogProperty_Create {
void NiFogProperty_CreateObject();

void CreateNS_NiFogProperty_Create(void)
{
    NiFogProperty_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiFogProperty_Create

// @f4 0x141bd20f0
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiFogProperty {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiFogProperty(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiFogProperty

// @f4 0x141bd2110
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiFogProperty {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// src: RTTI (class key)
class NiFogProperty;

// Bit flags stored in a T, owned by class Owner.  src: modding community (Buffout 4 PDB)
template <class T, class Owner>
class NiTFlags {
public:
    T flags;
};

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
void NiBinaryStreamSave<NiTFlags<uint16_t, NiFogProperty>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiFogProperty>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiFogProperty>);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiFogProperty

// @f4 0x141bd2130
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiFogProperty {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadBinary_NiTFlags_unsigned_short_NiFogProperty(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_NiTFlags_unsigned_short_NiFogProperty(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiFogProperty

// @f4 0x141bd2160
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiFogProperty {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void NiStreamSaveBinary_NiTFlags_unsigned_short_NiFogProperty(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_NiTFlags_unsigned_short_NiFogProperty(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiFogProperty

// @f4 0x141bd21b0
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
    virtual void Dummy1();

    uint16_t flags;             // 0x28
    float depth;                // 0x2c
    Colors colors;    // 0x30
};

NiFogProperty::NiFogProperty() throw()
{
    colors.q[0] = 0;
    colors.q[1] = 0;
    colors.q[2] = 0;
    flags = 0;
    depth = 1.0f;
    uint16_t* w = &flags;
    *w &= 0xfff9;
    colors.c1[0] = NiColor_BLACK;
    colors.c1[1] = NiColor_BLACK_g;
    colors.c1[2] = NiColor_BLACK_b;
    colors.c2[0] = NiColor_BLACK;
    colors.c2[1] = NiColor_BLACK_g;
    colors.c2[2] = NiColor_BLACK_b;
}
}   // namespace ns_NiFogProperty_ctor

// @f4 0x141bd2260
namespace ns_NiPointer_NiFogProperty_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiFogProperty_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiFogProperty_operator_assign

// @f4 0x141bd22b0
namespace ns_NiFogProperty_scalar_deleting_dtor {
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
}   // namespace ns_NiFogProperty_scalar_deleting_dtor

// @f4 0x141bd2380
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

// @f4 0x141bd2390
namespace ns_NiPointer_NiFogProperty_Release {
// NiPointer_NiFogProperty_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiFogProperty_Release(Inner* a_object);
};

void Object::NiPointer_NiFogProperty_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiFogProperty_Release

// @f4 0x141bd23b0
namespace ns_NiTFlags_unsigned_short_NiFogProperty_SetField {
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: reasoned name

class BitFieldMerge
{
public:
    BitFieldMerge* Merge(unsigned short value, unsigned short clear, unsigned char shift);

    unsigned short m_field;   // +0x00
};

BitFieldMerge* BitFieldMerge::Merge(unsigned short value, unsigned short clear, unsigned char shift)
{
    m_field = (unsigned short)((m_field & ~clear) | (value << shift));
    return this;
}
}   // namespace ns_NiTFlags_unsigned_short_NiFogProperty_SetField

// @f4 0x141bd23d0
namespace ns_NiFogProperty_SetField {
struct Object {
    char unk00[0x28];
    unsigned short flags;  // 28
};

// src: reasoned; replaces the masked bits of the +0x28 flags with value << shift, returning the object. Name unknown.
Object* NiFogProperty_SetField(Object* object, unsigned short value, unsigned short mask, unsigned char shift)
{
    object->flags = (value << shift) | (object->flags & ~mask);
    return object;
}
}   // namespace ns_NiFogProperty_SetField

// @f4 0x141bd23f0
namespace ns_NiFogProperty_SetFogFunction {
// src: reasoned layout: 16-bit flags at +0x28
struct Object {
    char unk00[0x28];
    unsigned short flags;  // 28
};

// src: reasoned; stores the two-bit value in bits 1-2 of the flags. Name unknown.
void NiFogProperty_SetFogFunction(Object* object, unsigned short value)
{
    object->flags &= 0xfff9;
    object->flags |= value << 1;
}
}   // namespace ns_NiFogProperty_SetFogFunction

// @f4 0x141bd2410
namespace ns_NiFogProperty_Type {
class NiFogProperty;

unsigned int NiFogProperty_Type(const NiFogProperty*)
{
    return 0x4u;
}
}   // namespace ns_NiFogProperty_Type

// @f4 0x142aeff40
namespace ns_init_NiFogProperty_ms_RTTI {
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
}   // namespace ns_init_NiFogProperty_ms_RTTI

// @f4 0x142aeff60
namespace ns_init_NiFogProperty_ms_spDefault {
void atexit_NiFogProperty_ms_spDefault();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NiFogProperty_ms_spDefault()
{
    atexit_atonexit(atexit_NiFogProperty_ms_spDefault);
}
}   // namespace ns_init_NiFogProperty_ms_spDefault

// @f4 0x142bfe100
namespace ns_atexit_NiFogProperty_ms_spDefault {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* NiFogProperty_ms_spDefault;

void atexit_NiFogProperty_ms_spDefault()
{
    RefObject* object = NiFogProperty_ms_spDefault;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiFogProperty_ms_spDefault
