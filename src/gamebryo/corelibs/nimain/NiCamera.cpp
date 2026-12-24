// Functions of gamebryo/corelibs/nimain/NiCamera in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141babc40
namespace ns_NiCamera_CopyMembers {
// NiCamera::CopyMembers  // src: PDB 1.10.155

struct NiCloningProcess;  // src: PDB 1.10.155

struct NiMatrix3  // src: PDB 1.10.155
{
    float m_afEntry[3][4];
};

struct NiTransform  // src: PDB 1.10.155
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiRectF  // src: PDB 1.10.155
{
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

struct NiFrustum  // src: PDB 1.10.155
{
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

struct NiCamera  // src: PDB 1.10.155
{
    void* vftable;
    char m_basePad0[0x20];
    void* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    char m_basePad1[0x70];
    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRectF m_kPort;
    float m_fLODAdjust;
};

void NiAVObject_CopyMembers(NiCamera* this_, NiCamera* pkDest, NiCloningProcess* kCloning);

void NiCamera_CopyMembers(NiCamera* this_, NiCamera* pkDest, NiCloningProcess* kCloning)
{
    NiAVObject_CopyMembers(this_, pkDest, kCloning);
    memcpy_s(pkDest->m_aafWorldToCam, 0x40, this_->m_aafWorldToCam, 0x40);
    pkDest->m_kWorld.m_Translate = this_->m_kWorld.m_Translate;
    pkDest->m_kViewFrustum = this_->m_kViewFrustum;
    pkDest->m_kPort = this_->m_kPort;
    pkDest->m_fLODAdjust = this_->m_fLODAdjust;
    pkDest->m_fMinNearPlaneDist = this_->m_fMinNearPlaneDist;
    pkDest->m_fMaxFarNearRatio = this_->m_fMaxFarNearRatio;
}
}   // namespace ns_NiCamera_CopyMembers

// @f4 0x141babd50
namespace ns_NiCamera_LoadBinary {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback7)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback8)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback9)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback10)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback11)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback12)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback13)(uint64_t, uint64_t, uint64_t);
void NiAVObject_LoadBinary();
void NiStream_ReadLinkID(uint64_t);
void NiStream_ReadMultipleLinkIDs(uint64_t);

void NiCamera_LoadBinary(int64_t argument1,int64_t argument2)

{

  int64_t *value1;

  int64_t value2;

  char acStackX_8 [8];

  uint8_t auStackX_10 [8];

  NiAVObject_LoadBinary();

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(auStackX_10), (uint64_t)(2));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x160), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x164), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x168), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x16c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x170), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback7*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x174), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback8*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(acStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  *(bool *)(argument1 + 0x178) = acStackX_8[0] != '\0';

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback9*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x184), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback10*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x188), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback11*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x18c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback12*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 400), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback13*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x194), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  NiStream_ReadLinkID((uint64_t)(argument2));

  NiStream_ReadMultipleLinkIDs((uint64_t)(argument2));

  NiStream_ReadMultipleLinkIDs((uint64_t)(argument2));

  return;

}
}   // namespace ns_NiCamera_LoadBinary

// @f4 0x141babf50
namespace ns_NiCamera_LinkObject {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void NiAVObject_LinkObject(void*, void*);
Object* NiStream_GetObjectFromLinkID(void*);
int NiStream_GetNumberOfLinkIDs(void*);

void NiCamera_LinkObject(void* apArg1, void* apArg2)
{
    NiAVObject_LinkObject(apArg1, apArg2);
    Object* result2 = (Object*)NiStream_GetObjectFromLinkID(apArg2);
    if (result2 != 0)
    {
        _InterlockedIncrement((long*)&result2->m8);
    }
    int result3 = NiStream_GetNumberOfLinkIDs(apArg2);
    if (result3 != 0)
    {
        unsigned __int64 cur = (unsigned int)result3;
        do
        {
            Object* result4 = (Object*)NiStream_GetObjectFromLinkID(apArg2);
            if (result4 != 0)
            {
                _InterlockedIncrement((long*)&result4->m8);
                long count0 = _InterlockedDecrement((long*)&result4->m8);
                if (count0 == 0)
                {
                    result4->vf1();
                }
            }
            cur = cur - 1;
        } while ((cur) != 0);
    }
    int result6 = NiStream_GetNumberOfLinkIDs(apArg2);
    if (result6 != 0)
    {
        unsigned __int64 cur2 = (unsigned int)result6;
        do
        {
            Object* result7 = (Object*)NiStream_GetObjectFromLinkID(apArg2);
            if (result7 != 0)
            {
                _InterlockedIncrement((long*)&result7->m8);
                if (_InterlockedDecrement((long*)&result7->m8) == 0)
                {
                    result7->vf1();
                }
            }
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    if (result2 != 0)
    {
        if (_InterlockedDecrement((long*)&result2->m8) == 0)
        {
            result2->vf1();
        }
    }
}
}   // namespace ns_NiCamera_LinkObject

// @f4 0x141bac020
namespace ns_NiCamera_RegisterStreamables {
void NiAVObject_RegisterStreamables();

void NiCamera_RegisterStreamables(void)
{
    NiAVObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiCamera_RegisterStreamables

// @f4 0x141bac030
namespace ns_NiCamera_SaveBinary {
struct BinaryOutput {
    struct Methods {
        void* unknown[6];
        size_t (*write)(BinaryOutput*, const void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Write(const T& value) {
        position += methods->write(this, &value, sizeof(value));
    }
};

struct NiStream {
    struct Methods {
        void* unknown[11];
        void (*saveLink)(NiStream*, const void*);
    };

    const Methods* methods;
    uint8_t unknown08[0x398];
    BinaryOutput* output;
};

struct NiCamera {
    uint8_t unknown00[0x160];
    float left, right, top, bottom, nearPlane, farPlane;
    bool orthographic;
    uint8_t unknown179[11];
    float viewportLeft, viewportRight, viewportTop, viewportBottom;
    float lodAdjust;

    void SaveBinary(NiStream& stream);
};

void NiAVObject_SaveBinary(NiCamera* camera, NiStream& stream);

// src: NiCamera RTTI and the serialized frustum and viewport fields.
void NiCamera::SaveBinary(NiStream& stream) {
    NiAVObject_SaveBinary(this, stream);
    uint16_t reserved = 0;
    stream.output->Write(reserved);
    stream.output->Write(left);
    stream.output->Write(right);
    stream.output->Write(top);
    stream.output->Write(bottom);
    stream.output->Write(nearPlane);
    stream.output->Write(farPlane);
    uint8_t projection = orthographic;
    stream.output->Write(projection);
    stream.output->Write(viewportLeft);
    stream.output->Write(viewportRight);
    stream.output->Write(viewportTop);
    stream.output->Write(viewportBottom);
    stream.output->Write(lodAdjust);
    stream.methods->saveLink(&stream, 0);
    uint32_t count = 0;
    stream.output->Write(count);
    stream.output->Write(count);
}
}   // namespace ns_NiCamera_SaveBinary

// @f4 0x141bac3f0
namespace ns_NiCamera_ctor {
// src: PC_PDB_2019 0x141bac3f0

struct NiUpdateData
{
    NiUpdateData()
        : m_fTime(0.0f), m_pkObject(0), m_pkResetNode(0), m_uiFlags(0)
    {
    }

    float m_fTime;           // 0x00
    void* m_pkObject;        // 0x08
    void* m_pkResetNode;     // 0x10
    unsigned int m_uiFlags;  // 0x18
};

struct NiFrustum
{
    NiFrustum(bool bOrtho = false);

    float m_fLeft;    // 0x00
    float m_fRight;   // 0x04
    float m_fTop;     // 0x08
    float m_fBottom;  // 0x0c
    float m_fNear;    // 0x10
    float m_fFar;     // 0x14
    bool m_bOrtho;    // 0x18
};

struct NiRect
{
    NiRect(float fLeft = 0.0f, float fRight = 0.0f, float fTop = 0.0f, float fBottom = 0.0f)
        : m_fLeft(fLeft), m_fRight(fRight), m_fTop(fTop), m_fBottom(fBottom)
    {
    }

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
};

class NiAVObject
{
public:
    virtual void Destroy();

    void UpdateWorldData(NiUpdateData* pkUpdateData);

protected:
    NiAVObject();

    unsigned char m_ucPadding[0x98];  // 0x08..0x9f

public:
    NiPoint3 m_kWorldTranslate;       // 0xa0
    unsigned char m_ucPad0ac[4];      // 0xac
    NiPoint3 m_kWorldBoundCenter;     // 0xb0
    float m_fWorldBoundRadius;        // 0xbc
    unsigned char m_ucPad0c0[0x60];   // 0xc0..0x11f
};

class NiCamera : public NiAVObject
{
public:
    NiCamera();
    virtual void Destroy();

    void WorldToCameraMatrix();

    float m_aafWorldToCam[16];    // 0x120
    NiFrustum m_kViewFrustum;     // 0x160
    float m_fMinNearPlaneDist;    // 0x17c
    float m_fMaxFarNearRatio;     // 0x180
    NiRect m_kPort;               // 0x184
    float m_fLODAdjust;           // 0x194
};

NiCamera::NiCamera()
{
    m_kViewFrustum.m_fNear = 1.0f;
    m_kViewFrustum.m_fFar = 2.0f;
    m_kViewFrustum.m_fTop = 0.5f;
    m_kViewFrustum.m_fBottom = -0.5f;
    m_kViewFrustum.m_fLeft = -0.5f;
    m_kViewFrustum.m_fRight = 0.5f;
    m_kViewFrustum.m_bOrtho = false;

    m_fMinNearPlaneDist = 0.1f;
    m_fMaxFarNearRatio = 10000.0f;

    m_kPort.m_fLeft = 0.0f;
    m_kPort.m_fTop = 1.0f;
    m_kPort.m_fBottom = 0.0f;
    m_kPort.m_fRight = 1.0f;

    m_fLODAdjust = 1.0f;

    NiUpdateData kUpdateData;
    UpdateWorldData(&kUpdateData);

    WorldToCameraMatrix();

    m_kWorldBoundCenter.x = m_kWorldTranslate.x;
    m_kWorldBoundCenter.y = m_kWorldTranslate.y;
    m_kWorldBoundCenter.z = m_kWorldTranslate.z;
}
}   // namespace ns_NiCamera_ctor

// @f4 0x141bac500
namespace ns_NiCamera_dtor {
struct DispatchObject { const void* dispatch; };
extern const char NiCamera_vftable[];
void NiAVObject_dtor(DispatchObject* self);

void NiCamera_dtor(DispatchObject* self)
{
    self->dispatch = NiCamera_vftable;
    NiAVObject_dtor(self);
}
}   // namespace ns_NiCamera_dtor

// @f4 0x141bac520
namespace ns_NiCamera_SetViewFrustum {
uint32_t NiCamera_SetViewFrustum(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg2 + 0x10);
    *reinterpret_cast<float*>(arg1 + 0x170) = value1;
    const float value131 = *reinterpret_cast<const float*>(arg2 + 0x14);
    const float value181 = *reinterpret_cast<const float*>(arg1 + 0x180);
    if (!(value1 >= (value131 / value181))) {
        *reinterpret_cast<float*>(arg1 + 0x170) = (value131 / value181);
    }
    const float value391 = *reinterpret_cast<const float*>(arg1 + 0x17c);
    const float value471 = *reinterpret_cast<const float*>(arg1 + 0x170);
    if (!(!(value391 > value471))) {
        *reinterpret_cast<float*>(arg1 + 0x170) = value391;
    }
    const uint32_t value641 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x160) = value641;
    const uint32_t value721 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x164) = value721;
    const uint32_t value811 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x168) = value811;
    const uint32_t value901 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x16c) = value901;
    const uint32_t value991 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x174) = value991;
    const uint8_t value1081 = *reinterpret_cast<const uint8_t*>(arg2 + 0x18);
    *reinterpret_cast<uint8_t*>(arg1 + 0x178) = static_cast<uint8_t>(static_cast<uint32_t>(value1081));
    return static_cast<uint32_t>(value1081);
}
}   // namespace ns_NiCamera_SetViewFrustum

// @f4 0x141bac5a0
namespace ns_NiCamera_AdjustAspectRatio {
struct Object;

struct Object
{
	char pad00[0x160];
	float f160;
	float f164;
	float f168;
	float f16c;
};

void NiCamera_AdjustAspectRatio(Object* apThis, float afArg1, unsigned char auiArg2)
{
	if ((unsigned char)auiArg2)
	{
	float v0 = ((apThis->f168 + apThis->f16c) * 0.5f) + (((apThis->f164 - apThis->f160) / afArg1) * 0.5f);
	apThis->f16c = ((apThis->f168 + apThis->f16c) * 0.5f) - (((apThis->f164 - apThis->f160) / afArg1) * 0.5f);
	apThis->f168 = v0;
	return;
	}
	float v1 = ((apThis->f160 + apThis->f164) * 0.5f) + (((apThis->f168 - apThis->f16c) * afArg1) * 0.5f);
	apThis->f160 = ((apThis->f160 + apThis->f164) * 0.5f) - (((apThis->f168 - apThis->f16c) * afArg1) * 0.5f);
	apThis->f164 = v1;
}
}   // namespace ns_NiCamera_AdjustAspectRatio

// @f4 0x141bac650
namespace ns_NiCamera_FitNearAndFarToBound {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3& operator-=(const NiPoint3& pt) { x -= pt.x; y -= pt.y; z -= pt.z; return *this; }
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
public:
    const NiPoint3& GetCenter() const { return m_kCenter; }
    float GetRadius() const { return m_fRadius; }

    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiCamera;

class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void SetAppCulled(bool bAppCulled);
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* pkData);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    NiAVObject* m_pkParent;              // +0x28
    NiTransform m_kLocal;                // +0x30
    NiTransform m_kWorld;                // +0x70
    NiBound m_kWorldBound;               // +0xb0
    NiTransform m_kPreviousWorld;        // +0xc0
    void* m_spCollisionObject;           // +0x100
    unsigned __int64 m_uFlags;           // +0x108
    unsigned __int64 uiUserData;         // +0x110
    float fFadeAmount;                   // +0x118
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiFrustum {
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

template <class T>
class NiRect {
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

template <class T>
inline T NiMax(T a, T b) { return a >= b ? a : b; }

class NiCamera : public NiAVObject {
public:
    bool FitNearAndFarToBound(const NiBound& kBound);

    const NiPoint3& GetWorldLocation() const { return m_kWorld.m_Translate; }
    NiPoint3 GetWorldDirection() const {
        return NiPoint3(m_kWorld.m_Rotate.m_pEntry[0][0], m_kWorld.m_Rotate.m_pEntry[0][1], m_kWorld.m_Rotate.m_pEntry[0][2]);
    }

    float m_aafWorldToCam[4][4];         // +0x120
    NiFrustum m_kViewFrustum;            // +0x160
    float m_fMinNearPlaneDist;           // +0x17c
    float m_fMaxFarNearRatio;            // +0x180
    NiRect<float> m_kPort;               // +0x184
    float m_fLODAdjust;                  // +0x194
    float fUnknown198;
    float fUnknown19C;
};

// src: PC_PDB_2019 0x141bac650
bool NiCamera::FitNearAndFarToBound(const NiBound& kBound)
{
    NiPoint3 kDiff = kBound.GetCenter();
    kDiff -= GetWorldLocation();
    float fDist = GetWorldDirection().Dot(kDiff);
    float fNear = fDist - kBound.GetRadius();
    float fFar = fDist + kBound.GetRadius();
    if (!(fFar > 0.0f)) {
        return false;
    }

    fNear = NiMax(fNear, fFar / m_fMaxFarNearRatio);
    fNear = NiMax(fNear, m_fMinNearPlaneDist);
    m_kViewFrustum.m_fNear = fNear;
    m_kViewFrustum.m_fFar = fFar;

    NiUpdateData UpdateData;
    UpdateWorldData(&UpdateData);
    UpdateWorldBound();
    return true;
}
}   // namespace ns_NiCamera_FitNearAndFarToBound

// @f4 0x141bacba0
namespace ns_NiCamera_WindowPointToRay {
class NiCamera;
class NiPoint3;
class NiCamera {
public:
    bool WindowPointToRay(long lWx, long lWy, NiPoint3 & kOrigin, NiPoint3 & kDir, float afWindowWidth, float afWindowHeight) const;
    void ViewPointToRay(float, float, NiPoint3 &, NiPoint3 &) const;
};

// src: PC_PDB_2019 0x141bacba0
bool NiCamera::WindowPointToRay(long lWx, long lWy, NiPoint3 & kOrigin, NiPoint3 & kDir, float afWindowWidth, float afWindowHeight) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a3 = (uint8_t *)&kOrigin;
    uint8_t * a4 = (uint8_t *)&kDir;
    float v1;
    float v2;
    float v3;

    v3 = (float)lWx / afWindowWidth;
    v2 = 1.0f - (float)lWy / afWindowHeight;
    if (((!(v3 > *(float *)(self + 0x188)) && (v1 = *(float *)(self + 0x184), v1 <= v3)) && !(v2 > *(float *)(self + 0x18c))) && (*(float *)(self + 400) <= v2)) {
        ((NiCamera *)(self))->ViewPointToRay(((v3 - v1) / (*(float *)(self + 0x188) - v1)) * (*(float *)(self + 0x164) - *(float *)(self + 0x160)) + *(float *)(self + 0x160), ((v2 - *(float *)(self + 400)) / (*(float *)(self + 0x18c) - *(float *)(self + 400))) * (*(float *)(self + 0x168) - *(float *)(self + 0x16c)) + *(float *)(self + 0x16c), *(NiPoint3 *)(a3), *(NiPoint3 *)(a4));
        return true;
    }
    return false;
}
}   // namespace ns_NiCamera_WindowPointToRay

// @f4 0x141bacca0
namespace ns_NiCamera_ViewPointToRay {
// src: PC_PDB_2019 0x141bacca0

class NiPoint3 {
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
	NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
	NiPoint3 operator*(float s) const
	{
		NiPoint3 r;
		r.x = x * s;
		r.y = y * s;
		r.z = z * s;
		return r;
	}
	NiPoint3 operator+(const NiPoint3& o) const
	{
		NiPoint3 r;
		r.x = x + o.x;
		r.y = y + o.y;
		r.z = z + o.z;
		return r;
	}
	NiPoint3& operator+=(const NiPoint3& o) { x += o.x; y += o.y; z += o.z; return *this; }
	void Unitize();
};

class NiPoint4 : public NiPoint3 {
public:
	float w;
};

class NiMatrix3 {
public:
	NiPoint4 m_pEntry[3];
};

class NiTransform {
public:
	NiMatrix3 m_Rotate;
	NiPoint3 m_Translate;
	float m_fScale;
};

class NiFrustum {
public:
	float m_fLeft;
	float m_fRight;
	float m_fTop;
	float m_fBottom;
	float m_fNear;
	float m_fFar;
	bool m_bOrtho;
};

class NiBound {
public:
	NiPoint3 m_kCenter;
	float m_fRadius;
};

class NiAVObject {
public:
	void* vtable;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* m_pkParent;
	NiTransform m_kLocal;
	NiTransform m_kWorld;
	NiBound m_kWorldBound;
	NiTransform m_kPreviousWorld;
	void* m_spCollisionObject;
	unsigned __int64 m_uFlags;
	unsigned __int64 uiUserData;
	float fFadeAmount;
	unsigned char eMultType;
	unsigned char cMeshLODFadingLevel;
	unsigned char ucCurrentMeshLODLevel;
	unsigned char ucPreviousMeshLODLevel;
};

class NiCamera : public NiAVObject {
public:
	float m_aafWorldToCam[4][4];
	NiFrustum m_kViewFrustum;
	NiPoint3 GetWorldDirection() const
	{
		NiPoint3 r;
		r.x = m_kWorld.m_Rotate.m_pEntry[0].x;
		r.y = m_kWorld.m_Rotate.m_pEntry[0].y;
		r.z = m_kWorld.m_Rotate.m_pEntry[0].z;
		return r;
	}
	NiPoint3 GetWorldUpVector() const
	{
		NiPoint3 r;
		r.x = m_kWorld.m_Rotate.m_pEntry[1].x;
		r.y = m_kWorld.m_Rotate.m_pEntry[1].y;
		r.z = m_kWorld.m_Rotate.m_pEntry[1].z;
		return r;
	}
	NiPoint3 GetWorldRightVector() const
	{
		NiPoint3 r;
		r.x = m_kWorld.m_Rotate.m_pEntry[2].x;
		r.y = m_kWorld.m_Rotate.m_pEntry[2].y;
		r.z = m_kWorld.m_Rotate.m_pEntry[2].z;
		return r;
	}
	void ViewPointToRay(float fVx, float fVy, NiPoint3& kOrigin, NiPoint3& kDir) const;
};

void NiCamera::ViewPointToRay(float fVx, float fVy, NiPoint3& kOrigin, NiPoint3& kDir) const
{
	if (m_kViewFrustum.m_bOrtho) {
		kDir = GetWorldDirection();
		kDir.Unitize();
		kOrigin = GetWorldRightVector() * fVx + GetWorldUpVector() * fVy;
		kOrigin.x += m_kWorld.m_Translate.x;
		kOrigin.y += m_kWorld.m_Translate.y;
		kOrigin.z += m_kWorld.m_Translate.z;
	} else {
		kDir = GetWorldRightVector() * fVx + GetWorldUpVector() * fVy;
		kDir += GetWorldDirection();
		kDir.Unitize();
		kOrigin = m_kWorld.m_Translate;
	}
}
}   // namespace ns_NiCamera_ViewPointToRay

// @f4 0x141bad300
namespace ns_NiCamera_ScreenSpaceBoundBoundNoClip {
struct CameraPoint {
    float x, y, z;

    CameraPoint(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    CameraPoint() {}
    CameraPoint operator+(const CameraPoint& p) const {
        return CameraPoint(x + p.x, y + p.y, z + p.z);
    }
    CameraPoint operator-(const CameraPoint& p) const {
        return CameraPoint(x - p.x, y - p.y, z - p.z);
    }
    CameraPoint& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    float dot(const CameraPoint& p) const {
        return x * p.x + y * p.y + z * p.z;
    }
};

struct CameraRow {
    float value[4];

    void direction(CameraPoint& p) const {
        p.x = value[0];
        p.y = value[1];
        p.z = value[2];
    }

    float evaluate(const CameraPoint& point) const {
        return value[0] * point.x + value[1] * point.y +
               value[2] * point.z + value[3];
    }
};

struct CameraSphere {
    CameraPoint center;
    float radius;
};

struct CameraProjection {
    unsigned char sceneObject[0x70];
    CameraRow forward, up, right;
    CameraPoint translation;
    unsigned char sceneState[0x120 - 0xac];
    CameraRow matrix[4];
    float left, rightEdge, top, bottom, nearDepth, farDepth;
    bool orthographic;
};

void NiCamera_ScreenSpaceBoundBoundNoClip(const CameraProjection& camera, const CameraSphere& bound,
                   CameraPoint& lower, CameraPoint& upper, float tolerance)
{
    const float radius = bound.radius;
    const CameraPoint center(bound.center.x, bound.center.y, bound.center.z);
    const CameraPoint delta = center - camera.translation;
    const float nearDepth = camera.nearDepth;
    const float reciprocal = 1.0f / (camera.farDepth - nearDepth);
    CameraPoint forward;
    camera.forward.direction(forward);
    const float depth = delta.dot(forward) - nearDepth;
    if (camera.orthographic) {
        lower.z = 0.0f;
        upper.z = 0.0f;
    } else {
        lower.z = (depth - radius) * reciprocal;
        upper.z = (depth + radius) * reciprocal;
    }

    auto project = [&](const CameraPoint& point, unsigned row, float& screen) {
        float w = camera.matrix[3].evaluate(point);
        if (w > tolerance) {
            screen = camera.matrix[row].evaluate(point) / w;
            return true;
        }
        return false;
    };
    CameraPoint horizontal;
    camera.right.direction(horizontal);
    horizontal *= radius;
    if (project(center - horizontal, 0, lower.x) &&
        project(center + horizontal, 0, upper.x)) {
        CameraPoint vertical;
        camera.up.direction(vertical);
        vertical *= radius;
        if (project(center - vertical, 1, lower.y) &&
            project(center + vertical, 1, upper.y)) {
            return;
        }
    }
    lower.x = lower.y = -1.0f;
    upper.y = upper.x = 1.0f;
}
}   // namespace ns_NiCamera_ScreenSpaceBoundBoundNoClip

// @f4 0x141bad6a0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiCamera_ScreenSpaceBoundSize {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiPoint2
{
public:
    float x;
    float y;
};

class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint3 GetCol(unsigned int uiCol) const
    {
        NiPoint3 kCol;
        kCol.x = m_pEntry[uiCol].x;
        kCol.y = m_pEntry[uiCol].y;
        kCol.z = m_pEntry[uiCol].z;
        return kCol;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

class NiAVObject
{
public:
    char pad00[0x70];
    NiTransform m_kWorld;        // 0x70
    char pad_b0[0x70];
};

class NiCamera : public NiAVObject
{
public:
    void ScreenSpaceBoundSize(const NiBound& kSBound, NiPoint2& kBoundSize, float fZeroTolerance) const;

    float m_aafWorldToCam[4][4];   // 0x120
    NiFrustum m_kViewFrustum;      // 0x160
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    float m_kPort[4];
    float m_fLODAdjust;
};

// src: PC_PDB_2019 0x141bad6a0
void NiCamera::ScreenSpaceBoundSize(const NiBound& kSBound, NiPoint2& kBoundSize, float fZeroTolerance) const
{
    NiPoint3 kRelative = kSBound.m_kCenter;
    kRelative -= m_kWorld.m_Translate;
    NiPoint3 kDir = m_kWorld.m_Rotate.GetCol(0);
    float fDistance = kRelative.x * kDir.x + kRelative.y * kDir.y + kRelative.z * kDir.z;
    if (!(fDistance >= fZeroTolerance))
    {
        if (fDistance > -fZeroTolerance)
        {
            kBoundSize.x = FLT_MAX;
            kBoundSize.y = FLT_MAX;
            return;
        }
        fDistance = -fDistance;
    }
    float fRadius = kSBound.m_fRadius;
    if (!m_kViewFrustum.m_bOrtho)
        fRadius /= fDistance;
    fRadius *= 2.0f;
    kBoundSize.x = fRadius / (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft);
    kBoundSize.y = fRadius / (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom);
}
}   // namespace ns_NiCamera_ScreenSpaceBoundSize
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141bad780
namespace ns_NiCamera_WorldPtToScreenPt {
class NiCamera;
class NiPoint3;
class NiCamera {
public:
    bool WorldPtToScreenPt(NiPoint3 const & kPt, float & fBx, float & fBy, float fZeroTolerance) const;
};

// src: PC_PDB_2019 0x141bad780
bool NiCamera::WorldPtToScreenPt(NiPoint3 const & kPt, float & fBx, float & fBy, float fZeroTolerance) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&kPt;
    float * a2 = (float *)&fBx;
    float * a3 = (float *)&fBy;
    float v1;
    float v2;

    v2 = *(float *)a1 * *(float *)(self + 0x150) + *(float *)(a1 + 4) * *(float *)(self + 0x154) + *(float *)(a1 + 8) * *(float *)(self + 0x158) + *(float *)(self + 0x15c);
    if (fZeroTolerance < v2) {
        v2 = 1.0f / v2;
        *a2 = *(float *)a1 * *(float *)(self + 0x120) + *(float *)(a1 + 4) * *(float *)(self + 0x124) + *(float *)(a1 + 8) * *(float *)(self + 0x128) + *(float *)(self + 300);
        *a3 = *(float *)(self + 0x134) * *(float *)(a1 + 4) + *(float *)(self + 0x130) * *(float *)a1 + *(float *)(self + 0x138) * *(float *)(a1 + 8) + *(float *)(self + 0x13c);
        *a2 = v2 * *a2;
        v2 = v2 * *a3;
        *a3 = v2;
        v1 = *a2;
        if (-1.0f <= v1 && !(v1 > 1.0f) && -1.0f <= v2 && !(v2 > 1.0f)) {
            *a2 = (*(float *)(self + 0x188) - *(float *)(self + 0x184)) * 0.5f * v1;
            *a3 = (*(float *)(self + 0x18c) - *(float *)(self + 400)) * 0.5f * *a3;
            *a2 = (*(float *)(self + 0x184) + *(float *)(self + 0x188)) * 0.5f + *a2;
            *a3 = (*(float *)(self + 400) + *(float *)(self + 0x18c)) * 0.5f + *a3;
            return true;
        }
    }
    return false;
}
}   // namespace ns_NiCamera_WorldPtToScreenPt

// @f4 0x141bad940
namespace ns_NiCamera_WorldPtToScreenPtNoClip {
void NiCamera_WorldPtToScreenPtNoClip(uint8_t *self,uint8_t *a1,float *a2,float *a3,float a4)
{
    float v1;

    v1 = *(float *)a1 * *(float *)(self + 0x150) + *(float *)(a1 + 4) * *(float *)(self + 0x154) + *(float *)(a1 + 8) * *(float *)(self + 0x158) + *(float *)(self + 0x15c);
    if (a4 < v1) {
        v1 = 1.0f / v1;
        *a2 = *(float *)a1 * *(float *)(self + 0x120) + *(float *)(a1 + 4) * *(float *)(self + 0x124) + *(float *)(a1 + 8) * *(float *)(self + 0x128) + *(float *)(self + 300);
        *a3 = *(float *)(self + 0x134) * *(float *)(a1 + 4) + *(float *)(self + 0x130) * *(float *)a1 + *(float *)(self + 0x138) * *(float *)(a1 + 8) + *(float *)(self + 0x13c);
        *a2 = v1 * *a2;
        *a3 = v1 * *a3;
        *a2 = (*(float *)(self + 0x188) - *(float *)(self + 0x184)) * 0.5f * *a2;
        *a3 = (*(float *)(self + 0x18c) - *(float *)(self + 400)) * 0.5f * *a3;
        *a2 = (*(float *)(self + 0x184) + *(float *)(self + 0x188)) * 0.5f + *a2;
        *a3 = (*(float *)(self + 400) + *(float *)(self + 0x18c)) * 0.5f + *a3;
    }
    return;
}
}   // namespace ns_NiCamera_WorldPtToScreenPtNoClip

// @f4 0x141badab0
namespace ns_NiCamera_WorldPtToScreenPt3 {
extern "C" void NiCamera_WorldPtToScreenPt3_NiRect(void* a, void* b, void* c, void* d, void* e, void* f, float g);

extern "C" void NiCamera_WorldPtToScreenPt3(void* self, void* a2, void* a3, void* a4, void* a5, float a6)
{
    NiCamera_WorldPtToScreenPt3_NiRect(reinterpret_cast<uint8_t*>(self) + 0x120,
                  reinterpret_cast<uint8_t*>(self) + 0x184,
                  a2, a3, a4, a5, a6);
}
}   // namespace ns_NiCamera_WorldPtToScreenPt3

// @f4 0x141badb00
namespace ns_NiCamera_WorldPtToScreenPt3_NiRect {
// src: PDB 1.10.155
template <class T>
class NiRect
{
public:
	T m_left;
	T m_right;
	T m_top;
	T m_bottom;
};

// src: PDB 1.10.155
class NiCamera
{
public:
	static bool WorldPtToScreenPt3(const float (*const afWorldToCam)[4], const NiRect<float>& arPort,
		const NiPoint3& kPt, float& fBx, float& fBy, float& fBz, float fZeroTolerance);
};

// src: PC_PDB_2019 0x141badb00
bool NiCamera::WorldPtToScreenPt3(const float (*const afWorldToCam)[4], const NiRect<float>& arPort,
	const NiPoint3& kPt, float& fBx, float& fBy, float& fBz, float fZeroTolerance)
{
	float fW = afWorldToCam[3][0] * kPt.x + afWorldToCam[3][1] * kPt.y + afWorldToCam[3][2] * kPt.z
		+ afWorldToCam[3][3];
	fW = fW < 0.0f ? -fW : fW;

	if (fW > fZeroTolerance)
	{
		float fInvW = 1.0f / fW;

		fBx = afWorldToCam[0][1] * kPt.y + afWorldToCam[0][0] * kPt.x + afWorldToCam[0][2] * kPt.z
			+ afWorldToCam[0][3];
		fBy = afWorldToCam[1][1] * kPt.y + afWorldToCam[1][0] * kPt.x + afWorldToCam[1][2] * kPt.z
			+ afWorldToCam[1][3];

		fBx = fInvW * fBx;
		fBy = fInvW * fBy;

		// Map the normalised coordinates onto the port rectangle.
		fBx = (arPort.m_right - arPort.m_left) * 0.5f * fBx;
		fBy = (arPort.m_top - arPort.m_bottom) * 0.5f * fBy;
		fBx = (_mm_cvtss_f32(_mm_load_ss(&arPort.m_right)) + arPort.m_left) * 0.5f + fBx;
		fBy = (_mm_cvtss_f32(_mm_load_ss(&arPort.m_bottom)) + arPort.m_top) * 0.5f + fBy;

		fBz = (afWorldToCam[2][1] * kPt.y + afWorldToCam[2][0] * kPt.x + afWorldToCam[2][2] * kPt.z
			+ afWorldToCam[2][3]) * fInvW;

		return true;
	}

	return false;
}
}   // namespace ns_NiCamera_WorldPtToScreenPt3_NiRect

// @f4 0x141badc90
namespace ns_NiCamera_WorldToCameraMatrix {
// src: PC_PDB_2019 0x141badc90 (function name)
// src: PDB 1.10.155 (class, member and method names, layouts)

// src: PDB 1.10.155 (members, constructors, Dot)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float Dot(const NiPoint3& point) const { return x * point.x + y * point.y + z * point.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (member)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, GetCol): three entries of four floats; column i is entry i (as the game's kept copy
// of GetCol reads it)
class NiMatrix3
{
public:
    void GetCol(unsigned int column, NiPoint3& result) const
    {
        result.x = m_pEntry[column].m_pt[0];
        result.y = m_pEntry[column].m_pt[1];
        result.z = m_pEntry[column].m_pt[2];
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (member)
class NiAVObject
{
public:
    uint8_t unknown000[0x70];
    NiTransform m_kWorld;
    uint8_t unknown0b0[0x70];
};

// src: PDB 1.10.155 (members)
class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: PDB 1.10.155 (base, members, methods)
class NiCamera : public NiAVObject
{
public:
    const NiPoint3& GetWorldLocation() const { return m_kWorld.m_Translate; }

    NiPoint3 GetWorldDirection() const
    {
        NiPoint3 direction;
        m_kWorld.m_Rotate.GetCol(0, direction);
        return direction;
    }

    NiPoint3 GetWorldUpVector() const
    {
        NiPoint3 up;
        m_kWorld.m_Rotate.GetCol(1, up);
        return up;
    }

    NiPoint3 GetWorldRightVector() const
    {
        NiPoint3 right;
        m_kWorld.m_Rotate.GetCol(2, right);
        return right;
    }

    void WorldToCameraMatrix();

    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
};

// Builds the world-to-screen matrix: the view transform (rows: the right, up and direction axes, each with minus its
// projection of the camera's location) multiplied by the frustum's projection, parallel or perspective.
void NiCamera::WorldToCameraMatrix()
{
    NiPoint3 location = GetWorldLocation();
    NiPoint3 direction = GetWorldDirection();
    NiPoint3 up = GetWorldUpVector();
    NiPoint3 right = GetWorldRightVector();

    float rightOffset = -(right.Dot(location));
    float upOffset = -(up.Dot(location));
    float directionOffset = -(direction.Dot(location));

    float widthSum = m_kViewFrustum.m_fRight + m_kViewFrustum.m_fLeft;
    float heightSum = m_kViewFrustum.m_fTop + m_kViewFrustum.m_fBottom;
    float inverseWidth = 1.0f / (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft);
    float inverseHeight = 1.0f / (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom);
    float inverseDepth = 1.0f / (m_kViewFrustum.m_fFar - m_kViewFrustum.m_fNear);

    if (m_kViewFrustum.m_bOrtho)
    {
        // parallel projection
        float scaleX = 2.0f * inverseWidth;
        float shiftX = widthSum * inverseWidth;
        float scaleY = 2.0f * inverseHeight;
        float shiftY = heightSum * inverseHeight;
        float scaleZ = inverseDepth;
        float shiftZ = -m_kViewFrustum.m_fNear * scaleZ;

        m_aafWorldToCam[0][0] = scaleX * right.x;
        m_aafWorldToCam[0][1] = scaleX * right.y;
        m_aafWorldToCam[0][2] = scaleX * right.z;
        m_aafWorldToCam[0][3] = scaleX * rightOffset + shiftX;
        m_aafWorldToCam[1][0] = scaleY * up.x;
        m_aafWorldToCam[1][1] = scaleY * up.y;
        m_aafWorldToCam[1][2] = scaleY * up.z;
        m_aafWorldToCam[1][3] = scaleY * upOffset + shiftY;
        m_aafWorldToCam[2][0] = scaleZ * direction.x;
        m_aafWorldToCam[2][1] = scaleZ * direction.y;
        m_aafWorldToCam[2][2] = scaleZ * direction.z;
        m_aafWorldToCam[2][3] = scaleZ * directionOffset + shiftZ;
        m_aafWorldToCam[3][0] = 0.0f;
        m_aafWorldToCam[3][1] = 0.0f;
        m_aafWorldToCam[3][2] = 0.0f;
        m_aafWorldToCam[3][3] = 1.0f;
    }
    else
    {
        // perspective projection: the depth row's w is the distance along the view direction
        float scaleX = 2.0f * inverseWidth;
        float skewX = -widthSum * inverseWidth;
        float scaleY = 2.0f * inverseHeight;
        float skewY = -heightSum * inverseHeight;
        float scaleZ = m_kViewFrustum.m_fFar * inverseDepth;
        float shiftZ = -m_kViewFrustum.m_fNear * scaleZ;

        m_aafWorldToCam[0][0] = scaleX * right.x + skewX * direction.x;
        m_aafWorldToCam[0][1] = scaleX * right.y + skewX * direction.y;
        m_aafWorldToCam[0][2] = scaleX * right.z + skewX * direction.z;
        m_aafWorldToCam[0][3] = scaleX * rightOffset + skewX * directionOffset;

        m_aafWorldToCam[1][0] = scaleY * up.x + skewY * direction.x;
        m_aafWorldToCam[1][1] = scaleY * up.y + skewY * direction.y;
        m_aafWorldToCam[1][2] = scaleY * up.z + skewY * direction.z;
        m_aafWorldToCam[1][3] = scaleY * upOffset + skewY * directionOffset;

        m_aafWorldToCam[2][0] = scaleZ * direction.x;
        m_aafWorldToCam[2][1] = scaleZ * direction.y;
        m_aafWorldToCam[2][2] = scaleZ * direction.z;
        m_aafWorldToCam[2][3] = scaleZ * directionOffset + shiftZ;

        m_aafWorldToCam[3][0] = direction.x;
        m_aafWorldToCam[3][1] = direction.y;
        m_aafWorldToCam[3][2] = direction.z;
        m_aafWorldToCam[3][3] = directionOffset;
    }
}
}   // namespace ns_NiCamera_WorldToCameraMatrix

// @f4 0x141bae120
namespace ns_NiCamera_UpdateWorldData {
void NiAVObject_UpdateWorldData(void*);
void NiCamera_WorldToCameraMatrix(void*);

void NiCamera_UpdateWorldData(void* apArg1)
{
    NiAVObject_UpdateWorldData(apArg1);
    NiCamera_WorldToCameraMatrix(apArg1);
}
}   // namespace ns_NiCamera_UpdateWorldData

// @f4 0x141bae150
namespace ns_NiCamera_UpdateWorldBound {
// Updates the camera's world bound: its center is the camera's world position.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

struct NiMatrix3
{
    float entry[3][4];
};

struct NiTransform
{
    NiMatrix3 rotate;     // 00
    NiPoint3 translate;   // 30
    float scale;          // 3C
};

struct NiBound
{
    NiPoint3 center;   // 00
    float radius;      // 0C
};

// src: RTTI (NiAVObject; bases NiObjectNET, NiObject); world and worldBound after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();

    unsigned char unknown008[0x68];
    NiTransform world;     // 070
    NiBound worldBound;    // 0B0
};

// src: RTTI (NiCamera)
class NiCamera : public NiAVObject
{
public:
    void UpdateWorldBound();   // NiCamera's UpdateWorldBound (src: CommonLibF4 NiAVObject.h, slot 33)
};

void NiCamera::UpdateWorldBound()
{
    worldBound.center = world.translate;
}
}   // namespace ns_NiCamera_UpdateWorldBound

// @f4 0x141bae180
namespace ns_CreateNS_NiCamera_Create {
void NiCamera_CreateObject();

void CreateNS_NiCamera_Create(void)
{
    NiCamera_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiCamera_Create

// @f4 0x141bae190
namespace ns_NiCamera_scalar_deleting_dtor {
extern const void* const NiCamera_vftable[];
void NiAVObject_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiCamera; REASONED; destroys the object and conditionally releases its storage.
void* DeleteNiCamera(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiCamera_vftable;
    NiAVObject_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_NiCamera_scalar_deleting_dtor

// @f4 0x141bae1f0
namespace ns_NiCamera_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiCamera_ms_RTTI;

class NiCamera {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiCamera::GetRTTI() const
{
    return &NiCamera_ms_RTTI;
}
}   // namespace ns_NiCamera_GetRTTI

// @f4 0x142aef040
namespace ns_init_NiCamera_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiCamera_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiCamera type by name.  src: STRING "NiCamera"
void init_NiCamera_ms_RTTI()
{
    NiRTTI_ctor(&NiCamera_ms_RTTI, "NiCamera", &NiAVObject_ms_RTTI);
}
}   // namespace ns_init_NiCamera_ms_RTTI
