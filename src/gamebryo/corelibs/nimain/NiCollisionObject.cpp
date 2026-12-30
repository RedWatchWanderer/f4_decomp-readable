// Functions of gamebryo/corelibs/nimain/NiCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "NiObject.h"

// @f4 0x142971c20
void NiObject_CopyMembers();

void NiCollisionObject_CopyMembers(void)
{
    NiObject_CopyMembers();
    return;
}

// @f4 0x142971c30
void NiObject_LoadBinary(void*, void*);
void NiStream_ReadLinkID(void*);

void NiCollisionObject_LoadBinary(void* apArg1, void* apArg2)
{
    NiObject_LoadBinary(apArg1, apArg2);
    NiStream_ReadLinkID(apArg2);
}

// @f4 0x142971c60
struct Stream{void* NiStream_GetObjectFromLinkID();};struct Controller{void* field0;void* field8;void* target;void NiObject_LinkObject(Stream*);void NiCollisionObject_LinkObject(Stream*);};void Controller::NiCollisionObject_LinkObject(Stream* stream){NiObject_LinkObject(stream);target=stream->NiStream_GetObjectFromLinkID();}

// @f4 0x142971ca0
namespace ns_NiCollisionObject_RegisterStreamables {
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void Notify(void* value);  // slot 29
};
struct NiCollisionObject {
    char pad00[0x10];
    NiAVObject* m_pkSceneObject;  // 10
};
bool NiObject_RegisterStreamables(NiCollisionObject* object, void* value);

// Applies the value (NiObject_RegisterStreamables), then passes it to the child (slot 29); false when it was not applied.
bool NiCollisionObject_RegisterStreamables(NiCollisionObject* object, void* value)
{
    if (!NiObject_RegisterStreamables(object, value)) {
        return false;
    }
    if (object->m_pkSceneObject) {
        object->m_pkSceneObject->Notify(value);
    }
    return true;
}
}   // namespace ns_NiCollisionObject_RegisterStreamables

// @f4 0x142971cf0
namespace ns_NiCollisionObject_SaveBinary {
class NiStream;
struct NiCollisionObject;

class NiStream
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void RegisterFixedString();
	virtual void RegisterSaveObject();
	virtual void ChangeObject();
	virtual void GetLinkIDFromObject();
	virtual void SaveLinkID(unsigned __int64);
};

struct NiCollisionObject
{
	char pad00[0x10];
	unsigned __int64 m_pkSceneObject;
};

void NiObject_SaveBinary();

void NiCollisionObject_SaveBinary(NiCollisionObject* apThis, NiStream* apArg1)
{
	NiObject_SaveBinary();
	apArg1->SaveLinkID(apThis->m_pkSceneObject);
}
}   // namespace ns_NiCollisionObject_SaveBinary

// @f4 0x142971d30
namespace ns_NiCollisionObject_IsEqual {
// src: PC_PDB_2019 0x142971d30




class NiCollisionObject : public NiObject
{
public:
    NiAVObject* m_pkSceneObject;
    virtual bool IsEqual(NiObject* pkObject);
};

bool NiCollisionObject::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    if (((m_pkSceneObject != NULL) && (pkObject == NULL)) ||
        ((m_pkSceneObject == NULL) && (pkObject != NULL)))
        return false;

    return true;
}
}   // namespace ns_NiCollisionObject_IsEqual

// @f4 0x142971d90
namespace ns_NiCollisionObject_ctor_NiAVObject {
// src: RTTI (??_7NiCollisionObject@@6B@ at NiCollisionObject_vftable, the vtable this constructor installs).
extern const void* NiCollisionObject_vftable;

class NiCollisionObject;

// The scene object: its collision object is a counted pointer at +0x100.
struct NiAVObject
{
	void* m_vtable;  // 000
	uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;  // 008-047
	uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080;  // 048-087
	uint64_t unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 088-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;          // 0C8-0FF
	NiCollisionObject* m_collisionObject;  // 100
};

// A collision object: reference counted (count at +8, deletion through the second virtual), its scene object at
// +0x10, told of a new scene object through the virtual at slot 0x28.
class NiCollisionObject
{
public:
	virtual ~NiCollisionObject();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual void Unk04();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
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
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void SetSceneObject(NiAVObject* a_sceneObject);  // 28

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;   // 08
	NiAVObject* m_sceneObject;  // 10

	NiCollisionObject* NiCollisionObject_ctor_NiAVObject(NiAVObject* a_sceneObject);
	void NiObject_ctor();
};

// The constructor written out: the base part's constructor, the vtable, the scene object; then the scene object
// takes this as its collision object (a counted assignment) and, if that object's scene object differs, tells it.
NiCollisionObject* NiCollisionObject::NiCollisionObject_ctor_NiAVObject(NiAVObject* a_sceneObject)
{
	NiObject_ctor();
	*reinterpret_cast<const void**>(this) = &NiCollisionObject_vftable;
	m_sceneObject = a_sceneObject;
	if (a_sceneObject) {
		NiCollisionObject* old = a_sceneObject->m_collisionObject;
		if (old != this) {
			_InterlockedIncrement(&m_refCount);
			a_sceneObject->m_collisionObject = this;
			if (old) {
				old->DecRefCount();
			}
			NiCollisionObject* collision = a_sceneObject->m_collisionObject;
			if (collision && collision->m_sceneObject != a_sceneObject) {
				collision->SetSceneObject(a_sceneObject);
			}
		}
	}
	return this;
}
}   // namespace ns_NiCollisionObject_ctor_NiAVObject

// @f4 0x142971e20
namespace ns_NiCollisionObject_dtor {
struct NiCollisionObject {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void NiCollisionObject_dtor(NiCollisionObject* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_NiCollisionObject_dtor

// @f4 0x142971e40
struct UserObject;
struct SelfObject;

// The self object's virtual table: the release entry and a late notification entry.
// src: reasoned name
struct SelfVtbl {
    void (*unknown00)(SelfObject*);       // +0x00
    void (*release)(SelfObject*);         // +0x08
    char pad10[0x140 - 0x10];
    void (*adopted)(SelfObject*, UserObject*);  // +0x140
};

// The ref-counted object that is registered with a user.  src: reasoned name
struct SelfObject {
    SelfVtbl* vtbl;          // +0x00
    volatile long refCount;  // +0x08
    char pad0c[4];
    UserObject* owner;       // +0x10
};

// The user object: the object it currently uses.  src: reasoned name
struct UserObject {
    char pad00[0x100];
    SelfObject* self;  // +0x100
};

// Registers this object with the user, releasing the object it used before.
void NiCollisionObject_SetSceneGraphObject(SelfObject* self, UserObject* user)
{
    self->owner = user;
    if (user == NULL)
        return;

    SelfObject* previous = user->self;
    if (previous == self)
        return;

    _InterlockedIncrement(&self->refCount);
    user->self = self;

    if (previous != NULL && _InterlockedDecrement(&previous->refCount) == 0)
        previous->vtbl->release(previous);

    if (user->self != NULL && user->self->owner != user)
        return user->self->vtbl->adopted(user->self, user);
}

// @f4 0x142971eb0
namespace ns_NiCollisionObject_ctor {
struct NiCollisionObject
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 m_pkSceneObject;
};
extern void* NiCollisionObject_vftable[];
void NiObject_ctor(NiCollisionObject* apThis);

NiCollisionObject* NiCollisionObject_ctor(NiCollisionObject* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiCollisionObject_vftable;
	apThis->m_pkSceneObject = 0;
	return apThis;
}
}   // namespace ns_NiCollisionObject_ctor

// @f4 0x142971ee0
namespace ns_NiCollisionObject_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiCollisionObject_ms_RTTI;

class NiCollisionObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiCollisionObject::GetRTTI() const
{
    return &NiCollisionObject_ms_RTTI;
}
}   // namespace ns_NiCollisionObject_GetRTTI

// @f4 0x142b51400
struct NiRTTI;

extern NiRTTI NiObject_ms_RTTI;
extern NiRTTI NiCollisionObject_ms_RTTI;

void NiRTTI_ctor(NiRTTI* type, const char* name, const NiRTTI* parent);

void init_NiCollisionObject_ms_RTTI()
{
    NiRTTI_ctor(&NiCollisionObject_ms_RTTI, "NiCollisionObject", &NiObject_ms_RTTI);
}
