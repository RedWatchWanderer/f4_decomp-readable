// Functions of gamebryo/corelibs/nianimation/BSAnimNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141c47c80
namespace ns_BSAnimNote_LoadBinary {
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

// src: RTTI (.?AVBSAnimNote@@); the two fields this function streams
struct BSAnimNoteView {
    void* vtable;
    void* unk08;
    uint32_t value10;  // 10
    uint32_t value14;  // 14
};

void NiObject_LoadBinary(BSAnimNoteView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSAnimNote) and RTTI. Streams the base part, then
// the fields at +0x10 and +0x14.
void LoadBinary(BSAnimNoteView* object, PairStream& stream)
{
    NiObject_LoadBinary(object, stream);
    PairLoadBinary(stream, object->value10);
    PairLoadBinary(stream, object->value14);
}
}   // namespace ns_BSAnimNote_LoadBinary

// @f4 0x141c47cf0
namespace ns_BSAnimNote_LinkObject {
void NiObject_LinkObject();

void BSAnimNote_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_BSAnimNote_LinkObject

// @f4 0x141c47d00
namespace ns_BSAnimNote_RegisterStreamables {
unsigned char NiObject_RegisterStreamables();

bool BSAnimNote_RegisterStreamables()
{
    unsigned char result = NiObject_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_BSAnimNote_RegisterStreamables

// @f4 0x141c47d20
namespace ns_BSAnimNote_SaveBinary {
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

// src: RTTI (.?AVBSAnimNote@@); the two fields this function streams
struct BSAnimNoteView {
    void* vtable;
    void* unk08;
    uint32_t value10;  // 10
    uint32_t value14;  // 14
};

void NiObject_SaveBinary(BSAnimNoteView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSAnimNote) and RTTI. Streams the base part, then
// the fields at +0x10 and +0x14.
void SaveBinary(BSAnimNoteView* object, PairStream& stream)
{
    NiObject_SaveBinary(object, stream);
    PairSaveBinary(stream, object->value10);
    PairSaveBinary(stream, object->value14);
}
}   // namespace ns_BSAnimNote_SaveBinary

// @f4 0x141c47de0
namespace ns_BSAnimNote_CreateClone {
class BSAnimNote;

BSAnimNote* BSAnimNote_CreateClone(BSAnimNote* self)
{
    return self;
}
}   // namespace ns_BSAnimNote_CreateClone

// @f4 0x141c47df0
namespace ns_BSAnimNote_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

void NiObject_CopyMembers();

void BSAnimNote_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiObject_CopyMembers();
	apArg1->u10 = apThis->u10;
	unsigned int v0 = apThis->u14;
	apArg1->u14 = v0;
}
}   // namespace ns_BSAnimNote_CopyMembers

// @f4 0x141c47e30
namespace ns_BSAnimNote_dtor {
struct Obj {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void BSAnimNote_dtor(Obj* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_BSAnimNote_dtor

// @f4 0x141c47e50
namespace ns_BSAnimNote_ParseTextKey {
// BSAnimNote is not in the shared headers yet; only the fields this
// function touches are declared here.
class BSAnimNote
{
public:
    bool ParseTextKey(uint32_t* value);

    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

static_assert(offsetof(BSAnimNote, unk14) == 0x14, "field offset");

// Copies a 32-bit value from the caller's buffer into the note and
// reports success.
bool BSAnimNote::ParseTextKey(uint32_t* value)
{
    unk14 = *value;
    return true;
}
}   // namespace ns_BSAnimNote_ParseTextKey

// @f4 0x141c47e60
namespace ns_BSAnimNotes_LoadBinary {
class Stream_141c44600;

class StreamReader
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint32_t size);

    uint64_t field08;
};

class Stream_141c47e60
{
public:
    uint64_t unk000[115];
    StreamReader* reader;   // 398
};

struct Holder
{
    uint8_t field00[0x10];
    void** items;       // 10
    uint16_t count;     // 18
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
void NiObject_LoadBinary(void*,Stream_141c44600*);
void NiStream_ReadLinkID(Stream_141c47e60* stream);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ArrayItem
{
    void* value;
    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

static inline void ReadBytes(Stream_141c47e60* stream, void* buffer, uint32_t size)
{
    StreamReader* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

void BSAnimNotes_LoadBinary(Holder* self, Stream_141c47e60* stream)
{
    NiObject_LoadBinary(self, (Stream_141c44600*)stream);
    ReadBytes(stream, &self->count, 2);
    if (self->count != 0)
        self->items = (void**)new ArrayItem[self->count];
    for (int i = 0; i < self->count; ++i)
        NiStream_ReadLinkID(stream);
}
}   // namespace ns_BSAnimNotes_LoadBinary

// @f4 0x141c47f30
namespace ns_BSAnimNotes_LinkObject {
class NiStream;

// src: RTTI (.?AVBSAnimNote@@) and the modding community (NiRefObject: reference count at +0x08)
class BSAnimNote {
public:
    virtual ~BSAnimNote();

    volatile long refCount;  // 08
};

BSAnimNote* NiStream_GetObjectFromLinkID(NiStream& stream);  // NiStream::GetObjectFromLinkID

// src: RTTI (.?AVBSAnimNotes@@); fields from this function
class BSAnimNotes {
public:
    virtual ~BSAnimNotes();

    void* unk08;
    BSAnimNote** notes;   // 10
    uint16_t noteCount;   // 18
};

void NiObject_LinkObject(BSAnimNotes* notes, NiStream& stream);  // NiObject::LinkObject

// src: modding community (NiObject::LinkObject, slot 28, overridden by BSAnimNotes) and RTTI. Resolves every note
// from the stream and takes a reference on it.
void LinkObject(BSAnimNotes* notes, NiStream& stream)
{
    NiObject_LinkObject(notes, stream);
    for (int i = 0; i < notes->noteCount; ++i) {
        notes->notes[i] = NiStream_GetObjectFromLinkID(stream);
        _InterlockedIncrement(&notes->notes[i]->refCount);
    }
}
}   // namespace ns_BSAnimNotes_LinkObject

// @f4 0x141c47fb0
namespace ns_BSAnimNotes_RegisterStreamables {
class NiStream;

// src: RTTI (.?AVBSAnimNote@@) seen through NiObject's RegisterStreamables (vtable slot 29); a separate stand-in name
// because another function of this file declares BSAnimNote without its virtual functions.
class StreamableAnimNote {
public:
    virtual ~StreamableAnimNote();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual bool RegisterStreamables(NiStream& stream);
};

// src: RTTI (.?AVBSAnimNotes@@), the same layout another function of this file declares as BSAnimNotes
struct StreamableAnimNotes {
    void* vtable;
    void* unk08;
    StreamableAnimNote** notes;  // 10
    uint16_t noteCount;          // 18
};

bool NiObject_RegisterStreamables(StreamableAnimNotes* notes, NiStream& stream);  // NiObject::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSAnimNotes) and RTTI. Registers the
// base object, then each note while every registration so far has succeeded.
bool RegisterStreamables(StreamableAnimNotes* notes, NiStream& stream)
{
    bool result = true;
    if (!NiObject_RegisterStreamables(notes, stream)) {
        result = false;
    }
    for (int i = 0; i < notes->noteCount && result; ++i) {
        result = notes->notes[i]->RegisterStreamables(stream);
    }
    return result;
}
}   // namespace ns_BSAnimNotes_RegisterStreamables

// @f4 0x141c48030
namespace ns_BSAnimNotes_SaveBinary {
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

class NiObject;

// src: modding community (NiStream: SaveLinkID is vtable slot 11; its output stream at +0x3A0)
class AnimNotesStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void SaveLinkID(NiObject* object);  // slot 11

    uint8_t unk008[0x3a0 - 8];
    PairBinaryStream* output;  // 3A0
};

// src: RTTI (.?AVBSAnimNotes@@, a NiObject); fields from this function
struct AnimNotesSaveView {
    void* vtable;
    void* unk08;
    NiObject** notes;      // 10
    uint16_t noteCount;    // 18
};

void NiObject_SaveBinary(AnimNotesSaveView* notes, AnimNotesStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSAnimNotes) and RTTI. Saves the base part,
// the note count, and a link to each note.
void SaveBinary(AnimNotesSaveView* notes, AnimNotesStream& stream)
{
    NiObject_SaveBinary(notes, stream);
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&notes->noteCount, sizeof(notes->noteCount));
    for (unsigned int i = 0; i < notes->noteCount; ++i) {
        stream.SaveLinkID(notes->notes[i]);
    }
}
}   // namespace ns_BSAnimNotes_SaveBinary

// @f4 0x141c480c0
namespace ns_BSAnimNotes_IsEqual {
void NiObject_IsEqual();

void BSAnimNotes_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_BSAnimNotes_IsEqual

// @f4 0x141c480d0
namespace ns_BSAnimNotes_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class NiObject_ctor_
{
public:
    NiObject_ctor_() throw();
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class BSAnimNote;

class NiObject : public NiObject_ctor_ {};

class BSAnimNotes : public NiObject
{
public:
    BSAnimNotes() throw() : NoteA(0), usNumNotes(0) {}
    virtual void Slot0();

    static NiObject* CreateObject();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    BSAnimNote** NoteA;         // 0x10
    uint16_t usNumNotes;        // 0x18
};

// src: PC_PDB_2019 0x141c480d0
NiObject* BSAnimNotes::CreateObject()
{
    ScopedMemoryContext context(0x74);
    return new BSAnimNotes;
}
}   // namespace ns_BSAnimNotes_CreateObject

// @f4 0x141c48190
namespace ns_BSAnimNotes_CreateClone {
class BSAnimNotes;

BSAnimNotes* BSAnimNotes_CreateClone(BSAnimNotes* self)
{
    return self;
}
}   // namespace ns_BSAnimNotes_CreateClone

// @f4 0x141c481a0
namespace ns_BSAnimNotes_CopyMembers {
class NiCloningProcess;
class BSAnimNote;

// src: PC_PDB_2019 0x141c481a0
class NiObject : public NiRefObject
{
public:
    void CopyMembers(NiObject* pDest, NiCloningProcess& arCloneData);
};

class BSAnimNotes : public NiObject
{
public:
    void CopyMembers(BSAnimNotes* pDest, NiCloningProcess& arCloneData);

    BSAnimNote** NoteA;
    unsigned short usNumNotes;
};

// src: PC_PDB_2019 0x141c481a0
void BSAnimNotes::CopyMembers(BSAnimNotes* pDest, NiCloningProcess& arCloneData)
{
    NiObject::CopyMembers(pDest, arCloneData);
}
}   // namespace ns_BSAnimNotes_CopyMembers

// @f4 0x141c481b0
namespace ns_BSAnimNotes_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned short u18;
};
extern void* BSAnimNotes_vftable[];
void NiObject_ctor(Object* apThis);

Object* BSAnimNotes_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = BSAnimNotes_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_BSAnimNotes_ctor

// @f4 0x141c481f0
namespace ns_BSAnimNotes_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

class BSAnimNote
{
public:
    virtual ~BSAnimNote() throw();
};

// src: RTTI
class BSAnimNotes : public NiRefObject
{
public:
    virtual ~BSAnimNotes() throw();

    BSAnimNote** notes;   // 0x10
    uint16_t count;       // 0x18
};

BSAnimNotes::~BSAnimNotes() throw()
{
    for (uint32_t i = 0; i < count; ++i)
    {
        BSAnimNote* note = notes[i];
        if (note)
            delete note;
    }
    BSAnimNote** data = notes;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(data, false);
}
}   // namespace ns_BSAnimNotes_dtor

// @f4 0x141c482c0
namespace ns_CreateNS_BSAnimNotes_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSAnimNotes_CreateObject();

void CreateNS_BSAnimNotes_Create(void)
{
    BSAnimNotes_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSAnimNotes_Create

// @f4 0x141c482d0
namespace ns_NiBinaryStreamLoad_BSAnimNote_AnimNoteType {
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

void NiBinaryStreamLoad_BSAnimNote_AnimNoteType(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace ns_NiBinaryStreamLoad_BSAnimNote_AnimNoteType

// @f4 0x141c482f0
namespace ns_NiBinaryStreamSave_BSAnimNote_AnimNoteType {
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
void NiBinaryStreamSave_BSAnimNote_AnimNoteType(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_BSAnimNote_AnimNoteType

// @f4 0x141c48320
namespace ns_NiStreamLoadBinary_BSAnimNote_AnimNoteType {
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

void NiStreamLoadBinary_BSAnimNote_AnimNoteType(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace ns_NiStreamLoadBinary_BSAnimNote_AnimNoteType

// @f4 0x141c48350
namespace ns_NiStreamSaveBinary_BSAnimNote_AnimNoteType {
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

void NiStreamSaveBinary_BSAnimNote_AnimNoteType(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_BSAnimNote_AnimNoteType

// @f4 0x141c48380
namespace ns_BSAnimNotes_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAnimNotes_dtor(void*, int);

void* BSAnimNotes_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSAnimNotes_dtor(apArg1, apArg2);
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
}   // namespace ns_BSAnimNotes_scalar_deleting_dtor

// @f4 0x141c483e0
namespace ns_BSAnimNotes_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSAnimNotes_ms_RTTI;

class BSAnimNotes {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSAnimNotes::GetRTTI() const
{
    return &BSAnimNotes_ms_RTTI;
}
}   // namespace ns_BSAnimNotes_GetRTTI

// @f4 0x142af1d50
namespace ns_init_BSAnimNote_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSAnimNote_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSAnimNote type by name.  src: STRING "BSAnimNote"
void init_BSAnimNote_ms_RTTI()
{
    NiRTTI_ctor(&BSAnimNote_ms_RTTI, "BSAnimNote", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSAnimNote_ms_RTTI

// @f4 0x142af1d70
namespace ns_init_BSAnimNotes_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSAnimNotes_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSAnimNotes type by name.  src: STRING "BSAnimNotes"
void init_BSAnimNotes_ms_RTTI()
{
    NiRTTI_ctor(&BSAnimNotes_ms_RTTI, "BSAnimNotes", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSAnimNotes_ms_RTTI
