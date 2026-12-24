// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "NiRefObject.h"

// @f4 0x141d984f0
namespace ns_bhkCharacterController_InitSDM {
extern int S3_bhkCharacterController;
extern unsigned char hknpBSMoveLimitModifier_vftable[];
extern unsigned char bhkCharacterController_uiBumperMaterialIDS[];
extern unsigned char BumperMaterialName[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_221[];
extern void* BSTSingletonSDMBase_pinstanceS_65;
extern void* BSTSingletonSDMBase_pinstanceS_353;
extern void* BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer_cBuffer;
void* BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, void*, int, int);
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_QString(void*);
void* bhkCharacterControllerShapeManager_ctor(void*);
void* atexit_atonexit(void (*)());
void atexit_bhkCharacterController_InitSDM_BumperMaterialName();

void bhkCharacterController_InitSDM()
{
    if ((S3_bhkCharacterController & 1) == 0)
    {
        S3_bhkCharacterController = S3_bhkCharacterController | 1;
        BSFixedString_ctor_char(BumperMaterialName, "CharacterBumper");
        atexit_atonexit(atexit_bhkCharacterController_InitSDM_BumperMaterialName);
    }
    void* result3 = BSFixedString_QString(BumperMaterialName);
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(bhkCharacterController_uiBumperMaterialIDS, result3, 0 + 1, 0);
    if (BSTSingletonSDMBase_pinstanceS_353 == 0)
    {
        void* result5 = bhkCharacterControllerShapeManager_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_221);
        BSTSingletonSDMBase_pinstanceS_353 = result5;
    }
    if (BSTSingletonSDMBase_pinstanceS_65 == 0)
    {
        BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer_cBuffer = hknpBSMoveLimitModifier_vftable;
        BSTSingletonSDMBase_pinstanceS_65 = &BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer_cBuffer;
    }
}
}   // namespace ns_bhkCharacterController_InitSDM

// @f4 0x141d985a0
namespace ns_bhkCharacterController_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_353;
void bhkCharacterControllerShapeManager_dtor(void*);

void bhkCharacterController_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_353 != 0)
    {
        bhkCharacterControllerShapeManager_dtor(BSTSingletonSDMBase_pinstanceS_353);
        BSTSingletonSDMBase_pinstanceS_353 = 0;
    }
}
}   // namespace ns_bhkCharacterController_KillSDM

// @f4 0x141d985d0
namespace ns_bhkCharacterController_SetPosition_hkVector4f_bool_bool {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
};


void bhkCharacterController_SetPosition_hkVector4f_bool_bool(Object* apArg1)
{
    apArg1->vf52();
}
}   // namespace ns_bhkCharacterController_SetPosition_hkVector4f_bool_bool

// @f4 0x141d985e0
namespace ns_bhkCharacterController_SetPosition_NiPoint3 {
extern float fBS2HkScaleSC_bhkCharacterController;

struct hkVector4 {
    __forceinline hkVector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    float x;
    float y;
    float z;
    float w;
};

class CharacterProxy {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void SetLinearVelocity(const hkVector4& velocity, bool activate, bool wake);

    void bhkCharacterController_SetPosition_NiPoint3(const NiPoint3& velocity);
};

// Sets the character velocity, converting to Havok units.
void CharacterProxy::bhkCharacterController_SetPosition_NiPoint3(const NiPoint3& velocity) {
    float scale = fBS2HkScaleSC_bhkCharacterController;
    hkVector4 scaled(scale * velocity.x, scale * velocity.y, scale * velocity.z, 0.0f);
    bool activate = true;
    SetLinearVelocity(scaled, activate, activate);
}
}   // namespace ns_bhkCharacterController_SetPosition_NiPoint3

// @f4 0x141d98640
namespace ns_bhkCharacterController_SetPosition_NiPoint3A {
extern __m128 vBS2HkScaleSC_bhkCharacterController;   // vBS2HkScaleSC
extern __m128 DirectX_g_XMMask3;

class NiPoint3A : public NiPoint3
{
public:
    float w;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class bhkCharacterController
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
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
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
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34(const hkVector4f& arPos, bool abFlag1, bool abFlag2);   // slot 52, +0x1a0 (real name unknown)
    void SetPosition(const NiPoint3A& arPos);
};

// src: PC_PDB_2019 0x141d98640
void bhkCharacterController::SetPosition(const NiPoint3A& arPos)
{
    hkVector4f hkp;
    hkp.m_quad = _mm_and_ps(_mm_mul_ps(*(const __m128*)&arPos, vBS2HkScaleSC_bhkCharacterController), DirectX_g_XMMask3);
    Unk34(hkp, true, true);
}
}   // namespace ns_bhkCharacterController_SetPosition_NiPoint3A

// @f4 0x141d98680
namespace ns_bhkCharacterController_SetTransform {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
};


void bhkCharacterController_SetTransform(Object* apArg1)
{
    apArg1->vf56();
}
}   // namespace ns_bhkCharacterController_SetTransform

// @f4 0x141d98690
namespace ns_bhkCharacterController_ClearPreviousStepCachedData {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    uint8_t pad8[0x388];
    Object4* m390; // +0x390
    uint8_t pad398[0x8];
    Object2* m3a0; // +0x3a0
    Object3* m3a8; // +0x3a8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void bhkCharacterController_ClearPreviousStepCachedData(Object* apArg1)
{
    if (apArg1->m3a0 != 0)
    {
        Object2* value = apArg1->m3a0;
        apArg1->m3a0 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m3a8 != 0)
    {
        Object3* value2 = apArg1->m3a8;
        apArg1->m3a8 = 0;
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m390 != 0)
    {
        Object4* value3 = apArg1->m390;
        apArg1->m390 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->vf54();
}
}   // namespace ns_bhkCharacterController_ClearPreviousStepCachedData

// @f4 0x141d98ca0
namespace ns_bhkCharacterController_SetWorld {
// src: PC_PDB_2019 0x141d98ca0
// bhkCharacterController::SetWorld (BSHavok/bhkCharacterController.cpp): moves the controller to another world (or out
// of the world). Leaving a world drops it from that world's per-update character list and clears its body's
// properties there; it is registered again in the new world if it was registered before, and a controller taken out
// of every world loses its cached velocity.

class bhkWorld;
class bhkCharacterController;

// src: PC_PDB_2019 (NiPoint3, with its member-wise assignment)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& aPt)
    {
        x = aPt.x;
        y = aPt.y;
        z = aPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO_2;   // NiPoint3::ZERO

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int auiSerialAndIndex) : m_serialAndIndex(auiSerialAndIndex) {}

    unsigned int m_serialAndIndex;
};

// src: PC_PDB_2019 (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// src: PC_PDB_2019 (hknpBodyManager)
class hknpBodyManager
{
public:
    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    void clearAllPropertiesFromBody(hknpBodyId bodyId)
    {
        m_threadSafetyCheck.acquireWriteAccess();
        m_bodyManager.clearAllPropertiesFromBody(bodyId);
        m_threadSafetyCheck.releaseWriteAccess();
    }

    char m_baseData00[0x10];
    hknpBodyManager m_bodyManager;                 // 10
    char m_data11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;     // 690
};

// src: PC_PDB_2019 (bhkWorld, reduced)
class bhkWorld
{
public:
    bool RegisterCharacterForNextUpdate(bhkCharacterController& arController);
    bool UnregisterCharacterForNextUpdate(bhkCharacterController& arController);

    void* pVtable;                  // 00
    char cNiObjectData08[0x58];
    hknpBSWorld* spWorldNP;         // 60 hkRefPtr<hknpBSWorld>
};

// src: PC_PDB_2019 (bhkICharOrientationController, reduced: virtual slot 12 takes the new world)
class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController();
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
    virtual void SetWorld(bhkWorld* apWorld);
};

// src: PC_PDB_2019 (bhkCharacterController, reduced)
class bhkCharacterController
{
public:
    enum
    {
        kCharacterControllerReference = 1001
    };

    virtual ~bhkCharacterController();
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
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void SetWorldImpl(bhkWorld* apWorld) = 0;    // 63
    virtual bhkWorld* GetWorldImpl() const = 0;          // 64
    virtual hknpBodyId GetBodyIdImpl() const = 0;        // 65

    void SetWorld(bhkWorld* apWorld);
    void SetBSReference(unsigned int auiType, void* apReference);

    char cBaseData08[0x248];
    NiPoint3 CachedLinearVelocity;                       // 250
    NiPoint3 RemainderDeltaWS;                           // 25c
    bhkICharOrientationController* pOrientationCtrl;     // 268
};

void bhkCharacterController::SetWorld(bhkWorld* apWorld)
{
    bool bWasRegistered = false;
    bhkWorld* pOldWorld = GetWorldImpl();
    if (pOldWorld && pOldWorld != apWorld)
    {
        bWasRegistered = pOldWorld->UnregisterCharacterForNextUpdate(*this);
        hknpBSWorld* pWorldNP = pOldWorld->spWorldNP;
        if (pWorldNP)
        {
            hknpBodyId bodyId = GetBodyIdImpl();
            pWorldNP->clearAllPropertiesFromBody(bodyId);
        }
    }
    pOrientationCtrl->SetWorld(apWorld);
    SetWorldImpl(apWorld);
    if (bWasRegistered && GetWorldImpl())
    {
        GetWorldImpl()->RegisterCharacterForNextUpdate(*this);
    }
    else if (!apWorld)
    {
        CachedLinearVelocity = NiPoint3_ZERO_2;
    }
    SetBSReference(kCharacterControllerReference, this);
}
}   // namespace ns_bhkCharacterController_SetWorld

// @f4 0x141d98de0
namespace ns_bhkCharacterController_Jump {
struct Object;

struct Object
{
	char pad00[0x304];
	unsigned int u304;
	char pad308[0x1c];
	float f324;
};

extern float fBS2HkScaleSC_bhkCharacterController;

void bhkCharacterController_Jump(Object* apThis, float afArg1)
{
	float v0 = fBS2HkScaleSC_bhkCharacterController;
	apThis->u304 = 1;
	apThis->f324 = v0 * afArg1;
}
}   // namespace ns_bhkCharacterController_Jump

// @f4 0x141d98e10
namespace ns_bhkCharacterController_SetCollisionGroup {
// bhkCharacterController::SetCollisionGroup: moves the controller into another collision group. The group goes into the
// upper 16 bits of the body's collision filter info (the collision layer in the lower 16 bits stays) and into the
// filter info of every material of the shape's material properties (the property the combined shapes carry).

class NiRTTI;
class NiStream;
struct NiCloningProcess;
class NiAVObject;
struct NiUpdateData;
class bhkWorld;
class hknpShape;

// The collision filter info of a Havok body (Havok's hkCollisionFilterInfo): the collision layer in the lower 16 bits,
// free filter bits in the upper 16 bits. Returned through the hidden pointer (it has a destructor), passed by value in
// a register.
class CFilter
{
public:
    CFilter() : m_data(0) {}
    ~CFilter() {}

    hkUint32 m_data;
};

// The Gamebryo and Havok wrapper classes the shared headers do not carry yet. Virtuals are listed in vftable order with
// their slot offset; a slot without a name in the symbol map is unkXXX, and only this unit's target is defined.
class NiCollisionObject : public NiObject
{
public:
    virtual ~NiCollisionObject();                                             // 00
    virtual void SetSceneGraphObject(NiAVObject* sceneGraphObject);           // 140
    virtual void UpdateWorldData(NiUpdateData& updateData) = 0;               // 148
    virtual void unk150();                                                    // 150
    virtual void unk158();                                                    // 158
};

class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
    virtual void unk160() = 0;                                                // 160
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    virtual void unk160();                                                    // 160
    virtual void CreateInstance(bhkWorld& world);                             // 168
    virtual void AddToWorld(bhkWorld& world);                                 // 170
    virtual void RemoveFromWorld();                                           // 178
    virtual bool SetCollisionFilterInfo(CFilter filterInfo);                  // 180

    CFilter GetCollisionFilterInfo() const;
};

class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* sceneGraphObject);           // 140
};

// The character controllers' common base (its private virtuals, slots 49 up, are implemented by the leaf controllers
// and are not needed here).
class bhkCharacterController : public bhkNPCollisionObjectUnlinked
{
public:
    hknpShape* GetShape() const;

    void SetCollisionGroup(unsigned int aiGroup);
};

// Havok's container of keyed properties.
class hkRefCountedProperties : public hkReferencedObject
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

// The next-physics shape (virtuals omitted: none is called here).
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;                       // 10
    hkUint8 m_numShapeKeyBits;              // 12
    hkUint8 m_dispatchType;                 // 13
    float unk14;                            // 14
    hkUint64 m_userData;                    // 18
    hkRefCountedProperties* m_properties;   // 20
};

// One entry of a shape's material properties: the collision filter info and the material of one sub-shape.
class hknpBSMaterial : public hkReferencedObject
{
public:
    hkUint32 uiFilterInfo;                  // 10
    hkUint32 uiMaterialCRC;                 // 14
};

class hknpBSMaterialProperties : public hkReferencedObject
{
public:
    hkArray<hknpBSMaterial> m_materials;    // 10
};

// The three 64-bit words of a material behind its vtable pointer: the reference-counted header of hkReferencedObject
// without the vtable, then the two material words.
struct hknpBSMaterialBody
{
    hkInt32 m_refCount;                      // 00
    hkInt32 m_memSize;                       // 04
    hkUint32 uiFilterInfo;                   // 08
    hkUint32 uiMaterialCRC;                  // 0c
};

// src: PC_PDB_2019 0x141d98e10
void bhkCharacterController::SetCollisionGroup(unsigned int aiGroup)
{
    CFilter info = GetCollisionFilterInfo();
    const hkUint32 ifilter = aiGroup << 16;
    info.m_data = (info.m_data & 0xffff) | ifilter;
    SetCollisionFilterInfo(info);

    hknpShape* shape = GetShape();
    hknpBSMaterialProperties* materials = shape && shape->m_properties ?
        static_cast<hknpBSMaterialProperties*>(shape->m_properties->accessProperty(0xf601)) : 0;
    int i = 0;
    if (materials)
    {
        for (; i < materials->m_materials.getSize(); ++i)
        {
            // Q14: the material is addressed through its words (the reference-count word of material i, the filter info
            // 8 bytes behind it), which keeps the data pointer as the base and the byte offset as the index of the store.
            hknpBSMaterialBody& body = *reinterpret_cast<hknpBSMaterialBody*>(
                &reinterpret_cast<hkUint64*>(materials->m_materials.begin())[i * 3 + 1]);
            body.uiFilterInfo = (body.uiFilterInfo & 0xffff) | ifilter;
        }
    }
}
}   // namespace ns_bhkCharacterController_SetCollisionGroup

// @f4 0x141d98eb0
namespace ns_bhkCharacterController_SetOrientationController {
class Controller
{
public:
    virtual ~Controller();   // 0x00
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual bool IsOwned();            // 0x50
};

struct Owner
{
    char pad000[0x268];
    Controller* controller;  // 0x268

    void bhkCharacterController_SetOrientationController(Controller* replacement);
};

// Replaces the controller, deleting the old one when it is owned and not the replacement.
void Owner::bhkCharacterController_SetOrientationController(Controller* replacement)
{
    if (controller && controller->IsOwned() && controller != replacement)
        delete controller;
    controller = replacement;
}
}   // namespace ns_bhkCharacterController_SetOrientationController

// @f4 0x141d98f20
namespace ns_bhkCharacterController_ReleaseCachedCollisionObjects {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
};

void bhkCharacterController_ClearPreviousStepCachedData();

void bhkCharacterController_ReleaseCachedCollisionObjects(Object* apThis)
{
	bhkCharacterController_ClearPreviousStepCachedData();
	apThis->V76();
}
}   // namespace ns_bhkCharacterController_ReleaseCachedCollisionObjects

// @f4 0x141d98f60
namespace ns_bhkCharacterController_SetTrueState {
struct Pair {
    uint32_t a;
    uint32_t b;
};

struct Sub {
    uint32_t hknpCharacterContext_getState();
};

struct List {
    void BSTEventSource_bhkCharacterStateChangeEvent_Notify(Pair* p);
};

struct Obj {
    char pad0[0xe0];
    List list;
    char pad1[0x2a0 - 0xe0 - sizeof(List)];
    Sub sub;
    char pad2[0x2c0 - 0x2a0 - sizeof(Sub)];
    uint32_t cur;
    char pad3[0x304 - 0x2c4];
    volatile uint32_t state;

    void bhkCharacterController_SetTrueState(uint32_t newState);
};

void Obj::bhkCharacterController_SetTrueState(uint32_t newState)
{
    uint32_t old = state;
    state = newState;
    if (newState != 0xb) {
        Pair p;
        uint32_t r = sub.hknpCharacterContext_getState();
        uint32_t s = state;
        cur = s;
        p.b = s;
        p.a = r;
        list.BSTEventSource_bhkCharacterStateChangeEvent_Notify(&p);
        state = 0xb;
    }
    state = old;
}
}   // namespace ns_bhkCharacterController_SetTrueState

// @f4 0x141d98ff0
namespace ns_bhkCharacterController_SetSize {
struct Object;
class Type1_268;

struct Object
{
	char pad00[0x268];
	Type1_268* p268;
};

class Type1_268
{

public:
	virtual void V0();
	virtual void V1(Object*, float);
};

void bhkCharacterController_SetSize(Object* apThis, float afArg1)
{
	apThis->p268->V1(apThis, afArg1);
}
}   // namespace ns_bhkCharacterController_SetSize
