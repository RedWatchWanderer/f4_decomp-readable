// Functions of gamebryo/corelibs/nianimation/BSGrabIKNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c483f0
namespace ns_BSGrabIKNote_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSGrabIKNote@@); the fields this function streams
struct BSGrabIKNoteStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t value1C;  // 1C
    uint32_t value20;  // 20
};

void BSAnimNote_LoadBinary(BSGrabIKNoteStreamView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSGrabIKNote) and RTTI. Streams the base part, then
// 3 fields in the order the format keeps them.
void LoadBinary(BSGrabIKNoteStreamView* object, PairStream& stream)
{
    BSAnimNote_LoadBinary(object, stream);
    PairLoadBinary(stream, object->value18);
    PairLoadBinary(stream, object->value1C);
    PairLoadBinary(stream, object->value20);
}
}   // namespace ns_BSGrabIKNote_LoadBinary

// @f4 0x141c48480
namespace ns_BSGrabIKNote_LinkObject {
void BSAnimNote_LinkObject();

void BSGrabIKNote_LinkObject(void)
{
    BSAnimNote_LinkObject();
    return;
}
}   // namespace ns_BSGrabIKNote_LinkObject

// @f4 0x141c48490
namespace ns_BSGrabIKNote_RegisterStreamables {
unsigned char BSAnimNote_RegisterStreamables();

bool BSGrabIKNote_RegisterStreamables()
{
    unsigned char result = BSAnimNote_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_BSGrabIKNote_RegisterStreamables

// @f4 0x141c484b0
namespace ns_BSGrabIKNote_SaveBinary {
// Binary input/output stream the object loader reads from.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoRead(void* buffer, size_t bytes);

    uint64_t absoluteCurrentPos;
};

// The engine's object stream; only the input stream is named.  src: RTTI
struct NiStreamInput {
    char unknown000[0x3a0];
    NiBinaryStream* input;
};

// An object that loads three 32-bit values after its base class data.  src: reasoned name
struct StreamedTripleObject {
    char base[0x18];
    uint32_t values[3];
};

void BSAnimNote_SaveBinary(StreamedTripleObject* object, NiStreamInput* stream);

// LoadBinary: reads the base class data, then three 32-bit values.  src: reasoned name
void BSGrabIKNote_SaveBinary(StreamedTripleObject* object, NiStreamInput* stream)
{
    BSAnimNote_SaveBinary(object, stream);
    NiBinaryStream* input = stream->input;
    input->absoluteCurrentPos += input->DoRead(&object->values[0], 4);
    input = stream->input;
    input->absoluteCurrentPos += input->DoRead(&object->values[1], 4);
    input = stream->input;
    input->absoluteCurrentPos += input->DoRead(&object->values[2], 4);
}
}   // namespace ns_BSGrabIKNote_SaveBinary

// @f4 0x141c48660
namespace ns_BSGrabIKNote_CreateClone {
// src: PC_PDB_2019 0x141c48660
// NiObject* BSGrabIKNote::CreateClone(NiCloningProcess& arCloneData) (Gamebryo/CoreLibs/NiAnimation/BSGrabIKNote.cpp):
// makes a new note and copies this note's settings into it.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiCloningProcess;

// src: PC_PDB_2019 (NiObject)
class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

protected:
    NiObject() throw();
};

// src: PC_PDB_2019 (BSAnimNote)
class BSAnimNote : public NiObject
{
public:
    enum ANIM_NOTE_TYPE
    {
        ANT_INVALID = 0,
        ANT_GRABIK = 1,
        ANT_LOOKIK = 2
    };

    BSAnimNote(ANIM_NOTE_TYPE aeType) : eType(aeType), fTime(0.0f) {}

    void CopyMembers(BSAnimNote* apDest, NiCloningProcess& arCloneData);

    ANIM_NOTE_TYPE eType;   // 10
    float fTime;            // 14
};

// src: PC_PDB_2019 (BSGrabIKNote)
class BSGrabIKNote : public BSAnimNote
{
public:
    enum GRABIK_ARM
    {
        GRABIK_LEFT = 0,
        GRABIK_RIGHT = 1
    };

    enum GRABIK_STATE
    {
        GRABIK_OFF = 0,
        GRABIK_ON = 1
    };

    BSGrabIKNote() : BSAnimNote(ANT_GRABIK), eArm(GRABIK_LEFT), fGain(0.0f), eState(GRABIK_OFF) {}

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    void CopyMembers(BSGrabIKNote* apDest, NiCloningProcess& arCloneData)
    {
        BSAnimNote::CopyMembers(apDest, arCloneData);
        apDest->eArm = eArm;
        apDest->fGain = fGain;
        apDest->eState = eState;
    }

    GRABIK_ARM eArm;        // 18
    float fGain;            // 1c
    GRABIK_STATE eState;    // 20
};

NiObject* BSGrabIKNote::CreateClone(NiCloningProcess& arCloneData)
{
    BSGrabIKNote* pClone = new BSGrabIKNote;
    CopyMembers(pClone, arCloneData);
    return pClone;
}
}   // namespace ns_BSGrabIKNote_CreateClone

// @f4 0x141c48710
namespace ns_BSGrabIKNote_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

void BSAnimNote_CopyMembers();

void BSGrabIKNote_CopyMembers(Object* apThis, Arg1* apArg1)
{
	BSAnimNote_CopyMembers();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	unsigned int v0 = apThis->u20;
	apArg1->u20 = v0;
}
}   // namespace ns_BSGrabIKNote_CopyMembers

// @f4 0x141c48750
namespace ns_BSGrabIKNote_ctor_BSGrabIKNote {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
	unsigned int u18;
	float f1c;
	unsigned int u20;
};

extern void* BSGrabIKNote_vftable[];
void NiObject_ctor();

Object* BSGrabIKNote_ctor_BSGrabIKNote(Object* apThis, float afArg1, unsigned int auiArg2, float afArg3, unsigned int auiArg4)
{
	NiObject_ctor();
	apThis->f14 = afArg1;
	apThis->pVtable = BSGrabIKNote_vftable;
	apThis->f1c = afArg3;
	apThis->u18 = (unsigned int)auiArg2;
	apThis->u20 = (unsigned int)auiArg4;
	apThis->u10 = 1;
	return apThis;
}
}   // namespace ns_BSGrabIKNote_ctor_BSGrabIKNote

// @f4 0x141c487c0
namespace ns_BSGrabIKNote_ctor_float {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
	unsigned __int64 u18;
	unsigned int u20;
};

extern void* BSGrabIKNote_vftable[];
void NiObject_ctor();

Object* BSGrabIKNote_ctor_float(Object* apThis, float afArg1)
{
	NiObject_ctor();
	apThis->u10 = 1;
	apThis->f14 = afArg1;
	apThis->pVtable = BSGrabIKNote_vftable;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_BSGrabIKNote_ctor_float

// @f4 0x141c48810
namespace ns_BSGrabIKNote_ctor_void {
struct BSGrabIKNote;

struct BSGrabIKNote
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    __int64 m10; // +0x10
    void* m18; // +0x18
    unsigned int m20; // +0x20
    BSGrabIKNote() throw();
};

extern uint8_t BSGrabIKNote_vftable[];
void NiObject_ctor(void*);

BSGrabIKNote::BSGrabIKNote()
{
    NiObject_ctor(this);
    (&this->m18)[0] = 0;
    (&this->m0)[0] = BSGrabIKNote_vftable;
    (&this->m10)[0] = 1;
    this->m20 = 0;
}
}   // namespace ns_BSGrabIKNote_ctor_void

// @f4 0x141c489b0
namespace ns_CreateNS_BSGrabIKNote_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSGrabIKNote_CreateObject();

void CreateNS_BSGrabIKNote_Create(void)
{
    BSGrabIKNote_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSGrabIKNote_Create

// @f4 0x141c489c0
namespace ns_NiBinaryStreamLoad_BSGrabIKNote_GRABIK_ARM {
class Stream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual uint64_t Write(const void* data, uint64_t size);

    uint64_t position;      // 0x08

    void WriteDwords(const void* data, uint32_t count)
    {
        position += Write(data, (uint64_t)count * 4);
    }
};

void NiBinaryStreamLoad_BSGrabIKNote_GRABIK_ARM(Stream* self, const void* data, uint32_t count)
{
    self->WriteDwords(data, count);
}
}   // namespace ns_NiBinaryStreamLoad_BSGrabIKNote_GRABIK_ARM

// @f4 0x141c489e0
namespace ns_NiBinaryStreamLoad_BSGrabIKNote_GRABIK_STATE {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

void NiBinaryStreamLoad_BSGrabIKNote_GRABIK_STATE(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace ns_NiBinaryStreamLoad_BSGrabIKNote_GRABIK_STATE

// @f4 0x141c48a00
namespace ns_NiBinaryStreamSave_BSGrabIKNote_GRABIK_ARM {
// The same machine code as NiBinaryStreamSave<uint>(NiBinaryStream&,uint*,uint) (0x140541140); the declarations below are named after that copy's types.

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
void NiBinaryStreamSave_BSGrabIKNote_GRABIK_ARM(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_BSGrabIKNote_GRABIK_ARM

// @f4 0x141c48a30
namespace ns_NiBinaryStreamSave_BSGrabIKNote_GRABIK_STATE {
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

// src: RTTI
class BSGrabIKNote {
public:
    // src: modding community (Buffout 4 PDB)
    enum GRABIK_STATE {
    };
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
void NiBinaryStreamSave<BSGrabIKNote::GRABIK_STATE>(NiBinaryStream& stream, BSGrabIKNote::GRABIK_STATE* values, uint32_t count)
{
    uint32_t elementSize = sizeof(BSGrabIKNote::GRABIK_STATE);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_BSGrabIKNote_GRABIK_STATE

// @f4 0x141c48a60
namespace ns_NiStreamLoadBinary_BSGrabIKNote_GRABIK_ARM {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadBinary_BSGrabIKNote_GRABIK_ARM(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace ns_NiStreamLoadBinary_BSGrabIKNote_GRABIK_ARM

// @f4 0x141c48a90
namespace ns_NiStreamLoadBinary_BSGrabIKNote_GRABIK_STATE {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadBinary_BSGrabIKNote_GRABIK_STATE(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace ns_NiStreamLoadBinary_BSGrabIKNote_GRABIK_STATE

// @f4 0x141c48ac0
namespace ns_NiStreamSaveBinary_BSGrabIKNote_GRABIK_ARM {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveBinary_BSGrabIKNote_GRABIK_ARM(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_BSGrabIKNote_GRABIK_ARM

// @f4 0x141c48af0
namespace ns_NiStreamSaveBinary_BSGrabIKNote_GRABIK_STATE {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveBinary_BSGrabIKNote_GRABIK_STATE(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_BSGrabIKNote_GRABIK_STATE

// @f4 0x141c48b20
namespace ns_BSAnimNote_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	float f14;
};

extern void* BSAnimNote_vftable[];
void NiObject_ctor();

Object* BSAnimNote_ctor(Object* apThis, unsigned int auiArg1, float afArg2)
{
	NiObject_ctor();
	apThis->f14 = afArg2;
	apThis->u10 = (unsigned int)auiArg1;
	apThis->pVtable = BSAnimNote_vftable;
	return apThis;
}
}   // namespace ns_BSAnimNote_ctor

// @f4 0x141c48b80
namespace ns_BSGrabIKNote_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAnimNote_dtor(void*, int);

void* BSGrabIKNote_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSAnimNote_dtor(apArg1, apArg2);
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
}   // namespace ns_BSGrabIKNote_scalar_deleting_dtor

// @f4 0x141c48be0
namespace ns_BSAnimNote_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSAnimNote_ms_RTTI;

class BSAnimNote {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSAnimNote::GetRTTI() const
{
    return &BSAnimNote_ms_RTTI;
}
}   // namespace ns_BSAnimNote_GetRTTI

// @f4 0x141c48bf0
namespace ns_BSGrabIKNote_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSGrabIKNote_ms_RTTI;

class BSGrabIKNote {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSGrabIKNote::GetRTTI() const
{
    return &BSGrabIKNote_ms_RTTI;
}
}   // namespace ns_BSGrabIKNote_GetRTTI

// @f4 0x142af1d90
namespace ns_init_BSGrabIKNote_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGrabIKNote_ms_RTTI;
extern TypeInfo BSAnimNote_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGrabIKNote type by name.  src: STRING "BSGrabIKNote"
void init_BSGrabIKNote_ms_RTTI()
{
    NiRTTI_ctor(&BSGrabIKNote_ms_RTTI, "BSGrabIKNote", &BSAnimNote_ms_RTTI);
}
}   // namespace ns_init_BSGrabIKNote_ms_RTTI
