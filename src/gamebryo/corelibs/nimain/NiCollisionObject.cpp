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
#include "types/NiStream.h"
#include "types/NiCollisionObject.h"

// @f4 0x142971c20  gamebryo/corelibs/nimain/NiCollisionObject.cpp:71
void NiObject_CopyMembers();

void NiCollisionObject_CopyMembers(void)
{
    NiObject_CopyMembers();
}

// @f4 0x142971c30  gamebryo/corelibs/nimain/NiCollisionObject.cpp:82
void NiObject_LoadBinary(void*, void*);
void NiStream_ReadLinkID(void*);

void NiCollisionObject_LoadBinary(void* apArg1, void* kStream)
{
    NiObject_LoadBinary(apArg1, kStream);
    NiStream_ReadLinkID(kStream);
}

// @f4 0x142971c60  gamebryo/corelibs/nimain/NiCollisionObject.cpp:89
struct Stream{void* NiStream_GetObjectFromLinkID();};struct Controller{void* field0;void* field8;void* target;void NiObject_LinkObject(Stream*);void NiCollisionObject_LinkObject(Stream*);};void Controller::NiCollisionObject_LinkObject(Stream* kStream){NiObject_LinkObject(kStream);target=kStream->NiStream_GetObjectFromLinkID();}

// @f4 0x142971ca0  gamebryo/corelibs/nimain/NiCollisionObject.cpp:95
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
    virtual bool RegisterStreamables(void* value);  // slot 29
};
struct NiCollisionObject {
    char pad00[0x10];
    NiAVObject* m_pkSceneObject;  // 10
};
bool NiObject_RegisterStreamables(NiCollisionObject* object, void* value);

// Applies the value (NiObject_RegisterStreamables), then passes it to the child (slot 29); false when it was not applied.
bool NiCollisionObject_RegisterStreamables(NiCollisionObject* object, void* kStream)
{
    if (!NiObject_RegisterStreamables(object, kStream)) {
        return false;
    }
    if (object->m_pkSceneObject) {
        object->m_pkSceneObject->RegisterStreamables(kStream);
    }
    return true;
}
}   // namespace ns_NiCollisionObject_RegisterStreamables

// @f4 0x142971cf0  gamebryo/corelibs/nimain/NiCollisionObject.cpp:106



void NiObject_SaveBinary();

void NiCollisionObject_SaveBinary(NiCollisionObject* apThis, NiStream& kStream)
{
	NiObject_SaveBinary();
	kStream.SaveLinkID(apThis->m_pkSceneObject);
}

// @f4 0x142971d30  gamebryo/corelibs/nimain/NiCollisionObject.cpp:113
// src: PC_PDB_2019 0x142971d30





bool NiCollisionObject::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    if (((m_pkSceneObject != NULL) && (pkObject == NULL)) ||
        ((m_pkSceneObject == NULL) && (pkObject != NULL)))
        return false;

    return true;
}

// @f4 0x142971d90  gamebryo/corelibs/nimain/NiCollisionObject.cpp:25
namespace ns_NiCollisionObject_ctor_NiAVObject {
// src: RTTI (??_7NiCollisionObject@@6B@ at NiCollisionObject_vftable, the vtable this constructor installs).
extern const void* NiCollisionObject_vftable;

class NiCollisionObject;

// The scene object: its collision object is a counted pointer at +0x100.
struct NiAVObject
{
	void* m_vtable;  // 000
	uint64_t unk008, m_kName, m_spControllers, pExtra, m_pkParent, unk030, unk038, unk040;  // 008-047
	uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080;  // 048-087
	uint64_t unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 088-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;          // 0C8-0FF
	NiCollisionObject* m_spCollisionObject;  // 100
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
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void SetSceneGraphObject(NiAVObject* a_sceneObject);  // 28

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_uiRefCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_uiRefCount;   // 08
	NiAVObject* m_pkSceneObject;  // 10

	NiCollisionObject* NiCollisionObject_ctor_NiAVObject(NiAVObject* a_sceneObject);
	void NiObject_ctor();
};

// The constructor written out: the base part's constructor, the vtable, the scene object; then the scene object
// takes this as its collision object (a counted assignment) and, if that object's scene object differs, tells it.
NiCollisionObject* NiCollisionObject::NiCollisionObject_ctor_NiAVObject(NiAVObject* pkSceneObject)
{
	NiObject_ctor();
	*reinterpret_cast<const void**>(this) = &NiCollisionObject_vftable;
	m_pkSceneObject = pkSceneObject;
	if (pkSceneObject) {
		NiCollisionObject* old = pkSceneObject->m_spCollisionObject;
		if (old != this) {
			_InterlockedIncrement(&m_uiRefCount);
			pkSceneObject->m_spCollisionObject = this;
			if (old) {
				old->DecRefCount();
			}
			NiCollisionObject* collision = pkSceneObject->m_spCollisionObject;
			if (collision && collision->m_pkSceneObject != pkSceneObject) {
				collision->SetSceneGraphObject(pkSceneObject);
			}
		}
	}
	return this;
}
}   // namespace ns_NiCollisionObject_ctor_NiAVObject

// @f4 0x142971e20  gamebryo/corelibs/nimain/NiCollisionObject.cpp:35
namespace ns_NiCollisionObject_dtor {
struct NiCollisionObject {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void NiCollisionObject_dtor(NiCollisionObject* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_NiCollisionObject_dtor

// @f4 0x142971e40  gamebryo/corelibs/nimain/NiCollisionObject.cpp:39
struct UserObject;
struct SelfObject;

// The self object's virtual table: the release entry and a late notification entry.
// src: reasoned name
struct SelfVtbl {
    void (*unknown00)(SelfObject*);       // +0x00
    void (*DeleteThis)(SelfObject*);         // +0x08
    char pad10[0x140 - 0x10];
    void (*SetSceneGraphObject)(SelfObject*, UserObject*);  // +0x140
};

// The ref-counted object that is registered with a user.  src: reasoned name
struct SelfObject {
    SelfVtbl* vtbl;          // +0x00
    volatile long m_uiRefCount;  // +0x08
    char pad0c[4];
    UserObject* m_pkSceneObject;       // +0x10
};

// The user object: the object it currently uses.  src: reasoned name
struct UserObject {
    char pad00[0x100];
    SelfObject* m_spCollisionObject;  // +0x100
};

// Registers this object with the user, releasing the object it used before.
void NiCollisionObject_SetSceneGraphObject(SelfObject* self, UserObject* pkSceneObject)
{
    self->m_pkSceneObject = pkSceneObject;
    if (pkSceneObject == NULL)
        return;

    SelfObject* previous = pkSceneObject->m_spCollisionObject;
    if (previous == self)
        return;

    _InterlockedIncrement(&self->m_uiRefCount);
    pkSceneObject->m_spCollisionObject = self;

    if (previous != NULL && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
        previous->vtbl->DeleteThis(previous);

    if (pkSceneObject->m_spCollisionObject != NULL && pkSceneObject->m_spCollisionObject->m_pkSceneObject != pkSceneObject)
        return pkSceneObject->m_spCollisionObject->vtbl->SetSceneGraphObject(pkSceneObject->m_spCollisionObject, pkSceneObject);
}

// @f4 0x142971eb0  gamebryo/corelibs/nimain/NiCollisionObject.cpp:30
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

// @f4 0x142971ee0  gamebryo/corelibs/nimain/NiCollisionObject.h:31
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

// @f4 0x142b51400  gamebryo/corelibs/nimain/NiCollisionObject.cpp:21
struct NiRTTI;

extern NiRTTI NiObject_ms_RTTI;
extern NiRTTI NiCollisionObject_ms_RTTI;

void NiRTTI_ctor(NiRTTI* type, const char* name, const NiRTTI* parent);

void init_NiCollisionObject_ms_RTTI()
{
    NiRTTI_ctor(&NiCollisionObject_ms_RTTI, "NiCollisionObject", &NiObject_ms_RTTI);
}
