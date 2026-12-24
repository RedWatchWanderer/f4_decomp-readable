// Functions of gamebryo/corelibs/nianimation/NiTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <string.h>
#include <atomic>

// @f4 0x141c1fc00
namespace ns_NiTransformInterpolator_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern float NiQuatTransform_INVALID_TRANSLATE;
extern float NiQuatTransform_INVALID_TRANSLATE_y;
extern float NiQuatTransform_INVALID_TRANSLATE_z;
extern unsigned int NiQuatTransform_INVALID_ROTATE;
extern unsigned int NiQuatTransform_INVALID_ROTATE_m_fX;
extern unsigned int NiQuatTransform_INVALID_ROTATE_m_fY;
extern unsigned int NiQuatTransform_INVALID_ROTATE_m_fZ;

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

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    unsigned char m_interpolatorState[8];
};

class NiTransformData : public NiObject
{
};

class NiTransformInterpolator;
extern "C" void NiTransformInterpolator_CopyMembers(NiTransformInterpolator* source, NiTransformInterpolator* clone,
    NiCloningProcess& kCloning);

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiTransformInterpolator() : NiKeyBasedInterpolator()
    {
        m_afRotation[0] = NiQuatTransform_INVALID_TRANSLATE;
        m_afRotation[1] = NiQuatTransform_INVALID_TRANSLATE_y;
        m_afRotation[2] = NiQuatTransform_INVALID_TRANSLATE_z;
        m_uiRotationW = NiQuatTransform_INVALID_ROTATE;
        m_auiTranslate[0] = NiQuatTransform_INVALID_ROTATE_m_fX;
        m_auiTranslate[1] = NiQuatTransform_INVALID_ROTATE_m_fY;
        m_auiTranslate[2] = NiQuatTransform_INVALID_ROTATE_m_fZ;
        m_spData = nullptr;
        m_uiIndices = 0;
        m_usLastScaleIdx = 0;
        m_bPose = 0;
        *reinterpret_cast<unsigned int*>(&m_afRotation[0]) = 0xff7fffff;
        *reinterpret_cast<unsigned int*>(&m_auiTranslate[0]) = 0xff7fffff;
        *reinterpret_cast<unsigned int*>(&m_fScale) = 0xff7fffff;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float m_afRotation[3];
    unsigned int m_uiRotationW;
    unsigned int m_auiTranslate[3];
    float m_fScale;
    NiTransformData* m_spData;
    unsigned int m_uiIndices;
    unsigned short m_usLastScaleIdx;
    unsigned char m_bPose;
};

static_assert(sizeof(NiTransformInterpolator) == 72, "layout");

// src: PC_PDB_2019 0x141c1fc00
NiObject* NiTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiTransformInterpolator* clone = new NiTransformInterpolator;
    NiTransformInterpolator_CopyMembers(this, clone, kCloning);
    return clone;
}
}   // namespace ns_NiTransformInterpolator_CreateClone

// @f4 0x141c1fd40
namespace ns_NiTransformInterpolator_CopyMembers {
class NiCloningProcess;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiTransformInterpolator;
struct NiTransformData;

class NiKeyBasedInterpolator
{
public:
    void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiTransformInterpolator*, NiCloningProcess&);

    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
    NiPointer<NiTransformData> m_spData;
    uint16_t m_usLastTransIdx;
    uint16_t m_usLastRotIdx;
    uint16_t m_usLastScaleIdx;
};

struct NiTransformData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c1fd40 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiTransformInterpolator::CopyMembers(NiTransformInterpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_CopyMembers(dest, cloning);
    dest->unknown018 = this->unknown018;
    dest->unknown01c = this->unknown01c;
    dest->unknown020 = this->unknown020;
    dest->unknown024 = this->unknown024;
    dest->unknown028 = this->unknown028;
    dest->unknown02c = this->unknown02c;
    dest->unknown030 = this->unknown030;
    dest->unknown034 = this->unknown034;
    dest->m_spData = this->m_spData;
    dest->m_usLastTransIdx = this->m_usLastTransIdx;
    dest->m_usLastRotIdx = this->m_usLastRotIdx;
    dest->m_usLastScaleIdx = this->m_usLastScaleIdx;
}
}   // namespace ns_NiTransformInterpolator_CopyMembers

// @f4 0x141c1fe90
namespace ns_NiTransformInterpolator_LinkObject {
void NiKeyBasedInterpolator_LinkObject();

void NiTransformInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiTransformInterpolator_LinkObject

// @f4 0x141c1fea0
namespace ns_NiTransformInterpolator_RegisterStreamables {
// Registers a transform interpolator with the stream: its base class's objects, then its transform data.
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

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    bool NiKeyBasedInterpolator_RegisterStreamables(NiStream& stream);   // NiKeyBasedInterpolator::RegisterStreamables, the base class's own
};

// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    bool NiTransformInterpolator_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

bool NiTransformInterpolator::NiTransformInterpolator_RegisterStreamables(NiStream& stream)
{
    if (!NiKeyBasedInterpolator::NiKeyBasedInterpolator_RegisterStreamables(stream))
        return false;
    if (data)
        data->RegisterStreamables(stream);
    return true;
}
}   // namespace ns_NiTransformInterpolator_RegisterStreamables

// @f4 0x141c1fef0
namespace ns_NiTransformInterpolator_SaveBinary {
// Writes a transform interpolator: its base class's data, its constant transform, then a link to its data.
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

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    void NiKeyBasedInterpolator_SaveBinary(NiStream& stream);   // NiKeyBasedInterpolator::SaveBinary, the base class's own
};

// The transform the interpolator holds when it has no keys (NifTools nif.xml: NiQuatTransform).
class NiQuatTransform
{
public:
    void NiQuatTransform_SaveBinary(NiStream& stream);

    unsigned char unknown000[0x20];
};

// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
};

// src: RTTI (NiTransformInterpolator); its fields as the NIF format names them (NifTools nif.xml).
class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    void NiTransformInterpolator_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x8];
    NiQuatTransform transform;
    NiTransformData* data;
};

void NiTransformInterpolator::NiTransformInterpolator_SaveBinary(NiStream& stream)
{
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_SaveBinary(stream);
    transform.NiQuatTransform_SaveBinary(stream);
    stream.SaveLinkID(data);
}
}   // namespace ns_NiTransformInterpolator_SaveBinary

// @f4 0x141c1ff30
namespace ns_NiTransformInterpolator_IsEqual {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class TransformInterpData {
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
    virtual bool IsEqual(TransformInterpData* other);  // slot 31
};

// src: modding community (NiQuatTransform)
struct TransformInterpValue {
    uint8_t storage[0x20];
};

bool NiQuatTransform_operator_ne(const TransformInterpValue* value, const TransformInterpValue* other);  // NiQuatTransform::operator!=

// src: RTTI (.?AVNiTransformInterpolator@@, a NiKeyBasedInterpolator); fields from this function, names from the
// modding community (Gamebryo)
struct TransformInterpolatorEqualView {
    void* vtable;
    void* unk08;
    void* unk10;
    TransformInterpValue transformValue;  // 18
    TransformInterpData* data;            // 38
};

bool NiKeyBasedInterpolator_IsEqual(TransformInterpolatorEqualView* interpolator, TransformInterpolatorEqualView* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiTransformInterpolator) and RTTI. Equal when the
// base part, the stored transform and the data (both or neither, and then equal) agree.
bool IsEqual(TransformInterpolatorEqualView* interpolator, TransformInterpolatorEqualView* other)
{
    if (!NiKeyBasedInterpolator_IsEqual(interpolator, other)) {
        return false;
    }
    if (NiQuatTransform_operator_ne(&interpolator->transformValue, &other->transformValue)) {
        return false;
    }
    if ((interpolator->data && !other->data) || (!interpolator->data && other->data)) {
        return false;
    }
    if (interpolator->data && !interpolator->data->IsEqual(other->data)) {
        return false;
    }
    return true;
}
}   // namespace ns_NiTransformInterpolator_IsEqual

// @f4 0x141c200d0
namespace ns_NiTransformInterpolator_ctor_NiTransformData {
extern float NiQuatTransform_INVALID_TRANSLATE;
extern float NiQuatTransform_INVALID_TRANSLATE_y;
extern float NiQuatTransform_INVALID_TRANSLATE_z;
extern uint32_t NiQuatTransform_INVALID_ROTATE;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fX;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fY;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fZ;
extern float NiQuatTransform_INVALID_SCALE;

struct NiObjectBase_NiKeyBasedInterpolator_ctor
{
    NiObjectBase_NiKeyBasedInterpolator_ctor() throw();
    virtual void Unk00();
    char pad[0x10];
};

struct NiRefData
{
    void* vtable;
    long refCount;
};

struct NiQuatTransform
{
    NiQuatTransform() throw()
    {
        tx = NiQuatTransform_INVALID_TRANSLATE;
        ty = NiQuatTransform_INVALID_TRANSLATE_y;
        tz = NiQuatTransform_INVALID_TRANSLATE_z;
        qw = NiQuatTransform_INVALID_ROTATE;
        qx = NiQuatTransform_INVALID_ROTATE_m_fX;
        qy = NiQuatTransform_INVALID_ROTATE_m_fY;
        qz = NiQuatTransform_INVALID_ROTATE_m_fZ;
        scale = NiQuatTransform_INVALID_SCALE;
    }
    float tx, ty, tz;
    uint32_t qw, qx, qy, qz;
    float scale;
};

// src: RTTI (vtable ??_7NiTransformInterpolator@@6B@)
class NiTransformInterpolator : public NiObjectBase_NiKeyBasedInterpolator_ctor
{
public:
    NiTransformInterpolator(NiRefData* d) throw();
    virtual void Unk08();

    NiQuatTransform value;   // 0x18
    NiRefData* data;         // 0x38
    uint32_t f40;
    uint16_t f44;
    uint8_t f46;
};

NiTransformInterpolator::NiTransformInterpolator(NiRefData* d) throw()
{
    data = d;
    if (d)
        _InterlockedIncrement(&d->refCount);
    value.tx = -3.402823466e+38f;
    *(float*)&value.qx = -3.402823466e+38f;
    f40 = 0;
    f44 = 0;
    f46 = 0;
    value.scale = -3.402823466e+38f;
}
}   // namespace ns_NiTransformInterpolator_ctor_NiTransformData

// @f4 0x141c20190
namespace ns_NiTransformInterpolator_ctor_NiQuatTransform {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned __int64 u38;
	unsigned int u40;
	unsigned short u44;
	unsigned char u46;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
};

extern void* NiTransformInterpolator_vftable[];
void NiKeyBasedInterpolator_ctor();

Object* NiTransformInterpolator_ctor_NiQuatTransform(Object* apThis, Arg1* apArg1)
{
	NiKeyBasedInterpolator_ctor();
	apThis->pVtable = NiTransformInterpolator_vftable;
	apThis->u18 = apArg1->u0;
	apThis->u1c = apArg1->u4;
	apThis->u20 = apArg1->u8;
	apThis->u24 = apArg1->uc;
	apThis->u28 = apArg1->u10;
	apThis->u2c = apArg1->u14;
	apThis->u30 = apArg1->u18;
	unsigned int v0 = apArg1->u1c;
	apThis->u34 = v0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u44 = 0;
	apThis->u46 = 0;
	return apThis;
}
}   // namespace ns_NiTransformInterpolator_ctor_NiQuatTransform

// @f4 0x141c20470
namespace ns_NiTransformInterpolator_IsTransformValueSupported {
class NiTransformInterpolator;

bool NiTransformInterpolator_IsTransformValueSupported(const NiTransformInterpolator*)
{
    return true;
}
}   // namespace ns_NiTransformInterpolator_IsTransformValueSupported

// @f4 0x141c20480
namespace ns_NiTransformInterpolator_GetKeyChannelCount {
class NiTransformInterpolator;

unsigned int NiTransformInterpolator_GetKeyChannelCount(const NiTransformInterpolator*)
{
    return 3u;
}
}   // namespace ns_NiTransformInterpolator_GetKeyChannelCount

// @f4 0x141c20490
namespace ns_NiTransformInterpolator_GetKeyCount {
// The number of keys of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint32_t GetKeyCount(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint32_t NiTransformInterpolator::GetKeyCount(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->numTranslationKeys;
    }
    else if (channel == 1)
    {
        if (data)
            return data->numRotationKeys;
    }
    else if (channel == 2 && data)
    {
        return data->numScaleKeys;
    }
    return 0;
}
}   // namespace ns_NiTransformInterpolator_GetKeyCount

// @f4 0x141c204e0
namespace ns_NiTransformInterpolator_GetKeyType {
// The key type of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint32_t GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint32_t NiTransformInterpolator::GetKeyType(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->translationType;
    }
    else if (channel == 1)
    {
        if (data)
            return data->rotationType;
    }
    else if (channel == 2 && data)
    {
        return data->scaleType;
    }
    return 0;
}
}   // namespace ns_NiTransformInterpolator_GetKeyType

// @f4 0x141c20530
namespace ns_NiTransformInterpolator_GetKeyContent {
// The kind of key content of a channel: 1 for channel 0, 2 for channel 1, 0 for channel 2 and 6 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiTransformInterpolator)
class NiTransformInterpolator : public NiObject
{
public:
    uint32_t GetKeyContent(uint16_t channel) const;
};

uint32_t NiTransformInterpolator::GetKeyContent(uint16_t channel) const
{
    if (channel == 0)
        return 1;
    if (channel == 1)
        return 2;
    return channel == 2 ? 0 : 6;
}
}   // namespace ns_NiTransformInterpolator_GetKeyContent

// @f4 0x141c20560
namespace ns_NiTransformInterpolator_GetKeyArray {
// The key array of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; null
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    void* GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

void* NiTransformInterpolator::GetKeyArray(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->translationKeys;
    }
    else if (channel == 1)
    {
        if (data)
            return data->rotationKeys;
    }
    else if (channel == 2 && data)
    {
        return data->scaleKeys;
    }
    return NULL;
}
}   // namespace ns_NiTransformInterpolator_GetKeyArray

// @f4 0x141c205b0
namespace ns_NiTransformInterpolator_GetKeyStride {
// The size of one key of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint8_t GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint8_t NiTransformInterpolator::GetKeyStride(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->translationKeySize;
    }
    else if (channel == 1)
    {
        if (data)
            return data->rotationKeySize;
    }
    else if (channel == 2 && data)
    {
        return data->scaleKeySize;
    }
    return 0;
}
}   // namespace ns_NiTransformInterpolator_GetKeyStride

// @f4 0x141c20b10
namespace ns_NiTransformInterpolator_GuaranteeTimeRange {
// Makes the interpolator's data cover a time range, when it has data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
};

// Makes a transform data's keys cover a time range.
void NiTransformData_GuaranteeKeysAtStartAndEnd(NiTransformData* data, float start, float end);

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools), Data).
class NiTransformInterpolator : public NiObject
{
public:
    void GuaranteeTimeRange(float start, float end);

    unsigned char unknown010[0x28];
    NiTransformData* data;   // 038
};

void NiTransformInterpolator::GuaranteeTimeRange(float start, float end)
{
    if (data)
        NiTransformData_GuaranteeKeysAtStartAndEnd(data, start, end);
}
}   // namespace ns_NiTransformInterpolator_GuaranteeTimeRange

// @f4 0x141c20c00
namespace ns_CreateNS_NiTransformInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiTransformInterpolator_CreateObject();

void CreateNS_NiTransformInterpolator_Create(void)
{
    NiTransformInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiTransformInterpolator_Create

// @f4 0x141c20c50
namespace ns_NiTransformInterpolator_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x38];
	NiRefObject* p38;
};
void NiKeyBasedInterpolator_dtor(Object* apThis);

void NiTransformInterpolator_dtor(Object* apThis)
{
	if (NiRefObject* p38 = apThis->p38)
	{
		if (_InterlockedDecrement(&p38->m_uiRefCount) == 0)
			p38->DeleteThis();
	}
	NiKeyBasedInterpolator_dtor(apThis);
}
}   // namespace ns_NiTransformInterpolator_dtor

// @f4 0x141c20c80
namespace ns_NiPointer_NiTransformData_operator_assign_NiPointer_NiTransformData {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiTransformData_operator_assign_NiPointer_NiTransformData(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiTransformData_operator_assign_NiPointer_NiTransformData

// @f4 0x141c20cc0
namespace ns_NiPointer_NiTransformData_operator_assign_NiTransformData {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiTransformData_operator_assign_NiTransformData(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiTransformData_operator_assign_NiTransformData

// @f4 0x141c20e00
namespace ns_NiTransformInterpolator_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x38];
	NiRefObject* p38;
};
void NiKeyBasedInterpolator_dtor(Object* apThis);

Object* NiTransformInterpolator_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p38 = apThis->p38)
	{
		if (_InterlockedDecrement(&p38->m_uiRefCount) == 0)
			p38->DeleteThis();
	}
	NiKeyBasedInterpolator_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_NiTransformInterpolator_scalar_deleting_dtor

// @f4 0x141c20f40
namespace ns_NiTransformInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTransformInterpolator_ms_RTTI;

class NiTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTransformInterpolator::GetRTTI() const
{
    return &NiTransformInterpolator_ms_RTTI;
}
}   // namespace ns_NiTransformInterpolator_GetRTTI

// @f4 0x141c20f50
namespace ns_NiTransformData_GetScaleAnim {
struct Object;
struct Arg1;
struct Arg2;
struct Arg3;

struct Object
{
	char pad00[0x14];
	unsigned short u14;
	char pad16[0xa];
	unsigned int u20;
	char pad24[0x2];
	unsigned char u26;
	char pad27[0x11];
	unsigned __int64 u38;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned char u0;
};

unsigned __int64 NiTransformData_GetScaleAnim(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	apArg1->u0 = apThis->u14;
	apArg2->u0 = apThis->u20;
	apArg3->u0 = (unsigned char)apThis->u26;
	return apThis->u38;
}
}   // namespace ns_NiTransformData_GetScaleAnim

// @f4 0x141c20f70
namespace ns_NiTransformInterpolator_GetScaleData {
uint64_t NiTransformInterpolator_GetScaleData(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x14);
        *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value2);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        *reinterpret_cast<uint32_t*>(arg3) = value4;
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value1 + 0x26);
        *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x38);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint32_t*>(arg3) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(value1);
    return value1;
}
}   // namespace ns_NiTransformInterpolator_GetScaleData

// @f4 0x141c20fc0
namespace ns_NiPointer_NiTransformData_Release {
// NiPointer_NiTransformData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiTransformData_Release(Inner* a_object);
};

void Object::NiPointer_NiTransformData_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiTransformData_Release

// @f4 0x141c20fe0
namespace ns_NiTransformInterpolator_SetTransformData {
struct RefCountedObject {
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct HolderWithRef {
    uint64_t unk00;
    uint64_t field08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    RefCountedObject* object;
    uint16_t flags;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t unk44;
    uint8_t unk45;
};

void NiTransformInterpolator_SetTransformData(HolderWithRef* holder, RefCountedObject* newObject)
{
    RefCountedObject* previous = holder->object;
    if (previous != newObject)
    {
        if (newObject != 0)
            _InterlockedIncrement(&newObject->refCount);
        holder->object = newObject;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }
    *reinterpret_cast<uint32_t*>(&holder->unk42) = 0;
    holder->flags = 0;
}
}   // namespace ns_NiTransformInterpolator_SetTransformData

// @f4 0x141c21020
namespace ns_NiTransformInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiTransformInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiTransformInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c21030
namespace ns_NiTransformInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiTransformInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiTransformInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c21040
namespace ns_NiTransformInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiTransformInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiTransformInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c21050
namespace ns_NiTransformInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiTransformInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiTransformInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c21060
namespace ns_NiTransformInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiTransformInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiTransformInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af0ac0
namespace ns_init_NiTransformInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTransformInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTransformInterpolator type by name.  src: STRING "NiTransformInterpolator"
void init_NiTransformInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiTransformInterpolator_ms_RTTI, "NiTransformInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiTransformInterpolator_ms_RTTI
