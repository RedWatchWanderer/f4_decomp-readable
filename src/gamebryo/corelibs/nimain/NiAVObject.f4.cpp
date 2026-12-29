// Functions of gamebryo/corelibs/nimain/NiAVObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141ba3b50
namespace ns_NiAVObject_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    char pad08[0x100 - 8];
};


class NiCollisionObject : public NiRefObject
{
public:
    virtual void GetRTTI(); virtual void Slot3(); virtual void Slot4();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry();
    virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject();
    virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone();
    virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(class NiAVObject* apObject);
};

class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    NiCollisionObject* m_spCollisionObject;     // 0x100
};

// src: PC_PDB_2019 0x141ba3b50
NiAVObject::~NiAVObject()
{
    if (m_spCollisionObject)
        m_spCollisionObject->SetSceneGraphObject(0);
    NiCollisionObject* p = m_spCollisionObject;
    if (p) {
        m_spCollisionObject = 0;
        p->DecRefCount();
    }
    if (m_spCollisionObject)
        m_spCollisionObject->DecRefCount();
}
}   // namespace ns_NiAVObject_dtor

// @f4 0x141ba4850
namespace ns_NiAVObject_ctor {


class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    void MakeIdentity();

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiBound();

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

extern NiBound NiAVObject_NullBoundS;

inline NiBound::NiBound() : m_kCenter(NiAVObject_NullBoundS.m_kCenter), m_fRadius(NiAVObject_NullBoundS.m_fRadius)
{
    m_iRadiusAsInt = NiAVObject_NullBoundS.m_iRadiusAsInt;
}


class NiTimeController;
class NiExtraDataContainer;
class NiObjectNET : public NiObject
{
protected:
    NiObjectNET();

    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtra;
};

class NiNode;
class NiCollisionObject;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <class T, class Owner>
class NiTFlags
{
public:
    NiTFlags() : m_uFlags(0) {}

    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    bool GetBit(T uMask) const
    {
        return (m_uFlags & uMask) != 0;
    }

    bool GetBitAt(T uPos) const
    {
        return ((m_uFlags >> uPos) & 1) != 0;
    }

    T m_uFlags;
};

class NiAVObject : public NiObjectNET
{
public:
    enum
    {
        APP_CULLED_MASK = 0x1,
        SELECTIVE_UPDATE_MASK = 0x2,
        SELECTIVE_UPDATE_TRANSFORMS_MASK = 0x4,
        SELECTIVE_UPDATE_CONTROLLER_MASK = 0x8,
        SELECTIVE_UPDATE_RIGID_MASK = 0x10,
        NEEDS_UPDATE_MASK = 0x20000000
    };

protected:
    NiAVObject();

    void SetAppCulled(bool bAppCulled);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
    friend class NiAVObject;
};

inline void NiAVObject::SetAppCulled(bool bAppCulled)
{
    if (m_uFlags.GetBit(APP_CULLED_MASK) != bAppCulled)
    {
        m_uFlags.SetBit(bAppCulled, APP_CULLED_MASK);
        m_uFlags.SetBit(true, NEEDS_UPDATE_MASK);
        NiAVObject* pkParent = m_pkParent;
        while (pkParent && !pkParent->m_uFlags.GetBitAt(29))
        {
            pkParent->m_uFlags.SetBit(true, NEEDS_UPDATE_MASK);
            pkParent = pkParent->m_pkParent;
        }
    }
}

// src: PC_PDB_2019 0x141ba4850
NiAVObject::NiAVObject() : m_pkParent(0), uiUserData(0), fFadeAmount(1.0f), eMultType(0), cMeshLODFadingLevel(0), ucCurrentMeshLODLevel(0), ucPreviousMeshLODLevel(0)
{
    SetAppCulled(false);
    m_kLocal.MakeIdentity();
    m_kWorld.MakeIdentity();
    m_kPreviousWorld.MakeIdentity();
    m_uFlags.SetBit(true, SELECTIVE_UPDATE_MASK);
    m_uFlags.SetBit(true, SELECTIVE_UPDATE_TRANSFORMS_MASK);
    m_uFlags.SetBit(true, SELECTIVE_UPDATE_CONTROLLER_MASK);
    m_uFlags.SetBit(false, SELECTIVE_UPDATE_RIGID_MASK);
}
}   // namespace ns_NiAVObject_ctor
