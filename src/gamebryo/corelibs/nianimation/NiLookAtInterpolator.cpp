// Functions of gamebryo/corelibs/nianimation/NiLookAtInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x141c3e0b0
namespace ns_NiLookAtInterpolator_CopyMembers {
// src: PC_PDB_2019 0x141c3e0b0
// NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* pkDest, NiCloningProcess& kCloning)

class String {
public:
    const char* value;
    void BSFixedString_ctor_char(const char* text);
    void BSFixedString_operator_assign_BSFixedString(const String& other);
};
extern "C" String BSFixedString_QEmptyString_empty;
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" const char string_2[];
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" int atexit(void (*)());

struct Ref {
    virtual void v0();
    virtual void DeleteThis();
    long count;
    Ref* NiObject_Clone_void();
};
struct Ptr {
    Ref* value;
    Ptr& operator=(Ref* p) {
        Ref* old = value;
        if (old != p) {
            if (p) _InterlockedIncrement(&p->count);
            value = p;
            if (old) {
                uint32_t newRefCount = _InterlockedDecrement(&old->count);
                if (newRefCount == 0) old->DeleteThis();
            }
        }
        return *this;
    }
};

union Flags {
    unsigned short w;
    struct {
        unsigned short bit0 : 1;
        unsigned short mid : 2;
        unsigned short rest : 13;
    } f;
    void SetBit(bool b, unsigned short m) { if (b) w |= m; else w &= ~m; }
};
struct Transform {
    unsigned field00, field04, field08, field0c, field10, field14, field18, field1c;
};
class NiCloningProcess {};
class NiLookAtInterpolator {
public:
    void* field00;
    void* field08;
    void* field10;
    Flags flags;
    unsigned short field1a;
    unsigned field1c;
    void* field20;
    String name;
    Transform transform;
    Ptr refs[3];
    void NiInterpolator_CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone);
    void CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone); // src: PC_PDB_2019 0x141c3e0b0
};

void NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone)
{
    NiInterpolator_CopyMembers(dest, clone);
    dest->flags.w = flags.w;
    dest->flags.SetBit((flags.w & 1) != 0, 1);
    dest->flags.f.mid = flags.f.mid;
    dest->field20 = field20;
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString_ctor_char(string_2);
        atexit(&atexit_BSFixedString_QEmptyString_empty);
    }
    dest->name.BSFixedString_operator_assign_BSFixedString(BSFixedString_QEmptyString_empty);
    dest->transform = transform;
    for (int i = 0; i < 3; ++i)
        if (refs[i].value)
            dest->refs[i] = refs[i].value->NiObject_Clone_void();
}
}   // namespace ns_NiLookAtInterpolator_CopyMembers

// @f4 0x141c3e1e0
namespace ns_NiLookAtInterpolator_LoadBinary {
extern "C" void NiInterpolator_LoadBinary(void* self);
extern "C" void* NiStream_ResolveLinkID(void* self);
extern "C" void NiStream_LoadFixedString(void* self, void* out);
extern "C" void NiQuatTransform_LoadBinary(void* self, void* src);

struct Cls_141c3e1e0 {
    uint8_t unk00[0x18];
    uint8_t unk18[0x08];
    void* unk20;
    uint8_t unk28[0x08];
    uint8_t unk30[0x20];
};

struct RefCounted_141c3e1e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Src_141c3e1e0 {
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void NiLookAtInterpolator_LoadBinary(Cls_141c3e1e0* self, Src_141c3e1e0* src)
{
    NiInterpolator_LoadBinary(self);
    void* rbx = src->unk398;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    void* rax = reinterpret_cast<void*(*)(void*, void*, uint32_t)>(vtbl[5])(rbx, &self->unk18, 2);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) =
        reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8)) + reinterpret_cast<uintptr_t>(rax));
    void* r = NiStream_ResolveLinkID(src);
    self->unk20 = r;
    NiStream_LoadFixedString(src, &self->unk28);
    NiQuatTransform_LoadBinary(&self->unk30, src);

    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x50;
    uint64_t count = 3;
    do {
        void* rax2 = NiStream_ResolveLinkID(src);
        void* rcx = *reinterpret_cast<void**>(p);
        if (rcx != rax2) {
            if (rax2 != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_141c3e1e0*>(rax2)->refCount);
            }
            *reinterpret_cast<void**>(p) = rax2;
            if (rcx != nullptr) {
                long count50 = _InterlockedDecrement(&reinterpret_cast<RefCounted_141c3e1e0*>(rcx)->refCount);
                if (count50 == 0) {
                    void** vtbl2 = *reinterpret_cast<void***>(rcx);
                    reinterpret_cast<void(*)(void*)>(vtbl2[1])(rcx);
                }
            }
        }
        p += 8;
        --count;
    } while (count != 0);
}
}   // namespace ns_NiLookAtInterpolator_LoadBinary

// @f4 0x141c3e2a0
namespace ns_NiLookAtInterpolator_LinkObject {
void NiInterpolator_LinkObject();

void NiLookAtInterpolator_LinkObject(void)
{
    NiInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiLookAtInterpolator_LinkObject

// @f4 0x141c3e2b0
namespace ns_NiLookAtInterpolator_RegisterStreamables {
// Registers the look-at interpolator with the stream: its base class's objects, its three interpolators (stops
// with false when one fails), then the name of its look-at target.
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

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
public:
    bool NiInterpolator_RegisterStreamables(NiStream& stream);   // NiInterpolator::RegisterStreamables, the base class's own
};

class BSFixedString
{
public:
    void* data;
};

// src: RTTI (NiLookAtInterpolator); a private stand-in until include/ has the type.
class NiLookAtInterpolator : public NiInterpolator
{
public:
    bool NiLookAtInterpolator_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x18];
    BSFixedString lookAtName;
    unsigned char unknown030[0x20];
    NiInterpolator* interpolators[3];
};

bool NiLookAtInterpolator::NiLookAtInterpolator_RegisterStreamables(NiStream& stream)
{
    if (!NiInterpolator::NiInterpolator_RegisterStreamables(stream))
        return false;
    for (uint32_t i = 0; i < 3; ++i)
    {
        NiInterpolator* interpolator = interpolators[i];
        if (interpolator && !interpolator->RegisterStreamables(stream))
            return false;
    }
    stream.RegisterFixedString(lookAtName);
    return true;
}
}   // namespace ns_NiLookAtInterpolator_RegisterStreamables

// @f4 0x141c3e340
namespace ns_NiLookAtInterpolator_SaveBinary {
// Reference: saved FNV nilookatinterpolator.cpp SaveToStream; binary stream and virtual link ABI independently checked, local helper family task0849.
struct BinaryStream {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual unsigned __int64 Write(const void*,unsigned __int64);unsigned __int64 position;void BinaryWrite(const void* p,unsigned __int64 bytes){position+=Write(p,bytes);}};
struct Stream {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void RegisterObject(void*);
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
void* field300;
void* field308;
void* field310;
void* field318;
void* field320;
void* field328;
void* field330;
void* field338;
void* field340;
void* field348;
void* field350;
void* field358;
void* field360;
void* field368;
void* field370;
void* field378;
void* field380;
void* field388;
void* field390;
void* field398;
BinaryStream* underlying;void NiStream_SaveFixedString(const void*);};
struct Name {void* data;};struct Transform {void* field0;void* field8;void* field10;void* field18;void NiQuatTransform_SaveBinary(Stream*);};
struct Object {void* field0;void* field8;void* field10;unsigned short flags,field1a;unsigned field1c;void* target;Name name;Transform transform;void* children[3];void NiInterpolator_SaveBinary(Stream*);void NiLookAtInterpolator_SaveBinary(Stream*);};
void Object::NiLookAtInterpolator_SaveBinary(Stream* stream){NiInterpolator_SaveBinary(stream);stream->underlying->BinaryWrite(&flags,sizeof(flags));stream->RegisterObject(target);stream->NiStream_SaveFixedString(&name);transform.NiQuatTransform_SaveBinary(stream);for(unsigned i=0;i<3;++i)stream->RegisterObject(children[i]);}
}   // namespace ns_NiLookAtInterpolator_SaveBinary

// @f4 0x141c3e3e0
namespace ns_NiLookAtInterpolator_IsEqual {
// src: PC_PDB_2019 0x141c3e3e0
// NiLookAtInterpolator equality: the interpolator base state, the look-at flags,
// the looked-at object, the transform value and the three child interpolator
// slots all have to agree.


// Base class of every game object: a vtable pointer and the reference count.
// The engine's object base declares thirty virtual functions ahead of IsEqual,
// so IsEqual sits in slot 31 (vtable offset 0xf8).
class NiObject
{
public:
    virtual ~NiObject();
    virtual void vBase01(); virtual void vBase02(); virtual void vBase03(); virtual void vBase04(); virtual void vBase05();
    virtual void vBase06(); virtual void vBase07(); virtual void vBase08(); virtual void vBase09(); virtual void vBase10();
    virtual void vBase11(); virtual void vBase12(); virtual void vBase13(); virtual void vBase14(); virtual void vBase15();
    virtual void vBase16(); virtual void vBase17(); virtual void vBase18(); virtual void vBase19(); virtual void vBase20();
    virtual void vBase21(); virtual void vBase22(); virtual void vBase23(); virtual void vBase24(); virtual void vBase25();
    virtual void vBase26(); virtual void vBase27(); virtual void vBase28(); virtual void vBase29(); virtual void vBase30();
    virtual bool IsEqual(NiObject* pkObject);

    uint32_t m_uiRefCount;      // 0x08
    uint32_t m_uiUnknown;       // 0x0c
};

// Base class of the interpolators: a plain NiObject with animation state.
class NiInterpolator : public NiObject
{
public:
    bool NiInterpolator_IsEqual(NiObject* pkObject);

    char m_kBase[0x18 - 0x10 - 4];  // 0x10: interpolator state
};

// A quaternion transform: rotation, translation and scale in one value.
class NiQuatTransform
{
public:
    bool operator!=(const NiQuatTransform& kRhs) const;

    float m_afValues[8];        // 0x00
};

// An interpolator that keeps an object pointed at another one.
class NiLookAtInterpolator : public NiInterpolator
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    uint16_t m_uFlags;                            // 0x18: look-at flags
    NiObject* m_pkLookAt;                         // 0x20: the looked-at object
    void* m_kLookAtName;                          // 0x28: name of the looked-at node
    NiQuatTransform m_kTransformValue;            // 0x30: current transform
    NiObject* m_aspInterpolators[3];               // 0x50: the child interpolators
};

bool NiLookAtInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiInterpolator_IsEqual(pkObject))
        return false;

    NiLookAtInterpolator* pkDest = (NiLookAtInterpolator*)pkObject;

    if (m_uFlags != pkDest->m_uFlags)
        return false;

    if ((m_pkLookAt && !pkDest->m_pkLookAt) || (!m_pkLookAt && pkDest->m_pkLookAt))
        return false;

    if (m_pkLookAt && pkDest->m_pkLookAt && !m_pkLookAt->IsEqual(pkDest->m_pkLookAt))
        return false;

    if (m_kTransformValue != pkDest->m_kTransformValue)
        return false;

    for (uint32_t i = 0; i < 3; ++i)
    {
        NiObject* pkA = m_aspInterpolators[i];
        NiObject* pkB = pkDest->m_aspInterpolators[i];

        // One of the two slots holds an object, or both hold different ones.
        if ((pkA && (!pkB || !pkA->IsEqual(pkB))) || (!pkA && pkB))
            return false;
    }

    return true;
}
}   // namespace ns_NiLookAtInterpolator_IsEqual

// @f4 0x141c3f030
namespace ns_NiLookAtInterpolator_IsTransformValueSupported {
class NiLookAtInterpolator;

bool NiLookAtInterpolator_IsTransformValueSupported(const NiLookAtInterpolator*)
{
    return true;
}
}   // namespace ns_NiLookAtInterpolator_IsTransformValueSupported

// @f4 0x141c3f040
namespace ns_NiLookAtInterpolator_Collapse {
// Collapses each of the three child interpolators that exists, in turn.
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
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();   // collapses the interpolator
};

// src: RTTI (NiLookAtInterpolator); the three child interpolators named in our own words.
class NiLookAtInterpolator : public NiInterpolator
{
public:
    void Collapse();

    unsigned char unknown010[0x40];
    NiInterpolator* interpolators[3];
};

void NiLookAtInterpolator::Collapse()
{
    for (int i = 0; i < 3; ++i)
    {
        if (interpolators[i])
            interpolators[i]->unknown1A0();
    }
}
}   // namespace ns_NiLookAtInterpolator_Collapse

// @f4 0x141c3f080
namespace ns_NiLookAtInterpolator_ProcessClone {
// NiLookAtInterpolator::ProcessClone (vtable slot 32): the clone takes the
// cloned field object (no null test here), else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
void NiObject_ProcessClone(NiObject* self, void* cloning);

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

struct NiLookAtInterpolator {
    char pad00[0x20];
    NiObject* lookAt;   // +0x20
};

void NiLookAtInterpolator_ProcessClone(NiLookAtInterpolator* self, NiCloningProcess* cloning)
{
    NiObject_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiLookAtInterpolator* dest = (NiLookAtInterpolator*)clone;
    NiObject* lookAtClone;
    bool cloned = cloning->cloneMap.Lookup(self->lookAt, lookAtClone);
    dest->lookAt = cloned ? lookAtClone : self->lookAt;
}
}   // namespace ns_NiLookAtInterpolator_ProcessClone

// @f4 0x141c3f190
namespace ns_NiLookAtInterpolator_ResolveDependencies {
class Stream {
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
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void* Slot40(void* name);
};

struct Controller {
    char unk00[0x20];
    void* target;    // 20
    char name[8];    // 28
};

// src: reasoned; resolves the target by name (slot 40 of the argument) once; false when it cannot. Name unknown.
bool NiLookAtInterpolator_ResolveDependencies(Controller* controller, Stream* stream)
{
    if (controller->target) {
        return true;
    }
    void* target = stream->Slot40(controller->name);
    if (target) {
        controller->target = target;
        return true;
    }
    return false;
}
}   // namespace ns_NiLookAtInterpolator_ResolveDependencies

// @f4 0x141c3f270
namespace ns_NiLookAtInterpolator_GuaranteeTimeRange {
// Makes the look-at interpolator's three child interpolators cover a time range, each that exists.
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
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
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
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    uint32_t refCount;   // 008
};

// src: RTTI (NiInterpolator); slots after NiObject's by their vtable offset
class NiInterpolator : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8(float start, float end);
};

// src: RTTI (NiLookAtInterpolator); its three child interpolators (nif.xml (NifTools): Interpolator: Translation,
// Roll, Scale) held as one array named in our own words
class NiLookAtInterpolator : public NiInterpolator
{
public:
    void GuaranteeTimeRange(float start, float end);   // GuaranteeTimeRange

    unsigned char unknown010[0x40];
    NiInterpolator* interpolators[3];   // 050
};

void NiLookAtInterpolator::GuaranteeTimeRange(float start, float end)
{
    for (int32_t i = 0; i < 3; ++i)
    {
        if (interpolators[i])
            interpolators[i]->unknown1A8(start, end);
    }
}
}   // namespace ns_NiLookAtInterpolator_GuaranteeTimeRange

// @f4 0x141c3f2d0
namespace ns_NiLookAtInterpolator_GetSequenceInterpolator {
// Reference: saved FNV nilookatinterpolator.cpp interval-clone method. Target adds null-result guard and retained child replacement; method identity unknown.
struct Interpolator {virtual void slot0();virtual void DeleteThis();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual Interpolator* GetInterval(float,float);long references;};
struct Ptr {Interpolator* data;Ptr& operator=(Interpolator* replacement){Interpolator* old=data;if(old!=replacement){if(replacement)_InterlockedIncrement(&replacement->references);data=replacement;if(old && !_InterlockedDecrement(&old->references))old->DeleteThis();}return *this;}};
struct Object:Interpolator {
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
Ptr children[3];Object* NiInterpolator_GetSequenceInterpolator(float,float);Object* NiLookAtInterpolator_GetSequenceInterpolator(float,float);};
Object* Object::NiLookAtInterpolator_GetSequenceInterpolator(float start,float end){Object* result=NiInterpolator_GetSequenceInterpolator(start,end);if(result){for(int i=0;i<3;++i)if(children[i].data)result->children[i]=children[i].data->GetInterval(start,end);}return result;}
}   // namespace ns_NiLookAtInterpolator_GetSequenceInterpolator

// @f4 0x141c3f380
namespace ns_NiLookAtInterpolator_AlwaysUpdate {
class NiLookAtInterpolator;

bool NiLookAtInterpolator_AlwaysUpdate(const NiLookAtInterpolator*)
{
    return true;
}
}   // namespace ns_NiLookAtInterpolator_AlwaysUpdate

// @f4 0x141c3f390
namespace ns_NiLookAtInterpolator_SetLookAtName {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void BSFixedString_operator_assign_BSFixedString(void*);

void NiLookAtInterpolator_SetLookAtName(Object* apArg1)
{
    BSFixedString_operator_assign_BSFixedString(&apArg1->m28);
}
}   // namespace ns_NiLookAtInterpolator_SetLookAtName

// @f4 0x141c3f460
namespace ns_CreateNS_NiLookAtInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiLookAtInterpolator_CreateObject();

void CreateNS_NiLookAtInterpolator_Create(void)
{
    NiLookAtInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiLookAtInterpolator_Create

// @f4 0x141c3f470
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLookAtInterpolator {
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

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLookAtInterpolator(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLookAtInterpolator

// @f4 0x141c3f490
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiLookAtInterpolator {
class Stream
{
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void v03(); virtual void v04(); virtual void v05();
    virtual uint64_t Write(const void* buffer, uint64_t size);    // 0x30
    void NiBinaryStreamSave_NiTFlags_unsigned_short_NiLookAtInterpolator(const void* buffer, uint32_t count);
    uint64_t unknown08;     // 0x08
};
void Stream::NiBinaryStreamSave_NiTFlags_unsigned_short_NiLookAtInterpolator(const void* buffer, uint32_t count)
{
    unknown08 += Write(buffer, count * 2);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiLookAtInterpolator

// @f4 0x141c3f4b0
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtInterpolator {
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

    void NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtInterpolator(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtInterpolator(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtInterpolator

// @f4 0x141c3f4e0
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtInterpolator {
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

    void NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtInterpolator(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtInterpolator(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtInterpolator

// @f4 0x141c3f530
namespace ns_NiLookAtInterpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiLookAtInterpolator_dtor(void*, int);

void* NiLookAtInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiLookAtInterpolator_dtor(apArg1, apArg2);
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
}   // namespace ns_NiLookAtInterpolator_scalar_deleting_dtor

// @f4 0x141c3f600
namespace ns_NiLookAtInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiLookAtInterpolator_ms_RTTI;

class NiLookAtInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLookAtInterpolator::GetRTTI() const
{
    return &NiLookAtInterpolator_ms_RTTI;
}
}   // namespace ns_NiLookAtInterpolator_GetRTTI

// @f4 0x141c3f610
namespace ns_NiLookAtInterpolator_GetRollInterpolator {
struct GetterSelf {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    long long value;
};

// src: reasoned - trivial 8-byte field getter at offset 0x58
long long NiLookAtInterpolator_GetRollInterpolator(GetterSelf* self)
{
    return self->value;
}
}   // namespace ns_NiLookAtInterpolator_GetRollInterpolator

// @f4 0x141c3f620
namespace ns_NiLookAtInterpolator_GetScaleInterpolator {
struct GetterSelf {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50, unk58;
    void* value; // 0x60
};

// src: reasoned â€” returns the pointer member at +0x60.
void* NiLookAtInterpolator_GetScaleInterpolator(GetterSelf* self)
{
    return self->value;
}
}   // namespace ns_NiLookAtInterpolator_GetScaleInterpolator

// @f4 0x141c3f630
namespace ns_NiLookAtInterpolator_GetTranslateInterpolator {
// src: reasoned â€” getter for the 8-byte field at offset 0x50
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long value;
};

long long NiLookAtInterpolator_GetTranslateInterpolator(C* self)
{
    return self->value;
}
}   // namespace ns_NiLookAtInterpolator_GetTranslateInterpolator

// @f4 0x141c3f640
namespace ns_NiLookAtInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiLookAtInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiLookAtInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c3f650
namespace ns_NiLookAtInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiLookAtInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiLookAtInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c3f660
namespace ns_NiLookAtInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiLookAtInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiLookAtInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c3f670
namespace ns_NiLookAtInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiLookAtInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiLookAtInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c3f680
namespace ns_NiLookAtInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiLookAtInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiLookAtInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1a40
namespace ns_init_NiLookAtInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLookAtInterpolator_ms_RTTI;
extern TypeInfo NiInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLookAtInterpolator type by name.  src: STRING "NiLookAtInterpolator"
void init_NiLookAtInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiLookAtInterpolator_ms_RTTI, "NiLookAtInterpolator", &NiInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiLookAtInterpolator_ms_RTTI
