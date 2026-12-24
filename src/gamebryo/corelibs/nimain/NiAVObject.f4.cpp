// Functions of gamebryo/corelibs/nimain/NiAVObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141ba3b50
namespace ns_NiAVObject_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    char pad08[0x100 - 8];
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount() { if (AtomicDecrement(&m_uiRefCount) == 0) DeleteThis(); }
};

class NiCollisionObject : public NiRefObject
{
public:
    virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void Slot9(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
    virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28();
    virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32();
    virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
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
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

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

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
protected:
    NiObjectNET();

    void* m_kName;
    void* m_spControllers;
    void* m_pExtra;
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
