// Functions of gamebryo/corelibs/niparticle/NiPSysGravityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <atomic>
#include <new>

// @f4 0x141c5eeb0
namespace ns_NiPSysGravityModifier_CreateClone {
// NiPSysGravityModifier::CreateClone (vtable slot 26): makes a new modifier on
// the game heap (memory context 0x3E), copies the base modifier members, then
// copies the gravity axis, decay, strength, force type, turbulence, scale and world-aligned flag.

extern __declspec(thread) uint32_t etMemContextS_2;

struct Point3_NiPSysGravityModifier_CreateClone
{
	float x;
	float y;
	float z;
};

struct NiObject;
struct NiCloningProcess;

struct NiPSysGravityModifier
{
	void* vtbl;
	char pad08[0x30];
	Point3_NiPSysGravityModifier_CreateClone gravityAxis;  // +0x38
	float decay;                       // +0x44
	float strength;                    // +0x48
	uint32_t forceType;                // +0x4C
	float turbulence;                  // +0x50
	float scale;                       // +0x54
	bool worldAligned;                 // +0x58
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysGravityModifier* NiPSysGravityModifier_ctor_void(void* memory);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysGravityModifier_CreateClone
{
	explicit ContextSave_NiPSysGravityModifier_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

NiObject* NiPSysGravityModifier_CreateClone(NiPSysGravityModifier* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysGravityModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysGravityModifier), 0, false);
	NiPSysGravityModifier* clone;
	if (memory)
		clone = NiPSysGravityModifier_ctor_void(memory);
	else
		clone = 0;
	NiPSysModifier_CopyMembers(self, clone, cloning);
	clone->gravityAxis = self->gravityAxis;
	clone->decay = self->decay;
	clone->strength = self->strength;
	clone->forceType = self->forceType;
	clone->turbulence = self->turbulence;
	clone->scale = self->scale;
	clone->worldAligned = self->worldAligned;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysGravityModifier_CreateClone

// @f4 0x141c5efb0
namespace ns_NiPSysGravityModifier_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned char u58;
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
	unsigned int u50;
	unsigned int u54;
	unsigned char u58;
};

void NiPSysModifier_CopyMembers();

void NiPSysGravityModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	apArg1->u54 = apThis->u54;
	unsigned char v0 = apThis->u58;
	apArg1->u58 = (unsigned char)v0;
}
}   // namespace ns_NiPSysGravityModifier_CopyMembers

// @f4 0x141c5f010
namespace ns_NiPSysGravityModifier_LoadBinary {
// NiPSysGravityModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, the gravity object link, axis, decay, strength, force type,
// turbulence (10.0.1.14 and up) and the world-aligned flag.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary_NiStream(NiPoint3* point, NiStream* stream);
struct NiPSysGravityModifier
{
	char pad00[0x38];
	NiPoint3 gravityAxis;   // +0x38
	float decay;            // +0x44
	float strength;         // +0x48
	uint32_t forceType;     // +0x4C
	float turbulence;       // +0x50
	float turbulenceScale;  // +0x54
	bool worldAligned;      // +0x58
};

void NiPSysModifier_LoadBinary(NiPSysGravityModifier* self, NiStream* stream);

void NiPSysGravityModifier_LoadBinary(NiPSysGravityModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
	NiPoint3_LoadBinary_NiStream(&self->gravityAxis, stream);
	StreamRead(stream, &self->decay, 4);
	StreamRead(stream, &self->strength, 4);
	StreamRead(stream, &self->forceType, 4);
	if (stream->fileVersion >= 0x0A00010E) {
		StreamRead(stream, &self->turbulence, 4);
		StreamRead(stream, &self->turbulenceScale, 4);
	}
	StreamRead(stream, &self->worldAligned, 1);
}
}   // namespace ns_NiPSysGravityModifier_LoadBinary

// @f4 0x141c5f120
namespace ns_NiPSysGravityModifier_LinkObject {
// Links a particle gravity modifier after loading: its base class's links, then its gravity object.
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

    NiObject* GetObjectFromLinkID();   // the next linked object of the stream being loaded

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysModifier)
class NiPSysModifier : public NiObject
{
public:
    void LinkObject(NiStream& stream);   // NiPSysModifier::LinkObject, the base class's own
};

// src: RTTI (NiAVObject)
// src: RTTI (NiPSysGravityModifier); the field as the NIF format names it (NifTools nif.xml).
class NiPSysGravityModifier : public NiPSysModifier
{
public:
    void LinkObject(NiStream& stream);

    unsigned char unknown010[0x20];
    NiAVObject* gravityObject;
};

void NiPSysGravityModifier::LinkObject(NiStream& stream)
{
    NiPSysModifier::LinkObject(stream);
    gravityObject = static_cast<NiAVObject*>(stream.GetObjectFromLinkID());
}
}   // namespace ns_NiPSysGravityModifier_LinkObject

// @f4 0x141c5f160
namespace ns_NiPSysGravityModifier_RegisterStreamables {
void NiPSysModifier_RegisterStreamables();

void NiPSysGravityModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysGravityModifier_RegisterStreamables

// @f4 0x141c5f170
namespace ns_NiPSysGravityModifier_SaveBinary {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback7)(uint64_t, uint64_t, uint64_t);
void NiPSysModifier_SaveBinary();
void NiPoint3_SaveBinary_NiStream(uint64_t, uint64_t);

void NiPSysGravityModifier_SaveBinary(int64_t argument1,int64_t *argument2)

{

  int64_t *value1;

  int64_t value2;

  NiPSysModifier_SaveBinary();

  (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x58)))((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x30)));

  NiPoint3_SaveBinary_NiStream((uint64_t)(argument1 + 0x38),(uint64_t)(argument2));

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x44), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x48), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x4c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x50), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x54), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback7*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x58), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace ns_NiPSysGravityModifier_SaveBinary

// @f4 0x141c5f3e0
namespace ns_NiPSysGravityModifier_ctor_NiPSysGravityModifier {
struct FixedString {
    const char* text;
};
struct SceneObject;
struct Point3 {
    float x;
    float y;
    float z;

    Point3(const Point3& point) : x(point.x), y(point.y), z(point.z) {}
};
enum GravityForceType {
    PlanarForce,
    SphericalForce
};
class NiPSysGravityModifier;
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_dtor(FixedString*);
void NiPSysModifier_ctor_BSFixedString_u_int(NiPSysGravityModifier*, const FixedString*, uint32_t);

class NiPSysGravityModifier {
public:
    virtual ~NiPSysGravityModifier();

    NiPSysGravityModifier(SceneObject* object, const Point3& axis, float decay,
                          float strength, GravityForceType force, float turbulence, float scale)
        : gravityObject(object), gravityAxis(axis), decay(decay), strength(strength),
          force(force), turbulence(turbulence), scale(scale), worldAligned(false)
    {
    }

    NiPSysGravityModifier* NiPSysGravityModifier_ctor_NiPSysGravityModifier(const char* name, SceneObject* object,
                                       const Point3& axis, float decay, float strength,
                                       GravityForceType force, float turbulence, float scale);

private:
    FixedString name;
    uint32_t order;
    void* particleSystem;
    bool active;
    void* modifierState;
    SceneObject* gravityObject;
    Point3 gravityAxis;
    float decay;
    float strength;
    GravityForceType force;
    float turbulence;
    float scale;
    bool worldAligned;
};

NiPSysGravityModifier* NiPSysGravityModifier::NiPSysGravityModifier_ctor_NiPSysGravityModifier(
    const char* name, SceneObject* object, const Point3& axis, float decay,
    float strength, GravityForceType force, float turbulence, float scale)
{
    FixedString modifierName;
    NiPSysModifier_ctor_BSFixedString_u_int(this, BSFixedString_ctor_char(&modifierName, name), 4000);
    BSFixedString_dtor(&modifierName);
    this->NiPSysGravityModifier::NiPSysGravityModifier(object, axis, decay, strength, force,
                                                      turbulence, scale);
    return this;
}
}   // namespace ns_NiPSysGravityModifier_ctor_NiPSysGravityModifier

// @f4 0x141c601d0
namespace ns_NiPSysGravityModifier_ProcessClone {
// NiPSysGravityModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.


void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysGravityModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysGravityModifier_ProcessClone(NiPSysGravityModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysGravityModifier* dest = (NiPSysGravityModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysGravityModifier_ProcessClone

// @f4 0x141c602e0
namespace ns_NiPSysGravityModifier_ctor_void {
// src: PC_PDB_2019 0x141c602e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiAVObject;

class NiPSysModifier
{
protected:
    NiPSysModifier();
    virtual ~NiPSysModifier();
    uint8_t pad08[0x28];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

struct NiPSysGravityModifier_ForceType
{
    NiPSysGravityModifier_ForceType() : unk00(0) {}

    uint32_t unk00;   // 00
};

extern NiPoint3 NiPoint3_UNIT_X;

class NiPSysGravityModifier : public NiPSysModifier
{
public:
protected:
    NiPSysGravityModifier();

public:
    NiAVObject* m_pkGravityObj;   // 30
    NiPoint3 m_kGravityAxis;   // 38 NiPoint3
    float m_fDecay;   // 44
    float m_fStrength;   // 48
    NiPSysGravityModifier_ForceType m_eType;   // 4C NiPSysGravityModifier::ForceType
    float m_fTurbulence;   // 50
    float m_fScale;   // 54
    bool m_bWorldAligned;   // 58
};

NiPSysGravityModifier::NiPSysGravityModifier()
    : NiPSysModifier(), m_pkGravityObj(0), m_kGravityAxis(NiPoint3_UNIT_X), m_fDecay(0.0f), m_fStrength(1.0f), m_eType(), m_fTurbulence(0.0f), m_fScale(1.0f), m_bWorldAligned(false)
{
}
}   // namespace ns_NiPSysGravityModifier_ctor_void

// @f4 0x141c60350
namespace ns_CreateNS_NiPSysGravityModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysGravityModifier_CreateObject();

void CreateNS_NiPSysGravityModifier_Create(void)
{
    NiPSysGravityModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysGravityModifier_Create

// @f4 0x141c60360
namespace ns_NiBinaryStreamLoadEnum_NiPSysGravityModifier_ForceType {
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

void NiBinaryStreamLoadEnum_NiPSysGravityModifier_ForceType(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiPSysGravityModifier_ForceType

// @f4 0x141c60380
namespace ns_NiBinaryStreamSaveEnum_NiPSysGravityModifier_ForceType {
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiPSysGravityModifier_ForceType

// @f4 0x141c603a0
namespace ns_NiStreamLoadEnum_NiPSysGravityModifier_ForceType {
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

void NiStreamLoadEnum_NiPSysGravityModifier_ForceType(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace ns_NiStreamLoadEnum_NiPSysGravityModifier_ForceType

// @f4 0x141c603d0
namespace ns_NiStreamSaveEnum_NiPSysGravityModifier_ForceType {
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

void NiStreamSaveEnum_NiPSysGravityModifier_ForceType(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiPSysGravityModifier_ForceType

// @f4 0x141c60410
namespace ns_NiPSysGravityModifier_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysGravityModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysGravityModifier_scalar_deleting_dtor

// @f4 0x141c60470
namespace ns_NiPSysGravityModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysGravityModifier_ms_RTTI;

class NiPSysGravityModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGravityModifier::GetRTTI() const
{
    return &NiPSysGravityModifier_ms_RTTI;
}
}   // namespace ns_NiPSysGravityModifier_GetRTTI

// @f4 0x141c60480
namespace ns_NiPSysGravityModifier_GetWorldAligned {
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    unsigned char unk58;
};

unsigned char NiPSysGravityModifier_GetWorldAligned(C* self)
{
    return self->unk58;
}
}   // namespace ns_NiPSysGravityModifier_GetWorldAligned

// @f4 0x141c60490
namespace ns_NiExp {
void expf_2();

void NiExp(void)
{
    expf_2();
    return;
}
}   // namespace ns_NiExp

// @f4 0x141c604a0
namespace ns_NiParticleInfo_QLastUpdate {
struct C {
    long long unk00;
    long long unk08;
    unsigned char pad10;
    unsigned char pad11;
    unsigned char pad12;
    unsigned char pad13;
    float unk14;
};

float NiParticleInfo_QLastUpdate(C* self)
{
    return self->unk14;
}
}   // namespace ns_NiParticleInfo_QLastUpdate

// @f4 0x142af2550
namespace ns_init_NiPSysGravityModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGravityModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGravityModifier type by name.  src: STRING "NiPSysGravityModifier"
void init_NiPSysGravityModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGravityModifier_ms_RTTI, "NiPSysGravityModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_NiPSysGravityModifier_ms_RTTI
