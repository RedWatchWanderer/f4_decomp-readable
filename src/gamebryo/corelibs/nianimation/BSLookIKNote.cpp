// Functions of gamebryo/corelibs/nianimation/BSLookIKNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/NiBinaryStream.h"
#include "shared/VirtualObject.h"
#include "types/NiStream.h"

// @f4 0x141c48c00
namespace ns_BSLookIKNote_LoadBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSLookIKNote@@); the two fields this function streams
struct BSLookIKNote {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t fGain;  // 18
    uint32_t eState;  // 1C
};

void BSAnimNote_LoadBinary(BSLookIKNote* object, NiStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSLookIKNote) and RTTI. Streams the base part, then
// the fields at +0x18 and +0x1C.
void LoadBinary(BSLookIKNote* object, NiStream& stream)
{
    BSAnimNote_LoadBinary(object, stream);
    PairLoadBinary(stream, object->fGain);
    PairLoadBinary(stream, object->eState);
}
}   // namespace ns_BSLookIKNote_LoadBinary

// @f4 0x141c48c70
void BSAnimNote_LinkObject();

void BSLookIKNote_LinkObject(void)
{
    BSAnimNote_LinkObject();
    return;
}

// @f4 0x141c48c80
unsigned char BSAnimNote_RegisterStreamables();

bool BSLookIKNote_RegisterStreamables()
{
    unsigned char result = BSAnimNote_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c48ca0
namespace ns_BSLookIKNote_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSLookIKNote@@); the two fields this function streams
struct BSLookIKNote {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t fGain;  // 18
    uint32_t eState;  // 1C
};

void BSAnimNote_SaveBinary(BSLookIKNote* object, NiStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSLookIKNote) and RTTI. Streams the base part, then
// the fields at +0x18 and +0x1C.
void SaveBinary(BSLookIKNote* object, NiStream& stream)
{
    BSAnimNote_SaveBinary(object, stream);
    PairSaveBinary(stream, object->fGain);
    PairSaveBinary(stream, object->eState);
}
}   // namespace ns_BSLookIKNote_SaveBinary

// @f4 0x141c48e20
namespace ns_BSLookIKNote_CreateClone {
class NiCloningProcess;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: reasoned name for the allocator stored in the initialization buffer
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 0x141b94ee0
class NiObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

protected:
    NiObject() throw();

private:
    unsigned int refCount; // src: modding community
};

// src: PC_PDB_2019 0x141c47df0
class BSAnimNote : public NiObject
{
public:
    void CopyMembers(BSAnimNote* clone, NiCloningProcess& arCloneData);

protected:
    enum AnimNoteType
    {
        kLookIK = 2
    };

    explicit BSAnimNote(AnimNoteType type) : eType(type), fTime(0.0f) {}

private:
    AnimNoteType eType; // src: reasoned name from the note type passed to construction
    float fTime; // src: reasoned name for an animation note timestamp
};

// src: PC_PDB_2019 0x141c48e20
class BSLookIKNote : public BSAnimNote
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    BSLookIKNote() : BSAnimNote(kLookIK), fGain(0.0f), eState(kInactive) {}

private:
    enum LOOKIK_STATE
    {
        kInactive = 0 // src: reasoned name for the initial state
    };

    float fGain;
    LOOKIK_STATE eState;
};

// src: PC_PDB_2019 0x141c48e20
NiObject* BSLookIKNote::CreateClone(NiCloningProcess& arCloneData)
{
    BSLookIKNote* clone = new BSLookIKNote;
    BSAnimNote::CopyMembers(clone, arCloneData);
    clone->fGain = fGain;
    clone->eState = eState;
    return clone;
}
}   // namespace ns_BSLookIKNote_CreateClone

// @f4 0x141c48ed0
namespace ns_BSLookIKNote_CopyMembers {
struct BSLookIKNote;
struct Arg1;

struct BSLookIKNote
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int eState;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
};

void BSAnimNote_CopyMembers();

void BSLookIKNote::CopyMembers(Arg1* apArg1)
{
	BSAnimNote_CopyMembers();
	apArg1->u18 = u18;
	unsigned int u1c2 = eState;
	apArg1->u1c = u1c2;
}
}   // namespace ns_BSLookIKNote_CopyMembers

// @f4 0x141c48f10
namespace ns_BSLookIKNote_ctor_LOOKIK_STATE {
struct BSLookIKNote;

struct BSLookIKNote
{
	void** pVtable;
	char pad08[0x8];
	unsigned int eType;
	float fTime;
	float fGain;
	unsigned int eState;
};

extern void* BSLookIKNote_vftable[];
void NiObject_ctor();

BSLookIKNote* BSLookIKNote_ctor(BSLookIKNote* apThis, float afArg1, float afArg2, unsigned int auiArg3)
{
	NiObject_ctor();
	apThis->fTime = afArg1;
	apThis->pVtable = BSLookIKNote_vftable;
	apThis->fGain = afArg2;
	apThis->eType = 2;
	apThis->eState = (unsigned int)auiArg3;
	return apThis;
}
}   // namespace ns_BSLookIKNote_ctor_LOOKIK_STATE

// @f4 0x141c48f80
namespace ns_BSLookIKNote_ctor_float {
// The engine object base: a vftable pointer, a reference count, then padding.
// Its constructor is external; the decorated name binds to the game's base ctor.
class NiObject {
public:
    virtual void LinkObject(void* stream);
    virtual bool IsEqual(const NiObject* other);

protected:
    NiObject();

    unsigned int m_uiRefCount;
};

// src: RTTI (vftable ??_7BSLookIKNote@@6B@ and the constructor's own decorated name).
// A look-at animation note; the enum selects the note type, the float its duration.
class BSLookIKNote : public NiObject {
public:
    BSLookIKNote(float duration);

    virtual bool ParseTextKey(const void* textKey);
    virtual void LinkObject(void* stream);
    virtual bool IsEqual(const NiObject* other);

    unsigned int m_noteType;
    float m_duration;
    unsigned int m_targetIndex;
    unsigned int m_flags;
};

BSLookIKNote::BSLookIKNote(float duration)
    : m_noteType(2), m_duration(duration), m_targetIndex(0), m_flags(0)
{
}
}   // namespace ns_BSLookIKNote_ctor_float

// @f4 0x141c48fd0
namespace ns_BSLookIKNote_ctor {
class NiObject
{
protected:
    NiObject();
public:
    virtual ~NiObject();

    uint32_t m_uiRefCount;      // 0x08
};

class BSAnimNote : public NiObject
{
public:
    enum AnimNoteType { ANT_DEFAULT = 0, ANT_GRABIK = 1, ANT_LOOKIK = 2 };

    BSAnimNote(AnimNoteType aeType = ANT_DEFAULT) : eType(aeType), fTime(0.0f) {}

    AnimNoteType eType;         // 0x10
    float fTime;                // 0x14
};

class BSLookIKNote : public BSAnimNote
{
public:
    enum LOOKIK_STATE { LOOKIK_STATE_0 = 0 };

    BSLookIKNote();
    virtual ~BSLookIKNote();

    float fGain;                // 0x18
    LOOKIK_STATE eState;        // 0x1c
};

// src: PC_PDB_2019 0x141c48fd0
BSLookIKNote::BSLookIKNote() : BSAnimNote(ANT_LOOKIK), fGain(0.0f), eState(LOOKIK_STATE_0)
{
}
}   // namespace ns_BSLookIKNote_ctor

// @f4 0x141c49150
// Same code as 0x14019c020 (matched). Original name unknown.
void BSLookIKNote_CreateObject();

void CreateNS_BSLookIKNote_Create(void)
{
    BSLookIKNote_CreateObject();
    return;
}

// @f4 0x141c49160
namespace ns_NiBinaryStreamLoad_BSLookIKNote_LOOKIK_STATE {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t value, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_BSLookIKNote_LOOKIK_STATE(NiBinaryStream* object, uint64_t value, uint32_t count)
{
    object->m_uiAbsoluteCurrentPos += object->DoRead(value, (uint64_t)count << 2);
}
}   // namespace ns_NiBinaryStreamLoad_BSLookIKNote_LOOKIK_STATE

// @f4 0x141c49180
// The same machine code as NiBinaryStreamSave<uint>(NiBinaryStream&,uint*,uint) (0x140541140); the declarations below are named after that copy's types.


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
void NiBinaryStreamSave_BSLookIKNote_LOOKIK_STATE(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}

// @f4 0x141c491b0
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

void NiStreamLoadBinary_BSLookIKNote_LOOKIK_STATE(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}

// @f4 0x141c491e0
namespace ns_NiStreamSaveBinary_BSLookIKNote_LOOKIK_STATE {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_BSLookIKNote_LOOKIK_STATE(NiStream* object, void* context)
{
    VirtualObject* vo = object->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_BSLookIKNote_LOOKIK_STATE

// @f4 0x141c49220
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAnimNote_dtor(void*, int);

void* BSLookIKNote_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c49280
namespace ns_BSLookIKNote_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSLookIKNote_ms_RTTI;

class BSLookIKNote {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLookIKNote::GetRTTI() const
{
    return &BSLookIKNote_ms_RTTI;
}
}   // namespace ns_BSLookIKNote_GetRTTI

// @f4 0x142af1db0
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLookIKNote_ms_RTTI;
extern TypeInfo BSAnimNote_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLookIKNote type by name.  src: STRING "BSLookIKNote"
void init_BSLookIKNote_ms_RTTI()
{
    NiRTTI_ctor(&BSLookIKNote_ms_RTTI, "BSLookIKNote", &BSAnimNote_ms_RTTI);
}
