// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <DirectXMath.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <string.h>
#include <type_traits>
#include <emmintrin.h>
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "shared/ArrayCount.h"
#include "shared/DatabaseHandles.h"
#include "shared/HashSlot.h"
#include "shared/InitObject.h"
#include "shared/LookupKey.h"
#include "shared/ScatterTable.h"
#include "shared/Vector3.h"
#include "shared/hkObj.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/ScrapHeap.h"
#include "types/bhkPhysicsSystem.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hkGeometry.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/hkRefCountedProperties.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "types/hknpWorld.h"
#include "layout/NiAVObject.h"
#include "layout/NiPointer_NiCollisionObject.h"
#include "MemoryManager.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x141d8bbc0  Havok/common/base/config/hkProductFeatures.cxx:50
namespace ns_hkProductFeatures_initialize {
// Does nothing (an empty override or callback).
void hkProductFeatures_initialize()
{
}
}   // namespace ns_hkProductFeatures_initialize

// @f4 0x141d8c200  bshavok/bhkUtilFunctions.cpp:314
namespace ns_bhkUtilFunctions_AddTagForMaterial {
class hknpBSMaterial : public hkReferencedObject {
public:
    int m_uiFilterInfo;
    int m_uiMaterialCRC;

    hknpBSMaterial() : m_uiFilterInfo(0), m_uiMaterialCRC(0) {}
};

struct hknpBSMaterialProperties {
    char pad[0x10];
    hkArray<hknpBSMaterial> m_materials;

    hkUint16 bhkUtilFunctions_AddTagForMaterial(int id);
};

hkUint16 hknpBSMaterialProperties::bhkUtilFunctions_AddTagForMaterial(int aeMat) {
    hkUint16 found = 0xffff;
    for (hkUint16 ui = 0; found == 0xffff && ui < m_materials.getSize(); ++ui) {
        if (aeMat == m_materials[ui].m_uiMaterialCRC) {
            found = ui;
        }
    }
    if (found == 0xffff) {
        found = (hkUint16)m_materials.getSize();
        hknpBSMaterial& rnewMaterial = m_materials.expandOne();
        rnewMaterial.m_uiMaterialCRC = aeMat;
    }
    return found;
}
}   // namespace ns_bhkUtilFunctions_AddTagForMaterial

// @f4 0x141d8c310  bshavok/bhkUtilFunctions.cpp:272
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkUtilFunctions_GetMaterialForShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpShapeCollector;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject {
public:
    virtual hkUint32 getType() const;
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask();
    virtual void getShapeKeys();
    virtual void getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint64 m_pad28;
};

class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_childShape;
};

struct hknpTriangleVecBlock {
    hkVector4f v0, v1, v2, v3;
};

class hknpInplaceTriangleShape {
public:
    hknpInplaceTriangleShape(float convexRadius);

    hknpTriangleVecBlock m_blk0;
    hknpTriangleVecBlock m_blk1;
    hknpTriangleVecBlock m_blk2;
    hkVector4f m_v12, m_v13, m_v14;
};

struct hknpCollectorScratch256 {
    hknpTriangleVecBlock b0, b1, b2, b3;
};

class hknpShapeCollectorBase {
public:
    __forceinline hknpShapeCollectorBase(hknpInplaceTriangleShape* pBuf)
    {
        m_shapeKey = 0xffffffffu;
        m_numShapeTags = 0;
        m_shapeBuffer = pBuf;
        m_internalFlags = 0;
    }

    __forceinline void reset(const hkTransformf& transform, hkVector4fParameter scale, hkUint32 flags)
    {
        m_transform.setRotation(transform.getRotation());
        m_shape = 0;
        m_parentShape = 0;
        m_shapeKey = 0xffffffffu;
        m_numShapeTags = 0;
        m_internalFlags = 0;
        m_flags = flags;
        m_scale = scale;
        m_transform.setTranslation(transform.getTranslation());

        if (transform.getRotation().isApproximatelyEqualSimd(hkMatrix3f::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= 4;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= 1;
            }
        }
    }

    hkTransformf m_transform;                   // 0x000
    hkVector4f m_scale;                         // 0x040
    hkUint32 m_flags;                           // 0x050
    hkUint32 m_pad54;                           // 0x054
    const hknpShape* m_shape;                   // 0x058
    hkUint64 m_pad60;                           // 0x060
    hknpInplaceTriangleShape* m_shapeBuffer;    // 0x068
    const hknpShape* m_parentShape;             // 0x070
    hkUint32 m_shapeKey;                        // 0x078
    int m_numShapeTags;                         // 0x07c
    hknpCollectorScratch256 m_scratch080;       // 0x080..0x180
    hkUint32 m_internalFlags;                   // 0x180
    hkUint32 m_pad184;                          // 0x184
    hkUint64 m_pad188;                          // 0x188
    hkVector4f m_v190, m_v1a0, m_v1b0, m_v1c0, m_v1d0, m_v1e0, m_v1f0; // 0x190..0x200
    hknpCollectorScratch256 m_scratch200;       // 0x200..0x300
    hknpCollectorScratch256 m_scratch300;       // 0x300..0x400
    hkVector4f m_v400;                          // 0x400
    hkUint16 m_shapeTags[10];                   // 0x410..0x424
    hkUint32 m_pad424;                          // 0x424
    hkUint64 m_pad428;                          // 0x428
    hkVector4f m_v430, m_v440;                  // 0x430..0x450
    hknpCollectorScratch256 m_scratch450;       // 0x450..0x550
    hknpCollectorScratch256 m_scratch550;       // 0x550..0x650
    hknpCollectorScratch256 m_scratch650;       // 0x650..0x750
    hknpCollectorScratch256 m_scratch750;       // 0x750..0x850
    hknpCollectorScratch256 m_scratch850;       // 0x850..0x950
    hknpCollectorScratch256 m_scratch950;       // 0x950..0xa50
    hknpCollectorScratch256 m_scratcha50;       // 0xa50..0xb50
    hknpCollectorScratch256 m_scratchb50;       // 0xb50..0xc50
};

class hknpShapeCollector : public hknpShapeCollectorBase {
public:
    __forceinline hknpShapeCollector()
        : hknpShapeCollectorBase(&m_inplaceTriangleShape)
        , m_inplaceTriangleShape(0.01f)
    {
        reset(hkTransformf::getIdentity(), hkVector4f::getConstant<HK_QUADREAL_1>(), 8);
    }

    hknpInplaceTriangleShape m_inplaceTriangleShape; // 0xc50..0xd40
};

class hknpShapeTagCodec {
public:
    struct DecodeOutput {
        DecodeOutput()
            : m_materialId(0xffff)
            , m_collisionFilterInfo(0)
            , m_userData(0)
        {
        }

        hkUint16 m_materialId;
        hkUint32 m_collisionFilterInfo;
        hkUint64 m_userData;
    };

    virtual ~hknpShapeTagCodec();
    virtual void Slot01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(hkUint16 shapeTag, int type, const void* body, const hknpShape* rootShape,
                        const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* leafShape,
                        DecodeOutput* out) const;
};

extern hknpShapeTagCodec* BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec;

namespace bhkUtilFunctions {
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int aKey);
}

// src: PC_PDB_2019 0x141d8c310
unsigned int bhkUtilFunctions::GetMaterialForShape(const hknpShape* apShape, unsigned int aKey)
{
    unsigned int emat = 0;
    if (aKey == 0xffffffffu) {
        emat = static_cast<unsigned int>(apShape->m_userData);
    } else if (apShape->m_flags & ::hknpShape::IS_COMPOSITE_SHAPE) {
        hknpShapeCollector leafShapeCollector;
        for (int i = 0; i < 10; ++i)
            leafShapeCollector.m_shapeTags[i] = 0xffff;

        apShape->getLeafShapes(&aKey, 1, &leafShapeCollector);

        hknpShapeTagCodec::DecodeOutput decoded;
        BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec->decode(
            leafShapeCollector.m_shapeTags[0],
            0,
            0,
            apShape,
            leafShapeCollector.m_parentShape,
            aKey,
            leafShapeCollector.m_shape,
            &decoded);

        if (decoded.m_userData == 0 && leafShapeCollector.m_shape && leafShapeCollector.m_shape->getType() == 11) {
            const hknpShape* pchildShape = static_cast<const hknpDecoratorShape*>(leafShapeCollector.m_shape)->m_childShape;
            if (pchildShape)
                decoded.m_userData = pchildShape->m_userData;
        }

        emat = static_cast<unsigned int>(decoded.m_userData);
        if (!emat)
            emat = static_cast<unsigned int>(apShape->m_userData);
    }

    return emat;
}
}   // namespace ns_bhkUtilFunctions_GetMaterialForShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d8c540  bshavok/bhkUtilFunctions.cpp:334
namespace ns_bhkUtilFunctions_SyncInstanceTo3d {
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;

class hknpBSWorld;
struct bhkWorld
{
    char pad00[0x60];
    hknpBSWorld* spWorldNP;               // 0x60
};

void hknpBSWorld_markForWrite(void* target);
void hknpBSWorld_unmarkForWrite(void* target);
void hknpBSWorld_unmarkForRead(void* target);

struct NiAVObject
{
    void BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36(bhkWorld** item);
    void bhkUtilFunctions_SyncInstanceTo3d(bhkWorld* item);
};

void NiAVObject::bhkUtilFunctions_SyncInstanceTo3d(bhkWorld* item)
{
    int mode = 1;
    void* target;
    if (!bhkAutoWorldMark_UseEmptyMarks)
    {
        if (item)
        {
            target = item->spWorldNP;
            if (target)
                hknpBSWorld_markForWrite(target);
        }
        else
            target = 0;
    }
    else
    {
        mode = 2;
        target = 0;
    }
    bhkWorld* arg = item;
    BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36(&arg);
    if (target)
    {
        if (mode == 0)
            hknpBSWorld_unmarkForRead(target);
        else
            hknpBSWorld_unmarkForWrite(target);
    }
}
}   // namespace ns_bhkUtilFunctions_SyncInstanceTo3d

// @f4 0x141d8c5f0  bshavok/bhkUtilFunctions.cpp:357
bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_hknpBSWorld(void* map, const uint32_t* key);

// Looks the key up with bhkNPCollisionObject_Getbhk_hknpBSWorld and returns the found entry's value (+0x10), or null.
void* bhkUtilFunctions_GetAVObjectFromBodyID(void* arWorld, uint32_t aBodyId)
{
    bhkNPCollisionObject* pcol = bhkNPCollisionObject_Getbhk_hknpBSWorld(arWorld, &aBodyId);
    if (pcol) {
        return pcol->m_pkSceneObject;
    }
    return 0;
}

// @f4 0x141d8c7a0  bshavok/bhkUtilFunctions.cpp:1614
void TGenerateCombinedShape_hkLocalArray_hknpBodyCinfo();

void bhkUtilFunctions_GenerateCombinedShape_hkLocalArray(void)
{
    TGenerateCombinedShape_hkLocalArray_hknpBodyCinfo();
    return;
}

// @f4 0x141d8c7b0  bshavok/bhkUtilFunctions.cpp:1623
void TGenerateCombinedShape();

void bhkUtilFunctions_GenerateCombinedShape_BSTObjectArena(void)
{
    TGenerateCombinedShape();
    return;
}

// @f4 0x141d8ce00  bshavok/bhkUtilFunctions.cpp:724
namespace ns_bhkUtilFunctions_CalculateTotalCenterOfMass {
class NiAVObject;
struct Arguments {
    uint32_t* afMass;
    __m128* arCenter;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6(void* object, Arguments* arguments);

// Clears the count and the sum, then lets BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6 accumulate into them through a local argument record.
void bhkUtilFunctions_CalculateTotalCenterOfMass(NiAVObject* apObject, __m128* arCenter, uint32_t* afMass)
{
    *afMass = 0;
    Arguments arguments;
    arguments.arCenter = arCenter;
    arguments.afMass = afMass;
    *arCenter = _mm_setzero_ps();
    BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6(apObject, &arguments);
}
}   // namespace ns_bhkUtilFunctions_CalculateTotalCenterOfMass

// @f4 0x141d8ce30  bshavok/bhkUtilFunctions.cpp:364
namespace ns_bhkUtilFunctions_GatherBodies {
class NiAVObject;
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe(void* owner, void* value);

void bhkUtilFunctions_GatherBodies(NiAVObject* apObject, void* arBodyA)
{
    void* saved = arBodyA;
    BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe(apObject, &saved);
}
}   // namespace ns_bhkUtilFunctions_GatherBodies

// @f4 0x141d8ce50  bshavok/bhkUtilFunctions.cpp:375
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(void* owner, void* value);

void bhkUtilFunctions_GatherNPCollisionObjects(void* apObject, void* arColObjA)
{
    void* saved = arColObjA;
    BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(apObject, &saved);
}

// @f4 0x141d8ce70  bshavok/bhkUtilFunctions.cpp:385
namespace ns_bhkUtilFunctions_FindFirstCollisionObject {
class NiAVObject;
// The callee writes the result through the back-pointer slot.
void BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(void* context, void** slot);

void* bhkUtilFunctions_FindFirstCollisionObject(NiAVObject* apObject) {
    void* pfirstColObj = 0;
    void* back = &pfirstColObj;
    BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(apObject, &back);
    return pfirstColObj;
}
}   // namespace ns_bhkUtilFunctions_FindFirstCollisionObject

// @f4 0x141d8ceb0  bshavok/bhkUtilFunctions.cpp:616
namespace ns_bhkUtilFunctions_AddVelocity_hkVector4f {
struct ActionContext;

struct ActionParams {
    uint64_t aVelocity;
    bool* abReset;
};

extern void BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(ActionContext* context, const ActionParams& params);

// bhkUtilFunctions_AddVelocity_hkVector4f: 39 bytes.
// src: staging blob f4blk; no named symbol recovered, so bhkUtilFunctions_AddVelocity_hkVector4f.
void bhkUtilFunctions_AddVelocity_hkVector4f(ActionContext* apObject, uint64_t aVelocity, bool abReset)
{
    ActionParams params;
    params.aVelocity = aVelocity;
    params.abReset = &abReset;
    BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(apObject, params);
}
}   // namespace ns_bhkUtilFunctions_AddVelocity_hkVector4f

// @f4 0x141d8cee0  bshavok/bhkUtilFunctions.cpp:606
namespace ns_bhkUtilFunctions_AddVelocity_NiPoint3 {
extern float fBS2HkScaleSC_bhkUtilFunctions;

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(void* object, void** results);

void bhkUtilFunctions_AddVelocity_NiPoint3(NiAVObject* apObject, Vector3* aVelocity, bool abReset)
{
    float scale = fBS2HkScaleSC_bhkUtilFunctions;
    Vector4 vec;
    void* results[2];
    results[0] = &vec;
    uint8_t flagValue = abReset;
    vec.x = scale * aVelocity->x;
    vec.y = scale * aVelocity->y;
    vec.z = scale * aVelocity->z;
    vec.w = 0.0f;
    results[1] = &flagValue;
    BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(apObject, results);
}
}   // namespace ns_bhkUtilFunctions_AddVelocity_NiPoint3

// @f4 0x141d8cf50  bshavok/bhkUtilFunctions.cpp:648
namespace ns_bhkUtilFunctions_AddAngularVelocity_hkVector4f {
class NiAVObject;
struct Arguments {
    void* aVelocity;
    bool* abReset;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(void* object, Arguments* arguments);

// Packs the value and the address of the flag into a local record for BSVisit_TraverseScenegraphNPCollision_lambda_e0993463.
void bhkUtilFunctions_AddAngularVelocity_hkVector4f(NiAVObject* apObject, void* aVelocity, bool abReset)
{
    Arguments arguments;
    arguments.aVelocity = aVelocity;
    arguments.abReset = &abReset;
    BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(apObject, &arguments);
}
}   // namespace ns_bhkUtilFunctions_AddAngularVelocity_hkVector4f

// @f4 0x141d8cf80  bshavok/bhkUtilFunctions.cpp:638
namespace ns_bhkUtilFunctions_AddAngularVelocity_NiPoint3 {
extern float fBS2HkScaleSC_bhkUtilFunctions;

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(void* object, void** results);

void bhkUtilFunctions_AddAngularVelocity_NiPoint3(NiAVObject* apObject, Vector3* aVelocity, bool abReset)
{
    float scale = fBS2HkScaleSC_bhkUtilFunctions;
    Vector4 vec;
    void* results[2];
    results[0] = &vec;
    uint8_t flagValue = abReset;
    vec.x = scale * aVelocity->x;
    vec.y = scale * aVelocity->y;
    vec.z = scale * aVelocity->z;
    vec.w = 0.0f;
    results[1] = &flagValue;
    BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(apObject, results);
}
}   // namespace ns_bhkUtilFunctions_AddAngularVelocity_NiPoint3

// @f4 0x141d8cff0  bshavok/bhkUtilFunctions.cpp:669
void BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20(void* apThis, bool** appResult);

bool bhkUtilFunctions_CheckForDynamicBody(void* apObject)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20(apObject, &pResult);
	return bResult;
}

// @f4 0x141d8d020  bshavok/bhkUtilFunctions.cpp:715
namespace ns_bhkUtilFunctions_RemoveHavokFromSceneGraph {
class NiAVObject;
// bhkUtilFunctions_RemoveHavokFromSceneGraph: starts a recursive walk of a scene object's tree (BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30) with a fresh visitor, and returns
// the walk's answer. The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30(void* object, const WalkVisitor& visitor);   // the recursive walk

int bhkUtilFunctions_RemoveHavokFromSceneGraph(NiAVObject* apObject)
{
    return BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30(apObject, WalkVisitor());
}
}   // namespace ns_bhkUtilFunctions_RemoveHavokFromSceneGraph

// @f4 0x141d8d040  bshavok/bhkUtilFunctions.cpp:687
namespace ns_bhkUtilFunctions_FindRootCollisionObject {
// Walks up from the node through its parents (+0x28) until it reaches `stop`; returns the last node on the way that
// has a body (+0x100), or `stop` when none has one.
char* bhkUtilFunctions_FindRootCollisionObject(layout::NiAVObject* apPickObj, char* apRefRoot)
{
    char* pret = apRefRoot;
    if (apPickObj && apRefRoot) {
        do {
            if (apPickObj->m_spCollisionObject.m_pObject) {
                pret = reinterpret_cast<char*>(apPickObj);
            }
            if (reinterpret_cast<char*>(apPickObj) == apRefRoot) {
                break;
            }
            apPickObj = reinterpret_cast<layout::NiAVObject*>(apPickObj->m_pkParent);
        } while (apPickObj);
    }
    return pret;
}
}   // namespace ns_bhkUtilFunctions_FindRootCollisionObject

// @f4 0x141d8d080  bshavok/bhkUtilFunctions.cpp:563
namespace ns_bhkUtilFunctions_MoveCollisionToNewObject {
struct NiAVObject;
struct NiNode;

struct NiCollisionObject
{
    virtual void LocalUnk00();
    virtual void DeleteThis();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual void unk20();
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
    virtual NiCollisionObject* IsbhkNPCollisionObject();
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
    virtual void LocalUnk130();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(NiAVObject* other);

    long m_uiRefCount;
    NiAVObject* m_pkSceneObject;
};

struct NiAVObject
{
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual NiNode* IsNode();

    void* unk08;
    void* m_kName;
    uint8_t unk18[0xe8];
    NiCollisionObject* m_spCollisionObject;
};

struct NiNode
{
    uint8_t unk00[0x128];
    NiAVObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

void bhkUtilFunctions_MoveCollisionToNewObject(NiAVObject* from, NiAVObject* apTo)
{
    if (!from)
        return;
    if (!apTo)
        return;

    NiCollisionObject* saved = from->m_spCollisionObject;
    if (saved)
        _InterlockedIncrement(&saved->m_uiRefCount);

    NiCollisionObject* previous = from->m_spCollisionObject;
    if (previous)
    {
        from->m_spCollisionObject = 0;
        long count0 = _InterlockedDecrement(&previous->m_uiRefCount);
        if (count0 == 0)
            previous->DeleteThis();
    }

    NiCollisionObject* current = from->m_spCollisionObject;
    if (current && current->m_pkSceneObject != from)
        current->SetSceneGraphObject(from);

    NiCollisionObject* previousTo = apTo->m_spCollisionObject;
    if (previousTo)
    {
        apTo->m_spCollisionObject = 0;
        if (_InterlockedDecrement(&previousTo->m_uiRefCount) == 0)
            previousTo->DeleteThis();
    }

    NiCollisionObject* currentTo = apTo->m_spCollisionObject;
    if (currentTo && currentTo->m_pkSceneObject != apTo)
        currentTo->SetSceneGraphObject(apTo);

    if (saved && from->m_kName == apTo->m_kName)
    {
        NiCollisionObject* linked = saved->IsbhkNPCollisionObject();
        if (linked)
            linked->SetSceneGraphObject(apTo);
    }

    NiNode* pfromNode = from->IsNode();
    NiNode* ptoNode = apTo->IsNode();

    if (pfromNode && ptoNode)
    {
        for (uint32_t n = 0; pfromNode->m_kChildren_m_usSize > n; ++n)
        {
            NiAVObject* pfromChild = pfromNode->m_kChildren_m_usSize <= n ? 0 : pfromNode->m_kChildren_m_pBase[n];
            NiAVObject* ptoChild = ptoNode->m_kChildren_m_usSize <= n ? 0 : ptoNode->m_kChildren_m_pBase[n];
            if (pfromChild && ptoChild)
                bhkUtilFunctions_MoveCollisionToNewObject(pfromChild, ptoChild);
        }
    }

    if (saved && _InterlockedDecrement(&saved->m_uiRefCount) == 0)
        saved->DeleteThis();
}
}   // namespace ns_bhkUtilFunctions_MoveCollisionToNewObject

// @f4 0x141d8d220  bshavok/bhkUtilFunctions.cpp:757
#pragma push_macro("g_vectorfConstants")
namespace ns_bhkUtilFunctions_IsRaycastResultBackfaceHit {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

class hknpShape;
class hknpCompositeShape;
class hknpWorld;
struct hknpShapeCollector;
class hknpTriangleShape;
class hknpBody;
class hknpShapeSignals;
class hknpShapeKeyMask;
template <class T> struct hkBlockStream;

// src: Havok 2014.1.0 SDK, hkRelArray.h
template <typename T>
class hkRelArray
{
public:
    __forceinline hkRelArray() {}
    __forceinline hkRelArray(unsigned short size, const void* ptr) : m_size(size)
    {
        m_offset = static_cast<unsigned short>(ptr - this);
    }
    __forceinline void set(unsigned short size, const void* ptr)
    {
        m_size = size;
        m_offset = static_cast<unsigned short>(ptr - this);
    }
    __forceinline T& operator[](int index) const
    {
        const T* ptr = (reinterpret_cast<const char*>(this) + m_offset);
        return const_cast<T&>(ptr[index]);
    }
    __forceinline T& operator[](int index)
    {
        T* ptr = (reinterpret_cast<char*>(this) + m_offset);
        return ptr[index];
    }
    __forceinline unsigned short getSize() const { return m_size; }
    __forceinline unsigned short getOffset() const { return m_offset; }
    __forceinline const T* begin() const
    {
        return (reinterpret_cast<const char*>(this) + m_offset);
    }
    __forceinline T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }
    __forceinline void _setSize(int size) { m_size = static_cast<unsigned short>(size); }
    __forceinline void _setOffset(int offset) { m_offset = static_cast<unsigned short>(offset); }

protected:
    unsigned short m_size;
    unsigned short m_offset;
};



// src: PDB 1.10.155 (struct, the discriminant, the base)
struct hknpMaterialIdBaseDiscriminant {};
struct hknpMaterialId : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class, the lock calls, the size, 0x38)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    void setEnabled(bool enabled);
    static unsigned int getThreadId();

    // src: PDB 1.10.155 (the scoped accessor and its reference member; access 0 is the read access)
    template <int ACCESS>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

    unsigned char unknown000[0x38];
};

// src: PDB 1.10.155 (class template, the members at their offsets, the size, 0x108)
template <class T, int N>
class hkFixedInplaceArray
{
public:
    __forceinline void clear() { m_size = 0; }
    void setSize(int size) { m_size = size; }
    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }
    const T& operator[](int index) const { return m_data[index]; }
    T* begin() { return m_data; }
    const T* begin() const { return m_data; }

    T m_data[N];
    int m_size;
};

// src: PDB 1.10.155 (enum hknpCollisionQueryType::Enum, struct)
struct hknpCollisionQueryType
{
    enum Enum
    {
    };
};

// src: PDB 1.10.155 (struct, the nested BodyInfo, the members at their offsets, the size, 0x60)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

// src: PDB 1.10.155 (struct, the base, the size, 0x60)
struct hknpShapeCastQueryResult : hknpCollisionResult
{
    __forceinline hknpBodyId getHitBodyId() const { return m_hitBodyInfo.m_bodyId; }
    __forceinline unsigned int getHitShapeKey() const { return m_hitBodyInfo.m_shapeKey.val(); }
    __forceinline const hkVector4f& getHitShapeContactNormal() const { return m_normal; }
};

// src: PDB 1.10.155 (struct, the base, the size, 0x60)
struct hknpRayCastQueryResult : hknpCollisionResult
{
    hknpBodyId getBodyId() const { return m_hitBodyInfo.m_bodyId; }
    unsigned int getShapeKey() const { return m_hitBodyInfo.m_shapeKey.val(); }
    const hkVector4f& getSurfaceNormal() const { return m_normal; }
    const hkVector4f& getPosition() const { return m_position; }
};

// src: PDB 1.10.155 (class, the base, the members used at their offsets, the size, 0x90)
class hknpBody
{
public:
    hkTransformf m_transform;
    unsigned char unknown040[0x8];
    const hknpShape* m_shape;
    unsigned char unknown050[0x40];
};

// src: PDB 1.10.155 (class, the members used at their offsets, the size, 0xc8)
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    unsigned char unknown020[0xc8 - 0x20];

    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[(int)id.valueUnchecked()]; }
};

// src: PDB 1.10.155 (enum hknpShape::FlagsEnum, struct hknpShapeType, class, the base, virtual slots 0 to 21, the members at their offsets, the size, 0x30)
struct hknpShapeType
{
    enum Enum
    {
    };
};
struct hkcdGsk
{
    struct Cache;
};
template <class T>
struct hkBlockStream
{
    struct Writer;
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1,
        IS_CONVEX_POLYTOPE_SHAPE = 2,
        IS_COMPOSITE_SHAPE = 4,
        IS_HEIGHT_FIELD_SHAPE = 8,
        USE_SINGLE_POINT_MANIFOLD = 0x10,
        IS_INTERIOR_TRIANGLE = 0x20,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
        USE_SMALL_FACE_INDICES = 0x100,
        NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
        SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
        IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
        IS_QUAD_SHAPE = 0x1000
    };
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int maxNumberOfVertices) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* vertexIds, int numVertices, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceIndex, hkVector4f& faceNormal, int& numFaceVertices) const;
    virtual int getFaceVertices(int faceIndex, hkVector4f& planeEquation, hkcdVertex* vertices) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& translation, const hkcdGsk::Cache* cache, bool onlyThisFace, unsigned int faceIndex, hkVector4f& planeEquation, int& numFaceVertices) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& cdBody, float signedDistanceTolerance, int maxContacts, hkBlockStream<SdfContactPoint>::Writer& writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int* shapeKeys, int maxNumShapeKeys, unsigned int shapeKeyFilter, const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const unsigned int* shapeKeys, int numShapeKeys, hknpShapeCollector* collector) const;

    __forceinline const hknpCompositeShape* asCompositeShape() const { return (m_flags.get() & IS_COMPOSITE_SHAPE) != 0 ? reinterpret_cast<const hknpCompositeShape*>(this) : 0; }

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    class hkRefCountedProperties* m_properties;
    unsigned char unknown028[0x8];
};

// src: PDB 1.10.155 (class, the base, the size, 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    unsigned char unknown030[0x30];
};

// src: PDB 1.10.155 (class, the base, the member at its offset, the size, 0x40)
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[0xc];
};

// src: PDB 1.10.155 (class, the base, the nested Face, the members at their offsets, the size, 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        unsigned short m_firstIndex;
        unsigned char m_numIndices;
        unsigned char m_minHalfAngle;
    };

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};

// src: PDB 1.10.155 (class, the base, _setVertices with its parameters a, b, c and d, the size, 0x50)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        hkVector4f* verts = m_vertices.begin();
        hkVector4f* planes = m_planes.begin();
        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        hkVector4f plane;
        plane.setXYZ_W(normal, -a.dot<3>(normal));
        plane.mul(normal.lengthInverse<3>());
        verts[0] = a;
        verts[1] = b;
        verts[2] = c;
        verts[3] = d;
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(3);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }
};

// src: PDB 1.10.155 (class, the radius constructor, the size, 0xf0)
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius);

    unsigned char m_buffer[240];
};

// src: PDB 1.10.155 (struct, the members, reset)
struct hknpShapeKeyPath
{
    __forceinline void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (struct, the tag path entry)
struct hknpShapeTagPathEntry
{
    unsigned short m_shapeTag;
    unsigned char unknown002[0x6];
    const hknpShape* m_parentShape;
    unsigned int m_shapeKey;
    unsigned int unknown014[0x1];
    const hknpShape* m_shape;
};

// src: PDB 1.10.155 (enum hknpShapeCollector::Flags, struct, the constructor, reset and prepareShape with their parameters, the members at their offsets, the size, 0xc50)
struct hknpShapeCollector
{
    enum Flags
    {
        TRANSFORM_IS_IDENTITY = 1,
        TRANSFORM_MODIFIED = 2,
        ROTATION_IS_IDENTITY = 4,
        COLLECTOR_HAS_BEEN_RESET = 8,
        COLLECTOR_STORES_TRIANGLES = 0x10
    };

    hknpShapeCollector(hknpTriangleShape* triangleShapePrototype) : m_triangleShapePrototype(triangleShapePrototype)
    {
        m_parentShapeKeyPath.reset();
        m_shapeTagPath.clear();
    }

    __forceinline void reset(const hkTransformf& transform, int numTriangles)
    {
        m_transformOut = transform;
        m_scaleOut.setConstant<HK_QUADREAL_1>();
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_shapeTagPath.clear();
        m_flags = COLLECTOR_HAS_BEEN_RESET;
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        {
            m_flags |= ROTATION_IS_IDENTITY;
            hkVector4f translation;
            translation.setSub(transform.getTranslation(), hkVector4f::getZero());
            translation.setAbs(translation);
            if (translation.lessEqual(hkVector4f::getConstant<HK_QUADREAL_EPS>()).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
                m_flags |= TRANSFORM_IS_IDENTITY;
        }
        for (int i = 0; i < numTriangles; ++i)
            m_shapeTags[i] = 0xffff;
    }

    __forceinline void prepareShape(int index)
    {
        if ((m_flags & COLLECTOR_STORES_TRIANGLES) != 0)
        {
            const unsigned short triangleFlags = m_trianglesFlags[index];
            hknpTriangleShape* triangleShape = m_triangleShapePrototype;
            triangleShape->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1], m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangleShape->m_flags = triangleFlags;
            triangleShape->m_convexRadius = m_convexRadius;
            triangleShape->m_userData = m_parentShape->m_userData;
            if ((triangleFlags & hknpShape::IS_QUAD_SHAPE) == 0)
            {
                hkcdVertex* vertices = triangleShape->m_vertices.begin();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangleShape;
            m_shapeTagOut = m_shapeTags[index];
        }
        else
        {
            m_shapeTagOut = m_shapeTags[0];
        }
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    unsigned short unknown062[0x3];
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    unsigned char unknown43c[0x4];
    unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
    unsigned char unknownc44[0xc];
};

// src: PDB 1.10.155 (struct, the base, the default constructor, the member at its offset, the size, 0xd40)
struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector
{
    hknpShapeCollectorWithInplaceTriangle() : hknpShapeCollector(reinterpret_cast<hknpTriangleShape*>(&m_inplaceTriangleShape)), m_inplaceTriangleShape(0.01f) {}

    hknpInplaceTriangleShape m_inplaceTriangleShape;
};

// src: PDB 1.10.155 (class, the base, the members used at their offsets, getBodyUnchecked with its parameter, the size, 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
    hknpBodyManager m_bodyManager;
    unsigned char unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    unsigned char unknown6c8[0x8];

    __forceinline const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_bodyManager.getBody(bodyId);
    }
};

// src: PDB 1.10.155 (class, the base, the member at its offset, the size, 0x730)
class hknpBSWorld : public hknpWorld
{
public:
    unsigned char unknown6d0[0x730 - 0x6d0];
};

// src: PDB 1.10.155 (class, the static GetDotProductAgainstShape with its parameters)
class hknpBackfaceCollisionModifier
{
public:
    static hkSimdFloat32 GetDotProductAgainstShape(const hknpTriangleShape& shape, const hkRotationf& rotation, const hkVector4f& normal);
};

// src: PDB 1.10.155 (class, the base, the member at its offset, the size, 0x180, AccessNPWorld)
class bhkWorld
{
public:
    unsigned char unknown000[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
    unsigned char unknown068[0x180 - 0x68];

    hknpBSWorld* AccessNPWorld() const;
};

// src: PC_PDB_2019 0x141d8d220 (function name and the locals)
namespace bhkUtilFunctions
{
bool IsRaycastResultBackfaceHit(const hknpRayCastQueryResult& arResult, const bhkWorld& arWorld)
{
    const hknpBody& body = arWorld.spWorldNP->getBodyUnchecked(arResult.getBodyId()); // the hit body, read again for its transform after the leaf-shape call
    const hknpCompositeShape* compositeShape = body.m_shape->asCompositeShape(); // the hit body's composite shape, read again as the leaf-shape receiver
    bool isInsideHit = ((arResult.m_hitResult.val() >> 2) & 1) != 0;
    bool bbackface = false; // the accumulator returned together with the inside-hit flag
    if (!isInsideHit && compositeShape && arResult.getShapeKey() != 0xffffffff)
    {
        hknpShapeCollectorWithInplaceTriangle leafShapeCollector;
        leafShapeCollector.reset(hkTransformf::getIdentity(), 10);

        unsigned int key = arResult.getShapeKey();
        compositeShape->getLeafShapes(&key, 1, &leafShapeCollector);

        if ((leafShapeCollector.m_flags & hknpShapeCollector::COLLECTOR_STORES_TRIANGLES) != 0)
        {
            if (!leafShapeCollector.m_shapeOut)
                leafShapeCollector.prepareShape(0);

            hkSimdFloat32 fdot = hknpBackfaceCollisionModifier::GetDotProductAgainstShape(
                *static_cast<const hknpTriangleShape*>(leafShapeCollector.m_shapeOut), body.m_transform.getRotation(), arResult.getSurfaceNormal());
            bbackface = (fdot < hkSimdFloat32(0.0f));
        }
    }
    return bbackface || isInsideHit;
}
}
}   // namespace ns_bhkUtilFunctions_IsRaycastResultBackfaceHit
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d8d5e0  bshavok/bhkUtilFunctions.cpp:787
#pragma push_macro("g_vectorfConstants")
namespace ns_bhkUtilFunctions_IsShapecastResultBackfaceHit {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpShapeCollector;
struct hknpShapeKeyIteratorState;

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() {
        m_key = 0xffffffff;
        m_size = 0;
    }
    hknpShapeKey m_key;
    int m_size;
};

template <class T> class hkRelArray {
public:
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask();
    virtual int getNextShapeKeys(hknpShapeKey *keysOut, int maxKeys, hknpShapeKey previousKey,
                                 hknpShapeKeyIteratorState *state) const;
    virtual int getLeafShapes(const hknpShapeKey *keys, int numKeys,
                              hknpShapeCollector *collector) const;

    enum Flags { IS_COMPOSITE = 4 };
    hkFlags<Flags, hkUint16> m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;

    hkUlong getUserData() const { return m_userData; }
};

class hknpTriangleShape : public hknpShape {
public:
    hkVector4f *getVertices() { return m_vertices.begin(); }
    hkVector4f *getPlanes() { return m_planes.begin(); }

    __forceinline static void buildPlane(hkVector4f &plane, const hkVector4f &a,
                                         const hkVector4f &b, const hkVector4f &c) {
        hkVector4f normal;
        hkVector4Util::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        plane.setXYZ_W(normal, -a.dot<3>(normal));
        plane.mul(invLength);
    }

    __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                    const hkVector4f &d) {
        hkVector4f *vertices = getVertices();
        hkVector4f *planes = getPlanes();
        hkVector4f plane;
        buildPlane(plane, a, b, c);
        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = d;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(3);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    char m_convexData[8];
    hkRelArray<hkVector4f> m_vertices;
    char m_polytopeData[0xc];
    hkRelArray<hkVector4f> m_planes;
};

class hknpInplaceTriangleShape {
public:
    hknpInplaceTriangleShape(hkReal radius);
    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeCollector {
    enum Flags { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    hknpShapeCollector(hknpTriangleShape *prototype)
        : m_triangleShapePrototype(prototype), m_shapeTagPath_m_size(0) {}

    __forceinline void reset(const hkTransformf &transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_shapeTagPath_m_size = 0;
        m_flags.setAll(SCALE_IDENTITY);
        if (transform.getRotation().isApproximatelyEqualSimd(
                hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags.orWith(ROTATION_IDENTITY);
            if (transform.getTranslation().allEqual<3>(
                    hkVector4f::getConstant<HK_QUADREAL_0>(),
                    hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags.orWith(IS_IDENTITY);
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags.anyIsSet(TRIANGLES)) {
            hknpTriangleShape *triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1],
                                   m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags.setAll(triangleFlags);
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->getUserData();
            if (!(triangleFlags & 0x1000)) {
                hkVector4f *vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
        }
        m_shapeTagOut = m_shapeTags[index];
    }

    bool hasShape() const { return m_shapeOut != 0; }

    __forceinline const hknpShape *getShape(int index) {
        if (!hasShape()) {
            prepareShape(index);
        }
        return m_shapeOut;
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkFlags<Flags, hkUint32> m_flags;
    const hknpShape *m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_shapeTagPath_m_size;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
    __declspec(align(16)) hkUint8 m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape *>(&m_inplaceTriangleShape)),
          m_inplaceTriangleShape(0.01f) {}
    hknpInplaceTriangleShape m_inplaceTriangleShape;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    char boundsAndMotion[0x90 - 0x50];
};
struct hknpBodyManager {
    char bodyPoolState[0x10];
    hkArray<hknpBody> m_bodies;
};
class hknpWorld : public hkReferencedObject {
public:
    hknpBodyManager m_bodyManager;
    char simulationState[0x690 - sizeof(hkReferencedObject) - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadAccess {
        hknpThreadSafetyCheck &check;
        __forceinline ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
        __forceinline ~ReadAccess() { check.releaseReadAccess(); }
    };
    __forceinline const hknpBody &getBody(hknpBodyId aBodyId) const {
        ReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[int(aBodyId.value())];
    }
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
public:
    char worldState[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
    hknpWorld *GetWorldNP() const { return spWorldNP.val(); }
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkPadSpu<hknpShapeKey> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };

    hkVector4f m_position, m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo, m_hitBodyInfo;
    int m_queryType;
    const hkVector4f &getNormal() const { return m_normal; }
};

struct hknpShapeCastQueryResult : hknpCollisionResult {};

class hknpBackfaceCollisionModifier {
public:
    static hkSimdFloat32 GetDotProductAgainstShape(const hknpTriangleShape &arTri,
                                                   const hkRotationf &arTriRot,
                                                   const hkVector4f &arContactNormWS);
};

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8d5e0
bool IsShapecastResultBackfaceHit(const hknpShapeCastQueryResult &arResult,
                                  const bhkWorld &arWorld) {
    const hknpBody &body = arWorld.GetWorldNP()->getBody(arResult.m_hitBodyInfo.m_bodyId);
    const hknpShape *shape = body.m_shape;
    bool bbackface;
    if (shape->m_flags.anyIsSet(hknpShape::IS_COMPOSITE) &&
        arResult.m_hitBodyInfo.m_shapeKey.val() != 0xffffffff) {

        hknpShapeCollectorWithInplaceTriangle leafShapeCollector;
        leafShapeCollector.reset(hkTransformf::getIdentity(), 10);
        hknpShapeKey key = arResult.m_hitBodyInfo.m_shapeKey.val();
        shape->getLeafShapes(&key, 1, &leafShapeCollector);
        if (leafShapeCollector.m_flags.anyIsSet(hknpShapeCollector::TRIANGLES)) {

            const hknpTriangleShape *triangle =
                static_cast<const hknpTriangleShape *>(leafShapeCollector.getShape(0));
            hkSimdFloat32 fdot = hknpBackfaceCollisionModifier::GetDotProductAgainstShape(
                *triangle, body.m_transform.getRotation(), arResult.getNormal());
            bbackface = fdot.isLessZero() != 0;
        } else {
            bbackface = false;
        }
    } else {
        bbackface = false;
    }
    return bbackface;
}
} // namespace bhkUtilFunctions
}   // namespace ns_bhkUtilFunctions_IsShapecastResultBackfaceHit
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d8da30  bshavok/bhkUtilFunctions.cpp:130
void BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a(void* object, const uint32_t* value);

// Hands a local copy of the 32-bit value, by address, to BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a.
void bhkUtilFunctions_SetLayer(void* apObject, uint32_t aeLayer)
{
    uint32_t copy = aeLayer;
    BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a(apObject, &copy);
}

// @f4 0x141d8da50  bshavok/bhkUtilFunctions.cpp:148
namespace ns_bhkUtilFunctions_SetLayerAndGroup {
class NiAVObject;
struct Pair
{
    uint32_t aeLayer;
    uint32_t aiGroup;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2(void* self, Pair* pair);

void bhkUtilFunctions_SetLayerAndGroup(NiAVObject* apObject, uint32_t aeLayer, uint32_t aiGroup)
{
    if (aeLayer || aiGroup)
    {
        Pair pair;
        pair.aeLayer = aeLayer;
        pair.aiGroup = aiGroup;
        BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2(apObject, &pair);
    }
}
}   // namespace ns_bhkUtilFunctions_SetLayerAndGroup

// @f4 0x141d8da80  bshavok/bhkUtilFunctions.cpp:173
namespace ns_bhkUtilFunctions_SetLayerAndSync {
class NiAVObject;
struct Pair {
    uint32_t aeLayer;
    bool abSync;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f(void* object, const Pair* pair);

// Hands the value and the flag, packed in a local pair, to BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f.
void bhkUtilFunctions_SetLayerAndSync(NiAVObject* apObject, uint32_t aeLayer, bool abSync)
{
    Pair pair;
    pair.aeLayer = aeLayer;
    pair.abSync = abSync;
    BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f(apObject, &pair);
}
}   // namespace ns_bhkUtilFunctions_SetLayerAndSync

// @f4 0x141d8dab0  bshavok/bhkUtilFunctions.cpp:1152
void BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor(void* object, const float* value);

// Hands a local copy of a positive value, by address, to BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor; ignores values that are not positive.
void bhkUtilFunctions_ScaleDynamicMass(void* apObject, float afScale)
{
    if (afScale > 0.0f) {
        float functor = afScale;
        BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor(apObject, &functor);
    }
}

// @f4 0x141d8dae0  bshavok/bhkUtilFunctions.cpp:431
namespace ns_bhkUtilFunctions_AttachBodies {
struct hknpThreadSafetyCheck {
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
};

struct Guard {
    explicit Guard(hknpThreadSafetyCheck* l) throw() : lock(l) { lock->hknpThreadSafetyCheck_acquireReadAccess(); }
    ~Guard() throw() { lock->hknpThreadSafetyCheck_releaseReadAccess(); }
    hknpThreadSafetyCheck* lock;
};

struct hknpBody {
    char pad00[0x40];
    uint32_t m_flags;             // 0x40
    char pad44[0x68 - 0x44];
    uint32_t m_motionId;             // 0x68
    char pad6c[0x90 - 0x6c];
};

struct hknpBodyId {
    int m_value;
};

struct hkLocalArray_hknpBodyId {
    void* m_data;
    uint32_t m_size;
};

struct hknpBSWorld {
    char pad00[0x20];
    hknpBody* m_bodyManager_m_bodies_m_data;   // 0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;        // 0x690

    void bhkUtilFunctions_AttachBodies(hknpBodyId index, hkLocalArray_hknpBodyId* items);
};

void hknpBSWorld_attachBodies(hknpBSWorld* w, int index, void* data, uint32_t size, int mode);
float bhkUtilFunctions_ComputeAttachedBodySystemMass(hknpBSWorld* w, int index);
void hknpWorld_rebuildMotionMassProperties(hknpBSWorld* w, uint32_t value, int arg);
void hknpBSWorld_setBodyMass(hknpBSWorld* w, int index, float v);

void hknpBSWorld::bhkUtilFunctions_AttachBodies(hknpBodyId aParentBodyId, hkLocalArray_hknpBodyId* arAttachBodiesA) {
    if (arAttachBodiesA->m_size == 0)
        return;
    hknpBSWorld_attachBodies(this, aParentBodyId.m_value, arAttachBodiesA->m_data, arAttachBodiesA->m_size, hknpWorld::KEEP_MASS_PROPERTIES);
    hknpBody* e;
    {
        Guard g(&m_threadSafetyCheck);
        e = &m_bodyManager_m_bodies_m_data[aParentBodyId.m_value];
    }
    if (e->m_flags & 5)
        return;
    float systemMassTotal = bhkUtilFunctions_ComputeAttachedBodySystemMass(this, aParentBodyId.m_value);
    hknpBody* e2;
    {
        Guard g(&m_threadSafetyCheck);
        e2 = &m_bodyManager_m_bodies_m_data[aParentBodyId.m_value];
    }
    hknpWorld_rebuildMotionMassProperties(this, e2->m_motionId, hknpWorld::REBUILD_NOW);
    hknpBSWorld_setBodyMass(this, aParentBodyId.m_value, systemMassTotal);
}
}   // namespace ns_bhkUtilFunctions_AttachBodies

// @f4 0x141d8dbc0  bshavok/bhkUtilFunctions.cpp:403
namespace ns_bhkUtilFunctions_ComputeAttachedBodySystemMass {

class hknpAutoReadAccess
{
public:
    explicit hknpAutoReadAccess(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
    ~hknpAutoReadAccess() { check->releaseReadAccess(); }
    hknpThreadSafetyCheck* check;
};

struct hknpBodyId
{
    int m_value;
};

class hknpBody
{
public:
    char pad00[0x64];
    hknpBodyId m_nextAttachedBodyId;    // 0x64
    int m_motionId;                     // 0x68
    char pad6c[0x90 - 0x6c];
};

class hknpMotion
{
public:
    char pad00[0x28];
    hknpBodyId m_firstAttachedBodyId;   // 0x28
    char pad2c[0x80 - 0x2c];
};

class hknpBSWorld
{
public:
    char pad00[0x20];
    hknpBody* m_bodies;                 // 0x20
    char pad28[0xe0 - 0x28];
    hknpMotion* m_motions;              // 0xe0
    char padE8[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690

    const hknpBody& getBody(const hknpBodyId& id) const
    {
        hknpAutoReadAccess access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_bodies[id.m_value];
    }
    const hknpBody& getBodyById(hknpBodyId id) const
    {
        hknpAutoReadAccess access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_bodies[id.m_value];
    }
    const hknpMotion& getMotion(int motionId) const
    {
        hknpAutoReadAccess access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        return m_motions[motionId];
    }
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* world, const hknpBodyId& bodyId);
    float GetMassFromSystemData() const;
};

namespace bhkUtilFunctions {

// src: PC_PDB_2019 0x141d8dbc0
float ComputeAttachedBodySystemMass(const hknpBSWorld& arPhysicsWorld, hknpBodyId aBodyId)
{
    float totalMass = 0.0f;
    const hknpBody* pBody = &arPhysicsWorld.getBody(aBodyId);
    const hknpMotion* pMotion = &arPhysicsWorld.getMotion(pBody->m_motionId);
    hknpBodyId firstBodyId = pMotion->m_firstAttachedBodyId;
    hknpBodyId attachedBodyId = firstBodyId;
    do
    {
        const bhkNPCollisionObject* pcolObj = bhkNPCollisionObject::Getbhk(&arPhysicsWorld, attachedBodyId);
        if (pcolObj)
            totalMass += pcolObj->GetMassFromSystemData();
        pBody = &arPhysicsWorld.getBodyById(attachedBodyId);
        attachedBodyId = pBody->m_nextAttachedBodyId;
    } while (attachedBodyId.m_value != firstBodyId.m_value);
    return totalMass;
}

}
}   // namespace ns_bhkUtilFunctions_ComputeAttachedBodySystemMass

// @f4 0x141d8e900  bshavok/bhkUtilFunctions.cpp:814
namespace ns_bhkUtilFunctions_MoveFirstCollisionObjectToRoot {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            const NiPoint4& source = other.m_pEntry[i];
            m_pEntry[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;
class NiAVObject;


template <class T> class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(T* const& pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void Virtual0A();
    virtual void Virtual0B();
    virtual void Virtual0C();
    virtual void Virtual0D();
    virtual void Virtual0E();
    virtual void Virtual0F();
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
    virtual void Virtual1A();
    virtual void Virtual1B();
    virtual void Virtual1C();
    virtual void Virtual1D();
    virtual void Virtual1E();
    virtual void Virtual1F();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
};

class NiCollisionObject : public NiObject {
public:
    NiAVObject* m_pkSceneObject;
    NiAVObject* GetSceneGraphObject() const { return m_pkSceneObject; }
    virtual void SetSceneGraphObject(NiAVObject* pkSceneObject);
};

class NiAVObject : public NiObject {
public:
    char pad18[0x30 - 0x18];
    NiTransform m_kLocal;
    char pad70[0x100 - 0x70];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    unsigned long long m_uFlags;
    void SetBit(bool bVal, unsigned long long uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    void SetCollisionObject(NiCollisionObject* pkCollisionObject);
};

class NiNode : public NiAVObject {
};

inline void NiAVObject::SetCollisionObject(NiCollisionObject* pkCollisionObject)
{
    m_spCollisionObject = pkCollisionObject;
    if (m_spCollisionObject && m_spCollisionObject->GetSceneGraphObject() != this)
        m_spCollisionObject->SetSceneGraphObject(this);
}

extern const NiPoint3 NiPoint3_ZERO;      // NiPoint3::ZERO
extern const NiMatrix3 NiMatrix3_IDENTITY;     // NiMatrix3::IDENTITY

struct FindFirstCollisionObject {
    NiCollisionObject** pfirstColObj;
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(NiAVObject*, FindFirstCollisionObject&);

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8e900
void MoveFirstCollisionObjectToRoot(NiAVObject& arRootObj, NiAVObject* apRootToProcessFrom)
{
    NiNode* apRootNode = arRootObj.IsNode();
    if (apRootNode) {
        if (!apRootToProcessFrom)
            apRootToProcessFrom = &arRootObj;
        NiCollisionObject* pCollisionObject = 0;
        FindFirstCollisionObject functor = { &pCollisionObject };
        BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(apRootToProcessFrom, functor);
        NiAVObject* pnodeWithCollision = pCollisionObject ? pCollisionObject->GetSceneGraphObject() : 0;
        if (pnodeWithCollision && pCollisionObject->GetSceneGraphObject() != apRootNode) {
            apRootNode->m_spCollisionObject = pCollisionObject;
            if (apRootNode->m_spCollisionObject && apRootNode->m_spCollisionObject->GetSceneGraphObject() != apRootNode)
                apRootNode->m_spCollisionObject->SetSceneGraphObject(apRootNode);
            pnodeWithCollision->SetCollisionObject(0);
            pnodeWithCollision->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
            pnodeWithCollision->m_kLocal.m_Translate = NiPoint3_ZERO;
            pnodeWithCollision->SetBit(true, 2);
            pnodeWithCollision->SetBit(true, 4);
            pnodeWithCollision->SetBit(false, 0x10);
        }
    }
}
}
}   // namespace ns_bhkUtilFunctions_MoveFirstCollisionObjectToRoot

// @f4 0x141d8f480  bshavok/bhkUtilFunctions.cpp:1078
namespace ns_bhkUtilFunctions_GetLeftUp {
class NiAVObject;
// An empty tag passed by value.
struct Tag {
};
void GetDirectionUp_lambda_bbfe5385(Tag tag, void* first, void* second);

void bhkUtilFunctions_GetLeftUp(NiAVObject* apRoot, void* apName)
{
    GetDirectionUp_lambda_bbfe5385(Tag(), apRoot, apName);
}
}   // namespace ns_bhkUtilFunctions_GetLeftUp

// @f4 0x141d8f4a0  bshavok/bhkUtilFunctions.cpp:1062
namespace ns_bhkUtilFunctions_GetFaceUp {
class NiAVObject;
// An empty tag passed by value.
struct Tag {
};
void GetDirectionUp_lambda_51162b4a(Tag tag, void* first, void* second);

void bhkUtilFunctions_GetFaceUp(NiAVObject* apRoot, void* apName)
{
    GetDirectionUp_lambda_51162b4a(Tag(), apRoot, apName);
}
}   // namespace ns_bhkUtilFunctions_GetFaceUp

// @f4 0x141d8f4c0  bshavok/bhkUtilFunctions.cpp:1087
namespace ns_bhkUtilFunctions_GetTriangleCountOfShape {
class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  hkRefCountedProperties* m_properties;
  virtual int getType() const;
  virtual void calcSize();
  virtual void calcAabb();
  virtual void getMutationSignals();
  virtual void getNumberOfSupportVertices();
  virtual void getSupportVertices();
  virtual void getSupportingVertex();
  virtual void convertVertexIdsToVertices();
  virtual unsigned getNumberOfFaces() const;
};
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];
  bool isEmpty() const { return m_padding[4] != 0; }
};
class hknpCompositeShape : public hknpShape {
public:
  __declspec(align(16)) char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpMeshShape : public hknpCompositeShape {
public:
  char padMesh[0x38];
  unsigned m_numTriangles;
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  hkArray<hknpShapeInstance> m_instances;

  struct Iterator {
    const hkArray<hknpShapeInstance> &m_freeListArray;
    int m_index;
    __forceinline Iterator(const hkArray<hknpShapeInstance> &shapes)
        : m_freeListArray(shapes), m_index(-1) {
      next();
    }
    __forceinline hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>
    id() const {
      return hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant>(
          m_index);
    }
    __forceinline const hknpShapeInstance &element() const {
      return m_freeListArray[id().value()];
    }
    __forceinline void next() {
      while (++m_index < m_freeListArray.getSize())
        if (!element().isEmpty())
          return;
      m_index = -1;
    }
    __forceinline bool valid() const { return m_index != -1; }
  };
};

class bhkUtilFunctions {
public:
  static unsigned GetTriangleCountOfShape(const hknpShape &arShape);
};

// src: PC_PDB_2019 0x141d8f4c0
unsigned bhkUtilFunctions::GetTriangleCountOfShape(const hknpShape &arShape) {
  unsigned uitriCount = 0;
  switch (arShape.getType()) {
  case 5:
    uitriCount = static_cast<const hknpMeshShape &>(arShape).m_numTriangles;
    break;
  case 0:
  case 1:
  case 11:
    uitriCount = arShape.getNumberOfFaces();
    break;
  case 7:
  case 8: {
    const hknpCompoundShape &compound = static_cast<const hknpCompoundShape &>(arShape);
    for (hknpCompoundShape::Iterator it(compound.m_instances); it.valid(); it.next()) {
      const hknpShape *pchildShape = it.element().m_shape;
      if (pchildShape)
        uitriCount += GetTriangleCountOfShape(*pchildShape);
    }
    break;
  }
  }
  return uitriCount;
}
}   // namespace ns_bhkUtilFunctions_GetTriangleCountOfShape

// @f4 0x141d8f640  bshavok/bhkUtilFunctions.cpp:249
extern void* pfGetMaterialStairCallback;

void bhkUtilFunctions_SetCallbackIsStairs(void* apfFunction)
{
    pfGetMaterialStairCallback = apfFunction;
}

// @f4 0x141d8f650  bshavok/bhkUtilFunctions.cpp:260
extern "C" {
    extern void* pfGetMaterialStairCallback;
}

extern "C" void bhkUtilFunctions_GetMaterialIsStairs()
{
    void* func_ptr = pfGetMaterialStairCallback;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}

// @f4 0x141d8f670  bshavok/bhkUtilFunctions.cpp:91
namespace ns_FindCollisionObjectBFSRec {
class NiNode;


// The children of a scene graph node.  src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject> >
struct Unknown_Children {
    const void* const* vtable;
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// A scene graph node.  src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject {
public:
    Unknown_Children m_children;
};

// The collision object of a scene graph object.  src: PC_PDB_2019 bhkNPCollisionObject, f4decomp_symbols.json
class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
};

// An object waiting in the search queue and its depth.  src: PC_PDB_2019 AVLevel
struct Unknown_Level {
    NiAVObject* pObj;
    uint32_t uiLevel;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// BSTArrayBase::InsertUninitialized.  src: f4decomp_symbols.json
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, Unknown_Functor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// A BSScrapArray<AVLevel>, the search queue.
struct Unknown_Queue {
    Unknown_Level* Data() const { return static_cast<Unknown_Level*>(allocator.data); }

    void Insert(uint32_t index, const Unknown_Level& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        bool inserted = BSTArrayBase_InsertUninitialized(&base, functor, allocator.data, allocator.capacity, index, sizeof(Unknown_Level));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (inserted) {
            new (Data() + index) Unknown_Level(item);
        }
    }

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};

// Breadth-first search below apObject (at most auiMaxLevel deep) for the first object with a collision object:
// queues the children of each object at the front and continues with the object at the back.
// src: PC_PDB_2019 0x141d8f670
bhkNPCollisionObject* FindCollisionObjectBFSRec(NiAVObject* apObject, Unknown_Queue& apQueue, uint32_t auiMaxLevel, uint32_t auiCurLevel)
{
    bhkNPCollisionObject* pnpcol = bhkNPCollisionObject::GetbhkNPCollisionObject(apObject);
    if (!pnpcol) {
        if (apObject->IsNode() && auiCurLevel < auiMaxLevel) {
            NiNode* node = static_cast<NiNode*>(apObject);
            for (uint32_t ui = 0; ui < node->m_children.m_usSize; ++ui) {
                NiAVObject* pchild = node->m_children.m_pBase[ui];
                if (pchild) {
                    Unknown_Level avchild;
                    avchild.pObj = pchild;
                    avchild.uiLevel = auiCurLevel + 1;
                    apQueue.Insert(0, avchild);
                }
            }
        }
    }
    if (apQueue.base.size && !pnpcol) {
        uint32_t index = apQueue.base.size - 1;
        Unknown_Level next = apQueue.Data()[index];
        apQueue.base.size = index;
        pnpcol = FindCollisionObjectBFSRec(next.pObj, apQueue, auiMaxLevel, next.uiLevel);
    }
    return pnpcol;
}
}   // namespace ns_FindCollisionObjectBFSRec

// @f4 0x141d8f7f0  bshavok/bhkUtilFunctions.cpp:132
namespace ns_bhkUtilFunctions_lambda_93666d3a_operator_call {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, uint32_t* out);

struct bhkUtilFunctions_lambda_93666d3a_operator_call_Struct {
    uint32_t aeLayer;
};

extern "C" int32_t bhkUtilFunctions_lambda_93666d3a_operator_call(bhkUtilFunctions_lambda_93666d3a_operator_call_Struct* self, void* apColObj)
{
    uint32_t value;
    bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &value);
    uint32_t mixed = (self->aeLayer ^ value) & 0x7F;
    value ^= mixed;
    void** vtable = *reinterpret_cast<void***>(apColObj);
    typedef void (*VFunc)(void*, uint32_t);
    VFunc func = reinterpret_cast<VFunc>(vtable[0x180 / 8]);
    func(apColObj, value);
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_93666d3a_operator_call

// @f4 0x141d8f860  bshavok/bhkUtilFunctions.cpp:151
namespace ns_bhkUtilFunctions_lambda_65a5f2f2_operator_call {
// Packed settings: a 7-bit layer, then 9 more bits, then a 16-bit group.
struct PackedFlags {
    uint32_t layer : 7;
    uint32_t unk07 : 9;
    uint32_t group : 16;
};

class bhkNPCollisionObject {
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
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual bool SetCollisionFilterInfo(PackedFlags flags);
};

void bhkNPCollisionObject_GetCollisionFilterInfo(bhkNPCollisionObject* target, PackedFlags* flags);

// Overrides the target's layer and group with the non-zero values given.
struct FlagOverride {
    uint32_t aeLayer;
    uint32_t aiGroup;
};

int32_t bhkUtilFunctions_lambda_65a5f2f2_operator_call(const FlagOverride* override, bhkNPCollisionObject* apColObj) {
    PackedFlags flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &flags);
    if (override->aeLayer) {
        flags.layer = override->aeLayer;
    }
    if (override->aiGroup) {
        flags.group = override->aiGroup;
    }
    apColObj->SetCollisionFilterInfo(flags);
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_65a5f2f2_operator_call

// @f4 0x141d8f8f0  bshavok/bhkUtilFunctions.cpp:175
namespace ns_bhkUtilFunctions_lambda_a6a52f4f_operator_call {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

struct Cls {
    uint32_t aeLayer;
    uint8_t abSync;
};

struct bhkNPCollisionObject {
    uint8_t unk00[0x18];
    uint16_t m_uFlags;
};

extern "C" int bhkUtilFunctions_lambda_a6a52f4f_operator_call(Cls* self, bhkNPCollisionObject* apColObj)
{
    if (self->aeLayer != 0) {
        uint32_t out;
        bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &out);
        uint32_t eax = self->aeLayer ^ out;
        eax &= 0x7f;
        out ^= eax;
        void** vtbl = *reinterpret_cast<void***>(apColObj);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x30])(apColObj, out);
    }
    if (self->abSync != 0) {
        apColObj->m_uFlags |= 0x80;
    } else {
        apColObj->m_uFlags &= 0xff7f;
    }
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_a6a52f4f_operator_call

// @f4 0x141d8f980  bshavok/bhkUtilFunctions.cpp:338
namespace ns_bhkUtilFunctions_lambda_05a06b36_operator_call {

namespace BSVisit {
enum BSVisitControl {
    BSVisit_Continue = 0,
    BSVisit_Stop = 1,
};
}



struct hknpActivationBehavior {
    enum Enum {
        DO_NOT_ACTIVATE = 0,
        ACTIVATE = 1,
    };
};

class hknpBSWorld {
public:
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& transform, hknpActivationBehavior::Enum activation);
};

struct bhkWorld {
    uint8_t pad0[0x60];
    hknpBSWorld* m_pWorld;
};

struct NiAVObject {
    uint8_t pad0[0x70];
    DirectX::XMVECTOR m_worldRot0;
    DirectX::XMVECTOR m_worldRot1;
    DirectX::XMVECTOR m_worldRot2;
    DirectX::XMVECTOR m_worldTrans;
};

class bhkNPCollisionObject {
public:
    uint8_t pad0[0x10];
    NiAVObject* m_pkSceneObject;

    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
};

extern DirectX::XMVECTOR vBS2HkScaleSC_bhkUtilFunctions;

struct SyncInstanceTo3dLambda {
    bhkWorld* pWorld;
};

// src: PC_PDB_2019 0x141d8f980
BSVisit::BSVisitControl bhkUtilFunctions_lambda_05a06b36_operator_call(const SyncInstanceTo3dLambda* self, bhkNPCollisionObject* apColObj) {
    if (apColObj->GetBody()) {
        NiAVObject* pSceneObj = apColObj->m_pkSceneObject;
        if (pSceneObj) {
            hkTransformf worldTransfHk;
            worldTransfHk.getRotation().getColumn<0>().m_quad = DirectX::XMVectorAndInt(pSceneObj->m_worldRot0, DirectX::g_XMMask3);
            worldTransfHk.getRotation().getColumn<1>().m_quad = DirectX::XMVectorAndInt(pSceneObj->m_worldRot1, DirectX::g_XMMask3);
            worldTransfHk.getRotation().getColumn<2>().m_quad = DirectX::XMVectorAndInt(pSceneObj->m_worldRot2, DirectX::g_XMMask3);
            worldTransfHk.getTranslation().m_quad = DirectX::XMVectorOrInt(
                DirectX::XMVectorMultiply(pSceneObj->m_worldTrans, vBS2HkScaleSC_bhkUtilFunctions),
                DirectX::g_XMIdentityR3);
            hknpBSWorld* pWorld = self->pWorld->m_pWorld;
            pWorld->setBodyTransform(
                apColObj->GetBodyId(), worldTransfHk, hknpActivationBehavior::ACTIVATE);
        }
    }
    return BSVisit::BSVisit_Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_05a06b36_operator_call

// @f4 0x141d8fa50  bshavok/bhkUtilFunctions.cpp:367
namespace ns_bhkUtilFunctions_lambda_cbe814fe_operator_call {
void* bhkNPCollisionObject_GetBody(void* obj);
void** BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve(void* target);

struct Owner
{
    void* arBodyA; // 0x00
    int bhkUtilFunctions_lambda_cbe814fe_operator_call(void* obj);
};

int Owner::bhkUtilFunctions_lambda_cbe814fe_operator_call(void* apColObj)
{
    if (bhkNPCollisionObject_GetBody(apColObj)) {
        void* value = bhkNPCollisionObject_GetBody(apColObj);
        void** slot = BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve(arBodyA);
        if (slot)
            *slot = value;
    }
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_cbe814fe_operator_call

// @f4 0x141d8fab0  bshavok/bhkUtilFunctions.cpp:377
void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(void* table);

// Stores the value into a new slot of the table (BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve), when there is a value and a slot; returns 0.
int bhkUtilFunctions_lambda_9472f4b7_operator_call(void** table, void* apColObj)
{
    if (apColObj) {
        void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(*table);
        if (slot) {
            *slot = apColObj;
        }
    }
    return 0;
}

// @f4 0x141d8fb20  bshavok/bhkUtilFunctions.cpp:458
namespace ns_bhkUtilFunctions_lambda_55b07c92_operator_call {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap*    pScrapHeap;
    void*    pBuffer;
    uint32_t uiAllocSize;
};

// BSScrapArray<T>  // src: modding community
template <class T>
struct BSScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase          base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    ScrapAllocatorFunctor(BSScrapArrayAllocator* allocator)
        : __vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), pAllocator(allocator) {}

    const void*            __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// src: modding community
struct bhkNPCollisionObject
{
    char     pad[0x28];
    uint32_t uiSystemBodyIdx;
};

// BSTArrayBase::AddUninitialized  // src: modding community
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, const ScrapAllocatorFunctor& allocator,
                       uint32_t capacity, uint32_t itemSize);

uint32_t bhkUtilFunctions_lambda_55b07c92_operator_call(BSScrapArray<uint32_t>* const* owner, const bhkNPCollisionObject* apColObj)
{
    uint32_t value = apColObj->uiSystemBodyIdx;
    BSScrapArray<uint32_t>* array = *owner;

    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, ScrapAllocatorFunctor(&array->allocator),
                                   array->allocator.uiAllocSize, sizeof(uint32_t));

    uint32_t* slot = (uint32_t*)array->allocator.pBuffer + index;
    if (slot != nullptr)
        *slot = value;
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_55b07c92_operator_call

// @f4 0x141d8fba0  bshavok/bhkUtilFunctions.cpp:470
namespace ns_bhkUtilFunctions_lambda_78fd6051_operator_call {
struct Object;
struct Object2;
struct bhkNPCollisionObject;
struct NiAVObject;
struct NiCollisionObject;

struct Object
{
    Object2* uicurrentBodyIdx;
    void* pnewSystem;
};

struct Object2
{
    int m0;
};

struct bhkNPCollisionObject
{
    uint8_t pad0[0x10];
    NiAVObject* m_pkSceneObject;
};

struct NiAVObject
{
    uint8_t pad0[0x100];
    NiCollisionObject* m_spCollisionObject;
};

struct NiCollisionObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void SetSceneGraphObject(void*);
    int m_uiRefCount;
    uint8_t padc[0x4];
    void* m_pkSceneObject;
};

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* bhkNPCollisionObject_ctor(void*, unsigned int, void*);

int bhkUtilFunctions_lambda_78fd6051_operator_call(Object* apArg1, bhkNPCollisionObject* apColObj)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* ptr = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x30, 0, 0);
    if (ptr != 0)
    {
        ptr = bhkNPCollisionObject_ctor(ptr, (unsigned int)apArg1->uicurrentBodyIdx->m0, apArg1->pnewSystem);
    }
    NiAVObject* owner = apColObj->m_pkSceneObject;
    if (owner->m_spCollisionObject != ptr)
    {
        NiCollisionObject* old = owner->m_spCollisionObject;
        if (ptr != 0)
        {
            _InterlockedIncrement((long*)&((NiCollisionObject*)ptr)->m_uiRefCount);
        }
        owner->m_spCollisionObject = (NiCollisionObject*)ptr;
        if (old != 0)
        {
            long count0 = _InterlockedDecrement((long*)&old->m_uiRefCount);
            if (count0 == 0)
            {
                old->DeleteThis();
            }
        }
    }
    NiCollisionObject* cur = owner->m_spCollisionObject;
    if (cur != 0 && cur->m_pkSceneObject != owner)
    {
        cur->SetSceneGraphObject(owner);
    }
    ++apArg1->uicurrentBodyIdx->m0;
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_78fd6051_operator_call

// @f4 0x141d8fc80  bshavok/bhkUtilFunctions.cpp:494
namespace ns_bhkUtilFunctions_lambda_f19d660e_operator_call {
struct IntArray {
    uint32_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

struct Outer {
    void* bodyIdA;
    void* psystem;
};

struct bhkNPCollisionObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkSceneObject;
    uint64_t unk18;
    void* spSystem;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(uint8_t* lock, IntArray* array, int32_t itemSize);
int* bhkNPCollisionObject_GetBodyId(bhkNPCollisionObject* source, void** out);

int bhkUtilFunctions_lambda_f19d660e_operator_call(Outer* outer, bhkNPCollisionObject* apColObj)
{
    if (apColObj->spSystem != outer->psystem)
        return BSVisit::Continue;

    void* local;
    int* value = bhkNPCollisionObject_GetBodyId(apColObj, &local);

    IntArray* array = (IntArray*)outer->bodyIdA;
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    uint32_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;

    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_f19d660e_operator_call

// @f4 0x141d8fd10  bshavok/bhkUtilFunctions.cpp:524
namespace ns_bhkUtilFunctions_lambda_4187f77e_operator_call {
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;
    void** data;
    uint32_t capacity;
};

struct ItemArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct Holder {
    ItemArray* systemA;
};

struct bhkNPCollisionObject {
    char field00[0x20];
    void* spSystem;
};

int bhkUtilFunctions_lambda_4187f77e_operator_call(Holder* holder, bhkNPCollisionObject* apColObj)
{
    ItemArray* array = holder->systemA;
    void* psystem = apColObj->spSystem;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < array->base.size && found == 0xffffffff; ++i) {
        if (array->allocator.data[i] == psystem)
            found = i;
    }
    if (found == 0xffffffff) {
        uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), array->allocator.capacity, 8);
        if (index != 0xffffffff) {
            void** slot = &array->allocator.data[index];
            if (slot)
                *slot = psystem;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_4187f77e_operator_call

// @f4 0x141d8fde0  bshavok/bhkUtilFunctions.cpp:538
namespace ns_bhkUtilFunctions_lambda_e0a6c0a9_operator_call {
// src: PC_PDB_2019 0x141d8fde0


class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;

    char pad_00[0x20];
    bhkPhysicsSystem* spSystem;     // 0x20
};

extern void hkArrayUtil_reserveMore(void* allocator, void* array, int elementSize);
extern char hkContainerHeapAllocator_s_alloc;

struct hkLocalArray_hknpBodyId
{
    hknpBodyId* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const hknpBodyId& id)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(hknpBodyId));
        hknpBodyId* slot = &m_data[m_size];
        if (slot)
            *slot = id;
        ++m_size;
    }
};

struct BodyIdCollector
{
    void* const* psystem;
    bhkNPCollisionObject** pfirstCO;
    hkLocalArray_hknpBodyId* bodyIdA;
};

int bhkUtilFunctions_lambda_e0a6c0a9_operator_call(const BodyIdCollector* self, bhkNPCollisionObject* apColObj)
{
    if (apColObj->spSystem != *self->psystem)
        return BSVisit::Continue;

    *self->pfirstCO = apColObj;
    self->bodyIdA->pushBack(apColObj->GetBodyId());

    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_e0a6c0a9_operator_call

// @f4 0x141d8fe90  bshavok/bhkUtilFunctions.cpp:618
namespace ns_bhkUtilFunctions_lambda_e1fd6e01_operator_call {
// Four floats handled as one SIMD value.
struct Vector4 {
    Vector4() {}
    Vector4(const Vector4& other) : quad(other.quad) {}

    __m128 quad;
};

// The id of a body in the physics world; 0x7FFFFFFF means none.
struct BodyId {
    uint32_t m_value;
};

// What is known about a body's motion; the flags at +0x40 are tested here.
struct MotionInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flags;
};

struct Body {
    BodyId bhkNPCollisionObject_GetBodyId();
    MotionInfo* bhkNPCollisionObject_GetBody();
    bool bhkNPCollisionObject_GetLinearVelocity(Vector4* velocity);
    void bhkNPCollisionObject_SetLinearVelocity(const Vector4* velocity);
};

// Gives every suitable body a velocity: the captured one, added to the body's own unless it is absolute.
struct SetVelocityFunctor {
    uint32_t bhkUtilFunctions_lambda_e1fd6e01_operator_call(Body* body);

    const Vector4* aVelocity;
    const bool* abReset;
};

uint32_t SetVelocityFunctor::bhkUtilFunctions_lambda_e1fd6e01_operator_call(Body* apColObj)
{
    if (apColObj->bhkNPCollisionObject_GetBodyId().m_value != 0x7FFFFFFF) {
        if (!(apColObj->bhkNPCollisionObject_GetBody()->flags & 5)) {
            Vector4 result = *aVelocity;
            if (!*abReset) {
                Vector4 bodyLinVel;
                if (apColObj->bhkNPCollisionObject_GetLinearVelocity(&bodyLinVel)) {
                    result.quad = _mm_add_ps(result.quad, bodyLinVel.quad);
                }
            }
            apColObj->bhkNPCollisionObject_SetLinearVelocity(&result);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_e1fd6e01_operator_call

// @f4 0x141d8ff40  bshavok/bhkUtilFunctions.cpp:650
namespace ns_bhkUtilFunctions_lambda_e0993463_operator_call {
// Four floats packed for scalar SSE math. // src: PDB 1.10.155, Havok 2013 headers
struct hkVector4f {
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};


// A rigid body of the physics system; only the flag word the visitor tests is named. // src: reasoned
struct hknpBody {
    unsigned char pad_00[0x40];
    unsigned short m_flags;
};


// Captures of the visitor that drives the angular velocities of NPC collision
// objects. // src: PDB 1.10.155
struct SetNPCollisionAngularVelocityVisitor {
    const hkVector4f* aVelocity; // target angular velocity
    const bool* abReset;       // when false, the body's current angular velocity is added
};

hknpBodyId* bhkNPCollisionObject_GetBodyId(bhkNPCollisionObject* object, hknpBodyId* bodyId); // bhkNPCollisionObject::GetBodyId // src: PDB 1.10.155
hknpBody* bhkNPCollisionObject_GetBody(bhkNPCollisionObject* object);                       // bhkNPCollisionObject::GetBody // src: PDB 1.10.155
bool bhkNPCollisionObject_GetAngularVelocity(bhkNPCollisionObject* object, hkVector4f* angularVelocity); // bhkNPCollisionObject::GetAngularVelocity // src: PDB 1.10.155
void bhkNPCollisionObject_SetAngularVelocity(bhkNPCollisionObject* object, const hkVector4f* angularVelocity); // bhkNPCollisionObject::SetAngularVelocity // src: PDB 1.10.155

// <lambda_e09934638fed2e0279aac207c119b0a0>::operator(): the visitor of a
// scenegraph traversal that sets the angular velocity of each NPC collision
// object it visits. // src: PDB 1.10.155
int bhkUtilFunctions_lambda_e0993463_operator_call(const SetNPCollisionAngularVelocityVisitor* visitor, bhkNPCollisionObject* apColObj)
{
    hknpBodyId bodyId;
    if (bhkNPCollisionObject_GetBodyId(apColObj, &bodyId)->m_value != 0x7FFFFFFF
        && (bhkNPCollisionObject_GetBody(apColObj)->m_flags & 5) == 0) {
        hkVector4f velocity = *visitor->aVelocity;
        hkVector4f bodyAngVel;
        if (!*visitor->abReset && bhkNPCollisionObject_GetAngularVelocity(apColObj, &bodyAngVel))
            velocity.m_quad = _mm_add_ps(velocity.m_quad, bodyAngVel.m_quad);
        bhkNPCollisionObject_SetAngularVelocity(apColObj, &velocity);
    }
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_e0993463_operator_call

// @f4 0x141d8ffe0  bshavok/bhkUtilFunctions.cpp:672
namespace ns_bhkUtilFunctions_lambda_b2064e20_operator_call {
struct lambda_b2064e20 { bool* bresult; };   // the members used here

extern "C" void* bhkNPCollisionObject_GetBodyId(void* self, void* out);
extern "C" void* bhkNPCollisionObject_GetBody(void* self);

extern "C" bool bhkUtilFunctions_lambda_b2064e20_operator_call(lambda_b2064e20* out, void* apColObj)
{
    void* local;
    void* p = bhkNPCollisionObject_GetBodyId(apColObj, &local);
    if (*static_cast<uint32_t*>(p) != 0x7FFFFFFF) {
        void* q = bhkNPCollisionObject_GetBody(apColObj);
        *reinterpret_cast<uint8_t*>(out->bresult) = (static_cast<uint8_t*>(q)[0x40] & 5) == 0;
    }
    return *reinterpret_cast<uint8_t*>(out->bresult) != 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_b2064e20_operator_call

// @f4 0x141d90040  bshavok/bhkUtilFunctions.cpp:717
namespace ns_bhkUtilFunctions_lambda_a13dde30_operator_call {
struct NiAVObject;

// Reference-counted object stored in the holder; slot 40 attaches it to a holder.
struct NiCollisionObject
{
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
    virtual void SetSceneGraphObject(NiAVObject* holder);

    long m_uiRefCount;
    NiAVObject* m_pkSceneObject;
};

struct NiAVObject
{
    uint8_t unk000[0x100];
    NiCollisionObject* m_spCollisionObject;
};

struct HolderVisitor
{
    uint32_t bhkUtilFunctions_lambda_a13dde30_operator_call(NiAVObject* holder);
};

// Releases the holder's attachment, then re-attaches whatever it holds afterwards.
uint32_t HolderVisitor::bhkUtilFunctions_lambda_a13dde30_operator_call(NiAVObject* apAvObj)
{
    NiCollisionObject* old = apAvObj->m_spCollisionObject;
    if (old)
    {
        apAvObj->m_spCollisionObject = 0;
        if (_InterlockedDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
    NiCollisionObject* current = apAvObj->m_spCollisionObject;
    if (current && current->m_pkSceneObject != apAvObj)
        current->SetSceneGraphObject(apAvObj);
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_a13dde30_operator_call

// @f4 0x141d900a0  bshavok/bhkUtilFunctions.cpp:720
namespace ns_bhkUtilFunctions_lambda_a13dde30_helper_func_cdecl {
struct NiAVObject;

struct NiCollisionObject {
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual void Unk20();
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
    virtual void SetSceneGraphObject(NiAVObject* obj);

    volatile long m_uiRefCount;
    uint32_t unk0c;
    NiAVObject* m_pkSceneObject;
};

struct NiAVObject {
    uint8_t unk00[0x100];
    NiCollisionObject* m_spCollisionObject;
};

extern "C" uint32_t bhkUtilFunctions_lambda_a13dde30_helper_func_cdecl(NiAVObject* apAvObj)
{
    NiCollisionObject* p = apAvObj->m_spCollisionObject;
    if (p != nullptr) {
        apAvObj->m_spCollisionObject = nullptr;
        if (_InterlockedDecrement(&p->m_uiRefCount) == 0) {
            p->DeleteThis();
        }
    }
    NiCollisionObject* q = apAvObj->m_spCollisionObject;
    if (q != nullptr && q->m_pkSceneObject != apAvObj) {
        q->SetSceneGraphObject(apAvObj);
    }
    return BSVisit::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_a13dde30_helper_func_cdecl

// @f4 0x141d905c0  bshavok/bhkUtilFunctions.cpp:975
namespace ns_bhkUtilFunctions_lambda_352b0f28_operator_call {
// <lambda_352b0f28734a2e5dbd1d1a1d8945e53e>::operator()
// src: PC_PDB_2019 0x141d905c0
namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc





struct Lambda
{
    hkArray<hknpBodyId>& arConstrainedBodiesA;
    const bhkPhysicsSystem* pphysicsSystem;
    hknpBodyId aBodyId;
    BSContainer::ForEachResult operator()(unsigned int auiIndex) const;
};

BSContainer::ForEachResult Lambda::operator()(unsigned int auiSystemBodyIdx) const
{
    hknpBodyId bodyId = pphysicsSystem->GetBodyId(auiSystemBodyIdx);
    if (bodyId.isValid() && aBodyId != bodyId)
    {
        if (arConstrainedBodiesA.indexOf(bodyId) == -1)
            arConstrainedBodiesA.pushBack(bodyId);
    }
    return BSContainer::Continue;
}
}   // namespace ns_bhkUtilFunctions_lambda_352b0f28_operator_call

// @f4 0x141d90670  bshavok/bhkUtilFunctions.cpp:998
namespace ns_GatherConnectedBodies {
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;




class ReadGuard
{
public:
    explicit ReadGuard(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~ReadGuard()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};



struct hknpMotionManager
{
    char m_pad0[8];
    hkArray<hknpMotion> m_motions;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const
    {
        ReadGuard guard(m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId id) const
    {
        ReadGuard guard(m_threadSafetyCheck);
        return m_motionManager.m_motions[id.value()];
    }

private:
    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0xd8 - 0x30];
    hknpMotionManager m_motionManager;
    char m_padf0[0x690 - 0xf0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld
{
};

typedef hkArray<hknpBodyId, hkContainerHeapAllocator> BodyIdArray;

extern "C" void GatherConstrainedSystemBodiesHelper(const hknpBSWorld&, hknpBodyId, BodyIdArray&);

// src: PC_PDB_2019 0x141d90670
void GatherConnectedBodies(const hknpBSWorld& arWorld, hknpBodyId aBodyId,
                           BodyIdArray& arAttachedAndConstrainedBodies)
{
    const hknpBodyId firstBodyId = arWorld.getMotion(arWorld.getBody(aBodyId).m_motionId).m_firstAttachedBodyId;
    hknpBodyId attachedBodyId = firstBodyId;
    do
    {
        if (attachedBodyId.isValid() && aBodyId != attachedBodyId &&
            arAttachedAndConstrainedBodies.indexOf(attachedBodyId) == -1)
        {
            arAttachedAndConstrainedBodies.pushBack(attachedBodyId);
        }
        attachedBodyId = arWorld.getBody(attachedBodyId).m_nextAttachedBodyId;
    } while (attachedBodyId != firstBodyId);

    GatherConstrainedSystemBodiesHelper(arWorld, aBodyId, arAttachedAndConstrainedBodies);
}
}   // namespace ns_GatherConnectedBodies

// @f4 0x141d90aa0  bshavok/bhkUtilFunctions.cpp:1379
namespace ns_GetMaterial {
struct MaterialData
{
    uint32_t uiFilterInfo;
    uint32_t uiMaterialID;
};

struct ShapeMaterial
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t filterInfo;
    uint32_t materialId;
};

struct ShapeProperty
{
    void* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t unk0c;
    ShapeMaterial* entries;
    int numEntries;
};

void* hkRefCountedProperties_accessProperty(void* properties, unsigned short key);

struct Shape
{
    void* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t unk0c;
    uint16_t flags;
    uint8_t numShapeKeyBits;
    uint8_t dispatchType;
    float convexRadius;
    uint64_t userData;
    void* properties;

    inline ShapeProperty* GetMaterialProperty() const;
};

inline ShapeProperty* Shape::GetMaterialProperty() const
{
    if (!properties)
        return 0;
    return static_cast<ShapeProperty*>(hkRefCountedProperties_accessProperty(properties, 0xf601));
}

namespace
{

// src: PC_PDB_2019 0x141d90aa0
void GetMaterial(const Shape* apParentShape, const Shape* apChildShape, unsigned short aShapeTag,
    unsigned int aRootFilterInfo, MaterialData& arMaterialOut)
{
    ShapeProperty* pproperties = apParentShape ? apParentShape->GetMaterialProperty() : 0;
    if (pproperties && pproperties->numEntries > 0)
    {
        arMaterialOut.uiFilterInfo = pproperties->entries[aShapeTag].filterInfo;
        uint32_t materialId = pproperties->entries[aShapeTag].materialId;
        if (materialId == 0)
            materialId = static_cast<uint32_t>(apParentShape->userData);
        arMaterialOut.uiMaterialID = materialId;
    }
    else if (apChildShape)
    {
        arMaterialOut.uiFilterInfo = aRootFilterInfo;
        arMaterialOut.uiMaterialID = static_cast<uint32_t>(apChildShape->userData);
    }
}

} // namespace
}   // namespace ns_GetMaterial

// @f4 0x141d90bf0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_bhkPhysicsSystem_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_bhkPhysicsSystem_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_bhkPhysicsSystem_BSScrapArrayAllocator

// @f4 0x141d90ca0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_MaterialData_bhkUtilFunctions: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_MaterialData_bhkUtilFunctions(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x141d90cc0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_MaterialData_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_MaterialData_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_MaterialData_BSIntToType

// @f4 0x141d90d40  bscore/bstarrayalg.h:197
namespace ns_Find_bhkPhysicsSystem_BSScrapArrayAllocator {
// An array of pointers, laid out as the engine's dynamic array.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void*& operator[](uint32_t index) { return static_cast<void**>(data)[index]; }
};

struct Owner {
    int32_t Find_bhkPhysicsSystem(void* const& item, uint32_t start, const ArrayEqualFunctor<bhkPhysicsSystem*,bhkPhysicsSystem*>& arFunctor);

    void* unk00;
    PointerArray items;
};

// Returns the index of the first entry equal to `item` at or after `start`, or -1.
int32_t Owner::Find_bhkPhysicsSystem(void* const& arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<bhkPhysicsSystem*,bhkPhysicsSystem*>& arFunctor)
{
    int32_t found = -1;
    uint32_t isize = items.size;
    for (uint32_t i = aiStartIndex; i < isize && found == -1; ++i) {
        if (items[i] == arValue) {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_Find_bhkPhysicsSystem_BSScrapArrayAllocator

// @f4 0x141d90d90  bscore/bstarrayalg.h:220
namespace ns_Find_bhkPhysicsSystem_BSScrapArrayAllocator_bhkPhysicsSystem {
struct BSTArray_bhkPhysicsSystem_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    const void** pBuffer;
    signed char pad10[8];
    uint32_t iSize;
};

int Find_bhkPhysicsSystem_BSScrapArrayAllocator_bhkPhysicsSystem(BSTArray_bhkPhysicsSystem_ptr_BSScrapArrayAllocator* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->iSize; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->pBuffer + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_bhkPhysicsSystem_BSScrapArrayAllocator_bhkPhysicsSystem

// @f4 0x141d90e00  bscore/bstscrapset.h:82
uint64_t bhkUtilFunctions_lambda_352b0f28_operator_call(uint64_t, uint32_t);
uint64_t BSTBTreePolicy_IterateNode_lambda_352b0f28(uint64_t, uint64_t);

void BSTScrapSet_unsigned_int_ForEach_lambda_352b0f28(uint64_t self, uint64_t arFunctor)
{
    uint64_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    outputValue1 = arFunctor;
    if (value61 == 0) {
        return;
    } else {
        const uint32_t value251 = *reinterpret_cast<const uint32_t*>(value61 + 0x68);
        if (value251 == 0) {
            return;
        } else {
            uint64_t loopValue1 = value61;
            uint64_t loopValue2 = value61 + 0x20;
            uint32_t loopValue3 = value251;
            for (;;) {
                const uint64_t value481 = *reinterpret_cast<const uint64_t*>(loopValue2);
                if (value481 == 0) {
                    const uint32_t value711 = *reinterpret_cast<const uint32_t*>(loopValue1);
                    const uint64_t value731 = outputValue1;
                    const uint64_t callResult781 = bhkUtilFunctions_lambda_352b0f28_operator_call(value731, value711);
                    if (static_cast<uint32_t>(callResult781) != 1) {
                        return;
                    } else {
                        loopValue1 = (loopValue1 + 4);
                        loopValue2 = (loopValue2 + 8);
                        loopValue3 = (loopValue3 - 1);
                        if (loopValue3 != 0) {
                            continue;
                        } else {
                            const uint64_t value1001 = *reinterpret_cast<const uint64_t*>(loopValue2);
                            if (!(value1001 == 0)) {
                                const uint64_t callResult1131 = BSTBTreePolicy_IterateNode_lambda_352b0f28(value1001, reinterpret_cast<uintptr_t>(&outputValue1));
                            }
                            return;
                        }
                    }
                } else {
                    const uint64_t callResult611 = BSTBTreePolicy_IterateNode_lambda_352b0f28(value481, reinterpret_cast<uintptr_t>(&outputValue1));
                    if (static_cast<uint32_t>(callResult611) != 1) {
                        return;
                    } else {
                        const uint32_t value711 = *reinterpret_cast<const uint32_t*>(loopValue1);
                        const uint64_t value731 = outputValue1;
                        const uint64_t callResult781 = bhkUtilFunctions_lambda_352b0f28_operator_call(value731, value711);
                        if (static_cast<uint32_t>(callResult781) != 1) {
                            return;
                        } else {
                            loopValue1 = (loopValue1 + 4);
                            loopValue2 = (loopValue2 + 8);
                            loopValue3 = (loopValue3 - 1);
                            if (loopValue3 != 0) {
                                continue;
                            } else {
                                const uint64_t value1001 = *reinterpret_cast<const uint64_t*>(loopValue2);
                                if (!(value1001 == 0)) {
                                    const uint64_t callResult1131 = BSTBTreePolicy_IterateNode_lambda_352b0f28(value1001, reinterpret_cast<uintptr_t>(&outputValue1));
                                }
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}

// @f4 0x141d90ea0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_523791d3 {
struct hknpBSMaterial
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    uint32_t m_uiFilterInfo;
    uint32_t m_uiMaterialCRC;
};

struct SlotRecordArray
{
    void* unk00;
    void* unk08;
    hknpBSMaterial* m_MaterialA_m_data;
};

struct SlotValue
{
    uint32_t Key_FilterInfo;
    uint32_t Key_MaterialCRC;
    uint16_t Value;
};

struct SlotEntry
{
    SlotValue value;
    SlotEntry* pNext;
};

// Scatter table of 0x18-byte entries (empty slots have a null next link).
struct SlotTable
{
    struct iterator
    {
        SlotEntry* entry;
        SlotEntry* last;

        iterator(SlotEntry* e, SlotEntry* l) : entry(e), last(l) {}
        explicit iterator(SlotEntry* e) : entry(e), last(e) {}
        SlotValue& operator*() const { return entry->value; }
        iterator& operator++()
        {
            do
            {
                ++entry;
            } while (entry < last && !entry->pNext);
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
    };

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    SlotEntry* pTerminator;
    void* pThreadScrapHeap;
    SlotEntry* pTable;

    iterator begin()
    {
        SlotEntry* first = 0;
        SlotEntry* last = 0;
        if (pTable)
        {
            last = pTable + uiSize;
            first = pTable;
            bool found = false;
            while (!found && first < last) { if (first->pNext) found = true; else ++first; }
        }
        return iterator(first, last);
    }
    iterator end() { SlotEntry* last = 0; if (pTable) last = pTable + uiSize; return iterator(last); }

    void BSTScatterTableBase_ForEachImpl_lambda_523791d3(SlotRecordArray** records);
};

// Copies each entry's two values into the record its index selects.
void SlotTable::BSTScatterTableBase_ForEachImpl_lambda_523791d3(SlotRecordArray** aFunctor)
{
    for (SlotValue& value : *this)
    {
        uint16_t index = value.Value;
        (*aFunctor)->m_MaterialA_m_data[index].m_uiFilterInfo = value.Key_FilterInfo;
        (*aFunctor)->m_MaterialA_m_data[index].m_uiMaterialCRC = value.Key_MaterialCRC;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_523791d3

// @f4 0x141d90f40  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c9247df6 {
struct hknpBSMaterial
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    uint32_t m_uiFilterInfo;
    uint32_t m_uiMaterialCRC;
};

struct SlotRecordArray
{
    void* unk00;
    void* unk08;
    hknpBSMaterial* m_MaterialA_m_data;
};

struct SlotValue
{
    uint32_t Key_FilterInfo;
    uint32_t Key_MaterialCRC;
    uint16_t Value;
};

struct SlotEntry
{
    SlotValue value;
    SlotEntry* pNext;
};

// Scatter table of 0x18-byte entries (empty slots have a null next link).
struct SlotTable
{
    struct iterator
    {
        SlotEntry* entry;
        SlotEntry* last;

        iterator(SlotEntry* e, SlotEntry* l) : entry(e), last(l) {}
        explicit iterator(SlotEntry* e) : entry(e), last(e) {}
        SlotValue& operator*() const { return entry->value; }
        iterator& operator++()
        {
            do
            {
                ++entry;
            } while (entry < last && !entry->pNext);
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
    };

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    SlotEntry* pTerminator;
    void* pThreadScrapHeap;
    SlotEntry* pTable;

    iterator begin()
    {
        SlotEntry* first = 0;
        SlotEntry* last = 0;
        if (pTable)
        {
            last = pTable + uiSize;
            first = pTable;
            bool found = false;
            while (!found && first < last) { if (first->pNext) found = true; else ++first; }
        }
        return iterator(first, last);
    }
    iterator end() { SlotEntry* last = 0; if (pTable) last = pTable + uiSize; return iterator(last); }

    void BSTScatterTableBase_ForEachImpl_lambda_c9247df6(SlotRecordArray** records);
};

// Copies each entry's two values into the record its index selects.
void SlotTable::BSTScatterTableBase_ForEachImpl_lambda_c9247df6(SlotRecordArray** aFunctor)
{
    for (SlotValue& value : *this)
    {
        uint16_t index = value.Value;
        (*aFunctor)->m_MaterialA_m_data[index].m_uiFilterInfo = value.Key_FilterInfo;
        (*aFunctor)->m_MaterialA_m_data[index].m_uiMaterialCRC = value.Key_MaterialCRC;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c9247df6

// @f4 0x141d90ff0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions {
struct MaterialData { unsigned int FilterInfo; unsigned int MaterialCRC; };   // the members used here

struct HashEntry {
    uint32_t Key_FilterInfo;
    uint32_t Key_MaterialCRC;
    uint16_t Value;
    uint16_t unk0a;
    uint32_t unk0c;
    HashEntry* pNext;
};

struct HashTable {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
};

bool BSTScatterTableKernel_GetAt_MaterialData(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const MaterialData* aKey, uint16_t* aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->uiSize - 1) & auiHashValue];
        if (entry != 0 && entry->pNext != 0) {
            do {
                if (entry->Key_FilterInfo == aKey->FilterInfo && entry->Key_MaterialCRC == aKey->MaterialCRC) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != 0 && entry != table->pTerminator);
        }
    }
    bool ok = found != 0;
    if (ok)
        *aValue = found->Value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions

// @f4 0x141d91140  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_352b0f28 {
int bhkUtilFunctions_lambda_352b0f28_operator_call(void* a, uint32_t b);

struct Node {
    uint32_t Entries[8];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_lambda_352b0f28(Node* apNode, void** arFunctor)
{
    uint32_t uientry = *(uint32_t*)((uint8_t*)apNode + 0x68);
    int eresult = BSContainer::Continue;
    if (uientry != 0)
    {
        Node** kid = (Node**)((uint8_t*)apNode + 0x20);
        uint32_t* pentry = (uint32_t*)apNode;
        do
        {
            if (*kid)
            {
                eresult = BSTBTreePolicy_IterateNode_lambda_352b0f28(*kid, arFunctor);
                if (eresult != BSContainer::Continue)
                    return eresult;
            }
            eresult = bhkUtilFunctions_lambda_352b0f28_operator_call(*arFunctor, *pentry);
            if (eresult != BSContainer::Continue)
                return eresult;
            pentry++;
            kid++;
            uientry--;
        } while (uientry != 0);
        if (*kid)
            eresult = BSTBTreePolicy_IterateNode_lambda_352b0f28(*kid, arFunctor);
        return eresult;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_352b0f28

// @f4 0x141d911d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_MaterialData {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* pNext;
};
struct Map {
    uint32_t u0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    void* pThreadScrapHeap;
    Entry* pTable;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_MaterialData(Map* m, DestroyFn aFunctor, bool abFreeMemory) {
    Entry* pentry = m->pTable;
    if (pentry) {
        uint32_t uisize = m->uiSize;
        while (uisize) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(&pentry->key, &pentry->val);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->pThreadScrapHeap, m->pTable);
            m->uiSize = 0;
            m->pTable = 0;
        }
    } else {
        m->uiSize = 0;
    }
    m->uiFree = m->uiSize;
    m->uiLastFree = m->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MaterialData

// @f4 0x141d913f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions {
void BSTScatterTableBase_Rehash_MaterialData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_MaterialData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions

// @f4 0x141d91ef0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30 {
struct NiAVObject;
struct NiNode;

// Reference-counted base: the count follows the vtable and slot 1 frees the object.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

// The object attached to a scene object at 0x100; it points back at its owner.
struct NiCollisionObject : NiRefObject
{
    virtual void GetRTTI();
    virtual void Slot18();
    virtual void Slot20();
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
    virtual void SetSceneGraphObject(NiAVObject* owner);

    NiAVObject* m_pkSceneObject;
};

struct NiAVObject : NiRefObject
{
    virtual void GetRTTI();
    virtual void Slot18();
    virtual NiNode* IsNode();

    void ClearAttached()
    {
        NiCollisionObject* old = m_spCollisionObject;
        if (old != NULL)
        {
            m_spCollisionObject = NULL;
            old->DecRefCount();
        }
        if (m_spCollisionObject != NULL && m_spCollisionObject->m_pkSceneObject != this)
            m_spCollisionObject->SetSceneGraphObject(this);
    }

    uint8_t unknown010[0xF0];
    NiCollisionObject* m_spCollisionObject;
};

struct NiNode : NiAVObject
{
    uint8_t unknown108[0x20];
    NiAVObject** m_kChildren_m_pBase;
    unsigned short m_kChildren_m_usMaxSize;
    unsigned short m_kChildren_m_usSize;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject != NULL)
    {
        apAVObject->ClearAttached();

        NiNode* pnode = apAVObject->IsNode();
        if (pnode != NULL)
        {
            unsigned int icount = pnode->m_kChildren_m_usSize;
            for (unsigned int i = 0; i < icount && econtrol != 1; ++i)
            {
                NiAVObject* child = pnode->m_kChildren_m_pBase[i];
                econtrol = BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30

// @f4 0x141d91fe0  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor {
// src: PC_PDB_2019 0x141d91fe0
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::ScaleDynamicMassFunctor>: visits an object and,
// for a node, every child depth-first until the functor stops; this functor scales the mass of each dynamic body.

class NiNode;
class NiAVObject;

// src: modding community (NiObject virtuals: GetRTTI, then IsNode const / non-const)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};


// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> >, reduced)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                  // 08
    unsigned short m_usMaxSize;  // 10
    unsigned short m_usSize;     // 12
};

// src: modding community (NiNode: the children array at +0x120)
class NiNode : public NiAVObject
{
public:
    char unk008[0x120 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    float GetMass() const;
    bool SetMass(float afMass);
    bool IsBodyStaticOrKeyframed() const;
};

namespace BSVisit
{
    // src: PC_PDB_2019 (BSVisit::BSVisitControl)
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    template <class Functor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apObject, Functor& arFunctor);
}

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::ScaleDynamicMassFunctor)
    struct ScaleDynamicMassFunctor
    {
        BSVisit::BSVisitControl operator()(NiAVObject* apObject)
        {
            bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apObject);
            float fMass = pCollision->GetMass();
            if (!pCollision->IsBodyStaticOrKeyframed() && fMass > 0.0f)
                pCollision->SetMass(fMass * fScale);
            return BSVisit::kContinue;
        }

        float fScale;
    };
}

namespace BSVisit
{
    template <class Functor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, Functor& visitor)
    {
        BSVisitControl econtrol = kContinue;
        if (apAVObject) {
            econtrol = visitor(apAVObject);
            if (econtrol == kContinue) {
                NiNode* pnode = apAVObject->IsNode();
                if (pnode) {
                    unsigned int icount = pnode->m_kChildren.GetSize();
                    for (unsigned int i = 0; i < icount && econtrol != kStop; ++i)
                        econtrol = TraverseScenegraphAVObjects(pnode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
        return econtrol;
    }

    template BSVisitControl TraverseScenegraphAVObjects<ScaleDynamicMassFunctor>(NiAVObject* apObject,
                                                                                 ScaleDynamicMassFunctor& arFunctor);
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor

// @f4 0x141d920c0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_05a06b36_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->IsbhkNPCollisionObject(child)) {
            result = bhkUtilFunctions_lambda_05a06b36_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->IsNode(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36

// @f4 0x141d921a0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_4187f77e_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_4187f77e_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e

// @f4 0x141d92280  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_55b07c92_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_55b07c92_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92

// @f4 0x141d92360  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_65a5f2f2_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_65a5f2f2_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2

// @f4 0x141d92440  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_78fd6051_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->IsbhkNPCollisionObject(child)) {
            result = bhkUtilFunctions_lambda_78fd6051_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->IsNode(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051

// @f4 0x141d92520  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_93666d3a_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_93666d3a_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a

// @f4 0x141d92600  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7 {
struct Context
{
    void* arColObjA;
};

class NiObject
{
public:
    virtual void v0(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v3();
    virtual void v4(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();      // 0xc8
};

class Node
{
public:
    virtual void v0(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v3();
    virtual Node* IsNode();       // 0x20

    char pad[0x100 - 8];
    NiObject* attached;           // 0x100
    char pad2[0x128 - 0x108];
    Node** children;              // 0x128
    char pad3[0x132 - 0x130];
    uint16_t childCount;                    // 0x132
};

void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(void* registry);

int BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(Node* apAVObject, Context* visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (apAVObject)
    {
        NiObject* pcolObj = apAVObject->attached;
        if (pcolObj)
        {
            if (pcolObj->IsbhkNPCollisionObject())
            {
                void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(visitor->arColObjA);
                if (slot)
                    *slot = pcolObj;
            }
        }
        Node* pnode = apAVObject->IsNode();
        if (pnode)
        {
            uint32_t icount = pnode->childCount;
            if (icount)
            {
                do
                {
                    if (result == 1)
                        break;
                    Node* child = pnode->children[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(child, visitor);
                    ++i;
                } while (i < icount);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7

// @f4 0x141d926d0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_a6a52f4f_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_a6a52f4f_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f

// @f4 0x141d927b0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_b2064e20_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_b2064e20_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20

// @f4 0x141d92890  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_b4a1bce6_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_b4a1bce6_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6

// @f4 0x141d92970  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_cbe814fe_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_cbe814fe_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe

// @f4 0x141d92a50  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_da74148e {
namespace BSVisit
{
enum BSVisitControl
{
    Continue = 0,
    Stop = 1,
    SkipChildren = 2
};
}

class NiNode;
class bhkNPCollisionObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void CollisionReserved00();
    virtual void CollisionReserved01();
    virtual void CollisionReserved02();
    virtual void CollisionReserved03();
    virtual void CollisionReserved04();
    virtual void CollisionReserved05();
    virtual void CollisionReserved06();
    virtual void CollisionReserved07();
    virtual void CollisionReserved08();
    virtual void CollisionReserved09();
    virtual void CollisionReserved10();
    virtual void CollisionReserved11();
    virtual void CollisionReserved12();
    virtual void CollisionReserved13();
    virtual void CollisionReserved14();
    virtual void CollisionReserved15();
    virtual void CollisionReserved16();
    virtual void CollisionReserved17();
    virtual void CollisionReserved18();
    virtual void CollisionReserved19();
    virtual void CollisionReserved20();
    virtual void CollisionReserved21();
    virtual void CollisionReserved22();
    virtual void CollisionReserved23();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void ObjectReserved01();
    virtual void ObjectReserved02();
    virtual void ObjectReserved03();
    virtual NiNode* IsNode();

    uint8_t ucObjectData[0xF8];
    NiCollisionObject* m_spCollisionObject;
};

class NiTObjectArray
{
public:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;

    uint16_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t ucNodeData[0x20];
    NiTObjectArray m_children;
};

// Visitor that records the first collision object it is shown and stops the traversal there.
struct FindNPCollisionVisitor
{
    NiCollisionObject** pfirstColObj;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *pfirstColObj = apCollisionObject;
        return *pfirstColObj != 0 ? BSVisit::Stop : BSVisit::Continue;
    }
};

// src: PC_PDB_2019 0x141d92a50
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl econtrol = BSVisit::Continue;
    if (apAVObject)
    {
        NiCollisionObject* pcolObj = apAVObject->m_spCollisionObject;
        if (pcolObj && pcolObj->IsbhkNPCollisionObject())
        {
            econtrol = visitor(pcolObj);
        }
        if (econtrol == BSVisit::SkipChildren)
        {
            econtrol = BSVisit::Continue;
        }
        else
        {
            NiNode* pnode = apAVObject->IsNode();
            if (pnode)
            {
                uint32_t icount = pnode->m_children.GetSize();
                for (uint32_t i = 0; i < icount && econtrol != BSVisit::Stop; ++i)
                {
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(pnode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_da74148e

// @f4 0x141d92b30  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0993463 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_e0993463_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_e0993463_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0993463

// @f4 0x141d92c10  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_e0a6c0a9_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_e0a6c0a9_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9

// @f4 0x141d92cf0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_e1fd6e01_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_e1fd6e01_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01

// @f4 0x141d92dd0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkUtilFunctions_lambda_f19d660e_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            result = bhkUtilFunctions_lambda_f19d660e_operator_call(visitor, pcolObj);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && result != 1; ++i) {
                    Node* item = pnode->items[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e

// @f4 0x141d92ff0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_bhkPhysicsSystem_ctor {
class BhkPhysicsSystem;  // bhkPhysicsSystem
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<bhkPhysicsSystem*>: a BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>.
class BhkPhysicsSystemPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BhkPhysicsSystemPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BhkPhysicsSystemPtrScrapArray* BhkPhysicsSystemPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(BhkPhysicsSystem*));
    return this;
}
}   // namespace ns_BSScrapArray_bhkPhysicsSystem_ctor

// @f4 0x141d93060  bscore/BSScrapArray.inl:48
void BSTArray_AVLevel_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_AVLevel_ctor(void* apThis)
{
	BSTArray_AVLevel_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}

// @f4 0x141d93080  bscore/BSTArray.inl:56
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_ctor {
class BhkPhysicsSystem;  // bhkPhysicsSystem
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>
class BhkPhysicsSystemPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BhkPhysicsSystemPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BhkPhysicsSystemPtrScrapBSTArray* BhkPhysicsSystemPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(BhkPhysicsSystem*));
    return this;
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_ctor

// @f4 0x141d930f0  bscore/BSTArray.inl:72
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_ctor {

void BSTArrayBase_ctor(void* self);
bool BSTArrayBase_InitialReserve(void* self, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// A scrap-allocated array: data pointer at +0, a second pointer at +8, a
// flag at +0x10 and the element count (BSTArrayBase) at +0x18.
struct ScrapArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad;
    uint32_t iSize;
};

// Constructs a scrap array with room for the larger of the two counts and
// seeds its element count from the second.  src: RTTI (functor vtable).
ScrapArray* BSTArray_AVLevel_BSScrapArrayAllocator_ctor(ScrapArray* self, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    self->pScrapHeap = nullptr;
    self->pBuffer = nullptr;
    self->uiAllocSize = 0;
    BSTArrayBase_ctor(&self->iSize);
    self->iSize = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t want = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    if (BSTArrayBase_InitialReserve(&self->iSize, functor, want, 16) && aiInitialSize)
        self->iSize = aiInitialSize;
    return self;
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_ctor

// @f4 0x141d931a0  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_hknpBodyId_BSTScrapSet {
struct BSTBTreePolicy_Node
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t uiUsedEntries;
};

struct BSTBTree
{
    uint8_t unknown000[0x8];
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    void* pAvailNodes;
};

void BSTObjectArenaScrapAllocBase_ctor(BSTBTree* object);
BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTree* object, uint32_t size);

BSTBTree* BSTBTree_ctor_hknpBodyId_BSTScrapSet(BSTBTree* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->uiAllocatedSize = 8;
    object->uiActiveEntry = 0;
    object->pRoot = nullptr;
    object->pAvailNodes = nullptr;
    BSTBTreePolicy_Node* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->uiUsedEntries = 0;
    result->unknown020 = nullptr;
    object->pRoot = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_hknpBodyId_BSTScrapSet

// @f4 0x141d931f0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_hknpBodyId_BSTScrapSet {
struct BSTBTreePolicy_Node
{
    uint64_t Entries[4];
    BSTBTreePolicy_Node* next;
    uint64_t savedState[8];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;

    BSTBTreePolicy* BSTBTreePolicy_ctor_hknpBodyId_BSTScrapSet();
};

void BSTObjectArenaScrapAllocBase_ctor(BSTBTreePolicy* pool);
BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* pool, size_t size);

BSTBTreePolicy* BSTBTreePolicy::BSTBTreePolicy_ctor_hknpBodyId_BSTScrapSet()
{
    BSTObjectArenaScrapAllocBase_ctor(this);
    uiAllocatedSize = 8;
    uiActiveEntry = 0;
    pRoot = 0;
    pAvailNodes = 0;
    BSTBTreePolicy_Node* node = BSTObjectArenaScrapAlloc_Allocate(this, 128);
    node->uiUsedEntries = 0;
    node->next = 0;
    pRoot = node;
    return this;
}
}   // namespace ns_BSTBTreePolicy_ctor_hknpBodyId_BSTScrapSet

// @f4 0x141d93240  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_MaterialData_unsigned_short_ctor {
extern const char BSTScatterTableKernel_deadbeef_MaterialData[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct Entry {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_MaterialData_unsigned_short_ctor(Entry* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_MaterialData;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_MaterialData_unsigned_short_ctor

// @f4 0x141d932a0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_MaterialData {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_MaterialData;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_MaterialData(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_MaterialData;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_MaterialData

// @f4 0x141d93300  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_bhkUtilFunctions {
struct BSTBTreePolicy_Node
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t uiUsedEntries;
};

struct BSTHashMapBase
{
    uint8_t unknown000[0x8];
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    void* pAvailNodes;
};

void BSTObjectArenaScrapAllocBase_ctor(BSTHashMapBase* object);
BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTHashMapBase* object, uint32_t size);

BSTHashMapBase* BSTHashMapBase_ctor_bhkUtilFunctions(BSTHashMapBase* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->uiAllocatedSize = 8;
    object->uiActiveEntry = 0;
    object->pRoot = nullptr;
    object->pAvailNodes = nullptr;
    BSTBTreePolicy_Node* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->uiUsedEntries = 0;
    result->unknown020 = nullptr;
    object->pRoot = result;
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_bhkUtilFunctions

// @f4 0x141d93350  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_MaterialData {
extern const char BSTScatterTableKernel_deadbeef_MaterialData[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct Entry {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_MaterialData(Entry* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_MaterialData;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_MaterialData

// @f4 0x141d93420  bscore/bstscraphashmap.h:32

void* BSTScatterTableScrapAllocator_ctor_MaterialData(void* apArg1)
{
    void* result = MemoryManager::Instance().GetThreadScrapHeap();
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}

// @f4 0x141d93460  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_MaterialData_unsigned_short_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_MaterialData;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_MaterialData_unsigned_short_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_MaterialData;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_MaterialData_unsigned_short_ctor

// @f4 0x141d934c0  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_hknpBodyId_ctor_bhkUtilFunctions {
// src: modding community — the allocator accessor and the sized allocation helper
void BSTObjectArenaScrapAllocBase_ctor(void* object);
void* BSTObjectArenaScrapAlloc_Allocate(void* object, uint32_t bytes);

// A 128-byte heap record owned by the collection.
struct BSTBTreePolicy_Node {
    char Entries[0x20];
    uint64_t handle;       // +0x20
    char middle[0x68 - 0x28];
    uint32_t uiUsedEntries;        // +0x68
    char suffix[0x80 - 0x6c];
};

// The collection header: allocator, element count, stride, record and spare link.
struct BSTScrapSet_hknpBodyId {
    void* Map_pScrapHeap;       // +0x00
    uint32_t Map_uiActiveEntry;        // +0x08
    uint32_t Map_uiAllocatedSize;       // +0x0c
    BSTBTreePolicy_Node* Map_pRoot;   // +0x10
    void* Map_pAvailNodes;           // +0x18
};

// src: reasoned name — constructs a collection with one freshly allocated record.
BSTScrapSet_hknpBodyId* ConstructCollection(BSTScrapSet_hknpBodyId* self) {
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->Map_uiAllocatedSize = 8;
    self->Map_uiActiveEntry = 0;
    self->Map_pRoot = nullptr;
    self->Map_pAvailNodes = nullptr;
    BSTBTreePolicy_Node* record = static_cast<BSTBTreePolicy_Node*>(BSTObjectArenaScrapAlloc_Allocate(self, 0x80));
    record->uiUsedEntries = 0;
    record->handle = 0;
    self->Map_pRoot = record;
    return self;
}
}   // namespace ns_BSTScrapSet_hknpBodyId_ctor_bhkUtilFunctions

// @f4 0x141d93520
namespace ns_CombinedData_ctor {
struct CombinedData;

struct CombinedData
{
    void* m0;
    uint32_t Geometry_m_memSizeAndRefCount;
    uint32_t mc;
    void* m10;
    uint32_t Geometry_m_vertices_m_size;
    uint32_t Geometry_m_vertices_m_capacityAndFlags;
    void* m20;
    uint32_t Geometry_m_triangles_m_size;
    uint32_t Geometry_m_triangles_m_capacityAndFlags;
    void* ConvexShapesA_m_data;
    uint32_t ConvexShapesA_m_size;
    uint32_t ConvexShapesA_m_capacityAndFlags;
    uint32_t m40;
    uint32_t m44;
    uint32_t m48;
    uint32_t MaterialMap_uiSize;
    uint32_t MaterialMap_uiFree;
    uint32_t MaterialMap_uiLastFree;
    void* MaterialMap_pTerminator;
    void* m60;
    void* MaterialMap_pTable;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char hkGeometry_vftable[];
extern char BSTScatterTableKernel_deadbeef_MaterialData[];
extern uint8_t MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

CombinedData* CombinedData_ctor(CombinedData* apArg1)
{
    uint32_t zero = 0;
    apArg1->Geometry_m_memSizeAndRefCount = 0xffff0001;
    (&apArg1->m0)[0] = hkGeometry_vftable;
    (&apArg1->m10)[0] = (void*)zero;
    zero = 0;
    (&apArg1->Geometry_m_vertices_m_size)[0] = zero;
    apArg1->Geometry_m_vertices_m_capacityAndFlags = 0x80000000;
    (&apArg1->m20)[0] = (void*)zero;
    (&apArg1->Geometry_m_triangles_m_size)[0] = zero;
    auto t1 = apArg1->Geometry_m_triangles_m_capacityAndFlags;
    (*(decltype(t1)*)(0x2c + (char*)apArg1)) = 0x80000000;
    (&apArg1->ConvexShapesA_m_data)[0] = (void*)zero;
    (&apArg1->ConvexShapesA_m_size)[0] = zero;
    apArg1->ConvexShapesA_m_capacityAndFlags = 0x80000000;
    (&apArg1->MaterialMap_uiSize)[0] = zero;
    (&apArg1->MaterialMap_uiFree)[0] = zero;
    (&apArg1->MaterialMap_uiLastFree)[0] = zero;
    (&apArg1->MaterialMap_pTerminator)[0] = BSTScatterTableKernel_deadbeef_MaterialData;
    if (2 != MemoryManager_Instance_uiinitFence)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    auto* fieldPtr1 = &apArg1->m60;
    (fieldPtr1)[0] = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    (&apArg1->MaterialMap_pTable)[0] = (void*)zero;
    return apArg1;
}
}   // namespace ns_CombinedData_ctor

// @f4 0x141d93640  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeCinfo.h:143
// src: PC_PDB_2019 0x141d93640

struct hknpShapeInstance;

class hknpCompressedMeshShapeCinfo {
public:
    hknpCompressedMeshShapeCinfo();
    virtual ~hknpCompressedMeshShapeCinfo() {}
    char m_base[0x30];
};

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo {
public:
    hknpDefaultCompressedMeshShapeCinfo(const hkGeometry* geometry, const hknpShapeInstance* convexShapes, int numConvexShapes);
    virtual ~hknpDefaultCompressedMeshShapeCinfo() {}
    const hkGeometry* m_geometry;
    const hknpShapeInstance* m_convexShapes;
    int m_numConvexShapes;
};

hknpDefaultCompressedMeshShapeCinfo::hknpDefaultCompressedMeshShapeCinfo(const hkGeometry* geometry, const hknpShapeInstance* convexShapes, int numConvexShapes)
    : hknpCompressedMeshShapeCinfo()
{
    m_geometry = geometry;
    m_convexShapes = convexShapes;
    m_numConvexShapes = numConvexShapes;
}

// @f4 0x141d936a0  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.inl:27
namespace ns_hknpShapeInstance_ctor_hknpShape {
// src: PC_PDB_2019 0x141d936a0
// Constructs an hknpShapeInstance with identity defaults, then applies shape and transform.



struct hkRotationf
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;

extern void hkString_memSet(void* dst, int value, int size);

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    uint16_t m_shapeTag;
    uint16_t m_destructionTag;
    uint8_t m_padding[30];

    void setShape(const hknpShape* shape);
    void setTransform(const hkTransformf& transform);

    hknpShapeInstance(const hknpShape* shape, const hkTransformf& transform);
};

hknpShapeInstance::hknpShapeInstance(const hknpShape* shape, const hkTransformf& transform)
{
    __m128 col0 = g_vectorfConstants_29_m128_f32_0;
    __m128 col1 = g_vectorfConstants_30_m128_f32_0;
    __m128 col2 = g_vectorfConstants_31_m128_f32_0;
    __m128 trans = g_vectorfConstants_32_m128_f32_0;
    m_transform.m_rotation.m_col0.m_quad = col0;
    m_transform.m_rotation.m_col1.m_quad = col1;
    m_transform.m_rotation.m_col2.m_quad = col2;
    m_transform.m_translation.m_quad = trans;
    _mm_store_ps(m_scale.m_quad.m128_f32, g_vectorfConstants_3_m128_f32_0);
    m_shape = 0;
    m_shapeTag = 0xffff;
    m_destructionTag = 0xffff;
    m_transform.m_rotation.m_col0.m_quad.m128_u32[3] = 0x3f000040;
    hkString_memSet(m_padding, 0, sizeof(m_padding));
    setShape(shape);
    setTransform(transform);
}
}   // namespace ns_hknpShapeInstance_ctor_hknpShape

// @f4 0x141d93740
namespace ns_BSScrapArray_bhkPhysicsSystem_dtor {
struct BSScrapArray_bhkPhysicsSystem_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_bhkPhysicsSystem_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_bhkPhysicsSystem_ptr* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_bhkPhysicsSystem_ptr::BSScrapArray_bhkPhysicsSystem_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_bhkPhysicsSystem_dtor

// @f4 0x141d93770
namespace ns_BSScrapArray_AVLevel_dtor {
struct AllocatorArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_AVLevel_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_AVLevel_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_AVLevel_dtor

// @f4 0x141d937a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_dtor {
struct BSTArray_bhkPhysicsSystem_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_bhkPhysicsSystem_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_bhkPhysicsSystem_ptr_BSScrapArrayAllocator::BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_dtor

// @f4 0x141d937d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_AVLevel_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_AVLevel_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_dtor

// @f4 0x141d93840  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_MaterialData {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_MaterialData(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_MaterialData(Table* table)
{
    Entry* entry = table->pTable;
    if (entry) {
        uint32_t remaining = table->uiSize;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_MaterialData(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = 0;
        table->uiLastFree = 0;
        return;
    }
    table->uiSize = 0;
    table->uiFree = 0;
    table->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_MaterialData

// @f4 0x141d93930
namespace ns_CombinedData_dtor {
struct hknpShape {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    union {
        uint32_t m_memSizeAndRefCount;
        struct CountHalves {
            uint16_t lowCount;
            uint16_t flag;
        } halves;
    };
};

struct SubObject {
    uint64_t unk00;
};

struct hknpShapeInstance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    hknpShape* m_shape;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct CombinedData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    hknpShapeInstance* data;
    uint32_t size;
    uint32_t capacity;
    uint64_t unk40;
    SubObject sub;
};

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void BSTScatterTableBase_dtor_MaterialData(SubObject* sub, void* arg);
void hkGeometry_dtor(CombinedData* container);

void CombinedData_dtor(CombinedData* container, void* arg)
{
    BSTScatterTableBase_dtor_MaterialData(&container->sub, arg);

    int index = (int)container->size - 1;
    hknpShapeInstance* data = container->data;
    for (; index >= 0; --index) {
        hknpShape* object = data[index].m_shape;
        if (object != 0 && object->halves.flag != 0) {
            uint32_t newCount;
            for (;;) {
                uint32_t count = object->m_memSizeAndRefCount;
                newCount = (((count - 1) ^ count) & 0xffff) ^ count;
                if (_InterlockedCompareExchange((long*)&object->m_memSizeAndRefCount, (long)newCount, (long)count) == (long)count)
                    break;
            }
            if ((uint16_t)newCount == 0)
                object->deleteThisReferencedObject();
        }
        data[index].m_shape = 0;
    }

    uint32_t capacity = container->capacity;
    container->size = 0;
    if ((int)capacity >= 0)
        GlobalAllocator()->bufFree(container->data, (capacity & 0x3fffffff) * 128);
    container->data = 0;
    container->capacity = 0x80000000;
    return hkGeometry_dtor(container);
}
}   // namespace ns_CombinedData_dtor

// @f4 0x141d93a60  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.h:53
namespace ns_hknpCompressedMeshShape_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpCompressedMeshShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpCompressedMeshShape_operator_new

// @f4 0x141d93a90  Havok/physics/physics/collide/shape/decorator/masked/hknpMaskedShape.h:27
namespace ns_hknpMaskedShape_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpMaskedShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpMaskedShape_operator_new

// @f4 0x141d93ac0  Havok/physics/physics/collide/shape/composite/compound/static/hknpStaticCompoundShape.h:29
namespace ns_hknpStaticCompoundShape_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpStaticCompoundShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpStaticCompoundShape_operator_new

// @f4 0x141d93af0  Havok/physics/custom/collide/shape/material/hknpBSMaterial.h:20
namespace ns_hknpBSMaterial_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpBSMaterial_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpBSMaterial_operator_delete

// @f4 0x141d93b40  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeCinfo.h:24
namespace ns_hknpCompressedMeshShapeCinfo_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCompressedMeshShapeCinfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x38);
    }
}
}   // namespace ns_hknpCompressedMeshShapeCinfo_operator_delete

// @f4 0x141d93b80  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeCinfo.h:138
namespace ns_hknpDefaultCompressedMeshShapeCinfo_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpDefaultCompressedMeshShapeCinfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x50);
    }
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_operator_delete

// @f4 0x141d93cb0  bshavok/bhkUtilFunctions.cpp:1131
extern "C" void* bhkNPCollisionObject_GetbhkNPCollisionObject(void* self);
extern "C" float bhkNPCollisionObject_GetMass(void* self);
extern "C" bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(void* self);
extern "C" void bhkNPCollisionObject_SetMass(void* self, float value);

extern "C" int ScaleDynamicMassFunctor_operator_call(float* self, void* apObject)
{
    void* pco = bhkNPCollisionObject_GetbhkNPCollisionObject(apObject);
    float value = bhkNPCollisionObject_GetMass(pco);
    bool flag = bhkNPCollisionObject_IsBodyStaticOrKeyframed(pco);
    if (!flag && value > 0.0f) {
        value = value * *self;
        bhkNPCollisionObject_SetMass(pco, value);
    }
    return BSVisit::Continue;
}

// @f4 0x141d93d10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MaterialData {
struct BSTScatterTableEntry { char pad00[0x10]; BSTScatterTableEntry* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_MaterialData(BSTScatterTableEntry* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MaterialData

// @f4 0x141d93d60
namespace ns_hknpBSMaterial_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpBSMaterial_scalar_deleting_dtor

// @f4 0x141d93dc0
namespace ns_hknpCompressedMeshShapeCinfo_scalar_deleting_dtor {
extern uint8_t hknpCompressedMeshShapeCinfo_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpCompressedMeshShapeCinfo_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpCompressedMeshShapeCinfo_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    (*(hkMemoryAllocator **)(value1 + 0x58))->blockFree((void *)argument1, 0x38);
  }
  return argument1;
}
}   // namespace ns_hknpCompressedMeshShapeCinfo_scalar_deleting_dtor

// @f4 0x141d93e00
namespace ns_hknpDefaultCompressedMeshShapeCinfo_scalar_deleting_dtor {
extern uint8_t hknpCompressedMeshShapeCinfo_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpDefaultCompressedMeshShapeCinfo_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpCompressedMeshShapeCinfo_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    (*(hkMemoryAllocator **)(value1 + 0x58))->blockFree((void *)argument1, 0x50);
  }
  return argument1;
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_scalar_deleting_dtor

// @f4 0x141d93e40  bscore/BSTArray.inl:584
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Add {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(&size);
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return this->data[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t iindex = AddUninitialized();
        if (iindex != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[iindex]) T(aValue);
        }
        return iindex;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&this->data[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = this->data + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

class bhkPhysicsSystem;

// src: PC_PDB_2019 0x141d93e40
template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Add

// @f4 0x141d93ea0  bscore/BSTObjectArena.h:185
extern uint64_t BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve(void);

int BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Add(int64_t self,uint64_t *amValue)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *amValue;
  }
  return *(int *)(self + 0x38) + -1;
}

// @f4 0x141d949a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_AddUninitialized {

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_AddUninitialized(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141d94a40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Clear {
struct BSTArray_bhkPhysicsSystem_ptr_BSScrapArrayAllocator;

struct BSTArray_bhkPhysicsSystem_ptr_BSScrapArrayAllocator
{
    uint8_t pad0[0x8];
    void* pBuffer; // +0x8
    uint8_t pad10[0x8];
    int iSize; // +0x18
};

void BSScrapArrayAllocator_Deallocate(BSTArray_bhkPhysicsSystem_ptr_BSScrapArrayAllocator*, unsigned char);

void BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Clear(BSTArray_bhkPhysicsSystem_ptr_BSScrapArrayAllocator* apArg1, unsigned char abFreeMemory)
{
    if (apArg1->pBuffer != 0)
    {
        if (abFreeMemory != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1, abFreeMemory);
        }
        apArg1->iSize = 0;
    }
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Clear

// @f4 0x141d94a70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* pBuffer; // +0x8
    uint8_t pad10[0x8];
    int iSize; // +0x18
};

void BSScrapArrayAllocator_Deallocate(Object*, unsigned char);

void BSTArray_AVLevel_BSScrapArrayAllocator_Clear(Object* apArg1, unsigned char abFreeMemory)
{
    if (apArg1->pBuffer != 0)
    {
        if (abFreeMemory != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1, abFreeMemory);
        }
        apArg1->iSize = 0;
    }
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Clear

// @f4 0x141d94b50  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2 {
// src: PC_PDB_2019 0x141d94b50

namespace {
class MaterialData {
public:
    unsigned int a;
    unsigned int b;
};
}

typedef struct {} BSTScatterTableDefaultKVStorage;

template <class T> struct BSTScatterTableDefaultHashPolicy {};


template <class Key, class Hash, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Hash hash;
    unsigned short pad;
    BSTScatterTableEntry* next;
};

template <class Key, class Val, class Storage, class Policy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Val, Storage> EntryType;
};

template <class Traits, unsigned int N>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    unsigned int pad0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue, MaterialData const& aKey) const;
};

typedef BSTScatterTableTraits<MaterialData, unsigned short, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<MaterialData>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, BSTScatterTableDefaultKVStorage> >, 8> Traits8;
typedef BSTScatterTableKernel<Traits8, 8> Kernel8;

Kernel8::Entry const* Kernel8::GetAt(Entry const* apTable, unsigned int aHashValue, MaterialData const& aKey) const
{
    Entry const* presult = 0;
    if (apTable) {
        unsigned int idx = aHashValue & (uiSize - 1);
        Entry const* pentry = apTable + idx;
        if (pentry && pentry->next) {
            do {
                if (pentry->key.a == aKey.a && pentry->key.b == aKey.b) { presult = pentry; break; }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2

// @f4 0x141d94bc0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_MaterialData {
// BSTScatterTableBase<BSTScatterTableTraits<`anonymous namespace'::MaterialData,unsigned short,...> >::GetAtImpl
// src: PC_PDB_2019 0x141d94bc0
namespace BSCRC32 { void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiStart); }

struct MaterialData
{
    unsigned int FilterInfo;
    unsigned int MaterialCRC;
    bool operator==(const MaterialData& rhs) const { return FilterInfo == rhs.FilterInfo && MaterialCRC == rhs.MaterialCRC; }
};

struct Entry
{
    MaterialData key;
    unsigned short value;
    Entry* pNext;
};

struct ScatterTable
{
    unsigned int uiPad00;
    unsigned int uiCapacity;    // +0x04
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel; // +0x10
    void* pAllocator;
    Entry* pEntries;  // +0x20

    unsigned int CalculateHash(const MaterialData& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *(const unsigned __int64*)&aKey, 0);
        return uiHash;
    }
    __forceinline Entry* FindEntry(const MaterialData& aKey) const
    {
        unsigned int uiHash = CalculateHash(aKey);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                for (;;)
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry || pEntry == pSentinel)
                        break;
                }
            }
        }
        return pFound;
    }
    bool BSTScatterTableBase_GetAtImpl_MaterialData(const MaterialData& aKey, unsigned short& aValue) const;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_MaterialData(const MaterialData& aKey, unsigned short& aValue) const
{
    Entry* pEntry = FindEntry(aKey);
    bool bFound = pEntry != 0;
    if (bFound)
        aValue = pEntry->value;
    return bFound;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MaterialData

// @f4 0x141d94c70  bshavok/bhkUtilFunctions.cpp:1547
namespace ns_CombinedData_GetMaterialIndex {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

namespace
{
    // src: PC_PDB_2019 (MaterialData: the two ids a combined material is keyed by; names assumed)
    struct MaterialData
    {
        unsigned int uiMaterialID;   // 0x0
        unsigned int uiTextureID;    // 0x4

        bool operator==(const MaterialData& arOther) const { return uiMaterialID == arOther.uiMaterialID && uiTextureID == arOther.uiTextureID; }
    };

    // src: PC_PDB_2019 (BSTScatterTable<MaterialData, unsigned short>: the capacity at 0x4, the free count at 0x8, the
    // end marker at 0x10, the entries at 0x20)
    class MaterialIndexMap
    {
    public:
        struct Entry
        {
            MaterialData kKey;        // 0x00
            unsigned short usValue;   // 0x08
            Entry* pNext;             // 0x10
        };

        struct NoOpPreviousValueFunctor
        {
        };

        static unsigned int CalculateHash(const MaterialData& arKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
            return uiHash;
        }

        const Entry* Find(const MaterialData& arKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                    do
                    {
                        if (pEntry->kKey == arKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
            }
            return pFound;
        }

        bool GetAt(const MaterialData& arKey, unsigned short& arusValue) const
        {
            const Entry* pEntry = Find(arKey, CalculateHash(arKey));
            const bool bFound = pEntry != 0;
            if (bFound)
                arusValue = pEntry->usValue;
            return bFound;
        }

        unsigned int GetSize() const { return uiCapacity - uiFree; }

        bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(Entry* apEntries, unsigned int auiHash, const MaterialData& arKey, const unsigned short& arusValue,
                           NoOpPreviousValueFunctor& arFunctor);   // SetAt
        void BSTScatterTableBase_Rehash_MaterialData();                                      // Rehash

        bool Insert(const MaterialData& arKey, const unsigned short& arusValue)
        {
            const unsigned int uiHash = CalculateHash(arKey);
            NoOpPreviousValueFunctor kNoOp;
            bool bInserted;
            while (!(bInserted = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(pEntries, uiHash, arKey, arusValue, kNoOp)))
                BSTScatterTableBase_Rehash_MaterialData();
            return bInserted;
        }

        unsigned int uiPad00;
        unsigned int uiCapacity;   // 0x04
        unsigned int uiFree;       // 0x08
        unsigned int uiLastFree;   // 0x0c
        Entry* pEndMarker;         // 0x10
        void* pAllocator;          // 0x18
        Entry* pEntries;           // 0x20
    };

    // src: PC_PDB_2019 (CombinedData: the material indices at 0x48)
    class CombinedData
    {
    public:
        unsigned short GetMaterialIndex(const MaterialData& arMaterial);

        char cData00[0x48];
        MaterialIndexMap kMaterialIndices;   // 0x48
    };
}

// The index of a material in the combined data, adding it at the end when it is new.
// src: PC_PDB_2019 0x141d94c70
unsigned short CombinedData::GetMaterialIndex(const MaterialData& arMaterial)
{
    unsigned short usIndex;
    if (!kMaterialIndices.GetAt(arMaterial, usIndex))
    {
        usIndex = static_cast<unsigned short>(kMaterialIndices.GetSize());
        const unsigned short materialIndex = usIndex;
        kMaterialIndices.Insert(arMaterial, materialIndex);
    }
    return usIndex;
}
}   // namespace ns_CombinedData_GetMaterialIndex

// @f4 0x141d94da0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_MaterialData {
// src: PC_PDB_2019 0x141d94da0
// BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short,
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>,
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short,
// BSTScatterTableDefaultKVStorage> >, 8> >::GetNewEntry
//
// Take the next free slot of a Havok material scatter table: walk the slot
// array backwards from the last slot taken and return the first slot whose
// link is empty, or null when the table reports no free slot.

// Key of the material table: an 8-byte material identifier.
struct MaterialData
{
    unsigned __int64 unk00;    // 0x00
};

// One slot: its key and mapped value first, then the link that keeps the
// bucket chain; a zero link marks a slot that was never used or was freed.
struct LocalBSTScatterTableEntry
{
    MaterialData            Key;     // 0x00
    unsigned short                    Value;   // 0x08
    LocalBSTScatterTableEntry*   pNext;    // 0x10  null while the slot is free
};

struct MaterialScatterTableKernel
{
    unsigned int                       unk00;          // 0x00
    unsigned int                       uiSize;         // 0x04  slot count, a power of two
    unsigned int                       uiFree;         // 0x08  free slot count
    unsigned int                       uiLastFree;     // 0x0c  last slot taken
    LocalBSTScatterTableEntry*    pTerminator;    // 0x10

    LocalBSTScatterTableEntry* GetNewEntry(LocalBSTScatterTableEntry* apTable);
};

LocalBSTScatterTableEntry* MaterialScatterTableKernel::GetNewEntry(LocalBSTScatterTableEntry* apTable)
{
    LocalBSTScatterTableEntry* presult = 0;
    if (uiFree)
    {
        unsigned int uiMask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & uiMask;
            if (apTable[uiLastFree].pNext == 0)
                presult = &apTable[uiLastFree];
        }
        while (presult == 0);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MaterialData

// @f4 0x141d94e20  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_MaterialData_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_MaterialData_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_MaterialData_Hash

// @f4 0x141d94e90  bscore/BSTArray.inl:1486
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_InitialReserve {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void*, void*, int, int);

void BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_InitialReserve(Object* apArg1, int aiReserveSize)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_InitialReserve(&apArg1->m18, &tmp, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_InitialReserve

// @f4 0x141d94ed0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InitialReserve {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void*, void*, int, int);

void BSTArray_AVLevel_BSScrapArrayAllocator_InitialReserve(Object* apArg1, int aiReserveSize)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_InitialReserve(&apArg1->m18, &tmp, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InitialReserve

// @f4 0x141d94f10  bscore/BSTArray.inl:1495
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InitialSetup {
// The array of AVLevel records that the Havok utilities build up, and the
// scrap-heap allocator it uses.

class ScrapHeap;


namespace
{
// One AVLevel record: the four values of one level.
struct AVLevel
{
    float Min;
    float Max;
    float Step;
    float Scale;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

// The array base's reserve entry; not part of the shared header yet.
bool BSTArrayBase_InitialReserve(BSTArrayBase* pBase, const BSTArrayBase::IAllocatorFunctor& functor,
                   unsigned int maxCount, unsigned int itemSize);

// src: PC_PDB_2019 0x141d94f10
bool BSTArray<AVLevel, BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize,
                                                            unsigned int aiInitialSize)
{
    size = 0;

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    bool bResult = BSTArrayBase_InitialReserve(this, kFunctor,
                                 aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize,
                                 sizeof(AVLevel));
    if (bResult && aiInitialSize)
        size = aiInitialSize;
    return bResult;
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InitialSetup

// @f4 0x141d94f90  bscore/BSTArray.inl:745
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Insert {
struct AVLevel
{
    void* pObj;
    void* second;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    AVLevel* data;
    uint32_t capacity;
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;
    bool Insert(uint32_t aiIndex, const AVLevel& aValue);
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool ScrapArray::Insert(uint32_t aiIndex, const AVLevel& aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool inserted = BSTArrayBase_InsertUninitialized(&base, functor, data, capacity, aiIndex, sizeof(AVLevel));
    if (inserted)
        new (data + aiIndex) AVLevel(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Insert

// @f4 0x141d95010  bscore/BSTArray.inl:1024
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InsertUninitialized {
struct ArrayStorage
{
    uint8_t pad0[0x8];
    void* data;
    uint32_t capacity;
    uint8_t pad14[0x4];
    uint8_t elements;
};

struct Functor
{
    void* vtable;
    void* allocator;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BSTArrayBase_InsertUninitialized(void*, void*, void*, uint32_t, uint32_t, uint32_t);

bool BSTArray_AVLevel_BSScrapArrayAllocator_InsertUninitialized(void* storage, uint32_t aiIndex)
{
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    Functor functor;
    uint32_t capacity = array->capacity;
    void* data = array->data;
    functor.allocator = storage;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    return BSTArrayBase_InsertUninitialized(&array->elements, &functor, data, capacity, aiIndex, 0x10);
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InsertUninitialized

// @f4 0x141d95050  bscore/BSTScatterTable.h:148
// Empty stub: returns immediately without touching any state.
void BSTScatterTableKernel_NoOpFunctor_MaterialData() {
}

// @f4 0x141d95060  bscore/BSTScatterTable.h:1615
// src: PC_PDB_2019 0x141d95060
struct BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey
{
    BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey();
};

BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey::BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey()
{
}

// @f4 0x141d95070  bscore/BSTScatterTable.h:77
// src: PC_PDB_2019 0x141d95070  `anonymous namespace'::MaterialData const& BSTScatterTableEntry<`anonymous namespace'::MaterialData,unsigned short,BSTScatterTableDefaultKVStorage>::QKey() const
struct BSTScatterTableEntry_QKey_MaterialData
{
    BSTScatterTableEntry_QKey_MaterialData();
};

BSTScatterTableEntry_QKey_MaterialData::BSTScatterTableEntry_QKey_MaterialData()
{
}

// @f4 0x141d95080  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_BSTBTreePolicy {
// src: PC_PDB_2019 0x141d95080
struct BSTHashMapBase
{
    void** pScrapHeap;              // 0x00
    int uiActiveEntry;                 // 0x08
    int BSTHashMapBase_QSize_BSTBTreePolicy() const;
};

int BSTHashMapBase::BSTHashMapBase_QSize_BSTBTreePolicy() const
{
    return uiActiveEntry;
}
}   // namespace ns_BSTHashMapBase_QSize_BSTBTreePolicy

// @f4 0x141d95090  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_MaterialData {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTHashMapBase_QSize_MaterialData(const Record* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTHashMapBase_QSize_MaterialData

// @f4 0x141d950a0  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_QSize {
// src: PC_PDB_2019 0x141d950a0
struct BSTObjectArena_hknpBody_ptr_BSTObjectArenaScrapAlloc_32
{
    uint8_t pad0[0x38];   // 0x00
    int Size;                // 0x38
    int get() const;
};

int BSTObjectArena_hknpBody_ptr_BSTObjectArenaScrapAlloc_32::get() const
{
    return Size;
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x141d950b0  bscore/bstscrapset.h:78
namespace ns_BSTScrapSet_unsigned_int_QSize {
// src: PC_PDB_2019 0x141d950b0  unsigned int BSTScrapSet<unsigned int>::QSize() const
struct BSTScrapSet_unsigned_int
{
    void** Map_pScrapHeap;              // 0x00
    int Map_uiActiveEntry;                 // 0x08
    int BSTScrapSet_unsigned_int_QSize() const;
};

int BSTScrapSet_unsigned_int::BSTScrapSet_unsigned_int_QSize() const
{
    return Map_uiActiveEntry;
}
}   // namespace ns_BSTScrapSet_unsigned_int_QSize

// @f4 0x141d950c0  bscore/bstbtree.h:406
namespace ns_BSTBTreePolicy_QSizeImpl {
// src: PC_PDB_2019 0x141d950c0  unsigned int BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::QSizeImpl() const
struct BSTBTreePolicy
{
    void** pScrapHeap;              // 0x00
    int uiActiveEntry;                 // 0x08
    int BSTBTreePolicy_QSizeImpl() const;
};

int BSTBTreePolicy::BSTBTreePolicy_QSizeImpl() const
{
    return uiActiveEntry;
}
}   // namespace ns_BSTBTreePolicy_QSizeImpl

// @f4 0x141d950d0  bscore/BSTScatterTable.h:1243
struct Unk {
    int unk00;
    int uiSize;
    int uiFree;
};

int BSTScatterTableBase_QSizeImpl_MaterialData(Unk* self) {
    return self->uiSize - self->uiFree;
}

// @f4 0x141d950e0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_MaterialData {
extern unsigned char BSTScatterTableKernel_deadbeef_MaterialData[];

void* BSTScatterTableKernel_QTerminatorAddr_MaterialData()
{
    return BSTScatterTableKernel_deadbeef_MaterialData;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_MaterialData

// @f4 0x141d950f0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QValue {
namespace {
struct MaterialData {
    uint64_t uiKey;
};
}

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;       // 00
    Value value;   // 08
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value> {
    const Value& QValue() const;
    BSTScatterTableEntry* pNext;   // 10
};

// src: PC_PDB_2019 0x141d950f0
template <>
const uint16_t& BSTScatterTableEntry<MaterialData, uint16_t, BSTScatterTableDefaultKVStorage>::QValue() const {
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QValue

// @f4 0x141d95100  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_MaterialData {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* BSTScatterTableEntry_QValue_MaterialData(Object* object)
{
    return &object->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_MaterialData

// @f4 0x141d95110  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_MaterialData {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* pNext;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t uiSize;           // +0x04 count
    uint32_t uiFree;           // +0x08
    uint32_t uiLastFree;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* pThreadScrapHeap;              // +0x18 allocator context
    Node* pTable;     // +0x20 data

    void BSTScatterTableBase_Rehash_MaterialData();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_MaterialData()
{
    uint32_t count = uiSize;
    Node* poldTable = pTable;
    uint32_t uinewsize = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(pThreadScrapHeap, (uint64_t)uinewsize * sizeof(Node), 16);
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = data;
    uiLastFree = uinewsize;
    if (data) {
        Node* q = data;
        for (uint32_t i = uinewsize; i != 0; --i) {
            q->pNext = 0;
            ++q;
        }
    }
    if (poldTable) {
        Node* pentry = poldTable;
        uint32_t uioldsize = count;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(this, pTable, h, pentry);
            }
            ++pentry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_MaterialData

// @f4 0x141d951f0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve {


template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char cBuffer[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141d951f0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* presult = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return presult;
}

template class BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x141d95290  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2 {
class BSTScatterTable {
public:
    struct Entry {
        uint64_t Key;
        uint64_t value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_MaterialData(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_MaterialData(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
            Entry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(Entry), apEntry, sizeof(Entry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(Entry), phead, sizeof(Entry));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
                phead->pNext = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2

// @f4 0x141d953e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t Key;
        uint64_t value;
        Entry* pNext;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_MaterialData();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* pTable;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(const uint64_t& aKey, const uint64_t& aValue)
{
    uint32_t hash = HashKey(aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(pTable, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_MaterialData();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2

// @f4 0x141d954a0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpBSMaterial_expandOne {
extern unsigned char hknpBSMaterial_vftable[];

class hkReferencedObject_d954a0
{
public:
    void* vtable;
    unsigned int m_memSizeAndRefCount;
    uint8_t pad0c[0x4];
};

class hknpBSMaterial : public hkReferencedObject_d954a0
{
public:
    unsigned int m_uiFilterInfo;
    unsigned int m_uiMaterialCRC;
};


template <class T>
class hkArrayBase
{
public:
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);

// src: PC_PDB_2019 0x141d954a0
hknpBSMaterial& hkArrayBase<hknpBSMaterial>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, this, sizeof(hknpBSMaterial));
    }
    if (&m_data[m_size] != 0)
    {
        hknpBSMaterial* material = &m_data[m_size];
        material->m_memSizeAndRefCount = 0xffff0001;
        material->vtable = hknpBSMaterial_vftable;
        material->m_uiFilterInfo = 0;
        material->m_uiMaterialCRC = 0;
    }
    hknpBSMaterial* added = &m_data[m_size];
    m_size = m_size + 1;
    return *added;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_expandOne

// @f4 0x141d95510  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpShapeInstance_pushBack {
struct hkArrayBase_hknpShapeInstance
{
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* lock, hkArrayBase_hknpShapeInstance* array, int itemSize);
void hknpShapeInstance_ctor_hknpCompoundShape(void* dest, const void* src);

void hkArrayBase_hknpShapeInstance_pushBack(hkArrayBase_hknpShapeInstance* array, void* alloc, const void* t)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x80);

    char* slot = (char*)array->m_data + ((int64_t)array->m_size << 7);
    if (slot != 0)
        hknpShapeInstance_ctor_hknpCompoundShape(slot, t);

    array->m_size++;
}
}   // namespace ns_hkArrayBase_hknpShapeInstance_pushBack

// @f4 0x141d95570  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpBSMaterial_reserve {
struct hkArrayBase_hknpBSMaterial
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, hkArrayBase_hknpBSMaterial* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpBSMaterial_reserve(hkArrayBase_hknpBSMaterial* table, HashSlot* slot, void* alloc, int n)
{
    const int capacity = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_reserve

// @f4 0x141d955c0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpBSMaterial_setSize {
// src: PDB 1.10.155
class hknpBSMaterial : public hkReferencedObject
{
public:
	unsigned int m_uiFilterInfo;
	unsigned int m_uiMaterialCRC;

	hknpBSMaterial() : m_uiFilterInfo(0), m_uiMaterialCRC(0) {}
};

class MaterialArray : public hkArrayBase<hknpBSMaterial>
{
public:
	// src: PC_PDB_2019 0x141d955c0
	void hkArrayBase_hknpBSMaterial_setSize(hkMemoryAllocator& alloc, int n);
};

void MaterialArray::hkArrayBase_hknpBSMaterial_setSize(hkMemoryAllocator& alloc, int n)
{
	_reserve(alloc, n);
	hkArrayUtil::destruct(m_data + n, m_size - n, hkTrait::IsPodType<hknpBSMaterial>::type());
	hkArrayUtil::construct(m_data + m_size, n - m_size, hkTrait::IsPodType<hknpBSMaterial>::type());
	m_size = n;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_setSize

// @f4 0x141d957b0  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeCinfo.h:61
namespace ns_hknpCompressedMeshShapeCinfo_getConvexShapeTag {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hknpCompressedMeshShapeCinfo_getConvexShapeTag();
};

int BGSActionData::hknpCompressedMeshShapeCinfo_getConvexShapeTag() {
    return 0;
}
}   // namespace ns_hknpCompressedMeshShapeCinfo_getConvexShapeTag

// @f4 0x141d957c0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hknpBSMaterial_getSize {
// src: PC_PDB_2019 0x141d957c0  int hkArrayBase<hknpBSMaterial>::getSize() const
struct hkArrayBase
{
    void** m_data;              // 0x00
    int m_size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return m_size;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_getSize

// @f4 0x141d957d0  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeCinfo.h:47
namespace ns_hknpCompressedMeshShapeCinfo_getTriangleShapeTag {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hknpCompressedMeshShapeCinfo_getTriangleShapeTag();
};

int BGSActionData::hknpCompressedMeshShapeCinfo_getTriangleShapeTag() {
    return 0;
}
}   // namespace ns_hknpCompressedMeshShapeCinfo_getTriangleShapeTag

// @f4 0x141d957e0  Havok/common/base/container/array/hkarray.inl:59
namespace ns_hkArrayBase_hkGeometry_Triangle_isEmpty {
// A one-byte yes/no result returned by value.
struct BoolResult
{
	bool m_value;  // 00
};

// An object holding a 32-bit count at +8.
struct hkArrayBase_hkGeometry_Triangle
{
	void* m_data;
	unsigned int m_size;  // 08

	BoolResult hkArrayBase_hkGeometry_Triangle_isEmpty() const;
};

// Returns whether the count is zero.
BoolResult hkArrayBase_hkGeometry_Triangle::hkArrayBase_hkGeometry_Triangle_isEmpty() const
{
	BoolResult result;
	result.m_value = m_size == 0;
	return result;
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_isEmpty

// @f4 0x141d957f0  Havok/geometry/internal/types/hkcdRay.h:136
// Stand-in for the object whose first dword is a flags word.
class FlagObject {
public:
    int m_value;
    int hkcdRayCastResult_isInsideHit();
};

// Returns the flags word masked with bit 2 (value 4).
int FlagObject::hkcdRayCastResult_isInsideHit()
{
    return m_value & 4;
}

// @f4 0x141d95800  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_pushBack {
struct HavokAllocator;
struct HavokReferencedObject;

struct hknpShapeInstance
{
    __m128 m_transform_m_rotation_m_col0;
    __m128 m_transform_m_rotation_m_col1;
    __m128 m_transform_m_rotation_m_col2;
    __m128 m_transform_m_translation;
    __m128 m_scale;
    HavokReferencedObject* m_shape;
    std::aligned_storage<0x28, 8>::type shapeState;
};

struct hkArray_hknpShapeInstance
{
    hknpShapeInstance* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(HavokAllocator* allocator, hkArray_hknpShapeInstance* array, int32_t entrySize);
void hknpShapeInstance_ctor_hknpCompoundShape(hknpShapeInstance* destination, const hknpShapeInstance& source);

void hkArray_hknpShapeInstance_hkContainerHeapAllocator_pushBack(hkArray_hknpShapeInstance* array, const hknpShapeInstance& e)
{
    if (static_cast<uint32_t>(array->m_size) == (array->m_capacityAndFlags & 0x3fffffffu))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(hknpShapeInstance));

    hknpShapeInstance* destination = array->m_data + array->m_size;
    if (destination)
        hknpShapeInstance_ctor_hknpCompoundShape(destination, e);
    ++array->m_size;
}
}   // namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_pushBack

// @f4 0x142af7aa0  bshavok/bhkUtilFunctions.cpp:242
class BSFixedString;

extern BSFixedString bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC();

// src: The initializer's string literal supplies the name.
void InitializeNPCFixedString()
{
    BSFixedString_ctor_char(&bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC, "NPC");
    atexit_atonexit(atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC);
}

// @f4 0x142af7ad0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkUtilFunctions {
extern float fHk2BSScaleSC_bhkUtilFunctions;
extern float fBS2HkScaleSC_bhkUtilFunctions;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkUtilFunctions()
{
    fBS2HkScaleSC_bhkUtilFunctions = 1.0f / fHk2BSScaleSC_bhkUtilFunctions;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkUtilFunctions

// @f4 0x142af7af0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_bhkUtilFunctions;
extern float vBS2HkScaleSC_bhkUtilFunctions;
extern float vBS2HkScaleSC_m128_f32_1_bhkUtilFunctions;
extern float vBS2HkScaleSC_m128_f32_2_bhkUtilFunctions;

void init_bhkConvert_vBS2HkScaleSC_bhkUtilFunctions()
{
    const float initialValue = fBS2HkScaleSC_bhkUtilFunctions;
    vBS2HkScaleSC_bhkUtilFunctions = initialValue;
    vBS2HkScaleSC_m128_f32_1_bhkUtilFunctions = initialValue;
    vBS2HkScaleSC_m128_f32_2_bhkUtilFunctions = initialValue;
}

// @f4 0x142bfff10
namespace ns_atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC;
void BSFixedString_dtor(void *object);

void atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC() { BSFixedString_dtor(&bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC); }
}   // namespace ns_atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC
