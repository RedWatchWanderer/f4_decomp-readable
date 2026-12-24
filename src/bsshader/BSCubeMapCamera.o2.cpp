// Functions of bsshader/BSCubeMapCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14288ae20
namespace ns_BSCubeMapCamera_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7BSCubeMapCamera@@6B@ at BSCubeMapCamera_vftable, the vtable this teardown installs).
extern const void* BSCubeMapCamera_vftable;

// The member at +0x1a0, torn down by BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor.
struct CubeMapCameraMember
{
	void* m_data;  // 00

	void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor();
};

// A BSCubeMapCamera: the camera base part (torn down by NiCamera_dtor) up to +0x1a0, then a member and three
// reference-counted pointers of its own.
struct BSCubeMapCamera
{
	const void* m_vtable;  // 000
	uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;  // 008-047
	uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080;  // 048-087
	uint64_t unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 088-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100;  // 0C8-107
	uint64_t unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140;  // 108-147
	uint64_t unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;  // 148-187
	uint64_t unk188, unk190, unk198;                                          // 188-19F
	CubeMapCameraMember    m_member;      // 1A0
	uint64_t               unk1A8, unk1B0;  // 1A8-1B7
	NiPointer<NiRefObject> m_object1B8;   // 1B8
	NiPointer<NiRefObject> m_object1C0;   // 1C0
	NiPointer<NiRefObject> m_object1C8;   // 1C8

	void BSCubeMapCamera_dtor();
	void NiCamera_dtor();
};

// The destructor written out: installs the class's vtable, releases the pointers at +0x1c8, +0x1c0 and +0x1b8, tears
// down the member at +0x1a0, then the base part's teardown.
void BSCubeMapCamera::BSCubeMapCamera_dtor()
{
	m_vtable = &BSCubeMapCamera_vftable;
	m_object1C8.Release();
	m_object1C0.Release();
	m_object1B8.Release();
	m_member.BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor();
	NiCamera_dtor();
}
}   // namespace ns_BSCubeMapCamera_dtor

// @f4 0x14288aeb0
namespace ns_BSCubeMapCamera_Click {
void BSCubeMapCamera_ClickCubeMap(void* a_1, void* a_2, void* a_3, void* a_4, bool a_5);

// Forwards all five arguments to BSCubeMapCamera_ClickCubeMap.
void BSCubeMapCamera_Click(void* a_1, void* a_2, void* a_3, void* a_4, bool a_5)
{
	BSCubeMapCamera_ClickCubeMap(a_1, a_2, a_3, a_4, a_5);
}
}   // namespace ns_BSCubeMapCamera_Click

// @f4 0x14288aed0
namespace ns_BSCubeMapCamera_SetupTransformation {
// src: PC_PDB_2019 0x14288aed0 (function name)
// src: PDB 1.10.155 (class, enum, enumerator, member, method, parameter and local names, layouts, virtual slots)
// Private stand-ins until include/ has these types.
class BSDynamicTriShape;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiNode;
class NiCamera;

// src: PDB 1.10.155 (members, constructors, assignment, unary minus)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    float x;
    float y;
    float z;
};

// NiPoint3::UNIT_X, NiPoint3::UNIT_Y and NiPoint3::UNIT_Z (src: PDB 1.10.155), static members the shared map does
// not name
extern const NiPoint3 NiPoint3_UNIT_X;
extern const NiPoint3 NiPoint3_UNIT_Y;
extern const NiPoint3 NiPoint3_UNIT_Z;

// src: PDB 1.10.155 (members, X / Y / Z / W, Set, QXMVector, assignments); 16-byte aligned, as the game's layouts and
// aligned copies show
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    const NiPoint4& operator=(const NiPoint4& pt)
    {
        Set(pt.X(), pt.Y(), pt.Z(), pt.W());
        return *this;
    }

    const NiPoint4& operator=(__m128 arVector)
    {
        _mm_store_ps(m_pt, arVector);
        return *this;
    }

    __m128 QXMVector() const { return _mm_load_ps(m_pt); }

    float X() const { return v.x; }
    float Y() const { return v.y; }
    float Z() const { return v.z; }
    float W() const { return v.w; }

    void Set(float fX, float fY, float fZ, float fW)
    {
        m_pt[0] = fX;
        m_pt[1] = fY;
        m_pt[2] = fZ;
        m_pt[3] = fW;
    }

    void Set(const NiPoint3& pt, float fW)
    {
        v.x = pt.x;
        v.y = pt.y;
        v.z = pt.z;
        v.w = fW;
    }

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (member, the constructor from three vectors and the copy constructor with their parameters);
// column i is entry i, as the game's kept copies of the constructor and GetCol write and read it
class NiMatrix3
{
public:
    NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2)
    {
        m_pEntry[0].Set(col0, 0.0f);
        m_pEntry[1].Set(col1, 0.0f);
        m_pEntry[2].Set(col2, 0.0f);
    }

    NiMatrix3(const NiMatrix3& aRhs)
    {
        m_pEntry[0] = aRhs.m_pEntry[0].QXMVector();
        m_pEntry[1] = aRhs.m_pEntry[1].QXMVector();
        m_pEntry[2] = aRhs.m_pEntry[2].QXMVector();
    }

    NiPoint4 m_pEntry[3];
};

// NiMatrix3::IDENTITY (src: PDB 1.10.155), a static member the shared map does not name
extern const NiMatrix3 NiMatrix3_IDENTITY;

// src: PDB 1.10.155 (members, constructor and its parameters)
class NiUpdateData
{
public:
    NiUpdateData(float aTime, unsigned int aFlags)
        : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (virtual slots 0 to 52, members, SetRotate); the reference count, name, controllers and extra
// data in between are not touched here
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();  // slot 1
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();  // slot 7
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual NiTriStrips* IsTriStrips();  // slot 9
    virtual BSTriShape* IsTriShape();  // slot 10
    virtual BSDynamicTriShape* IsDynamicTriShape();  // slot 11
    virtual BSSegmentedTriShape* IsSegmentedTriShape();  // slot 12
    virtual BSSubIndexTriShape* IsSubIndexTriShape();  // slot 13
    virtual NiGeometry* IsNiGeometry();  // slot 14
    virtual NiTriBasedGeom* IsNiTriBasedGeom();  // slot 15
    virtual NiTriShape* IsNiTriShape();  // slot 16
    virtual NiParticles* IsParticlesGeom();  // slot 17
    virtual NiParticleSystem* IsParticleSystem();  // slot 18
    virtual BSLines* IsLinesGeom();  // slot 19
    virtual NiLight* IsLight();  // slot 20
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();  // slot 21
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();  // slot 22
    virtual bhkRigidBody* IsBhkRigidBody() const;  // slot 23
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();  // slot 24
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();  // slot 25
    virtual NiObject* CreateClone(NiCloningProcess&);  // slot 26
    virtual void LoadBinary(NiStream&);  // slot 27
    virtual void LinkObject(NiStream&);  // slot 28
    virtual bool RegisterStreamables(NiStream&);  // slot 29
    virtual void SaveBinary(NiStream&);  // slot 30
    virtual bool IsEqual(NiObject*);  // slot 31
    virtual void ProcessClone(NiCloningProcess&);  // slot 32
    virtual void PostLinkObject(NiStream&);  // slot 33
    virtual bool StreamCanSkip();  // slot 34
    virtual const NiRTTI* GetStreamableRTTI() const;  // slot 35
    virtual unsigned int GetBlockAllocationSize() const;  // slot 36
    virtual NiObjectGroup* GetGroup() const;  // slot 37
    virtual void SetGroup(NiObjectGroup*);  // slot 38
    virtual NiControllerManager* IsNiControllerManager();  // slot 39
    virtual void UpdateControllers(NiUpdateData&);  // slot 40
    virtual void PerformOp(PerformOpFunc&);  // slot 41
    virtual void AttachProperty(NiAlphaProperty*);  // slot 42
    virtual void SetMaterialNeedsUpdate(bool);  // slot 43
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);  // slot 44
    virtual void SetAppCulled(bool);  // slot 45
    virtual NiAVObject* GetObjectByName(const BSFixedString&);  // slot 46
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);  // slot 47
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);  // slot 48
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);  // slot 49
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);  // slot 50
    virtual void UpdateWorldBound();  // slot 51
    virtual void UpdateWorldData(NiUpdateData*);  // slot 52

    void SetRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }

protected:
    uint8_t unknown008[0x20];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

// src: PDB 1.10.155 (base)
class NiCamera : public NiAVObject
{
};

// src: PDB 1.10.155 (base, face enum, SetupTransformation)
class BSCubeMapCamera : public NiCamera
{
public:
    enum etFace
    {
        FACE_POS_X = 0,
        FACE_NEG_X = 1,
        FACE_POS_Y = 2,
        FACE_NEG_Y = 3,
        FACE_POS_Z = 4,
        FACE_NEG_Z = 5,
        FACE_NUM = 6
    };

    void SetupTransformation(etFace aeFace);
};

// Turns the cube map camera to one face of the cube: the rotation's three vectors are the world axes (some reversed)
// that look out through that face. Then updates the camera's world transform and bound.
void BSCubeMapCamera::SetupTransformation(etFace aeFace)
{
    NiMatrix3 kRot = NiMatrix3_IDENTITY;
    switch (aeFace)
    {
    case FACE_POS_X:
        kRot = NiMatrix3(NiPoint3_UNIT_X, NiPoint3_UNIT_Y, -NiPoint3_UNIT_Z);
        break;
    case FACE_NEG_X:
        kRot = NiMatrix3(-NiPoint3_UNIT_X, NiPoint3_UNIT_Y, NiPoint3_UNIT_Z);
        break;
    case FACE_POS_Y:
        kRot = NiMatrix3(NiPoint3_UNIT_Y, -NiPoint3_UNIT_Z, NiPoint3_UNIT_X);
        break;
    case FACE_NEG_Y:
        kRot = NiMatrix3(-NiPoint3_UNIT_Y, NiPoint3_UNIT_Z, NiPoint3_UNIT_X);
        break;
    case FACE_POS_Z:
        kRot = NiMatrix3(NiPoint3_UNIT_Z, NiPoint3_UNIT_Y, NiPoint3_UNIT_X);
        break;
    case FACE_NEG_Z:
        kRot = NiMatrix3(-NiPoint3_UNIT_Z, NiPoint3_UNIT_Y, -NiPoint3_UNIT_X);
        break;
    }
    SetRotate(kRot);
    NiUpdateData UpdateData(0.0f, 0);
    UpdateWorldData(&UpdateData);
    UpdateWorldBound();
}
}   // namespace ns_BSCubeMapCamera_SetupTransformation
