// Functions of shared/havok/FOIslandActivationListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140631f80
namespace ns_FOIslandActivationListener_onBodyActivationEvent {
struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody {
    unsigned char pad0[0x40];
    unsigned char m_flags;
    unsigned char pad41[3];
    unsigned int m_collisionControl;
    unsigned char pad48[0x90 - 0x48];
};

struct hknpBodyId { int m_value; int value() const { return m_value; } };
struct hknpWorld {
    unsigned char pad0[0x20];
    hknpBody* m_bodies;
    unsigned char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_safetyCheck;
    inline const hknpBody& getBody(hknpBodyId id);
};

struct hknpEventHandlerInput {
    hknpWorld* m_world;
};

struct hknpEvent {
    unsigned char pad0[8];
    hknpBodyId m_bodyId;
    bool m_activate;
};

class NiAVObject;

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);
    unsigned char pad0[0x10];
    NiAVObject* m_sceneObject;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR;
class ExtraDataList;

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class ExtraDataList {
public:
    void GetAttachRef(NiPointer<TESObjectREFR>& arAttach) const;
};

class TESObjectREFR {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    unsigned char pad0[0x20];
    BSHandleRefObject m_handle;
    unsigned char pad30[0x100 - 0x30];
    ExtraDataList* m_extraList;

    void DecRefCount() { m_handle.DecRefCount(); }
};

void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck*);
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck*);
bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_hknpBody(const hknpBody&);
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject*);
void ExtraDataList_GetAttachRef(ExtraDataList*, NiPointer<TESObjectREFR>&);
void FOIslandActivationListener_ReferenceActivated(TESObjectREFR&, bool);
void FOIslandActivationListener_ReferenceDeactivated(TESObjectREFR*, const hknpBody&);
struct ReadGuard { hknpThreadSafetyCheck* c; ReadGuard(hknpThreadSafetyCheck* p) : c(p) { hknpThreadSafetyCheck_acquireReadAccess(c); } ~ReadGuard() { hknpThreadSafetyCheck_releaseReadAccess(c); } };
inline const hknpBody& hknpWorld::getBody(hknpBodyId id) { ReadGuard g(&m_safetyCheck); return m_bodies[id.value()]; }
inline const hknpBody& getBody2(hknpWorld* w, int id) { hknpThreadSafetyCheck_acquireReadAccess(&w->m_safetyCheck); const hknpBody& b = w->m_bodies[id]; hknpThreadSafetyCheck_releaseReadAccess(&w->m_safetyCheck); return b; }
namespace FOIslandActivationListener {
    void ReferenceActivated(TESObjectREFR& arRef, bool abActivate);
    void ReferenceDeactivated(TESObjectREFR* apRef, const hknpBody& arBody);
    void onBodyActivationEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEventIn);
}

// src: PC_PDB_2019 0x140631f80
void FOIslandActivationListener::onBodyActivationEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEventIn) {
    const hknpBody& body = arInput.m_world->getBody(arEventIn.m_bodyId);

    if ((body.m_collisionControl & 0x7f) == 0x1e || (body.m_flags & 0x10) != 0) {
        return;
    }

    bhkNPCollisionObject* pCol = bhkNPCollisionObject_Getbhk_hknpBody(body);
    TESObjectREFR* pRef = pCol ? TESObjectREFR_FindReferenceFor3D(pCol->m_sceneObject) : 0;
    NiPointer<TESObjectREFR> spattach;
    if (pRef) {
        ExtraDataList_GetAttachRef(pRef->m_extraList, spattach);
        if (spattach) {
            pRef = spattach;
        }
    }

    if (arEventIn.m_activate) {
        if (pRef) {
            FOIslandActivationListener_ReferenceActivated(*pRef, true);
        }
    } else {
        FOIslandActivationListener_ReferenceDeactivated(pRef, body);
    }
}
}   // namespace ns_FOIslandActivationListener_onBodyActivationEvent
