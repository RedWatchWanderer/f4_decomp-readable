// Functions of bsmain/BSOcclusionBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141cc7bd0
namespace ns_BSOcclusionBox_ctor_void {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
};

class NiPlane
{
public:
    NiPlane();
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class __declspec(align(16)) NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), uiUnknown64(0x3f) {}
    NiPlane m_akPlanes[6]; // One plane per frustum face.
    unsigned int m_uiActivePlanes; // Name inferred from DisablePlane.
    unsigned int uiUnknown64; // meaning unknown
};

class NiMatrix3
{
public:
    NiPoint3A rows[3]; // Aligned rotation axes.
};

class BSOcclusionShape : public NiObject
{
public:
    BSOcclusionShape();
    NiPoint3A position; // Name inferred from the shape constructors.
    NiMatrix3 rotation; // Name inferred from SetRotation.
    unsigned int uiUnknown50; // meaning unknown
    bool bUnknown54; // meaning unknown
};

class BSMultiBoundShape;

class BSOcclusionBox : public BSOcclusionShape
{
public:
    BSOcclusionBox();
    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
    NiPoint3A kCachedVertices[8];
    BSMultiBoundShape* pMBShape;
    bool bDisabledPlanes[12];
    int iSecondaryFacePlanes[6]; // One secondary plane index per face.
    unsigned int uiHullIndex[8]; // One index per possible hull vertex.
    unsigned int uiHullLength;
};

// src: PC_PDB_2019 0x141cc7bd0
BSOcclusionBox::BSOcclusionBox()
    : kHalfExtents(50.0f, 50.0f, 50.0f), pMBShape(0), uiHullLength(0)
{
    for (unsigned int i = 0; i < 6; ++i)
        iSecondaryFacePlanes[i] = -1;
}
}   // namespace ns_BSOcclusionBox_ctor_void

// @f4 0x141cc7ca0
namespace ns_BSOcclusionBox_ctor_NiPoint3_NiPoint3_NiMatrix3 {
class NiMatrix3 { public: float m[12]; };
class NiPoint3A { public: NiPoint3A() {} NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {} float x, y, z, w; };
class NiPlane { public: NiPlane(); float v[4]; };
class BSMultiBoundShape;

class NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiOriginalActivePlanes(0x3f) {}
    NiPlane m_akPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiOriginalActivePlanes;
    unsigned int pad[2];
};

class BSOcclusionShape
{
public:
    BSOcclusionShape(const NiPoint3& arCenter, const NiMatrix3& arRotation);
    virtual ~BSOcclusionShape();
    char pad[0x58];
};

class BSOcclusionBox : public BSOcclusionShape
{
public:
    BSOcclusionBox(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arRotation);
    virtual ~BSOcclusionBox();

    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
    NiPoint3A kCachedVertices[8];
    BSMultiBoundShape* pMBShape;
    bool bDisabledPlanes[12];
    int iSecondaryFacePlanes[6];
    unsigned int uiHullIndex[8];
    unsigned int uiHullLength;
};

// src: PC_PDB_2019 0x141cc7ca0
BSOcclusionBox::BSOcclusionBox(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arRotation)
    : BSOcclusionShape(arCenter, arRotation), kHalfExtents(arHalfExtents)
{
    pMBShape = 0;
    uiHullLength = 0;
    for (int i = 0; i < 6; ++i)
        iSecondaryFacePlanes[i] = -1;
}
}   // namespace ns_BSOcclusionBox_ctor_NiPoint3_NiPoint3_NiMatrix3
