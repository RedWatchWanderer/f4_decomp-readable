// Functions of gamebryo/corelibs/niparticle/NiPSysDragModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "NiObject.h"
#include <stddef.h>
#include "BSTArray.h"
#include "NiAVObject.h"
#include "types/NiRTTI.h"
#include "types/NiCloningProcess.h"
#include "types/NiPSysDragModifier.h"
#include "types/NiStream.h"
#include "layout/NiBinaryStream.h"

// @f4 0x141c6ef50  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:129
namespace ns_NiPSysDragModifier_CreateClone {
// NiPSysDragModifier::CreateClone (vtable slot 26): makes a new modifier on
// the game heap (memory context 0x3E), copies the base modifier members, then
// copies the drag direction, percentage, range and range falloff.

extern __declspec(thread) uint32_t etMemContextS;



struct NiPSysDragModifier
{
	void* vtbl;
	char pad08[0x30];
	NiPoint3 m_kDragAxis;  // +0x38
	float m_fPercentage;               // +0x44
	float m_fRange;                    // +0x48
	float m_fFalloff;             // +0x4C
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysDragModifier* NiPSysDragModifier_ctor(void* memory);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysDragModifier_CreateClone
{
	explicit ContextSave_NiPSysDragModifier_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysDragModifier_CreateClone(NiPSysDragModifier* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysDragModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysDragModifier), 0, false);
	NiPSysDragModifier* pkObject;
	if (memory)
		pkObject = NiPSysDragModifier_ctor(memory);
	else
		pkObject = 0;
	NiPSysModifier_CopyMembers(self, pkObject, &kCloning);
	pkObject->m_kDragAxis = self->m_kDragAxis;
	pkObject->m_fPercentage = self->m_fPercentage;
	pkObject->m_fRange = self->m_fRange;
	pkObject->m_fFalloff = self->m_fFalloff;
	save.Restore();
	return (NiObject*)pkObject;
}
}   // namespace ns_NiPSysDragModifier_CreateClone

// @f4 0x141c6f040  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:133
namespace ns_NiPSysDragModifier_CopyMembers {
struct NiPSysDragModifier;
struct Arg1;

struct NiPSysDragModifier
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int m_fFalloff;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
};

void NiPSysModifier_CopyMembers();

void NiPSysDragModifier::CopyMembers(Arg1* pkDest)
{
	NiPSysModifier_CopyMembers();
	pkDest->u38 = u38;
	pkDest->u3c = u3c;
	pkDest->u40 = u40;
	pkDest->u44 = u44;
	pkDest->u48 = u48;
	unsigned int u4c2 = m_fFalloff;
	pkDest->u4c = u4c2;
}
}   // namespace ns_NiPSysDragModifier_CopyMembers

// @f4 0x141c6f090  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:173
namespace ns_NiPSysDragModifier_LoadBinary {
// NiPSysDragModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the drag object link, the drag axis, percentage, range and falloff.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t m_uiAbsoluteCurrentPos;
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
	s->m_uiAbsoluteCurrentPos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysDragModifier
{
	char pad00[0x38];
	NiPoint3 m_kDragAxis;  // +0x38
	float m_fPercentage;   // +0x44
	float m_fRange;        // +0x48
	float m_fFalloff; // +0x4C
};

void NiPSysModifier_LoadBinary(NiPSysDragModifier* self, NiStream* stream);

void NiPSysDragModifier_LoadBinary(NiPSysDragModifier* self, NiStream& kStream)
{
	NiPSysModifier_LoadBinary(self, &kStream);
	NiStream_ReadLinkID(&kStream);
	NiPoint3_LoadBinary(&self->m_kDragAxis, &kStream);
	StreamRead(&kStream, &self->m_fPercentage, 4);
	StreamRead(&kStream, &self->m_fRange, 4);
	StreamRead(&kStream, &self->m_fFalloff, 4);
}
}   // namespace ns_NiPSysDragModifier_LoadBinary

// @f4 0x141c6f130  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:185
namespace ns_NiPSysDragModifier_LinkObject {
struct NiPSysDragModifier;

struct NiPSysDragModifier
{
	char pad00[0x30];
	unsigned __int64 m_pkDragObj;
};

unsigned __int64 NiPSysModifier_LinkObject();
unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

void NiPSysDragModifier_LinkObject(NiPSysDragModifier* apThis, unsigned __int64 kStream)
{
	unsigned __int64 linkObject = NiPSysModifier_LinkObject();
	unsigned __int64 v0 = linkObject;
	unsigned __int64 objectFromLinkID = NiStream_GetObjectFromLinkID(kStream);
	unsigned __int64 v1 = objectFromLinkID;
	apThis->m_pkDragObj = v1;
}
}   // namespace ns_NiPSysDragModifier_LinkObject

// @f4 0x141c6f170  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:192
void NiPSysModifier_RegisterStreamables();

void NiPSysDragModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141c6f180  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:197
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void SaveLinkID(uint64_t) = 0;
};
uint64_t NiPoint3_SaveBinary(uint64_t, NiStream*);
class DispatchInterface_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_68 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_86 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysDragModifier_SaveBinary(NiPSysDragModifier* self, NiStream* kStream)
{
    NiPSysModifier_SaveBinary();
    NiAVObject* value3 = self->m_pkDragObj;
    reinterpret_cast<DispatchInterface_24*>(kStream)->SaveLinkID(reinterpret_cast<uint64_t>(value3));
    NiPoint3_SaveBinary(reinterpret_cast<uint64_t>(&self->m_kDragAxis), kStream);
    layout::NiBinaryStream* value6 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkOstr);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_4a*>(value6)->Invoke(reinterpret_cast<uint64_t>(self) + 0x44, 4);
    value6->m_uiAbsoluteCurrentPos = (value6->m_uiAbsoluteCurrentPos + callResult4);
    layout::NiBinaryStream* value10 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkOstr);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_68*>(value10)->Invoke(reinterpret_cast<uint64_t>(self) + 0x48, 4);
    value10->m_uiAbsoluteCurrentPos = (value10->m_uiAbsoluteCurrentPos + callResult5);
    layout::NiBinaryStream* value14 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkOstr);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_86*>(value14)->Invoke(reinterpret_cast<uint64_t>(self) + 0x4c, 4);
    value14->m_uiAbsoluteCurrentPos = (value14->m_uiAbsoluteCurrentPos + callResult6);
    return callResult6;
}

// @f4 0x141c6f380  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:30
namespace ns_NiPSysDragModifier_ctor_char {
extern char NiPSysDragModifier_vftable[];

struct NiPoint3 {
    float x;
    float y;
    float z;
};

struct NiPSysDragModifier {
    void* vtbl;
    uint8_t pad8[0x28];
    void* m_pkDragObj;
    float m_kDragAxis[3];
    float m_fPercentage;
    float m_fRange;
    float m_fFalloff;
};

void* BSFixedString_ctor_char(void* buf, const char* s);
void BSFixedString_dtor(void* buf);
void* NiPSysModifier_ctor_BSFixedString(void* self, void* name, uint32_t order);

NiPSysDragModifier* NiPSysDragModifier_ctor_char(NiPSysDragModifier* self, const char* pcName, NiAVObject* pkDragObj, const NiPoint3* kDragAxis, float fPercentage, float fRange, float fFalloff)
{
    void* s;
    NiPSysModifier_ctor_BSFixedString(self, BSFixedString_ctor_char(&s, pcName), 0xfa0);
    BSFixedString_dtor(&s);
    self->m_pkDragObj = pkDragObj;
    ((void**)self)[0] = NiPSysDragModifier_vftable;
    self->m_kDragAxis[0] = kDragAxis->x;
    self->m_kDragAxis[1] = kDragAxis->y;
    self->m_kDragAxis[2] = kDragAxis->z;
    self->m_fPercentage = fPercentage;
    self->m_fRange = fRange;
    self->m_fFalloff = fFalloff;
    return self;
}
}   // namespace ns_NiPSysDragModifier_ctor_char

// @f4 0x141c6f8b0  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:143
namespace ns_NiPSysDragModifier_ProcessClone {
// NiPSysDragModifier::ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysDragModifier {
    char pad00[0x30];
    NiObject* m_pkDragObj; // +0x30
};

void NiPSysDragModifier_ProcessClone(NiPSysDragModifier* self, NiCloningProcess& kCloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiPSysDragModifier* dest = (NiPSysDragModifier*)clone;
    if (self->m_pkDragObj) {
        NiObject* fieldClone;
        bool cloned = kCloning.cloneMap.Lookup(self->m_pkDragObj, fieldClone);
        dest->m_pkDragObj = cloned ? fieldClone : self->m_pkDragObj;
    }
}
}   // namespace ns_NiPSysDragModifier_ProcessClone

// @f4 0x141c6f9c0  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:36
namespace ns_NiPSysDragModifier_ctor {
// src: RTTI
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_UNIT_X; // the default drag axis

class NiPSysDragModifier;

void NiPSysModifier_ctor(NiPSysDragModifier* modifier); // base class constructor

// The intermediate base: its inline constructor clears the pointer at 0x30.
class NiPSysModifierBase
{
public:
    NiPSysModifierBase() : unk30(NULL) {}
    virtual ~NiPSysModifierBase() {}

    uint8_t unk08[0x28];
    void*   unk30; // 0x30
};

// src: RTTI
class NiPSysDragModifier : public NiPSysModifierBase
{
public:
    NiPSysDragModifier() : m_kDragAxis(NiPoint3_UNIT_X), m_fPercentage(0.05f), m_fRange(3.402823466e+38f), m_fFalloff(3.402823466e+38f) {}
    virtual ~NiPSysDragModifier() {}

    NiPSysDragModifier* NiPSysDragModifier_ctor();

    NiPoint3 m_kDragAxis;     // 0x38
    float    m_fPercentage;   // 0x44
    float    m_fRange;        // 0x48
    float    m_fFalloff; // 0x4C
};

// Constructor: the base, then the default drag settings.
NiPSysDragModifier* NiPSysDragModifier::NiPSysDragModifier_ctor()
{
    NiPSysModifier_ctor(this);
    this->NiPSysDragModifier::NiPSysDragModifier();
    return this;
}
}   // namespace ns_NiPSysDragModifier_ctor

// @f4 0x141c6fa30  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:170
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysDragModifier_CreateObject();

void CreateNS_NiPSysDragModifier_Create(void)
{
    NiPSysDragModifier_CreateObject();
    return;
}

// @f4 0x141c6fa50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysDragModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c6fab0  gamebryo/corelibs/niparticle/NiPSysDragModifier.h:28
namespace ns_NiPSysDragModifier_GetRTTI {
extern const NiRTTI NiPSysDragModifier_ms_RTTI;

class NiPSysDragModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysDragModifier::GetRTTI() const
{
    return &NiPSysDragModifier_ms_RTTI;
}
}   // namespace ns_NiPSysDragModifier_GetRTTI

// @f4 0x142af3220  gamebryo/corelibs/niparticle/NiPSysDragModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysDragModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysDragModifier type by name.  src: STRING "NiPSysDragModifier"
void init_NiPSysDragModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysDragModifier_ms_RTTI, "NiPSysDragModifier", &NiPSysModifier_ms_RTTI);
}
