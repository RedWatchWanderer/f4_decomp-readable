// Functions of gamebryo/corelibs/nimain/NiAVObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>
#include "NiObject.h"
#include <windows.h>
#include <new>

// @f4 0x141ba3730
namespace ns_NiAVObject_CopyMembers {
// src: PC_PDB_2019 0x141ba3730 (declaration types; members are read and written at byte offsets)

void NiObjectNET_CopyMembers(uint8_t*, uint8_t*, uint8_t*);

void NiAVObject_CopyMembers(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t v0;
    float t0;
    float t1;
    float t2;
    float t3;
    float t4;
    float t5;
    float t6;
    float t7;
    float t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t r11;
    uint8_t* t12;
    uint64_t t13;
    int32_t r14;
    NiObjectNET_CopyMembers(self, a1, a2);
    *(uint64_t*)(a1 + 0x108) = *(uint64_t*)(self + 0x108);
    t0 = *(float*)(self + 0x3c);
    t1 = *(float*)(self + 0x38);
    t2 = *(float*)(self + 0x34);
    *(uint32_t*)(a1 + 0x30) = *(uint32_t*)(self + 0x30);
    *(float*)(a1 + 0x34) = t2;
    *(float*)(a1 + 0x38) = t1;
    *(float*)(a1 + 0x3c) = t0;
    t3 = *(float*)(self + 0x44);
    t4 = *(float*)(self + 0x48);
    t5 = *(float*)(self + 0x4c);
    *(uint32_t*)(a1 + 0x40) = *(uint32_t*)(self + 0x40);
    *(float*)(a1 + 0x44) = t3;
    *(float*)(a1 + 0x48) = t4;
    *(float*)(a1 + 0x4c) = t5;
    t6 = *(float*)(self + 0x54);
    t7 = *(float*)(self + 0x58);
    t8 = *(float*)(self + 0x5c);
    *(uint32_t*)(a1 + 0x50) = *(uint32_t*)(self + 0x50);
    *(float*)(a1 + 0x54) = t6;
    *(float*)(a1 + 0x58) = t7;
    *(float*)(a1 + 0x5c) = t8;
    *(uint32_t*)(a1 + 0x60) = *(uint32_t*)(self + 0x60);
    *(uint32_t*)(a1 + 0x64) = *(uint32_t*)(self + 0x64);
    *(uint32_t*)(a1 + 0x68) = *(uint32_t*)(self + 0x68);
    *(uint32_t*)(a1 + 0x6c) = *(uint32_t*)(self + 0x6c);
    t9 = *(uint64_t*)(self + 0x100);
    if ((t9 != (uint64_t)0)) {
        t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9);
        r11 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0xd0))(t9, a2);
        t12 = *(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0xd0);
        t13 = *(uint64_t*)(a1 + 0x100);
        if ((t13 != r11)) {
            if ((r11 != (uint64_t)0)) {
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)r11 + 0x8));
                v0 = r11;
            } else {
                v0 = (uint64_t)0;
            }
            *(uint64_t*)(a1 + 0x100) = v0;
            if ((t13 != (uint64_t)0)) {
                r14 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
                if ((r14 == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t13) + 0x8))();
                }
            }
        }
        if ((*(uint64_t*)(a1 + 0x100) != (uint64_t)0)) {
            if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1 + 0x100) + 0x10) != (uint64_t)a1)) {
                ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1 + 0x100)) + 0x140))(*(uint64_t*)(a1 + 0x100), a1);
            }
        }
    }
}
}   // namespace ns_NiAVObject_CopyMembers

// @f4 0x141ba3860
namespace ns_NiAVObject_LoadBinary {
// src: PC_PDB_2019 0x141ba3860
// NiAVObject::LoadBinary

class NiStream;

struct NiPoint3
{
    float x;                     // +0x00
    float y;                     // +0x04
    float z;                     // +0x08

    void NiPoint3_LoadBinary(NiStream& kStream);
};

struct NiMatrix3
{
    float m_fEntry[0x30 / 4];    // +0x00

    void NiMatrix3_LoadBinary(NiStream& kStream);
};

struct NiTransform
{
    NiMatrix3 kRot;              // +0x00
    NiPoint3 kTranslate;         // +0x30
    float fScale;                // +0x3C
};

struct NiTFlags64
{
    unsigned __int64 uiFlags;    // +0x00
};

struct BSStreamHeader
{
    unsigned int uiVersion;      // +0x00
};

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned __int64 Read(void* pvBuffer, unsigned int uiBytes);

    unsigned __int64 m_uiBytesRead;   // +0x08
};

class NiStream
{
public:
    unsigned char pad_00[0x08];            // +0x00
    BSStreamHeader m_BSStreamHeader;       // +0x08
    unsigned char pad_10[0x398 - 0x10];    // +0x10
    NiBinaryStream* m_pkIstr;              // +0x398

    unsigned int NiStream_ReadMultipleLinkIDs();          // ReadMultipleLinkIDs
    void NiStream_ReadLinkID();                  // ReadLinkID
};

class NiObjectNET
{
public:
    virtual void NiObjectNET_LoadBinary(NiStream& kStream);

    unsigned char pad_08[0x28 - 0x08];     // +0x08
};

class NiAVObject : public NiObjectNET
{
public:
    void* m_pkParent;                      // +0x28
    NiTransform m_kLocal;                  // +0x30
    NiTransform m_kWorld;                  // +0x70
    unsigned char m_kWorldBound[0x10];     // +0xB0
    NiTransform m_kPreviousWorld;          // +0xC0
    void* m_spCollisionObject;             // +0x100
    NiTFlags64 m_uFlags;                   // +0x108

    virtual void LoadBinary(NiStream& kStream);
};

void NiAVObject::LoadBinary(NiStream& kStream)
{
    NiObjectNET::NiObjectNET_LoadBinary(kStream);

    NiBinaryStream* pIstr = kStream.m_pkIstr;
    unsigned int uiFlags = 0;
    pIstr->m_uiBytesRead += pIstr->Read(&uiFlags, 4);

    unsigned int uiObjectFlags = uiFlags;
    if (kStream.m_BSStreamHeader.uiVersion < 0x75)
    {
        uiObjectFlags &= ~0x1000;
        if (uiObjectFlags & 0x08000000)
        {
            uiObjectFlags &= ~0x08000000;
            uiObjectFlags |= 0x1000;
        }
    }

    m_uFlags.uiFlags = (m_uFlags.uiFlags & ~0xFFFFFFull) | (uiObjectFlags & 0xFFFFFF);

    m_kLocal.kTranslate.NiPoint3_LoadBinary(kStream);
    m_kLocal.kRot.NiMatrix3_LoadBinary(kStream);

    pIstr = kStream.m_pkIstr;
    pIstr->m_uiBytesRead += pIstr->Read(&m_kLocal.fScale, 4);

    if (kStream.m_BSStreamHeader.uiVersion < 0x44)
        kStream.NiStream_ReadMultipleLinkIDs();

    kStream.NiStream_ReadLinkID();

    m_uFlags.uiFlags = (m_uFlags.uiFlags & ~0x10ull) | 0xE;
}
}   // namespace ns_NiAVObject_LoadBinary

// @f4 0x141ba3950
namespace ns_NiAVObject_LinkObject {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct NiRefObject_141ba3950
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target_141ba3950 : NiRefObject_141ba3950
{
    virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6();
    virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21();
    virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26();
    virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41();
    virtual void Slot42();
    virtual void Apply(uint32_t value, uint32_t flag);
};

struct Node_141ba3950
{
    uint8_t pad00[0x200];
    uint32_t value;             // 0x200
};


void NiObjectNET_LinkObject(void* self, void* src) throw();
Target_141ba3950* NiStream_GetObjectFromLinkID(void* src) throw();


struct Obj_141ba3950
{
    uint8_t pad00[0x100];
    Target_141ba3950* held;    // 0x100

    void NiAVObject_LinkObject(Node_141ba3950* src);
};

void Obj_141ba3950::NiAVObject_LinkObject(Node_141ba3950* src)
{
    NiObjectNET_LinkObject(this, src);
    Target_141ba3950* newObj = NiStream_GetObjectFromLinkID(src);
    Target_141ba3950* old = held;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        held = newObj;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
    if (held)
        held->Apply(src->value, 0);
}
}   // namespace ns_NiAVObject_LinkObject

// @f4 0x141ba39d0
namespace ns_NiAVObject_RegisterStreamables {
// Registers a scene object with the stream: its base class's objects, then its collision object.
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

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject
{
public:
    bool NiObjectNET_RegisterStreamables(NiStream& stream);   // NiObjectNET::RegisterStreamables, the base class's own
};

// src: RTTI (NiCollisionObject)
class NiCollisionObject : public NiObject
{
};

// src: RTTI (NiAVObject); collisionObject after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObjectNET
{
public:
    bool NiAVObject_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0xF0];
    NiCollisionObject* collisionObject;
};

bool NiAVObject::NiAVObject_RegisterStreamables(NiStream& stream)
{
    if (!NiObjectNET::NiObjectNET_RegisterStreamables(stream))
        return false;
    if (collisionObject)
        collisionObject->RegisterStreamables(stream);
    return true;
}
}   // namespace ns_NiAVObject_RegisterStreamables

// @f4 0x141ba3a20
namespace ns_NiAVObject_SaveBinary {
// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    void *vtbl;
    char pad[0x398];
    NiBinaryStream *m_pkOstr; // offset 0x3a0
};

// NiMatrix3 // src: PDB 1.10.155
struct NiMatrix3
{
    char pad[0x30];
};

// NiTransform // src: PDB 1.10.155
struct NiTransform
{
    NiMatrix3 m_Rotate;   // offset 0x0
    NiPoint3 m_Translate; // offset 0x30
    float m_fScale;       // offset 0x3c
};

// NiAVObject // src: PDB 1.10.155
struct NiAVObject
{
    char pad[0x28];
    void *m_pkParent;             // offset 0x28
    NiTransform m_kLocal;         // offset 0x30
    char pad2[0x90];
    void *m_spCollisionObject;    // offset 0x100
    uint64_t m_uFlags;            // offset 0x108
};

// NiObjectNET::SaveBinary // src: PDB 1.10.155
void __fastcall NiObjectNET_SaveBinary(NiAVObject *object, NiStream *stream);

// NiPoint3::SaveBinary // src: PDB 1.10.155
void __fastcall NiPoint3_SaveBinary(NiPoint3 *point, NiStream *stream);

// NiMatrix3::SaveBinary // src: PDB 1.10.155
void __fastcall NiMatrix3_SaveBinary(NiMatrix3 *matrix, NiStream *stream);

// NiAVObject::SaveBinary // src: PDB 1.10.155
void __fastcall NiAVObject_SaveBinary(NiAVObject *thisObj, NiStream *stream)
{
    NiObjectNET_SaveBinary(thisObj, stream);

    uint32_t uflags = (uint32_t)thisObj->m_uFlags;
    NiBinaryStream *ostr = stream->m_pkOstr;
    ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, &uflags, 4u);

    NiPoint3_SaveBinary(&thisObj->m_kLocal.m_Translate, stream);
    NiMatrix3_SaveBinary(&thisObj->m_kLocal.m_Rotate, stream);

    ostr = stream->m_pkOstr;
    ostr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)ostr->vtbl)[0x30 / 8])(ostr, &thisObj->m_kLocal.m_fScale, 4u);

    ((void (*)(NiStream *, void *))((void **)stream->vtbl)[0x58 / 8])(stream, thisObj->m_spCollisionObject);
}
}   // namespace ns_NiAVObject_SaveBinary

// @f4 0x141ba3ac0
namespace ns_NiAVObject_IsEqual {
class NiObject : public NiRefObject
{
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
    virtual bool IsEqual(NiObject* pkObject);
};

class NiObjectNET : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    char pad[0x18];
};

class NiTransform
{
public:
    bool operator!=(const NiTransform& xform) const;
    char data[0x40];
};

class NiCollisionObject : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    void* m_pkParent;                       // 0x28
    NiTransform m_kLocal;                   // 0x30
    char pad70[0x100 - 0x70];
    NiCollisionObject* m_spCollisionObject; // 0x100
    uint64_t m_uFlags;                      // 0x108
};

// src: PC_PDB_2019 0x141ba3ac0
bool NiAVObject::IsEqual(NiObject* pkObject)
{
    if (!NiObjectNET::IsEqual(pkObject))
        return false;
    NiAVObject* pkObj = (NiAVObject*)pkObject;
    if ((m_uFlags & 1) != (pkObj->m_uFlags & 1))
        return false;
    if (m_kLocal != pkObj->m_kLocal)
        return false;
    NiCollisionObject* pkThisCol = m_spCollisionObject;
    NiCollisionObject* pkOtherCol = pkObj->m_spCollisionObject;
    if (pkThisCol && pkOtherCol)
    {
        if (!pkThisCol->IsEqual(pkOtherCol))
            return false;
    }
    else if (pkThisCol != pkOtherCol)
    {
        return false;
    }
    return true;
}
}   // namespace ns_NiAVObject_IsEqual

// @f4 0x141ba3be0
namespace ns_NiAVObject_Update {
inline bool IsRequestForwardingSuppressed(uint32_t flags) {
  return (flags >> 9) & 1;
}

// src: reasoned initialization and conditional forwarding of a request.
void ProcessForwardableRequest(void *object, void *request) {
  uint8_t *data = static_cast<uint8_t *>(request);
  *reinterpret_cast<uint16_t *>(data + 0x12) = 0;
  *reinterpret_cast<uint32_t *>(data + 0x14) = 0;
  typedef void (*Initialize)(void *, void *, uint32_t);
  reinterpret_cast<Initialize>((*static_cast<void ***>(object))[48])(
      object, request, 0);
  void *receiver = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(object) + 0x28);
  if (receiver && !IsRequestForwardingSuppressed(
                      *reinterpret_cast<const uint32_t *>(data + 0x10))) {
    typedef void (*Forward)(void *, void *);
    reinterpret_cast<Forward>((*static_cast<void ***>(receiver))[66])(
        receiver, request);
  }
}
}   // namespace ns_NiAVObject_Update

// @f4 0x141ba3c40
namespace ns_NiAVObject_UpdateSelected {
inline bool IsRequestForwardingSuppressed(uint32_t flags) {
  return (flags >> 9) & 1;
}

// src: reasoned initialization and forwarding of an alternate request.
void ProcessAlternateForwardableRequest(void *object, void *request) {
  uint8_t *data = static_cast<uint8_t *>(request);
  *reinterpret_cast<uint16_t *>(data + 0x12) = 0;
  *reinterpret_cast<uint32_t *>(data + 0x14) = 0;
  typedef void (*Initialize)(void *, void *, uint32_t);
  reinterpret_cast<Initialize>((*static_cast<void ***>(object))[49])(
      object, request, 0);
  void *receiver = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(object) + 0x28);
  if (receiver && !IsRequestForwardingSuppressed(
                      *reinterpret_cast<const uint32_t *>(data + 0x10))) {
    typedef void (*Forward)(void *, void *);
    reinterpret_cast<Forward>((*static_cast<void ***>(receiver))[66])(
        receiver, request);
  }
}
}   // namespace ns_NiAVObject_UpdateSelected

// @f4 0x141ba3ca0
namespace ns_NiAVObject_UpdateControllers {
struct SceneUpdate
{
    std::aligned_storage<0x10, 8>::type updateState;
    uint8_t flags;
};

struct SceneObject;
struct SceneObjectDispatch
{
    std::aligned_storage<0x150, 8>::type objectMethods;
    void (*Update)(SceneObject* object, SceneUpdate& update);
};

struct SceneObject
{
    const SceneObjectDispatch* dispatch;
    std::aligned_storage<0x10, 8>::type objectState;
    SceneObject* firstLinkedObject;
    std::aligned_storage<0x20, 8>::type linkState;
    SceneObject* nextLinkedObject;
};

void NiAVObject_UpdateControllers(SceneObject* object, SceneUpdate& update)
{
    if (update.flags & 1)
    {
        for (SceneObject* link = object->firstLinkedObject; link; link = link->nextLinkedObject)
            link->dispatch->Update(link, update);
    }
}
}   // namespace ns_NiAVObject_UpdateControllers

// @f4 0x141ba3cf0
namespace ns_NiAVObject_PerformOp {
class NiAVObject;

// Visitor over scene-graph objects; slot 1 visits one object.
class NiVisitor
{
public:
    virtual ~NiVisitor();
    virtual void Visit(NiAVObject* object);
};

// Scene-graph object.  src: RTTI
class NiAVObject
{
public:
    void NiAVObject_PerformOp(NiVisitor* visitor);
};

// Lets the visitor visit this object.
void NiAVObject::NiAVObject_PerformOp(NiVisitor* visitor)
{
    visitor->Visit(this);
}
}   // namespace ns_NiAVObject_PerformOp

// @f4 0x141ba3d10
namespace ns_NiAVObject_SetMaterialNeedsUpdate {
class BGSDecalNode;

void NiAVObject_SetMaterialNeedsUpdate(BGSDecalNode*)
{
}
}   // namespace ns_NiAVObject_SetMaterialNeedsUpdate

// @f4 0x141ba3d20
namespace ns_NiAVObject_SetDefaultMaterialNeedsUpdateFlag {
class BGSDecalNode;

void NiAVObject_SetDefaultMaterialNeedsUpdateFlag(BGSDecalNode*)
{
}
}   // namespace ns_NiAVObject_SetDefaultMaterialNeedsUpdateFlag

// @f4 0x141ba3d30
namespace ns_NiAVObject_SetAppCulled {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0xd8];
    unsigned char m108; // +0x108
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0xd8];
    unsigned __int64 m108; // +0x108
};


void NiAVObject_SetAppCulled(Object* apArg1, unsigned char apArg2)
{
    if ((apArg1->m108 & 1) != apArg2)
    {
        if (apArg2 != 0)
        {
            (*(__int64*)&apArg1->m108) |= 1;
        }
        else
        {
            (*(__int64*)&apArg1->m108) &= -2;
        }
        (*(__int64*)&apArg1->m108) |= 0x20000000;
        if ((&apArg1->m28)[0] != 0)
        {
            void* value4 = apArg1->m28;
            Object2* cur = (Object2*)value4;
            unsigned __int64 value6;
            do
            {
                if ((((uint8_t)(cur->m108 >> 29) & 1)) != 0)
                {
                    return;
                }
                value6 = cur->m108 >> 0x1d;
                cur->m108 = ((unsigned __int64)cur->m108) | 0x20000000;
                cur = (Object2*)cur->m28;
            } while (cur != 0);
        }
    }
}
}   // namespace ns_NiAVObject_SetAppCulled

// @f4 0x141ba3da0
namespace ns_NiAVObject_GetObjectByName {
// Reasoned: this node when it has the key, else NULL.
struct NiAVObject_GetObjectByName_Node
{
    NiAVObject_GetObjectByName_Node* NiAVObject_GetObjectByName(void* const* key);

    uint8_t unk00[0x10];
    void*   key; // 0x10
};

NiAVObject_GetObjectByName_Node* NiAVObject_GetObjectByName_Node::NiAVObject_GetObjectByName(void* const* k)
{
    return key == *k ? this : NULL;
}
}   // namespace ns_NiAVObject_GetObjectByName

// @f4 0x141ba3dc0
namespace ns_NiAVObject_SetSelectiveUpdateFlags {
class NiTimeController
{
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual bool IsTransformController() const;  // slot 44

    uint8_t unk08[0x38];
    NiTimeController* next;  // 40
};

struct NiFlags
{
    uint64_t value;

    void SetBit(bool set, uint64_t mask)
    {
        if (set)
            value |= mask;
        else
            value &= ~mask;
    }
};

struct NiAVObject
{
    uint8_t unk00[0x18];
    NiTimeController* controllers;  // 18
    uint8_t unk20[0x108 - 0x20];
    NiFlags flags;  // 108

    bool IsFlag80Set() const { return (flags.value >> 7) & 1; }
    void NiAVObject_SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
};

// Works out the selective-update flags of the object from its controllers and flags.
void NiAVObject::NiAVObject_SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid)
{
    bool hasTransform = false;
    for (NiTimeController* controller = controllers; controller; controller = controller->next)
    {
        if (controller->IsTransformController())
        {
            hasTransform = true;
            break;
        }
    }
    rigid = !hasTransform && !IsFlag80Set();
    if (!selectiveUpdateTransforms)
        selectiveUpdateTransforms = !rigid;
    if (selectiveUpdateTransforms || controllers)
        selectiveUpdate = true;
    else
        selectiveUpdate = false;
    flags.SetBit(selectiveUpdate, 2);
    flags.SetBit(selectiveUpdateTransforms, 4);
    flags.SetBit(true, 0x10);
}
}   // namespace ns_NiAVObject_SetSelectiveUpdateFlags

// @f4 0x141ba3ea0
namespace ns_NiAVObject_UpdateDownwardPass {
struct UpdateData141ba3ea0 {
    char pad00[0x10];
    uint32_t flags;  // 10
};

// A time controller; slot 42 updates it; controllers are chained through +0x40.
struct Controller141ba3ea0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Update(UpdateData141ba3ea0& data);  // 42
    char pad08[0x38];
    Controller141ba3ea0* next;  // 40
};

// Stand-in for NiAVObject.
struct AVObject141ba3ea0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void UpdateWorldBound();                       // 51
    virtual void UpdateWorldData(UpdateData141ba3ea0& data);  // 52
    char pad08[0x10];
    Controller141ba3ea0* controllers;  // 18
    char pad20[0xe8];
    uint64_t flags;                    // 108

    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    void NiAVObject_UpdateDownwardPass(UpdateData141ba3ea0& data);
};

// src: RTTI - NiAVObject, virtual function slot 48: run the controllers when asked, update world data and bound,
// and mark the update when the object is not flagged (bit 30).
void AVObject141ba3ea0::NiAVObject_UpdateDownwardPass(UpdateData141ba3ea0& data)
{
    if (data.flags & 1)
    {
        for (Controller141ba3ea0* controller = controllers; controller != NULL; controller = controller->next)
        {
            controller->Update(data);
        }
    }
    UpdateWorldData(data);
    UpdateWorldBound();
    if (!TestFlag(30))
    {
        data.flags |= 0x80000;
    }
}
}   // namespace ns_NiAVObject_UpdateDownwardPass

// @f4 0x141ba3f30
namespace ns_NiAVObject_UpdateSelectedDownwardPass {
struct UpdateContext
{
    float time;
    float deltaTime;
    void* scene;
    uint32_t flags;

    bool UpdateControllers() const { return (static_cast<uint8_t>(flags) & 1) != 0; }
    bool SkipTransform() const { return ((flags >> 1) & 1) != 0; }

    void SetUpdateControllers(bool enabled)
    {
        if (enabled)
            flags |= 1;
        else
            flags &= ~1u;
    }
};

struct NiTimeController
{
    typedef void (*UpdateMethod)(NiTimeController*, UpdateContext&);
    const void* const* methods;
    uint32_t referenceCount;
    uint16_t flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    float lastWeightedTime;
    void* target;
    NiTimeController* next;

    void Update(UpdateContext& context)
    {
        reinterpret_cast<UpdateMethod>(methods[42])(this, context);
    }
};

struct NiTransform
{
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct NiBound
{
    float center[3];
    float radius;
};

struct NiAVObject
{
    typedef void (*UpdateTransformMethod)(NiAVObject*, UpdateContext&);
    typedef void (*UpdateBoundsMethod)(NiAVObject*);
    const void* const* methods;
    uint32_t referenceCount;
    const void* name;
    NiTimeController* controllers;
    void* extraData;
    void* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    void* collisionObject;
    uint64_t flags;

    bool HasSelectiveControllerUpdate() const { return (static_cast<uint8_t>(flags >> 3) & 1) != 0; }
    bool HasSelectiveTransformUpdate() const { return (static_cast<uint8_t>(flags >> 2) & 1) != 0; }

    void NiAVObject_UpdateSelectedDownwardPass(UpdateContext& context);
};

void NiAVObject::NiAVObject_UpdateSelectedDownwardPass(UpdateContext& context)
{
    const bool updateControllers = context.UpdateControllers();
    context.SetUpdateControllers(HasSelectiveControllerUpdate());
    if (context.UpdateControllers())
    {
        for (NiTimeController* controller = controllers; controller; controller = controller->next)
            controller->Update(context);
    }
    context.SetUpdateControllers(updateControllers);

    if (!context.SkipTransform() && HasSelectiveTransformUpdate())
    {
        reinterpret_cast<UpdateTransformMethod>(methods[52])(this, context);
        reinterpret_cast<UpdateBoundsMethod>(methods[51])(this);
        if ((static_cast<uint8_t>(flags >> 30) & 1) == 0)
            context.flags |= 0x80000;
    }
}
}   // namespace ns_NiAVObject_UpdateSelectedDownwardPass

// @f4 0x141ba4010
namespace ns_NiAVObject_UpdateRigidDownwardPass {
// NiAVObject_UpdateRigidDownwardPass: NiAVObject's rigid downward update pass (slot 0x32 of its vtable; src: CommonLibF4 NiAVObject.h,
// UpdateRigidDownwardPass, the vtable from the f4decomp symbol map): its controllers run only when the object's flag
// bit 3 asks for it (the update's own bit 0 is restored after), then, unless the update's bit 1 is set, an object
// with flag bit 2 updates its world data and bound and, without flag bit 30, marks the update (bit 19).
// Stand-ins after the matched 0x141ba7af0 source and CommonLibF4 (NiObject.h, NiObjectNET.h, NiAVObject.h,
// NiTimeController.h); unnamed slots and fields by offset.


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
class NiUpdateData
{
public:
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown000[0x10];
    uint32_t flags;
};

class NiBound
{
public:
    void SetCenterAndRadius(const NiPoint3& newCenter, float newRadius)
    {
        center = newCenter;
        radius = newRadius;
    }

    NiPoint3 center;
    float radius;
};

class NiAlphaProperty;
class PerformOpFunc;
class BSFixedString;
class NiNode;

// src: RTTI (NiTimeController); next after the NIF format (NifTools nif.xml: Next Controller).
class NiTimeController : public NiObject
{
public:
    // Slots 0x140-0x148 are not used here; named by their offsets.
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150(NiUpdateData& data);   // updates the controller

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

// NiAVObject's slots 28-34 after CommonLibF4 NiAVObject.h.
class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    void NiAVObject_UpdateRigidDownwardPass(NiUpdateData& data, uint32_t updateFlags);   // UpdateRigidDownwardPass (slot 0x32)
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown010[0x8];
    NiTimeController* controllers;       // NiObjectNET's controller list (src: CommonLibF4 NiObjectNET.h)
    unsigned char unknown020[0xE8];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};

void NiAVObject::NiAVObject_UpdateRigidDownwardPass(NiUpdateData& data, uint32_t updateFlags)
{
    bool controllersFlag = (data.flags & 1) != 0;
    if (TestFlag(3))
        data.flags |= 1;
    else
        data.flags &= ~1;
    if (data.flags & 1)
    {
        for (NiTimeController* controller = controllers; controller; controller = controller->next)
            controller->unknown150(data);
    }
    if (controllersFlag)
        data.flags |= 1;
    else
        data.flags &= ~1;
    if (!data.TestFlag(1) && TestFlag(2))
    {
        UpdateWorldData(&data);
        UpdateWorldBound();
        if (!TestFlag(30))
            data.flags |= 0x80000;
    }
}
}   // namespace ns_NiAVObject_UpdateRigidDownwardPass

// @f4 0x141ba40f0
namespace ns_NiAVObject_UpdateWorldData {
struct NiPoint4 {
    float x, y, z, w;
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
    NiPoint4& operator=(const NiPoint4& rhs) {
        Set(rhs.x, rhs.y, rhs.z, rhs.w);
        return *this;
    }
};
struct NiMatrix3 { NiPoint4 entry[3]; };
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform NiTransform_operator_mul_BGSInteractionUtils(const NiTransform& rhs) const;
};

struct NiUpdateData {
    float time;
    void* camera;
    unsigned flags;
    bool skipsCollisionUpdate() const { return (flags & (1u << 11)) != 0; }
};
struct NiCollisionObject;
struct CollisionOperations {
    void* inherited[41];
    void (*updateWorldData)(NiCollisionObject*, NiUpdateData&);
};
struct NiCollisionObject { CollisionOperations* operations; };
struct NiAVObject {
    unsigned char objectNet[0x28];
    NiAVObject* parent;
    NiTransform local, world;
    float worldBound[4];
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    unsigned __int64 flags;
    bool inheritsParentTransform() const { return (flags & (1ull << 45)) != 0; }
    void UpdateWorldData(NiUpdateData* data);
};

// src: public NiAVObject and NiCollisionObject virtual interfaces
void NiAVObject::UpdateWorldData(NiUpdateData* data) {
    if (data && collisionObject) {
        if (!data->skipsCollisionUpdate())
            collisionObject->operations->updateWorldData(collisionObject, *data);
        return;
    }
    previousWorld = world;
    if (parent) {
        if (inheritsParentTransform())
            world = parent->world;
        else
            world = parent->world.NiTransform_operator_mul_BGSInteractionUtils(local);
    } else {
        world = local;
    }
}
}   // namespace ns_NiAVObject_UpdateWorldData

// @f4 0x141ba4470
namespace ns_NiAVObject_CopyTransforms {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned int m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_spExtraDataList;
};

class NiAVObject : public NiObjectNET
{
public:
    void CopyTransforms(const NiAVObject* pkSrc);

    void* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

// src: PC_PDB_2019 0x141ba4470
void NiAVObject::CopyTransforms(const NiAVObject* pkSrc)
{
    m_kLocal = pkSrc->m_kLocal;
    m_kWorld = pkSrc->m_kWorld;
}
}   // namespace ns_NiAVObject_CopyTransforms

// @f4 0x141ba45d0
namespace ns_NiAVObject_UpdateTransformAndBounds {
struct NiUpdateData {
    char reserved[0x10];
    unsigned int flags;
};
class NiAVObject {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual void UnusedSlot31();
    virtual void UnusedSlot32();
    virtual void UnusedSlot33();
    virtual void UnusedSlot34();
    virtual void UnusedSlot35();
    virtual void UnusedSlot36();
    virtual void UnusedSlot37();
    virtual void UnusedSlot38();
    virtual void UnusedSlot39();
    virtual void UnusedSlot40();
    virtual void UnusedSlot41();
    virtual void UnusedSlot42();
    virtual void UnusedSlot43();
    virtual void UnusedSlot44();
    virtual void UnusedSlot45();
    virtual void UnusedSlot46();
    virtual void UnusedSlot47();
    virtual void UnusedSlot48();
    virtual void UnusedSlot49();
    virtual void UnusedSlot50();
    virtual void FinishUpdate();
    virtual void UpdateChildren(NiUpdateData& data);
    virtual void NiAVObject_UpdateTransformAndBounds(NiUpdateData& data);
    char reserved[0x100];
    uint64_t flags;   // 0x108
    bool GetBit2() const { return (flags >> 2) & 1; }
    bool GetBit30() const { return (flags >> 30) & 1; }
};
void NiAVObject::NiAVObject_UpdateTransformAndBounds(NiUpdateData& data)
{
    if (GetBit2())
    {
        UpdateChildren(data);
        FinishUpdate();
        if (!GetBit30())
            data.flags |= 0x80000;
    }
}
}   // namespace ns_NiAVObject_UpdateTransformAndBounds

// @f4 0x141ba4630
namespace ns_NiAVObject_UpdateTransforms {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
};


void NiAVObject_UpdateTransforms(Object* apArg1)
{
    apArg1->vf52();
}
}   // namespace ns_NiAVObject_UpdateTransforms

// @f4 0x141ba4640
namespace ns_NiAVObject_PreAttachUpdate {
// Updates an object before it is attached: under its future parent for the update, then without a parent again.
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
class NiNode;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class BSFixedString;

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject
{
public:
    unsigned char unknown010[0x18];
};

// src: RTTI (NiAVObject); slots 28-30 and parent after CommonLibF4 NiAVObject.h
class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* prop);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool appCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool selectiveUpdateTransforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, uint32_t flags);

    void NiAVObject_PreAttachUpdate(NiNode* eventualParent, NiUpdateData& data);   // NiAVObject's PreAttachUpdate (src: CommonLibF4 NiAVObject.h, slot 37)

    NiNode* parent;   // 028
};

void NiAVObject::NiAVObject_PreAttachUpdate(NiNode* eventualParent, NiUpdateData& data)
{
    parent = eventualParent;
    UpdateDownwardPass(data, 0);
    parent = NULL;
}
}   // namespace ns_NiAVObject_PreAttachUpdate

// @f4 0x141ba4680
namespace ns_NiAVObject_PostAttachUpdate {
// Stand-in for the small parameter block assembled on the stack and handed to both
// virtual calls: a float, two pointer-sized fields and a dword status field.
struct DecalParam {
    float        value;   // 0x00
    void*        unk08;   // 0x08
    void*        unk10;   // 0x10
    unsigned int flags;   // 0x18
};

struct DecalManager;

// Stand-in for BGSDecalNode. src: RTTI (BGSDecalNode, virtual function slot 56).
// Only the virtual slots this function reaches and the manager pointer at +0x28 are
// known from its code; the other data members are unnamed.
struct BGSDecalNode {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void vm53(DecalParam* param);  // 0x1A8: receives the parameter block
    unsigned __int64 unk08;                // 0x08
    unsigned __int64 unk10;                // 0x10
    unsigned __int64 unk18;                // 0x18
    unsigned __int64 unk20;                // 0x20
    DecalManager*    manager;              // 0x28: object driven by the second call
};

// Stand-in for the manager object: only the virtual slot reached here is known.
struct DecalManager {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void vm53();
    virtual void vm54();
    virtual void vm55();
    virtual void vm56();
    virtual void vm57();
    virtual void vm58();
    virtual void vm59();
    virtual void vm60();
    virtual void vm61();
    virtual void vm62();
    virtual void vm63();
    virtual void vm64();
    virtual void vm65();
    virtual void vm66(DecalParam* param);  // 0x210: receives the parameter block
};

// Builds a zeroed parameter block, hands it to the node's own slot 53 and then to the
// manager held at node+0x28 through its slot 66.
void NiAVObject_PostAttachUpdate(BGSDecalNode* node)
{
    DecalParam param = { 0.0f, 0, 0, 0 };
    node->vm53(&param);
    node->manager->vm66(&param);
}
}   // namespace ns_NiAVObject_PostAttachUpdate

// @f4 0x141ba46d0
namespace ns_NiAVObject_AttachParent {
struct NiAVObject_AttachParent_Sub {
    virtual void NiAVObject_AttachParent_v000();
    virtual void NiAVObject_AttachParent_v008();
    virtual void NiAVObject_AttachParent_v010();
    virtual void NiAVObject_AttachParent_v018();
    virtual void NiAVObject_AttachParent_v020();
    virtual void NiAVObject_AttachParent_v028();
    virtual void NiAVObject_AttachParent_v030();
    virtual void NiAVObject_AttachParent_v038();
    virtual void NiAVObject_AttachParent_v040();
    virtual void NiAVObject_AttachParent_v048();
    virtual void NiAVObject_AttachParent_v050();
    virtual void NiAVObject_AttachParent_v058();
    virtual void NiAVObject_AttachParent_v060();
    virtual void NiAVObject_AttachParent_v068();
    virtual void NiAVObject_AttachParent_v070();
    virtual void NiAVObject_AttachParent_v078();
    virtual void NiAVObject_AttachParent_v080();
    virtual void NiAVObject_AttachParent_v088();
    virtual void NiAVObject_AttachParent_v090();
    virtual void NiAVObject_AttachParent_v098();
    virtual void NiAVObject_AttachParent_v0a0();
    virtual void NiAVObject_AttachParent_v0a8();
    virtual void NiAVObject_AttachParent_v0b0();
    virtual void NiAVObject_AttachParent_v0b8();
    virtual void NiAVObject_AttachParent_v0c0();
    virtual void NiAVObject_AttachParent_v0c8();
    virtual void NiAVObject_AttachParent_v0d0();
    virtual void NiAVObject_AttachParent_v0d8();
    virtual void NiAVObject_AttachParent_v0e0();
    virtual void NiAVObject_AttachParent_v0e8();
    virtual void NiAVObject_AttachParent_v0f0();
    virtual void NiAVObject_AttachParent_v0f8();
    virtual void NiAVObject_AttachParent_v100();
    virtual void NiAVObject_AttachParent_v108();
    virtual void NiAVObject_AttachParent_v110();
    virtual void NiAVObject_AttachParent_v118();
    virtual void NiAVObject_AttachParent_v120();
    virtual void NiAVObject_AttachParent_v128();
    virtual void NiAVObject_AttachParent_v130();
    virtual void NiAVObject_AttachParent_v138();
    virtual void NiAVObject_AttachParent_v140();
    virtual void NiAVObject_AttachParent_v148();
    virtual void NiAVObject_AttachParent_v150();
    virtual void NiAVObject_AttachParent_v158();
    virtual void NiAVObject_AttachParent_v160();
    virtual void NiAVObject_AttachParent_v168();
    virtual void NiAVObject_AttachParent_v170();
    virtual void NiAVObject_AttachParent_v178();
    virtual void NiAVObject_AttachParent_v180();
    virtual void NiAVObject_AttachParent_v188();
    virtual void NiAVObject_AttachParent_v190();
    virtual void NiAVObject_AttachParent_v198();
    virtual void NiAVObject_AttachParent_v1a0();
    virtual void NiAVObject_AttachParent_v1a8();
    virtual void NiAVObject_AttachParent_v1b0();
    virtual void NiAVObject_AttachParent_v1b8();
    virtual void NiAVObject_AttachParent_v1c0();
    virtual void NiAVObject_AttachParent_v1c8();
    virtual void NiAVObject_AttachParent_v1d0();
    virtual void NiAVObject_AttachParent_v1d8();
    virtual void NiAVObject_AttachParent_v1e0();
    virtual void NiAVObject_AttachParent_v1e8(void* obj);
};

struct NiAVObject_AttachParent_Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    NiAVObject_AttachParent_Sub* unk28;
};

extern "C" void NiAVObject_AttachParent(NiAVObject_AttachParent_Obj* self, void* value)
{
    NiAVObject_AttachParent_Sub* sub = self->unk28;
    if (sub != nullptr) {
        sub->NiAVObject_AttachParent_v1e8(self);
    }
    self->unk28 = static_cast<NiAVObject_AttachParent_Sub*>(value);
}
}   // namespace ns_NiAVObject_AttachParent

// @f4 0x141ba4720
namespace ns_NiAVObject_DetachFromScenegraph {
class Owner_141ba4720 {
public:
    virtual void Slot00();
};

class Listener_141ba4720 {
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61(void* object);
};

struct Object_141ba4720 {
    char unk00[0x28];
    Listener_141ba4720* listener;  // 28
};

// src: reasoned; tells the listener (slot 61) about this object, when there is one. Name unknown.
void NiAVObject_DetachFromScenegraph(Object_141ba4720* object)
{
    Listener_141ba4720* listener = object->listener;
    if (listener) {
        listener->Slot61(object);
    }
}
}   // namespace ns_NiAVObject_DetachFromScenegraph

// @f4 0x141ba4740
namespace ns_NiAVObject_Cull {
class NiAVObject_Cull_Listener
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();    virtual void Notify(void* source); // 0xc8
};

// Reasoned: notifies the listener unless flag bit 0 (0x108) is set.
struct NiAVObject_Cull_Object
{
    void NiAVObject_Cull(NiAVObject_Cull_Listener* listener);

    uint8_t unk00[0x108];
    uint8_t flags; // 0x108
};

void NiAVObject_Cull_Object::NiAVObject_Cull(NiAVObject_Cull_Listener* listener)
{
    if ((flags & 1) == 0)
        listener->Notify(this);
}
}   // namespace ns_NiAVObject_Cull

// @f4 0x141ba4770
namespace ns_NiAVObject_OnVisible {
class NiAVObject;

void NiAVObject_OnVisible(NiAVObject*)
{
}
}   // namespace ns_NiAVObject_OnVisible

// @f4 0x141ba4780
namespace ns_NiAVObject_ProcessClone {
struct CloningProcess;

class SceneCloneComponent {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual void UnusedSlot31();
    virtual void ProcessClone(CloningProcess* cloning);
};

struct SceneObject {
    char reserved[0x100];
    SceneCloneComponent* component;
};

void NiObjectNET_ProcessClone(SceneObject* object, CloningProcess* cloning);

void NiAVObject_ProcessClone(SceneObject* object, CloningProcess* cloning) {
    NiObjectNET_ProcessClone(object, cloning);
    if (object->component) {
        object->component->ProcessClone(cloning);
    }
}
}   // namespace ns_NiAVObject_ProcessClone

// @f4 0x141ba47c0
namespace ns_NiAVObject_SetScenegraphChange {
// A scene graph object: parent node at 0x28, 64-bit flags at 0x108 (bit 29: scene graph changed).  src: modding community (F4SE NiAVObject)
class NiAVObject {
public:
    void SetScenegraphChange();

    NiAVObject* GetParent() const { return *reinterpret_cast<NiAVObject* const*>(reinterpret_cast<const char*>(this) + 0x28); }
    uint64_t& Flags() { return *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x108); }
    bool GetFlag(uint32_t bit) { return ((Flags() >> bit) & 1) != 0; }
};

// Marks this object and its parents as changed, up to the first parent already marked.  src: modding community (F4SE 0.6.23)
void NiAVObject::SetScenegraphChange()
{
    Flags() |= 0x20000000;
    for (NiAVObject* node = GetParent(); node; node = node->GetParent()) {
        if (node->GetFlag(29)) {
            break;
        }
        node->Flags() |= 0x20000000;
    }
}
}   // namespace ns_NiAVObject_SetScenegraphChange

// @f4 0x141ba4810
namespace ns_NiAVObject_ShouldMandatoryUpdate {
// Only the fields this function reads.
class NiTimeController
{
public:
    void* vtable;                    // 00
    uint32_t refCount;               // 08
    uint32_t pad0C;                  // 0C
    uint16_t flags;                  // 10
    uint16_t pad12;                  // 12
    float frequency;                 // 14
    float phase;                     // 18
    float loKeyTime;                 // 1C
    float hiKeyTime;                 // 20
    float startTime;                 // 24
    float lastTime;                  // 28
    float weightedLastTime;          // 2C
    float scaledTime;                // 30
    uint32_t pad34;                  // 34
    void* target;                    // 38
    NiTimeController* next;          // 40
};

class NiObjectNET
{
public:
    bool HasControllerWithFlag100() const;

    void* vtable;                    // 00
    uint32_t refCount;               // 08
    uint32_t pad0C;                  // 0C
    const char* name;                // 10
    NiTimeController* controllers;   // 18
};

// src: reasoned name (NiObjectNET walks its NiTimeController chain at +0x18 via next +0x40 and reports
// whether any controller has flag 0x100 set).
bool NiObjectNET::HasControllerWithFlag100() const
{
    bool found = false;
    for (NiTimeController* controller = controllers; controller && !found; controller = controller->next) {
        found = (controller->flags & 0x100) != 0;
    }
    return found;
}
}   // namespace ns_NiAVObject_ShouldMandatoryUpdate

// @f4 0x141ba4840
namespace ns_NiAVObject_DetachParent {
void NiAVObject_DetachParent(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x28) = 0;
}
}   // namespace ns_NiAVObject_DetachParent

// @f4 0x141ba4990
namespace ns_NiAVObject_HasTransformController {
struct Node_141ba4990 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Node_141ba4990* next;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node_141ba4990* child;
};

extern "C" bool NiAVObject_HasTransformController(Node_141ba4990* self)
{
    Node_141ba4990* node = self->next;
    if (node != nullptr) {
        do {
            if (reinterpret_cast<bool (*)(Node_141ba4990*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node->vtable) + 0x160))(node)) {
                return true;
            }
            node = node->child;
        } while (node != nullptr);
    }
    return false;
}
}   // namespace ns_NiAVObject_HasTransformController

// @f4 0x141ba4a10
namespace ns_NiAVObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiAVObject_dtor(void*, int);

void* NiAVObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiAVObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_NiAVObject_scalar_deleting_dtor

// @f4 0x141ba4a70
namespace ns_NiAVObject_AttachProperty {
class NiAVObject;

void NiAVObject_AttachProperty(NiAVObject*)
{
}
}   // namespace ns_NiAVObject_AttachProperty

// @f4 0x141ba4a80
namespace ns_NiStream_GetFileVersion {
struct Obj {
    char m_pad[0x200];
    int m_value;
};

int NiStream_GetFileVersion(Obj* self) { return self->m_value; }
}   // namespace ns_NiStream_GetFileVersion

// @f4 0x141ba4a90
namespace ns_NiAVObject_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiAVObject_ms_RTTI;

class NiAVObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAVObject::GetRTTI() const
{
    return &NiAVObject_ms_RTTI;
}
}   // namespace ns_NiAVObject_GetRTTI

// @f4 0x141ba4aa0
namespace ns_NiAVObject_GetWorldBoundChange {
int NiAVObject_GetWorldBoundChange(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t value = *reinterpret_cast<const uint32_t *>(bytes + 0x108);
  return (value >> 30) & 1;
}
}   // namespace ns_NiAVObject_GetWorldBoundChange

// @f4 0x141ba4ab0
namespace ns_NiTimeController_QMandatoryUpdate {
// An object with packed flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint16_t bits;

    uint32_t NiTimeController_QMandatoryUpdate() const;
};

// The 1-bit field at bit 8.
uint32_t Flags::NiTimeController_QMandatoryUpdate() const
{
    return (bits >> 8) & 1;
}
}   // namespace ns_NiTimeController_QMandatoryUpdate

// @f4 0x141ba4ac0
namespace ns_NiUpdateData_Reset {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields12And14(uint8_t* fields) {
    *reinterpret_cast<uint16_t*>(fields + 18) = 0;
    *reinterpret_cast<uint32_t*>(fields + 20) = 0;
}
}   // namespace ns_NiUpdateData_Reset

// @f4 0x141ba4ad0
namespace ns_NiAVObject_UpdateWorldBound {
class NiAVObject;

void NiAVObject_UpdateWorldBound(NiAVObject*)
{
}
}   // namespace ns_NiAVObject_UpdateWorldBound

// @f4 0x141ba4ae0
namespace ns_NiPointer_NiCollisionObject_getPtr {
__int64 NiPointer_NiCollisionObject_getPtr(const __int64* value)
{
    return *value;
}
}   // namespace ns_NiPointer_NiCollisionObject_getPtr

// @f4 0x142aeec20
namespace ns_init_NiAVObject_NullBoundS {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float NiAVObject_NullBoundS;
extern float NiAVObject_NullBoundS_m_kCenter_y;
extern float NiAVObject_NullBoundS_m_kCenter_z;

void init_NiAVObject_NullBoundS()
{
    NiAVObject_NullBoundS = NiPoint3_ZERO;
    NiAVObject_NullBoundS_m_kCenter_y = NiPoint3_ZERO_y;
    NiAVObject_NullBoundS_m_kCenter_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_NiAVObject_NullBoundS

// @f4 0x142aeec60
namespace ns_init_NiAVObject_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAVObject_ms_RTTI;
extern TypeInfo NiObjectNET_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAVObject type by name.  src: STRING "NiAVObject"
void init_NiAVObject_ms_RTTI()
{
    NiRTTI_ctor(&NiAVObject_ms_RTTI, "NiAVObject", &NiObjectNET_ms_RTTI);
}
}   // namespace ns_init_NiAVObject_ms_RTTI
