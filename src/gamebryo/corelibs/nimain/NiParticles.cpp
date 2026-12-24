// Functions of gamebryo/corelibs/nimain/NiParticles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <stddef.h>
#include "NiRefObject.h"
#include "NiObject.h"
#include <xmmintrin.h>

// @f4 0x141bb6a10
namespace ns_NiParticles_CopyMembers {
uint64_t BSGeometry_CopyMembers();
class DispatchInterface141bb6a10_7f {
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
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t BSGeometry_SetRendererData(uint64_t, uint64_t);
class DispatchInterface141bb6a10_63 {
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
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t IRendererResourceManager_pInstance;

void NiParticles_CopyMembers(uint64_t arg1, uint64_t arg2)
{
    BSGeometry_CopyMembers();
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0x168);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x148);
    *reinterpret_cast<uint16_t*>(arg2 + 0x168) = static_cast<uint16_t>(static_cast<uint32_t>(value2));
    const uint16_t value5 = *reinterpret_cast<const uint16_t*>(arg1 + 0x16a);
    *reinterpret_cast<uint16_t*>(arg2 + 0x16a) = static_cast<uint16_t>(static_cast<uint32_t>(value5));
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(arg1 + 0x16c);
    *reinterpret_cast<uint16_t*>(arg2 + 0x16c) = static_cast<uint16_t>(static_cast<uint32_t>(value7));
    const uint16_t value9 = *reinterpret_cast<const uint16_t*>(arg1 + 0x16e);
    *reinterpret_cast<uint16_t*>(arg2 + 0x16e) = static_cast<uint16_t>(static_cast<uint32_t>(value9));
    if (value3 == 0) {
        const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
        if (value11 == 0) {
            return;
        }
        const uint64_t value12 = IRendererResourceManager_pInstance;
        const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value12);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bb6a10_7f*>(value12)->Invoke(value11);
        const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
        const uint64_t callResult3 = BSGeometry_SetRendererData(arg2, value15);
        return;
    }
    const uint64_t value11 = IRendererResourceManager_pInstance;
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value11);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bb6a10_63*>(value11)->Invoke(value3);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    if (value14 == 0) {
        return;
    }
    const uint64_t value15 = IRendererResourceManager_pInstance;
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141bb6a10_7f*>(value15)->Invoke(value14);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    BSGeometry_SetRendererData(arg2, value18);
    return;
}
}   // namespace ns_NiParticles_CopyMembers

// @f4 0x141bb6ac0
namespace ns_NiParticles_LoadBinary {
struct Object_141bb6ac0;

struct RefObject_141bb6ac0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkF0() = 0;
    virtual void unkF8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140(Object_141bb6ac0* object) = 0;
    uint32_t refCount;
    Object_141bb6ac0* owner;
};

struct Stream_141bb6ac0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint64_t unk28(void* destination, size_t count) = 0;
    uint64_t position;
};

struct Object_141bb6ac0 {
    uint8_t unk00[0x100];
    RefObject_141bb6ac0* unk100;
    void* unk108;
    uint8_t unk110[0x58];
    uint16_t unk168;
    uint16_t unk16a;
    uint16_t unk16c;
    uint16_t unk16e;
};

struct SaveData_141bb6ac0 {
    uint8_t unk00[8];
    uint32_t version;
    uint8_t unk0c[0x38c];
    Stream_141bb6ac0* stream;
};

struct StreamData_141bb6ac0 {
    uint8_t unk00[0xf0];
    RefObject_141bb6ac0* unkF0;
    void* unkF8;
    uint8_t unk100[0x40];
};

struct Temp_141bb6ac0 {
    uint8_t unk00[0x10];
    StreamData_141bb6ac0 sub;
};

void NiGeometry_ctor(Temp_141bb6ac0* temp);
void NiGeometry_LoadBinary(Temp_141bb6ac0* temp, SaveData_141bb6ac0* data);
void NiGeometry_dtor(Temp_141bb6ac0* temp);
void NiAVObject_CopyTransforms(Object_141bb6ac0* object, Temp_141bb6ac0* temp);
void NiObjectNET_SetName(Object_141bb6ac0* object, void* out);
void BSGeometry_LoadBinary(Object_141bb6ac0* object, SaveData_141bb6ac0* data);
void NiStream_ReadLinkID(SaveData_141bb6ac0* data);

void NiParticles_LoadBinary(Object_141bb6ac0* object, SaveData_141bb6ac0* data)
{
    if (data->version < 0x64) {
        Temp_141bb6ac0 temp;
        NiGeometry_ctor(&temp);
        NiGeometry_LoadBinary(&temp, data);
        NiAVObject_CopyTransforms(object, &temp);
        NiObjectNET_SetName(object, &temp.sub);

        RefObject_141bb6ac0* incoming = temp.sub.unkF0;
        RefObject_141bb6ac0* previous = object->unk100;
        if (previous != incoming) {
            if (incoming)
                _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));

            object->unk100 = incoming;

            if (previous) {
                long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
                if (remaining == 0)
                    previous->unk08();
            }
        }

        RefObject_141bb6ac0* current = object->unk100;
        if (current && current->owner != object)
            current->unk140(object);

        object->unk108 = temp.sub.unkF8;
        NiGeometry_dtor(&temp);
    } else {
        BSGeometry_LoadBinary(object, data);
    }

    if (data->version >= 0x49) {
        Stream_141bb6ac0* stream = data->stream;
        stream->position += stream->unk28(&object->unk168, 2);
        stream = data->stream;
        stream->position += stream->unk28(&object->unk16a, 2);
        stream = data->stream;
        stream->position += stream->unk28(&object->unk16c, 2);
        stream = data->stream;
        stream->position += stream->unk28(&object->unk16e, 2);
    }

    if (data->version >= 0x65)
        NiStream_ReadLinkID(data);
}
}   // namespace ns_NiParticles_LoadBinary

// @f4 0x141bb6c50
namespace ns_NiParticles_LinkObject {
// src: PC_PDB_2019 0x141bb6c50

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() {
        long lCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }
    unsigned int m_uiRefCount;
};

template <class T> class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiObject : public NiRefObject {};
class NiParticlesData : public NiObject {};
class NiShadeProperty;

struct BSStreamHeader {
    unsigned int uiVersion;
};

class NiStream {
public:
    virtual ~NiStream();
    unsigned int GetVersion() const { return m_BSStreamHeader.uiVersion; }
    NiObject* GetObjectFromLinkID();
    BSStreamHeader m_BSStreamHeader;
};

class NiAVObject : public NiObject {
public:
    virtual void VirtualSlot02(); virtual void VirtualSlot03(); virtual void VirtualSlot04();
    virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10();
    virtual void VirtualSlot11(); virtual void VirtualSlot12(); virtual void VirtualSlot13();
    virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21(); virtual void VirtualSlot22();
    virtual void VirtualSlot23(); virtual void VirtualSlot24(); virtual void VirtualSlot25();
    virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void LinkObject(NiStream& stream);
    virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31();
    virtual void VirtualSlot32(); virtual void VirtualSlot33(); virtual void VirtualSlot34();
    virtual void VirtualSlot35(); virtual void VirtualSlot36(); virtual void VirtualSlot37();
    virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42(NiObject* pObject);
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
};

class BSGeometry : public NiAVObject {
public:
    virtual void LinkObject(NiStream& stream);
    void AttachProperty(NiShadeProperty* pProperty);
};

class NiParticles : public BSGeometry {
public:
    virtual void LinkObject(NiStream& stream);
    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

void NiParticles::LinkObject(NiStream& stream)
{
    if (stream.GetVersion() < 0x64) {
        NiAVObject::LinkObject(stream);
        m_spModelData = static_cast<NiParticlesData*>(stream.GetObjectFromLinkID());
        stream.GetObjectFromLinkID();
        if (stream.GetVersion() >= 0x44) {
            AttachProperty(reinterpret_cast<NiShadeProperty*>(stream.GetObjectFromLinkID()));
            VirtualSlot42(stream.GetObjectFromLinkID());
        }
    } else {
        BSGeometry::LinkObject(stream);
        m_spModelData = static_cast<NiParticlesData*>(stream.GetObjectFromLinkID());
    }
}
}   // namespace ns_NiParticles_LinkObject

// @f4 0x141bb6d40
namespace ns_NiParticles_RegisterStreamables {
// Registers particles with the stream: their particle data first, then the geometry's own objects.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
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
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (BSGeometry)
class BSGeometry : public NiObject
{
public:
    bool BSGeometry_RegisterStreamables(NiStream& stream);   // BSGeometry::RegisterStreamables, the base class's own
};

// src: RTTI (NiParticlesData)
class NiParticlesData : public NiObject
{
};

// src: RTTI (NiParticles); its data field named by its RTTI type.
class NiParticles : public BSGeometry
{
public:
    bool NiParticles_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x150];
    NiParticlesData* particlesData;
};

bool NiParticles::NiParticles_RegisterStreamables(NiStream& stream)
{
    particlesData->RegisterStreamables(stream);
    return BSGeometry::BSGeometry_RegisterStreamables(stream);
}
}   // namespace ns_NiParticles_RegisterStreamables

// @f4 0x141bb6d80
namespace ns_NiParticles_SaveBinary {
class Stream_141bb6d80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

class Loader_141bb6d80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Apply(void* value);

    uint8_t unk08[0x398];
    Stream_141bb6d80* stream;
};

struct Record_141bb6d80 {
    uint8_t unk00[0x160];
    void* unk160;
    uint16_t value168;
    uint16_t value16a;
    uint16_t value16c;
    uint16_t value16e;
};

void BSGeometry_SaveBinary(Record_141bb6d80* record, Loader_141bb6d80* loader);

void NiParticles_SaveBinary(Record_141bb6d80* record, Loader_141bb6d80* loader)
{
    BSGeometry_SaveBinary(record, loader);
    Stream_141bb6d80* stream = loader->stream;
    stream->position += stream->Read(&record->value168, 2);
    stream = loader->stream;
    stream->position += stream->Read(&record->value16a, 2);
    stream = loader->stream;
    stream->position += stream->Read(&record->value16c, 2);
    stream = loader->stream;
    stream->position += stream->Read(&record->value16e, 2);
    loader->Apply(record->unk160);
}
}   // namespace ns_NiParticles_SaveBinary

// @f4 0x141bb6e50
namespace ns_NiParticles_IsEqual {
void BSGeometry_IsEqual();

void NiParticles_IsEqual(void)
{
    BSGeometry_IsEqual();
    return;
}
}   // namespace ns_NiParticles_IsEqual

// @f4 0x141bb6e60
namespace ns_NiParticles_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern "C" void BSGeometry_SetVertexDesc(void* obj, unsigned __int64 desc);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kParticles = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class BSGeometry : public NiObject
{
public:
    __declspec(nothrow) BSGeometry();

    unsigned char m_pad[0xf8];
    unsigned __int64 m_flags;
    unsigned char m_pad2[0x48];
    unsigned char m_flagByte;
    unsigned char m_pad3[7];
};

class NiParticlesData;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_ptr(nullptr) {}

private:
    T* m_ptr;
};

class NiParticles : public BSGeometry
{
public:
    static NiObject* CreateObject();
    virtual ~NiParticles();

private:
    __forceinline NiParticles()
        : m_spModelData(), sFarFadeBegin(0), sFarFadeEnd(0), sNearFadeBegin(0), sNearFadeEnd(0)
    {
        m_flags |= 0x400000000ULL;
        m_flagByte = 1;
        BSGeometry_SetVertexDesc(this, 0x840200002000031ULL);
    }

    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

// src: PC_PDB_2019 0x141bb6e60
NiObject* NiParticles::CreateObject()
{
    AutoMemContext context(kParticles);
    return new NiParticles;
}
}   // namespace ns_NiParticles_CreateObject

// @f4 0x141bb6ff0
namespace ns_NiParticles_dtor {
class NiParticles_dtor_Manager {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Release(void* block);
};

class NiParticles_dtor_RefObject {
public:
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct NiParticles_dtor_Object {
    void** vtable;
    uint8_t base[0x140];
    void* particles;
    uint8_t reserved[0x10];
    NiParticles_dtor_RefObject* shared;
};

void BSGeometry_SetRendererData(NiParticles_dtor_Object* object, int flag);
void BSGeometry_dtor(NiParticles_dtor_Object* object);

extern void* NiParticles_vftable[];
extern NiParticles_dtor_Manager* IRendererResourceManager_pInstance;

// Destructor: releases the particle block and the shared reference, then runs the base destructor.
void NiParticles_dtor(NiParticles_dtor_Object* object)
{
    object->vtable = NiParticles_vftable;
    if (object->particles) {
        IRendererResourceManager_pInstance->Release(object->particles);
        BSGeometry_SetRendererData(object, 0);
    }
    NiParticles_dtor_RefObject* shared = object->shared;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        shared->Destroy();
    }
    BSGeometry_dtor(object);
}
}   // namespace ns_NiParticles_dtor

// @f4 0x141bb7060
namespace ns_NiParticles_IsParticlesGeom {
class NiParticles;

NiParticles* NiParticles_IsParticlesGeom(NiParticles* self)
{
    return self;
}
}   // namespace ns_NiParticles_IsParticlesGeom

// @f4 0x141bb7070
namespace ns_NiParticles_ShouldSort {
struct NiParticles_ShouldSort_Data
{
    uint8_t  unk00[0x28];
    union
    {
        uint16_t flags; // 0x28
        struct
        {
            uint8_t enabled : 1;
            uint8_t unkBits : 7;
        };
    };
};

// Reasoned: whether the data (0x130) is enabled (bit 0) and has any of the mode bits 0x1e0.
struct NiParticles_ShouldSort_Object
{
    bool NiParticles_ShouldSort() const;

    uint8_t             unk00[0x130];
    NiParticles_ShouldSort_Data* data; // 0x130
};

bool NiParticles_ShouldSort_Object::NiParticles_ShouldSort() const
{
    return data && data->enabled && (data->flags & 0x1e0);
}
}   // namespace ns_NiParticles_ShouldSort

// @f4 0x141bb70a0
namespace ns_NiParticles_UpdateGlobalEmissionScale {
extern long NiParticles_uiParticlesUpdatedThisFrameS;
extern float NiParticles_fGlobalEmissionScaleS;

// src: reasoned name from the atomic reset and squared count ratio.
void UpdateSquaredCountRatio(uint32_t count)
{
    const uint32_t accumulatedCount = static_cast<uint32_t>(_InterlockedExchange(&NiParticles_uiParticlesUpdatedThisFrameS, 0));
    if (accumulatedCount > count) {
        const float ratio = static_cast<float>(count) / static_cast<float>(accumulatedCount);
        NiParticles_fGlobalEmissionScaleS = ratio * ratio;
    } else {
        NiParticles_fGlobalEmissionScaleS = 1.0f;
    }
}
}   // namespace ns_NiParticles_UpdateGlobalEmissionScale

// @f4 0x141bb70f0
namespace ns_NiParticles_RecordParticleUpdate {
// Adds the given count to the shared total at NiParticles_uiParticlesUpdatedThisFrameS atomically, retrying while another thread changes it in
// between; a count of zero changes nothing.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


extern long NiParticles_uiParticlesUpdatedThisFrameS;

void NiParticles_RecordParticleUpdate(int32_t count)
{
    if (count)
    {
        long previous;
        do
        {
            previous = NiParticles_uiParticlesUpdatedThisFrameS;
        } while (_InterlockedCompareExchange(&NiParticles_uiParticlesUpdatedThisFrameS, previous + count, previous) != previous);
    }
}
}   // namespace ns_NiParticles_RecordParticleUpdate

// @f4 0x141bb7200
namespace ns_NiParticles_ctor {
struct ParticleData;
struct ParticleBuffer;

struct ParticleGeometryState
{
    uint8_t kind;
    ParticleData* particles;
    ParticleBuffer* buffer;
};

struct ParticleGeometry
{
    const void* dispatch;

    uint64_t& SceneFlags()
    {
        const size_t sceneFlagsOffset = 0x108;
        return *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + sceneFlagsOffset);
    }

    ParticleGeometryState& State()
    {
        const size_t stateOffset = 0x158;
        return *reinterpret_cast<ParticleGeometryState*>(reinterpret_cast<char*>(this) + stateOffset);
    }

    ParticleGeometry* NiParticles_ctor();
};

extern const void* const NiParticles_vftable[];
void BSGeometry_ctor(ParticleGeometry* geometry);
void BSGeometry_SetVertexDesc(ParticleGeometry* geometry, uint64_t vertexDescription);

ParticleGeometry* ParticleGeometry::NiParticles_ctor()
{
    const uint64_t particleSceneFlag = uint64_t(1) << 34;
    const uint64_t particleVertexDescription = 0x0840200002000031ull;
    const uint8_t particleGeometryType = 1;

    BSGeometry_ctor(this);
    dispatch = NiParticles_vftable;
    State().particles = 0;
    State().buffer = 0;
    SceneFlags() |= particleSceneFlag;
    State().kind = particleGeometryType;
    BSGeometry_SetVertexDesc(this, particleVertexDescription);
    return this;
}
}   // namespace ns_NiParticles_ctor

// @f4 0x141bb72b0
namespace ns_NiPointer_NiParticlesData_operator_assign {
// Smart pointer assignment from a raw pointer: takes a reference to the new object and releases the old one.

class NiRefObject  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08
};

struct NiRefPointer
{
	NiRefPointer& NiPointer_NiParticlesData_operator_assign(NiRefObject* a_object);

	NiRefObject* object;  // 00
};

NiRefPointer& NiRefPointer::NiPointer_NiParticlesData_operator_assign(NiRefObject* a_object)
{
	NiRefObject* old = object;
	if (old != a_object) {
		if (a_object)
			_InterlockedIncrement(&a_object->refCount);
		object = a_object;
		if (old && _InterlockedDecrement(&old->refCount) == 0)
			old->DeleteThis();
	}
	return *this;
}
}   // namespace ns_NiPointer_NiParticlesData_operator_assign

// @f4 0x141bb7310
namespace ns_NiParticles_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct RenderGeometry;
struct RenderDevice
{
    typedef void (*GeometryOperation)(RenderDevice*, RenderGeometry*);
    const GeometryOperation* dispatch;

    void ReleaseParticleGeometry(RenderGeometry* geometry)
    {
        dispatch[17](this, geometry);
    }
};

struct ParticleBuffer
{
    virtual ~ParticleBuffer();
    virtual void DeleteThis();
    volatile long references;

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            DeleteThis();
    }
};

struct NiParticles
{
    const void* dispatch;
    uint8_t shapeData[0x140];
    RenderGeometry* geometry;
    uint64_t geometryDescriptor;
    void* particleData;
    ParticleBuffer* buffer;
};

extern const char NiParticles_vftable;
extern RenderDevice* IRendererResourceManager_pInstance;

void BSGeometry_SetRendererData(NiParticles*, RenderGeometry*);
void BSGeometry_dtor(NiParticles*);

NiParticles* NiParticles_scalar_deleting_dtor(NiParticles* particles, uint32_t deletionFlags)
{
    RenderGeometry* geometry = particles->geometry;
    particles->dispatch = &NiParticles_vftable;
    if (geometry)
    {
        IRendererResourceManager_pInstance->ReleaseParticleGeometry(geometry);
        BSGeometry_SetRendererData(particles, 0);
    }

    if (particles->buffer)
        particles->buffer->Release();

    BSGeometry_dtor(particles);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, particles, true);
    }
    return particles;
}
}   // namespace ns_NiParticles_scalar_deleting_dtor

// @f4 0x141bb73d0
namespace ns_NiParticles_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiParticles_ms_RTTI;

class NiParticles {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticles::GetRTTI() const
{
    return &NiParticles_ms_RTTI;
}
}   // namespace ns_NiParticles_GetRTTI

// @f4 0x141bb73e0
namespace ns_NiAVObject_QFlags {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void* NiAVObject_QFlags(Obj* self) { return self->m_value; }
}   // namespace ns_NiAVObject_QFlags

// @f4 0x141bb73f0
namespace ns_NiPointer_NiParticlesData_Release {
// NiPointer_NiParticlesData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141bb73f0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141bb73f0 {
    uint64_t unk00;  // 00

    void NiPointer_NiParticlesData_Release(Inner_141bb73f0* a_object);
};

void Object_141bb73f0::NiPointer_NiParticlesData_Release(Inner_141bb73f0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiParticlesData_Release

// @f4 0x141bb7410
namespace ns_NiAVObject_SetFlags {
struct Obj {
    char m_pad_0x0[0x108];
    void* m_value;
};

void NiAVObject_SetFlags(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_NiAVObject_SetFlags

// @f4 0x141bb7420
namespace ns_BSGeometry_SetNeedsCustomRender {
uint64_t BSGeometry_SetNeedsCustomRender(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x108) | 0x400000000ULL);
        return 0x400000000ULL;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x108) & 0xfffffffbffffffffULL);
    return 0xfffffffbffffffffULL;
}
}   // namespace ns_BSGeometry_SetNeedsCustomRender

// @f4 0x142aef330
namespace ns_init_NiParticles_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticles_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticles type by name.  src: STRING "NiParticles"
void init_NiParticles_ms_RTTI()
{
    NiRTTI_ctor(&NiParticles_ms_RTTI, "NiParticles", &BSGeometry_ms_RTTI);
}
}   // namespace ns_init_NiParticles_ms_RTTI
