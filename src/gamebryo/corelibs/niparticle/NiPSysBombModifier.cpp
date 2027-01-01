// Functions of gamebryo/corelibs/niparticle/NiPSysBombModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <type_traits>
#include "shared/VirtualObject.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "types/NiRTTI.h"
#include "types/NiPSysBombModifier.h"
#include "types/NiStream.h"
#include "layout/NiBinaryStream.h"

// @f4 0x141c6a790  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:152
namespace ns_NiPSysBombModifier_CopyMembers {
struct NiPSysBombModifier;
struct Arg1;

struct NiPSysBombModifier
{
	char pad00[0x38];
	unsigned int m_kBombAxis_x;
	unsigned int m_kBombAxis_y;
	unsigned int m_kBombAxis_z;
	unsigned int m_fDecay;
	unsigned int m_fDeltaV;
	unsigned int m_eDecayType;
	unsigned int m_eSymmType;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x38];
	unsigned int m_kBombAxis_x;
	unsigned int m_kBombAxis_y;
	unsigned int m_kBombAxis_z;
	unsigned int m_fDecay;
	unsigned int m_fDeltaV;
	unsigned int m_eDecayType;
	unsigned int m_eSymmType;
};

void NiPSysModifier_CopyMembers();

void NiPSysBombModifier::CopyMembers(Arg1* pkDest)
{
	NiPSysModifier_CopyMembers();
	pkDest->m_kBombAxis_x = m_kBombAxis_x;
	pkDest->m_kBombAxis_y = m_kBombAxis_y;
	pkDest->m_kBombAxis_z = m_kBombAxis_z;
	pkDest->m_fDecay = m_fDecay;
	pkDest->m_fDeltaV = m_fDeltaV;
	pkDest->m_eDecayType = m_eDecayType;
	unsigned int u502 = m_eSymmType;
	pkDest->m_eSymmType = u502;
}
}   // namespace ns_NiPSysBombModifier_CopyMembers

// @f4 0x141c6a7e0  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:189
namespace ns_NiPSysBombModifier_LoadBinary {
// NiPSysBombModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the bomb object link, the axis, decay, delta-v and decay/symmetry types.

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
struct NiPSysBombModifier
{
	char pad00[0x38];
	NiPoint3 m_kBombAxis;      // +0x38
	float m_fDecay;            // +0x44
	float m_fDeltaV;           // +0x48
	uint32_t m_eDecayType;     // +0x4C
	uint32_t m_eSymmType;  // +0x50
};

void NiPSysModifier_LoadBinary(NiPSysBombModifier* self, NiStream* stream);

void NiPSysBombModifier_LoadBinary(NiPSysBombModifier* self, NiStream& kStream)
{
	NiPSysModifier_LoadBinary(self, &kStream);
	NiStream_ReadLinkID(&kStream);
	NiPoint3_LoadBinary(&self->m_kBombAxis, &kStream);
	StreamRead(&kStream, &self->m_fDecay, 4);
	StreamRead(&kStream, &self->m_fDeltaV, 4);
	StreamRead(&kStream, &self->m_eDecayType, 4);
	StreamRead(&kStream, &self->m_eSymmType, 4);
}
}   // namespace ns_NiPSysBombModifier_LoadBinary

// @f4 0x141c6a8a0  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:201
namespace ns_NiPSysBombModifier_LinkObject {
struct NiPSysBombModifier;

struct NiPSysBombModifier
{
	char pad00[0x30];
	unsigned __int64 m_pkBombObj;
};

unsigned __int64 NiPSysModifier_LinkObject();
unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

void NiPSysBombModifier_LinkObject(NiPSysBombModifier* apThis, unsigned __int64 kStream)
{
	unsigned __int64 linkObject = NiPSysModifier_LinkObject();
	unsigned __int64 v0 = linkObject;
	unsigned __int64 objectFromLinkID = NiStream_GetObjectFromLinkID(kStream);
	unsigned __int64 v1 = objectFromLinkID;
	apThis->m_pkBombObj = v1;
}
}   // namespace ns_NiPSysBombModifier_LinkObject

// @f4 0x141c6a8e0  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:208
void NiPSysModifier_RegisterStreamables();

void NiPSysBombModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141c6a8f0  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:213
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
class DispatchInterface_a4 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysBombModifier_SaveBinary(NiPSysBombModifier* self, NiStream* kStream)
{
    NiPSysModifier_SaveBinary();
    NiAVObject* value3 = self->m_pkBombObj;
    reinterpret_cast<DispatchInterface_24*>(kStream)->SaveLinkID(reinterpret_cast<uint64_t>(value3));
    NiPoint3_SaveBinary(reinterpret_cast<uint64_t>(&self->m_kBombAxis), kStream);
    layout::NiBinaryStream* value6 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkOstr);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_4a*>(value6)->Invoke(reinterpret_cast<uint64_t>(self) + 0x44, 4);
    value6->m_uiAbsoluteCurrentPos = (value6->m_uiAbsoluteCurrentPos + callResult4);
    layout::NiBinaryStream* value10 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkOstr);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_68*>(value10)->Invoke(reinterpret_cast<uint64_t>(self) + 0x48, 4);
    value10->m_uiAbsoluteCurrentPos = (value10->m_uiAbsoluteCurrentPos + callResult5);
    layout::NiBinaryStream* value14 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkOstr);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_86*>(value14)->Invoke(reinterpret_cast<uint64_t>(self) + 0x4c, 4);
    value14->m_uiAbsoluteCurrentPos = (value14->m_uiAbsoluteCurrentPos + callResult6);
    layout::NiBinaryStream* value18 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkOstr);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_a4*>(value18)->Invoke(reinterpret_cast<uint64_t>(self) + 0x50, 4);
    value18->m_uiAbsoluteCurrentPos = (value18->m_uiAbsoluteCurrentPos + callResult7);
    return callResult7;
}

// @f4 0x141c6ab60  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:30
namespace ns_NiPSysBombModifier_ctor_char {
class NiPSysModifier;

BSFixedString* BSFixedString_ctor_char(BSFixedString* str, const char* text);
void BSFixedString_dtor(BSFixedString* str) throw();
void NiPSysModifier_ctor_BSFixedString(NiPSysModifier* modifier, const BSFixedString& name, uint32_t order) throw();

struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

// The abstract particle-system modifier base; its constructor is out of line.
class __declspec(novtable) NiPSysModifier
{
public:
    NiPSysModifier(const char* name, uint32_t order)
    {
        BSFixedString fixedName;
        NiPSysModifier_ctor_BSFixedString(this, *BSFixedString_ctor_char(&fixedName, name), order);
        BSFixedString_dtor(&fixedName);
    }
    virtual ~NiPSysModifier();
    char modifierData[0x28];
};

class NiPSysBombModifier : public NiPSysModifier
{
public:
    enum DecayType {
        NONE,
        LINEAR,
        EXPONENTIAL
    };
    enum SymmType {
        SPHERICAL,
        CYLINDRICAL,
        PLANAR
    };

    NiPSysBombModifier(const char* name, NiAVObject* bombObject, NiPoint3 bombAxis, float decay, float deltaV,
                       DecayType decayType, SymmType symmType);
    virtual ~NiPSysBombModifier();

    NiAVObject* m_pkBombObj;
    NiPoint3 m_kBombAxis;
    float m_fDecay;
    float m_fDeltaV;
    DecayType m_eDecayType;
    SymmType m_eSymmType;
};

// src: RTTI (NiPSysBombModifier vtable); Gamebryo's ORDER_FORCE is 4000
NiPSysBombModifier::NiPSysBombModifier(const char* name, NiAVObject* bombObject, NiPoint3 bombAxis, float decay,
                                       float deltaV, DecayType decayType, SymmType symmType)
    : NiPSysModifier(name, 4000), m_pkBombObj(bombObject), m_kBombAxis(bombAxis), m_fDecay(decay), m_fDeltaV(deltaV),
      m_eDecayType(decayType), m_eSymmType(symmType)
{
}
}   // namespace ns_NiPSysBombModifier_ctor_char

// @f4 0x141c6b210  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:163
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object (no null test here), else keeps the original one.


void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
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
    CloneMap cloneMap;  // +0x08
};

struct Owner {
    char pad00[0x30];
    NiObject* m_pkBombObj;   // +0x30
};

void NiPSysBombModifier_ProcessClone(Owner* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner* dest = (Owner*)clone;
    NiObject* fieldClone;
    bool cloned = cloning->cloneMap.Lookup(self->m_pkBombObj, fieldClone);
    dest->m_pkBombObj = cloned ? fieldClone : self->m_pkBombObj;
}

// @f4 0x141c6b320  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:36
namespace ns_NiPSysBombModifier_ctor {
// The engine modifier constructor this type derives from.  src: reasoned name
extern "C" void NiPSysModifier_ctor(void* self);

// The vtable of NiPSysBombModifier.  src: RTTI
extern "C" char NiPSysBombModifier_vftable[];

// The unit-X components.  src: reasoned name
extern "C" const float NiPoint3_UNIT_X[];

// A particle-system bomb modifier.  src: reasoned name
struct NiPSysBombModifier {
    void* vtable;       // +0x00
    char pad08[0x28];   // +0x08
    NiAVObject* m_pkBombObj;       // +0x30
    float positionX;    // +0x38
    float m_kBombAxis_y;    // +0x3c
    float m_kBombAxis_z;    // +0x40
    float m_fDecay;       // +0x44
    float m_fDeltaV;     // +0x48
    int32_t m_eDecayType;  // +0x4c
    int32_t m_eSymmType;   // +0x50
};

// Builds a bomb modifier with its default position and no target.  src: reasoned name
NiPSysBombModifier* BuildBombModifier(NiPSysBombModifier* self)
{
    NiPSysModifier_ctor(self);
    self->vtable = NiPSysBombModifier_vftable;
    self->m_pkBombObj = NULL;
    float* position = &self->positionX;
    position[0] = NiPoint3_UNIT_X[0];
    position[1] = NiPoint3_UNIT_X[1];
    position[2] = NiPoint3_UNIT_X[2];
    self->m_fDecay = 0.0f;
    self->m_fDeltaV = 0.0f;
    self->m_eDecayType = 0;
    self->m_eSymmType = 0;
    return self;
}
}   // namespace ns_NiPSysBombModifier_ctor

// @f4 0x141c6b380  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:186
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysBombModifier_CreateObject();

void CreateNS_NiPSysBombModifier_Create(void)
{
    NiPSysBombModifier_CreateObject();
    return;
}

// @f4 0x141c6b390  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_NiPSysBombModifier_DecayType {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_NiPSysBombModifier_DecayType(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiPSysBombModifier_DecayType

// @f4 0x141c6b3b0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_NiPSysBombModifier_SymmType {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_NiPSysBombModifier_SymmType(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiPSysBombModifier_SymmType

// @f4 0x141c6b3d0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
namespace ns_NiBinaryStreamSaveEnum_NiPSysBombModifier_DecayType {
struct NiBinaryStream {
    typedef size_t (*Transfer)(NiBinaryStream*, void*, size_t);

    const Transfer* dispatch;
    size_t m_uiAbsoluteCurrentPos;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(NiBinaryStream* os, void* value)
{
    const size_t transferred = os->dispatch[6](os, value, 4);
    os->m_uiAbsoluteCurrentPos += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiPSysBombModifier_DecayType

// @f4 0x141c6b3f0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
namespace ns_NiBinaryStreamSaveEnum_NiPSysBombModifier_SymmType {
struct NiBinaryStream {
    typedef size_t (*Transfer)(NiBinaryStream*, void*, size_t);

    const Transfer* dispatch;
    size_t m_uiAbsoluteCurrentPos;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(NiBinaryStream* os, void* value)
{
    const size_t transferred = os->dispatch[6](os, value, 4);
    os->m_uiAbsoluteCurrentPos += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiPSysBombModifier_SymmType

// @f4 0x141c6b410  gamebryo/corelibs/nimain/NiStream.inl:42
struct DataStream {
    virtual ~DataStream();
    virtual bool IsOpen() const;
    virtual bool Seek(size_t position);
    virtual size_t GetLength() const;
    virtual void Flush();
    virtual size_t Read(void* buffer, uint32_t bytes);

    size_t m_uiAbsoluteCurrentPos;
};

struct DataReader {
    std::aligned_storage<0x398, 8>::type readerState;
    DataStream* m_pkIstr;

    void NiStreamLoadEnum_NiPSysBombModifier_DecayType(uint32_t* value);
};

void DataReader::NiStreamLoadEnum_NiPSysBombModifier_DecayType(uint32_t* value)
{
    DataStream* input = m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(value, sizeof(*value));
}

// @f4 0x141c6b440  gamebryo/corelibs/nimain/NiStream.inl:42
// A data stream that reads through a virtual function and tracks its position.
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct Reader {
    uint8_t unk000[0x398];
    Stream* m_pkIstr;

    void NiStreamLoadEnum_NiPSysBombModifier_SymmType(void* value);
};

// Reads a 4-byte value from the stream and advances its position by the amount read.
void Reader::NiStreamLoadEnum_NiPSysBombModifier_SymmType(void* value)
{
    Stream* source = m_pkIstr;
    source->m_uiAbsoluteCurrentPos += source->Read(value, 4);
}

// @f4 0x141c6b470  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_NiPSysBombModifier_DecayType {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveEnum_NiPSysBombModifier_DecayType(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiPSysBombModifier_DecayType

// @f4 0x141c6b4a0  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_NiPSysBombModifier_SymmType {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveEnum_NiPSysBombModifier_SymmType(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiPSysBombModifier_SymmType

// @f4 0x141c6b4e0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysBombModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c6b540  gamebryo/corelibs/niparticle/NiPSysBombModifier.h:26
namespace ns_NiPSysBombModifier_GetRTTI {
extern const NiRTTI NiPSysBombModifier_ms_RTTI;

class NiPSysBombModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysBombModifier::GetRTTI() const
{
    return &NiPSysBombModifier_ms_RTTI;
}
}   // namespace ns_NiPSysBombModifier_GetRTTI

// @f4 0x142af2f80  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysBombModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBombModifier type by name.  src: STRING "NiPSysBombModifier"
void init_NiPSysBombModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysBombModifier_ms_RTTI, "NiPSysBombModifier", &NiPSysModifier_ms_RTTI);
}
