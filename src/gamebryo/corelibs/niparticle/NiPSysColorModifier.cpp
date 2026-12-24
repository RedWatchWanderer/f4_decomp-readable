// Functions of gamebryo/corelibs/niparticle/NiPSysColorModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c6d910
namespace ns_NiPSysColorModifier_CreateClone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141c6d910
{
    explicit ScopedMemoryContext_141c6d910(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext_141c6d910() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class NiCloningProcess;

// base class NiPSysModifier (ctor at 0x141c65180)
class NiPSysModifier_ctor_void_
{
public:
    NiPSysModifier_ctor_void_() throw();
    virtual ~NiPSysModifier_ctor_void_() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    char data08[0x30 - 0x8];
};

// src: RTTI
class NiPSysColorModifier : public NiPSysModifier_ctor_void_
{
public:
    NiPSysColorModifier() throw() : m_spColorData(0), m_fLoKeyTime(0), m_fHiKeyTime(0) {}
    virtual ~NiPSysColorModifier() throw();

    void CopyMembers(NiPSysColorModifier* pkDest, NiCloningProcess& kCloning) throw();
    NiPSysColorModifier* NiPSysColorModifier_CreateClone(NiCloningProcess& kCloning);   // CreateClone

    void* m_spColorData;    // 0x30
    float m_fLoKeyTime;     // 0x38
    float m_fHiKeyTime;     // 0x3c
};

// src: PC_PDB_2019 0x141c6d910
NiPSysColorModifier* NiPSysColorModifier::NiPSysColorModifier_CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext_141c6d910 context(0x3e);
    NiPSysColorModifier* pkClone = new NiPSysColorModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
}   // namespace ns_NiPSysColorModifier_CreateClone

// @f4 0x141c6d9f0
namespace ns_NiPSysColorModifier_CopyMembers {
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    const char* data;
};

class NiColorData {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t refCount;
    uint32_t field0c;
    uint32_t keyCount;
    uint32_t field14;
    uint8_t* keys;
    uint32_t field20;
    uint8_t keyStride;
};

class NiPSysModifier_ctor_BSFixedString_u_int_ {
public:
    NiPSysModifier_ctor_BSFixedString_u_int_(const BSFixedString& name, uint32_t order) throw();
    virtual void Slot0();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
};

class ColorDataPtr {
public:
    ColorDataPtr() : p(0) {}
    ColorDataPtr& operator=(NiColorData* data) {
        NiColorData* old = p;
        if (old != data) {
            if (data)
                _InterlockedIncrement((long*)&data->refCount);
            p = data;
            if (old) {
                uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
                if (remaining == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }
    NiColorData* p;
};

class NiPSysColorModifier : public NiPSysModifier_ctor_BSFixedString_u_int_ {
public:
    virtual void Slot0();
    ColorDataPtr colorData;
    uint32_t firstKey;
    uint32_t lastKey;
};

void NiPSysModifier_CopyMembers(NiPSysColorModifier* self, NiPSysColorModifier* clone);

void NiPSysColorModifier_CopyMembers(NiPSysColorModifier* self, NiPSysColorModifier* clone)
{
    NiPSysModifier_CopyMembers(self, clone);
    clone->colorData = self->colorData.p;
    clone->firstKey = 0;
    clone->lastKey = 0;
    NiColorData* c = clone->colorData.p;
    if (c) {
        uint32_t count = c->keyCount;
        uint8_t stride = c->keyStride;
        uint8_t* keys = c->keys;
        if (count) {
            clone->firstKey = *(uint32_t*)keys;
            clone->lastKey = *(uint32_t*)(keys + (count - 1) * stride);
        }
    }
}
}   // namespace ns_NiPSysColorModifier_CopyMembers

// @f4 0x141c6da80
namespace ns_NiPSysColorModifier_LoadBinary {
// NiPSysColorModifier::LoadBinary (vtable slot 27): loads the base modifier data, then reads
// the link id of the color data.

struct NiPSysColorModifier;
struct NiStream;

void NiPSysModifier_LoadBinary(NiPSysColorModifier* self, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);

void NiPSysColorModifier_LoadBinary(NiPSysColorModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
}
}   // namespace ns_NiPSysColorModifier_LoadBinary

// @f4 0x141c6dab0
namespace ns_NiPSysColorModifier_LinkObject {
struct RefObject_141c6dab0 {
    virtual void unk00();
    virtual void unk08();
    long refCount;
    uint32_t unk0c;
    uint32_t count;
    uint32_t unk14;
    uint8_t* data;
    uint32_t unk20;
    uint8_t stride;
};

struct Owner_141c6dab0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    RefObject_141c6dab0* object;
    uint32_t first;
    uint32_t last;
};

void NiPSysModifier_LinkObject(Owner_141c6dab0* owner);
RefObject_141c6dab0* NiStream_GetObjectFromLinkID(void* arg);

void NiPSysColorModifier_LinkObject(Owner_141c6dab0* owner, void* arg)
{
    NiPSysModifier_LinkObject(owner);

    RefObject_141c6dab0* incoming = NiStream_GetObjectFromLinkID(arg);
    RefObject_141c6dab0* current = owner->object;
    if (current != incoming) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        owner->object = incoming;
        if (current != 0) {
            long count0 = _InterlockedDecrement(&current->refCount);
            if (count0 == 0)
                current->unk08();
        }
    }

    owner->first = 0;
    owner->last = 0;

    RefObject_141c6dab0* obj = owner->object;
    if (obj != 0) {
        uint32_t count = obj->count;
        uint8_t stride = obj->stride;
        uint8_t* data = obj->data;
        if (count != 0) {
            owner->first = *(uint32_t*)data;
            owner->last = *(uint32_t*)(data + (count - 1) * stride);
        }
    }
}
}   // namespace ns_NiPSysColorModifier_LinkObject

// @f4 0x141c6db40
namespace ns_NiPSysColorModifier_RegisterStreamables {
class NiStream;

// Streamable object; RegisterStreamables is virtual slot 29.
class NiObject
{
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
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual bool RegisterStreamables(NiStream& stream);
};

// Particle-system colour modifier.  src: RTTI (owner class)
struct NiPSysColorModifier
{
    uint8_t baseData[0x30];
    NiObject* colorData;  // 0x30

    bool NiPSysColorModifier_RegisterStreamables(NiStream& stream);
};

bool NiPSysModifier_RegisterStreamables(NiPSysColorModifier* modifier, NiStream& stream);

// Registers the modifier and its colour data with the stream.
bool NiPSysColorModifier::NiPSysColorModifier_RegisterStreamables(NiStream& stream)
{
    if (!NiPSysModifier_RegisterStreamables(this, stream))
        return false;
    if (colorData)
        colorData->RegisterStreamables(stream);
    return true;
}
}   // namespace ns_NiPSysColorModifier_RegisterStreamables

// @f4 0x141c6db90
namespace ns_NiPSysColorModifier_SaveBinary {
// Writes a particle color modifier: its base class's data, then a link to its color data.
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

// src: RTTI (NiPSysModifier)
class NiPSysModifier : public NiObject
{
public:
    void NiPSysModifier_SaveBinary(NiStream& stream);   // NiPSysModifier::SaveBinary, the base class's own
};

// src: RTTI (NiColorData)
class NiColorData : public NiObject
{
};

// src: RTTI (NiPSysColorModifier); the field as the NIF format names it (NifTools nif.xml).
class NiPSysColorModifier : public NiPSysModifier
{
public:
    void NiPSysColorModifier_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x20];
    NiColorData* data;
};

void NiPSysColorModifier::NiPSysColorModifier_SaveBinary(NiStream& stream)
{
    NiPSysModifier::NiPSysModifier_SaveBinary(stream);
    stream.SaveLinkID(data);
}
}   // namespace ns_NiPSysColorModifier_SaveBinary

// @f4 0x141c6dbd0
namespace ns_NiPSysColorModifier_IsEqual {
// NiPSysColorModifier::IsEqual (vtable slot 31): equal when the base modifier
// data matches and the color data objects are equal.

struct NiColorData
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiColorData* other);  // slot 31
};

struct NiPSysColorModifier
{
	char pad00[0x30];
	NiColorData* colorData;  // +0x30
};

bool NiPSysModifier_IsEqual(NiPSysColorModifier* self, NiPSysColorModifier* other);

bool NiPSysColorModifier_IsEqual(NiPSysColorModifier* self, NiPSysColorModifier* other)
{
	if (!NiPSysModifier_IsEqual(self, other))
		return false;
	if (!self->colorData->IsEqual(other->colorData))
		return false;
	return true;
}
}   // namespace ns_NiPSysColorModifier_IsEqual

// @f4 0x141c6dcd0
namespace ns_NiPSysColorModifier_ctor_char_NiColorData {
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    const char* data;
};

class NiColorData {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t refCount;
    uint32_t field0c;
    uint32_t keyCount;
    uint32_t field14;
    uint8_t* keys;
    uint32_t field20;
    uint8_t keyStride;
};

class NiPSysModifier_ctor_BSFixedString_u_int_ {
public:
    NiPSysModifier_ctor_BSFixedString_u_int_(const BSFixedString& name, uint32_t order) throw();
    virtual void Slot0();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
};

class ColorDataPtr {
public:
    ColorDataPtr() : p(0) {}
    ColorDataPtr& operator=(NiColorData* data) {
        NiColorData* old = p;
        if (old != data) {
            if (data)
                _InterlockedIncrement((long*)&data->refCount);
            p = data;
            if (old) {
                if (_InterlockedDecrement((long*)&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }
    NiColorData* p;
};

class NiPSysColorModifier : public NiPSysModifier_ctor_BSFixedString_u_int_ {
public:
    NiPSysColorModifier(const char* name, NiColorData* data) throw();
    virtual void Slot0();
    ColorDataPtr colorData;
    uint32_t firstKey;
    uint32_t lastKey;
};

NiPSysColorModifier::NiPSysColorModifier(const char* name, NiColorData* data) throw()
    : NiPSysModifier_ctor_BSFixedString_u_int_(BSFixedString(name), 0xbb8)
{
    firstKey = 0;
    lastKey = 0;
    colorData = data;
    firstKey = 0;
    lastKey = 0;
    NiColorData* c = colorData.p;
    if (c) {
        uint32_t count = c->keyCount;
        uint8_t stride = c->keyStride;
        uint8_t* keys = c->keys;
        if (count) {
            firstKey = *(uint32_t*)keys;
            lastKey = *(uint32_t*)(keys + (count - 1) * stride);
        }
    }
}
}   // namespace ns_NiPSysColorModifier_ctor_char_NiColorData

// @f4 0x141c6dd90
namespace ns_NiPSysColorModifier_Update {
class NiColorA
{
public:
	NiColorA() {}
	NiColorA(const NiColorA& a_rhs) : r(a_rhs.r), g(a_rhs.g), b(a_rhs.b), a(a_rhs.a) {}

	float r;
	float g;
	float b;
	float a;
};

class NiAnimationKey
{
public:
	enum KeyType
	{
		NOINTERP,
		LINKEY,
		BEZKEY,
		TCBKEY,
		EULERKEY,
		STEPKEY,
		NUMKEYTYPES
	};

	float m_fTime;  // 00
};

class NiColorKey : public NiAnimationKey
{
public:
	static NiColorA GenInterp(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);

	NiColorA m_Color;  // 04
};

struct NiParticleInfo
{
	NiPoint3       m_kVelocity;         // 00
	float          m_fAge;              // 0C
	float          m_fLifeSpan;         // 10
	float          m_fLastUpdate;       // 14
	unsigned short m_usGeneration;      // 18
	unsigned short m_usCode;            // 1A
	short          sSubTexFrame;        // 1C
	unsigned short sSubTexFrameCount;   // 1E
};

class NiObject : public NiRefObject
{
};

class NiColorData : public NiObject
{
public:
	unsigned int             m_uiNumKeys;  // 10
	NiColorKey*              m_pkKeys;     // 18
	NiAnimationKey::KeyType  m_eType;      // 20
	unsigned char            m_ucKeySize;  // 24
};

class NiBound
{
public:
	NiPoint3 m_kCenter;  // 00
	float    m_fRadius;  // 0C
};

class NiParticlesData : public NiObject
{
public:
	bool            m_bIsOldRotatingParticlesObject;  // 10
	unsigned short  m_usVertices;                     // 12
	unsigned short  m_usActive;                       // 14
	void*           unk18;                            // 18
	NiBound         m_kBound;                         // 20
	void*           m_pkRotations;                    // 30
	NiPoint3*       pPositions;                       // 38
	NiColorA*       pColors;                          // 40
	float*          m_pfRadii;                        // 48
	float*          m_pfSizes;                        // 50
	float*          m_pfRotationAngles;               // 58
	NiPoint3*       m_pkRotationAxes;                 // 60
	NiColorA*       m_pkSubTextureOffsets;            // 68
	unsigned char*  m_pucTextureIndices;              // 70
	unsigned int    m_uiSubTextureOffsetCount;        // 78
	float           fAspectRatio;                     // 7C
	float           fSpeedToAspectAspect2;            // 80
	float           fSpeedToAspectSpeed1;             // 84
	float           fSpeedToAspectSpeed2;             // 88
	unsigned short  usFlags;                          // 8C
};

class NiPSysData : public NiParticlesData
{
public:
	NiParticleInfo* m_pkParticleInfo;  // 90
};

class NiParticleSystem;

class NiPSysModifier : public NiObject
{
public:
	void*              m_kName;    // 10
	unsigned int       m_uiOrder;  // 18
	NiParticleSystem*  m_pkTarget; // 20
	bool               m_bActive;  // 28
};

class NiPSysColorModifier : public NiPSysModifier
{
public:
	virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apPositions, NiPoint3* apUnused, NiColorA* apColors);

	NiColorData* m_spColorData;  // 30
	float        m_fLoKeyTime;   // 38
	float        m_fHiKeyTime;   // 3C
};

template <class T>
inline T NiMax(T a, T b)
{
	return (a > b) ? a : b;
}

template <class T>
inline T NiMin(T a, T b)
{
	return (a < b) ? a : b;
}

// src: PC_PDB_2019 0x141c6dd90
bool NiPSysColorModifier::Update(float fTime, NiPSysData* pkData, NiPoint3* apPositions, NiPoint3* apUnused, NiColorA* apColors)
{
	NiParticleInfo* pkInfo = pkData->m_pkParticleInfo;
	if (apColors) {
		unsigned short usActive = pkData->m_usActive;
		unsigned int uiLastIdx = 0;
		NiColorData* pkColorData = m_spColorData;
		unsigned int uiNumKeys = pkColorData->m_uiNumKeys;
		NiAnimationKey::KeyType eType = pkColorData->m_eType;
		unsigned char ucSize = pkColorData->m_ucKeySize;
		NiColorKey* pkKeys = pkColorData->m_pkKeys;
		for (unsigned short i = 0; i < usActive; ++i) {
			float fLoc = pkInfo->m_fAge / pkInfo->m_fLifeSpan;
			fLoc = NiMax(fLoc, m_fLoKeyTime);
			if (fLoc >= m_fHiKeyTime) {
				fLoc = m_fHiKeyTime;
			}
			uiLastIdx = 0;
			NiColorA kColor = NiColorKey::GenInterp(fLoc, pkKeys, eType, uiNumKeys, uiLastIdx, ucSize);
			apColors[i] = kColor;
			++pkInfo;
		}
	}
	return true;
}
}   // namespace ns_NiPSysColorModifier_Update

// @f4 0x141c6df20
namespace ns_NiPSysColorModifier_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
};
extern void* NiPSysColorModifier_vftable[];
void NiPSysModifier_ctor_void(Object* apThis);

Object* NiPSysColorModifier_ctor(Object* apThis)
{
	NiPSysModifier_ctor_void(apThis);
	apThis->pVtable = NiPSysColorModifier_vftable;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace ns_NiPSysColorModifier_ctor_void

// @f4 0x141c6df60
namespace ns_CreateNS_NiPSysColorModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysColorModifier_CreateObject();

void CreateNS_NiPSysColorModifier_Create(void)
{
    NiPSysColorModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysColorModifier_Create

// @f4 0x141c6df80
namespace ns_NiPSysColorModifier_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x30];
	NiRefObject* p30;
};
void NiPSysModifier_dtor(Object* apThis);

void NiPSysColorModifier_dtor(Object* apThis)
{
	if (NiRefObject* p30 = apThis->p30)
	{
		if (_InterlockedDecrement(&p30->m_uiRefCount) == 0)
			p30->DeleteThis();
	}
	NiPSysModifier_dtor(apThis);
}
}   // namespace ns_NiPSysColorModifier_dtor

// @f4 0x141c6dfb0
namespace ns_NiPSysColorModifier_scalar_deleting_dtor {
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
	char pad00[0x30];
	NiRefObject* p30;
};
void NiPSysModifier_dtor(Object* apThis);

Object* NiPSysColorModifier_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p30 = apThis->p30)
	{
		if (_InterlockedDecrement(&p30->m_uiRefCount) == 0)
			p30->DeleteThis();
	}
	NiPSysModifier_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_NiPSysColorModifier_scalar_deleting_dtor

// @f4 0x141c6e020
namespace ns_NiPSysColorModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysColorModifier_ms_RTTI;

class NiPSysColorModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysColorModifier::GetRTTI() const
{
    return &NiPSysColorModifier_ms_RTTI;
}
}   // namespace ns_NiPSysColorModifier_GetRTTI

// @f4 0x141c6e030
namespace ns_NiPSysColorModifier_SetColorData {
struct NiPSysColorModifier_SetColorData_RefObj
{
	virtual void VFunc00();
	virtual void VFunc01();
	volatile long refCount;	// 0x08
	uint32_t unk0C;			// 0x0C
	uint32_t count;			// 0x10
	uint32_t unk14;			// 0x14
	uint8_t *data;			// 0x18
	uint32_t unk20;			// 0x20
	uint8_t elementSize;	// 0x24
	uint8_t unk25;			// 0x25
	uint8_t unk26;			// 0x26
	uint8_t unk27;			// 0x27
};

struct NiPSysColorModifier_SetColorData_Object
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	NiPSysColorModifier_SetColorData_RefObj *refObj;	// 0x30
	uint32_t firstValue;			// 0x38
	uint32_t lastValue;				// 0x3C
};

void NiPSysColorModifier_SetColorData(NiPSysColorModifier_SetColorData_Object *self, NiPSysColorModifier_SetColorData_RefObj *newRef)
{
	NiPSysColorModifier_SetColorData_RefObj *oldRef = self->refObj;
	if (oldRef != newRef) {
		if (newRef) {
			_InterlockedIncrement(&newRef->refCount);
		}
		self->refObj = newRef;
		if (oldRef) {
			if (_InterlockedDecrement(&oldRef->refCount) == 0) {
				oldRef->VFunc01();
			}
		}
	}

	self->firstValue = 0;
	self->lastValue = 0;

	NiPSysColorModifier_SetColorData_RefObj *cur = self->refObj;
	if (cur) {
		uint32_t count = cur->count;
		uint8_t stride = cur->elementSize;
		uint8_t *data = cur->data;
		if (count) {
			self->firstValue = *(uint32_t *)data;
			uint32_t lastIndex = count - 1;
			self->lastValue = *(uint32_t *)(data + lastIndex * stride);
		}
	}
}
}   // namespace ns_NiPSysColorModifier_SetColorData

// @f4 0x142af3140
namespace ns_init_NiPSysColorModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysColorModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysColorModifier type by name.  src: STRING "NiPSysColorModifier"
void init_NiPSysColorModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysColorModifier_ms_RTTI, "NiPSysColorModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_NiPSysColorModifier_ms_RTTI
