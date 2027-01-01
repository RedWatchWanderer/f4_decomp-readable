// Functions of gamebryo/corelibs/niparticle/NiPSysFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/FixedString.h"
#include "NiObject.h"
#include "types/NiRTTI.h"

// @f4 0x141c802f0  gamebryo/corelibs/niparticle/NiPSysFieldModifier.cpp:47
namespace ns_NiPSysFieldModifier_CopyMembers {
struct NiPSysFieldModifier;
struct Arg1;

struct NiPSysFieldModifier
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned int u38;
	unsigned int u3c;
	unsigned char u40;
	char pad41[0x3];
	unsigned int u44;
	unsigned int m_fMaxDistanceSqr;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x30];
	unsigned __int64 m_pkFieldObj;
	unsigned int m_fMagnitude;
	unsigned int m_fAttenuation;
	unsigned char m_bUseMaxDistance;
	char pad41[0x3];
	unsigned int m_fMaxDistance;
	unsigned int m_fMaxDistanceSqr;
};

void NiPSysModifier_CopyMembers();

void NiPSysFieldModifier::CopyMembers(Arg1* pkDest)
{
	NiPSysModifier_CopyMembers();
	pkDest->m_pkFieldObj = u30;
	pkDest->m_fMagnitude = u38;
	pkDest->m_fAttenuation = u3c;
	pkDest->m_bUseMaxDistance = (unsigned char)u40;
	pkDest->m_fMaxDistance = u44;
	unsigned int u482 = m_fMaxDistanceSqr;
	pkDest->m_fMaxDistanceSqr = u482;
}
}   // namespace ns_NiPSysFieldModifier_CopyMembers

// @f4 0x141c80340  gamebryo/corelibs/niparticle/NiPSysFieldModifier.cpp:87
namespace ns_NiPSysFieldModifier_LoadBinary {
// NiPSysFieldModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the field object link, magnitude, attenuation and max distance, and
// keeps the squared max distance.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t m_uiAbsoluteCurrentPos;
    size_t Read(void* apBuffer, size_t auiBytes)
    {
        const size_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

struct NiStream
{
	char pad000[0x200];
	uint32_t m_uiNifFileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* m_pkIstr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->m_pkIstr;
	s->Read(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysFieldModifier
{
	char pad00[0x38];
	float m_fMagnitude;        // +0x38
	float m_fAttenuation;      // +0x3C
	bool m_bUseMaxDistance;    // +0x40
	char pad41[3];
	float m_fMaxDistance;      // +0x44
	float m_fMaxDistanceSqr;   // +0x48
};

void NiPSysModifier_LoadBinary(NiPSysFieldModifier* self, NiStream* stream);

void NiPSysFieldModifier_LoadBinary(NiPSysFieldModifier* self, NiStream& kStream)
{
	NiPSysModifier_LoadBinary(self, &kStream);
	NiStream_ReadLinkID(&kStream);
	StreamRead(&kStream, &self->m_fMagnitude, 4);
	StreamRead(&kStream, &self->m_fAttenuation, 4);
	char value;
	StreamRead(&kStream, &value, 1);
	self->m_bUseMaxDistance = value != 0;
	StreamRead(&kStream, &self->m_fMaxDistance, 4);
	self->m_fMaxDistanceSqr = self->m_fMaxDistance * self->m_fMaxDistance;
}
}   // namespace ns_NiPSysFieldModifier_LoadBinary

// @f4 0x141c80410  gamebryo/corelibs/niparticle/NiPSysFieldModifier.cpp:103
namespace ns_NiPSysFieldModifier_LinkObject {
struct NiPSysFieldModifier;

struct NiPSysFieldModifier
{
	char pad00[0x30];
	unsigned __int64 m_pkFieldObj;
};

unsigned __int64 NiPSysModifier_LinkObject();
unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

void NiPSysFieldModifier_LinkObject(NiPSysFieldModifier* apThis, unsigned __int64 kStream)
{
	unsigned __int64 linkObject = NiPSysModifier_LinkObject();
	unsigned __int64 v0 = linkObject;
	unsigned __int64 objectFromLinkID = NiStream_GetObjectFromLinkID(kStream);
	unsigned __int64 v1 = objectFromLinkID;
	apThis->m_pkFieldObj = v1;
}
}   // namespace ns_NiPSysFieldModifier_LinkObject

// @f4 0x141c80450  gamebryo/corelibs/niparticle/NiPSysFieldModifier.cpp:110
void NiPSysModifier_RegisterStreamables();

void NiPSysFieldModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141c80460  gamebryo/corelibs/niparticle/NiPSysFieldModifier.cpp:115
namespace ns_NiPSysFieldModifier_SaveBinary {
// src: modding community (NiBinaryStream: Write in slot 6, absolute position at 0x08)
class NiBinaryStream
{
public:
    virtual void     Unk00();
    virtual void     Unk01();
    virtual void     Seek();
    virtual void     GetPosition();
    virtual void     GetBufferInfo();
    virtual void     DoRead();
    virtual uint64_t DoWrite(const void* buffer, uint32_t bytes); // slot 6

    uint64_t m_uiAbsoluteCurrentPos; // 0x08
    uint64_t Write(const void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoWrite(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// Writes one value and advances the stream's position.
template <class T>
inline void SaveBinary(NiBinaryStream* stream, const T& value)
{
    stream->Write(&value, sizeof(T));
}

// src: modding community (NiStream: SaveLinkID in slot 11, the output stream at 0x3A0)
class NiStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID(void* object); // slot 11

    uint8_t         unk008[0x398];
    NiBinaryStream* m_pkOstr; // 0x3A0
};

// src: RTTI
class NiAVObject;
class NiPSysFieldModifier
{
public:
    void LocalSaveBinary(NiStream& stream);

    uint8_t unk00[0x30];
    NiAVObject*   m_pkFieldObj;  // 0x30
    float   m_fMagnitude;    // 0x38
    float   m_fAttenuation;  // 0x3C
    bool    m_bUseMaxDistance; // 0x40
    uint8_t unk41[3];
    float   m_fMaxDistance;  // 0x44
};

void NiPSysModifier_SaveBinary(NiPSysFieldModifier* modifier, NiStream* stream); // NiPSysModifier::SaveBinary

// Virtual slot 30 (SaveBinary): the base part, the field object link, then the field settings.
void NiPSysFieldModifier::LocalSaveBinary(NiStream& kStream)
{
    NiPSysModifier_SaveBinary(this, &kStream);
    kStream.SaveLinkID(m_pkFieldObj);
    SaveBinary(kStream.m_pkOstr, m_fMagnitude);
    SaveBinary(kStream.m_pkOstr, m_fAttenuation);
    uint8_t kBool = m_bUseMaxDistance;
    SaveBinary(kStream.m_pkOstr, kBool);
    SaveBinary(kStream.m_pkOstr, m_fMaxDistance);
}
}   // namespace ns_NiPSysFieldModifier_SaveBinary

// @f4 0x141c805c0  gamebryo/corelibs/niparticle/NiPSysFieldModifier.cpp:30
namespace ns_NiPSysFieldModifier_ctor_char {

struct SceneObject;
class NiPSysFieldModifier;

FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_dtor(FixedString* string);
void NiPSysModifier_ctor_BSFixedString(NiPSysFieldModifier* modifier, const FixedString* name, uint32_t order);

class NiPSysFieldModifier
{
public:
    virtual ~NiPSysFieldModifier();

    NiPSysFieldModifier(SceneObject* object, float strength, float falloff, bool limited, float radius)
        : m_pkFieldObj(object), m_fMagnitude(strength), m_fAttenuation(falloff),
          m_bUseMaxDistance(limited), m_fMaxDistance(radius), m_fMaxDistanceSqr(radius * radius)
    {
    }

    NiPSysFieldModifier* NiPSysFieldModifier_ctor_char(const char* name, SceneObject* object, float strength,
                                     float falloff, bool limited, float radius);

private:
    FixedString name;
    uint32_t order;
    void* particleSystem;
    bool active;
    void* modifierState;
    SceneObject* m_pkFieldObj;
    float m_fMagnitude;
    float m_fAttenuation;
    bool m_bUseMaxDistance;
    float m_fMaxDistance;
    float m_fMaxDistanceSqr;
};

NiPSysFieldModifier* NiPSysFieldModifier::NiPSysFieldModifier_ctor_char(
    const char* pcName, SceneObject* pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance)
{
    FixedString fieldName;
    NiPSysModifier_ctor_BSFixedString(this, BSFixedString_ctor_char(&fieldName, pcName), 4000);
    BSFixedString_dtor(&fieldName);
    this->NiPSysFieldModifier::NiPSysFieldModifier(pkFieldObj, fMagnitude, fAttenuation, bUseMaxDistance, fMaxDistance);
    return this;
}
}   // namespace ns_NiPSysFieldModifier_ctor_char

// @f4 0x141c80650  gamebryo/corelibs/niparticle/NiPSysFieldModifier.cpp:59
namespace ns_NiPSysFieldModifier_ProcessClone {
// NiPSysFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.


void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct NiCloningProcess_TableType_NiObject_ptr_NiObject_ptr {
    struct Entry {
        NiObject* Key;
        NiObject* Value;
        Entry* pNext;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (pTable) {
            Entry* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == k) {
                        result = e;
                        break;
                    }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->Value;
        return ok;
    }

    uint32_t pad00;
    uint32_t uiSize;  // +0x04
    uint64_t pad08;
    Entry* pTerminator;    // +0x10
    uint64_t pad18;
    Entry* pTable;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    NiCloningProcess_TableType_NiObject_ptr_NiObject_ptr cloneMap;  // +0x08
};

struct NiPSysFieldModifier {
    char pad00[0x30];
    NiObject* m_pkFieldObj; // +0x30
};

void NiPSysFieldModifier_ProcessClone(NiPSysFieldModifier* self, NiCloningProcess& kCloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiPSysFieldModifier* dest = (NiPSysFieldModifier*)clone;
    if (self->m_pkFieldObj) {
        NiObject* fieldClone;
        bool cloned = kCloning.cloneMap.Lookup(self->m_pkFieldObj, fieldClone);
        dest->m_pkFieldObj = cloned ? fieldClone : self->m_pkFieldObj;
    }
}
}   // namespace ns_NiPSysFieldModifier_ProcessClone

// @f4 0x141c80760  gamebryo/corelibs/niparticle/NiPSysFieldModifier.cpp:37
namespace ns_NiPSysFieldModifier_ctor {
#pragma pack(push, 1)
struct NiPSysFieldModifier
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 m_pkFieldObj;
	unsigned __int64 u38;
	unsigned char m_bUseMaxDistance;
	char pad41[0x3];
	unsigned __int64 u44;
};
#pragma pack(pop)
void NiPSysModifier_ctor(NiPSysFieldModifier* apThis);
extern void* NiPSysFieldModifier_vftable[];

NiPSysFieldModifier* NiPSysFieldModifier_ctor(NiPSysFieldModifier* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = NiPSysFieldModifier_vftable;
	apThis->m_pkFieldObj = 0;
	apThis->u38 = 0;
	apThis->m_bUseMaxDistance = 0;
	apThis->u44 = 0;
	return apThis;
}
}   // namespace ns_NiPSysFieldModifier_ctor

// @f4 0x141c807a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysFieldModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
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

// @f4 0x141c80800  gamebryo/corelibs/niparticle/NiPSysFieldModifier.h:28
namespace ns_NiPSysFieldModifier_GetRTTI {
extern const NiRTTI NiPSysFieldModifier_ms_RTTI;

class NiPSysFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldModifier::GetRTTI() const
{
    return &NiPSysFieldModifier_ms_RTTI;
}
}   // namespace ns_NiPSysFieldModifier_GetRTTI

// @f4 0x142af40e0  gamebryo/corelibs/niparticle/NiPSysFieldModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysFieldModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysFieldModifier type by name.  src: STRING "NiPSysFieldModifier"
void init_NiPSysFieldModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysFieldModifier_ms_RTTI, "NiPSysFieldModifier", &NiPSysModifier_ms_RTTI);
}
