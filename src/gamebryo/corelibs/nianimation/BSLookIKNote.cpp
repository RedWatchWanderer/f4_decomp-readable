// Functions of gamebryo/corelibs/nianimation/BSLookIKNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NewOverloads.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/NiBinaryStream.h"
#include "shared/VirtualObject.h"
#include "types/NiStream.h"
#include "types/BSLookIKNote.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"

// @f4 0x141c48c00  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:87
namespace ns_BSLookIKNote_LoadBinary {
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
    input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->Write(&value, sizeof(T));
}


void BSAnimNote_LoadBinary(BSLookIKNote* object, NiStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSLookIKNote) and RTTI. Streams the base part, then
// the fields at +0x18 and +0x1C.
void LoadBinary(BSLookIKNote* object, NiStream& arStream)
{
    BSAnimNote_LoadBinary(object, arStream);
    PairLoadBinary(arStream, object->fGain);
    PairLoadBinary(arStream, object->eState);
}
}   // namespace ns_BSLookIKNote_LoadBinary

// @f4 0x141c48c70  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:99
void BSAnimNote_LinkObject();

void BSLookIKNote_LinkObject(void)
{
    BSAnimNote_LinkObject();
}

// @f4 0x141c48c80  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:111
unsigned char BSAnimNote_RegisterStreamables();

bool BSLookIKNote_RegisterStreamables()
{
    unsigned char result = BSAnimNote_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c48ca0  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:125
namespace ns_BSLookIKNote_SaveBinary {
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
    input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->Write(&value, sizeof(T));
}


void BSAnimNote_SaveBinary(BSLookIKNote* object, NiStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSLookIKNote) and RTTI. Streams the base part, then
// the fields at +0x18 and +0x1C.
void SaveBinary(BSLookIKNote* object, NiStream& arStream)
{
    BSAnimNote_SaveBinary(object, arStream);
    PairSaveBinary(arStream, object->fGain);
    PairSaveBinary(arStream, object->eState);
}
}   // namespace ns_BSLookIKNote_SaveBinary

// @f4 0x141c48e20  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:59
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class NiCloningProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiSwitchNode;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
namespace ns_BSLookIKNote_CreateClone {

// src: PC_PDB_2019 0x141b0efd0

// src: PC_PDB_2019 0x141b94ee0
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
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
    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess&);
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
    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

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
    BSLookIKNote* pkCtlr = new BSLookIKNote;
    BSAnimNote::CopyMembers(pkCtlr, arCloneData);
    pkCtlr->fGain = fGain;
    pkCtlr->eState = eState;
    return pkCtlr;
}
}   // namespace ns_BSLookIKNote_CreateClone

// @f4 0x141c48ed0  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:71
namespace ns_BSLookIKNote_CopyMembers {
struct BSLookIKNote;
struct Arg1;

struct BSLookIKNote
{
	char pad00[0x18];
	float fGain;
	unsigned int eState;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x18];
	float fGain;
	unsigned int eState;
};

void BSAnimNote_CopyMembers();

void BSLookIKNote::CopyMembers(Arg1* pDest)
{
	BSAnimNote_CopyMembers();
	pDest->fGain = fGain;
	unsigned int u1c2 = eState;
	pDest->eState = u1c2;
}
}   // namespace ns_BSLookIKNote_CopyMembers

// @f4 0x141c48f10  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:36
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

BSLookIKNote* BSLookIKNote_ctor(BSLookIKNote* apThis, float afTime, float afGain, unsigned int aeState)
{
	NiObject_ctor();
	apThis->fTime = afTime;
	apThis->pVtable = BSLookIKNote_vftable;
	apThis->fGain = afGain;
	apThis->eType = BSAnimNote::BS_ANT_LOOKIK;
	apThis->eState = aeState;
	return apThis;
}
}   // namespace ns_BSLookIKNote_ctor_LOOKIK_STATE

// @f4 0x141c48f80  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:41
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

    unsigned int eType;
    float fTime;
    float fGain;
    unsigned int eState;
};

BSLookIKNote::BSLookIKNote(float afTime)
    : eType(2), fTime(afTime), fGain(0), eState(0)
{
}
}   // namespace ns_BSLookIKNote_ctor_float

// @f4 0x141c48fd0  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:46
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

// @f4 0x141c49150  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:51
// Same code as 0x14019c020 (matched). Original: CreateNS_BSLookIKNote::Create
void BSLookIKNote_CreateObject();

void CreateNS_BSLookIKNote_Create(void)
{
    BSLookIKNote_CreateObject();
}

// @f4 0x141c49160  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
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
    uint64_t Read(uint64_t apBuffer, uint64_t auiBytes)
    {
        const uint64_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

void NiBinaryStreamLoad_BSLookIKNote_LOOKIK_STATE(NiBinaryStream* is, uint64_t apValue, uint32_t auiNumEls)
{
    is->Read(apValue, (uint64_t)auiNumEls << 2);
}
}   // namespace ns_NiBinaryStreamLoad_BSLookIKNote_LOOKIK_STATE

// @f4 0x141c49180  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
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
void NiBinaryStreamSave_BSLookIKNote_LOOKIK_STATE(NiBinaryStream& os, uint32_t* pValue, uint32_t uiNumEls)
{
    uint32_t elementSize = sizeof(uint32_t);
    os.Write(pValue, uiNumEls * elementSize);
}

// @f4 0x141c491b0  gamebryo/corelibs/nimain/NiStream.inl:22
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 DoRead(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadBinary_BSLookIKNote_LOOKIK_STATE(NiStream* apThis, void* value)
{
	Stream* pStream = reinterpret_cast<Stream*>(apThis->m_pkIstr);
	pStream->iPos += pStream->DoRead(value, 4);
}

// @f4 0x141c491e0  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_BSLookIKNote_LOOKIK_STATE {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_BSLookIKNote_LOOKIK_STATE(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->DoWrite(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_BSLookIKNote_LOOKIK_STATE

// @f4 0x141c49220
void BSAnimNote_dtor(void*, int);

void* BSLookIKNote_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSAnimNote_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator delete(apArg1);
    }
    return apArg1;
}

// @f4 0x141c49280  gamebryo/corelibs/nianimation/BSLookIKNote.h:32
namespace ns_BSLookIKNote_GetRTTI {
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

// @f4 0x142af1db0  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:29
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
