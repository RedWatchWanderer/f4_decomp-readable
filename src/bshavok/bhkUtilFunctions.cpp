// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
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

// @f4 0x141d8bbc0
namespace ns_hkProductFeatures_initialize {
// Does nothing (an empty override or callback).
void hkProductFeatures_initialize()
{
}
}   // namespace ns_hkProductFeatures_initialize

// @f4 0x141d8c200
namespace ns_bhkUtilFunctions_AddTagForMaterial {
class hknpBSMaterial : public hkReferencedObject {
public:
    int m_10;
    int m_14;

    hknpBSMaterial() : m_10(0), m_14(0) {}
};

struct Obj {
    char pad[0x10];
    hkArray<hknpBSMaterial> m_materials;

    hkUint16 bhkUtilFunctions_AddTagForMaterial(int id);
};

hkUint16 Obj::bhkUtilFunctions_AddTagForMaterial(int id) {
    hkUint16 found = 0xffff;
    for (hkUint16 i = 0; found == 0xffff && i < m_materials.getSize(); ++i) {
        if (id == m_materials[i].m_14) {
            found = i;
        }
    }
    if (found == 0xffff) {
        found = (hkUint16)m_materials.getSize();
        hknpBSMaterial& mat = m_materials.expandOne();
        mat.m_14 = id;
    }
    return found;
}
}   // namespace ns_bhkUtilFunctions_AddTagForMaterial

// @f4 0x141d8c310
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkUtilFunctions_GetMaterialForShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpShapeCollector;

class hknpShape : public hkReferencedObject {
public:
    virtual hkUint32 getType() const;
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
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
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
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
    unsigned int uiMat = 0;
    if (aKey == 0xffffffffu) {
        uiMat = static_cast<unsigned int>(apShape->m_userData);
    } else if (apShape->m_flags & 4) {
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
            const hknpShape* pChild = static_cast<const hknpDecoratorShape*>(leafShapeCollector.m_shape)->m_childShape;
            if (pChild)
                decoded.m_userData = pChild->m_userData;
        }

        uiMat = static_cast<unsigned int>(decoded.m_userData);
        if (!uiMat)
            uiMat = static_cast<unsigned int>(apShape->m_userData);
    }

    return uiMat;
}
}   // namespace ns_bhkUtilFunctions_GetMaterialForShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d8c540
namespace ns_bhkUtilFunctions_SyncInstanceTo3d {
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;

struct Locked
{
    char pad00[0x60];
    void* lockTarget;               // 0x60
};

void hknpBSWorld_markForWrite(void* target);
void hknpBSWorld_unmarkForWrite(void* target);
void hknpBSWorld_unmarkForRead(void* target);

struct Owner
{
    void BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36(Locked** item);
    void bhkUtilFunctions_SyncInstanceTo3d(Locked* item);
};

void Owner::bhkUtilFunctions_SyncInstanceTo3d(Locked* item)
{
    int mode = 1;
    void* target;
    if (!bhkAutoWorldMark_UseEmptyMarks)
    {
        if (item)
        {
            target = item->lockTarget;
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
    Locked* arg = item;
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

// @f4 0x141d8c5f0
namespace ns_bhkUtilFunctions_GetAVObjectFromBodyID {
void* bhkNPCollisionObject_Getbhk_hknpBSWorld(void* map, const uint32_t* key);

// Looks the key up with bhkNPCollisionObject_Getbhk_hknpBSWorld and returns the found entry's value (+0x10), or null.
void* bhkUtilFunctions_GetAVObjectFromBodyID(void* map, uint32_t key)
{
    char* entry = static_cast<char*>(bhkNPCollisionObject_Getbhk_hknpBSWorld(map, &key));
    if (entry) {
        return *reinterpret_cast<void**>(entry + 0x10);
    }
    return 0;
}
}   // namespace ns_bhkUtilFunctions_GetAVObjectFromBodyID

// @f4 0x141d8c7a0
namespace ns_bhkUtilFunctions_GenerateCombinedShape_hkLocalArray {
void TGenerateCombinedShape_hkLocalArray_hknpBodyCinfo();

void bhkUtilFunctions_GenerateCombinedShape_hkLocalArray(void)
{
    TGenerateCombinedShape_hkLocalArray_hknpBodyCinfo();
    return;
}
}   // namespace ns_bhkUtilFunctions_GenerateCombinedShape_hkLocalArray

// @f4 0x141d8c7b0
namespace ns_bhkUtilFunctions_GenerateCombinedShape_BSTObjectArena {
void TGenerateCombinedShape();

void bhkUtilFunctions_GenerateCombinedShape_BSTObjectArena(void)
{
    TGenerateCombinedShape();
    return;
}
}   // namespace ns_bhkUtilFunctions_GenerateCombinedShape_BSTObjectArena

// @f4 0x141d8ce00
namespace ns_bhkUtilFunctions_CalculateTotalCenterOfMass {
struct Arguments {
    uint32_t* count;
    __m128* sum;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6(void* object, Arguments* arguments);

// Clears the count and the sum, then lets BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6 accumulate into them through a local argument record.
void bhkUtilFunctions_CalculateTotalCenterOfMass(void* object, __m128* sum, uint32_t* count)
{
    *count = 0;
    Arguments arguments;
    arguments.sum = sum;
    arguments.count = count;
    *sum = _mm_setzero_ps();
    BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6(object, &arguments);
}
}   // namespace ns_bhkUtilFunctions_CalculateTotalCenterOfMass

// @f4 0x141d8ce30
namespace ns_bhkUtilFunctions_GatherBodies {
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe(void* owner, void* value);

void bhkUtilFunctions_GatherBodies(void* owner, void* value)
{
    void* saved = value;
    BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe(owner, &saved);
}
}   // namespace ns_bhkUtilFunctions_GatherBodies

// @f4 0x141d8ce50
namespace ns_bhkUtilFunctions_GatherNPCollisionObjects {
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(void* owner, void* value);

void bhkUtilFunctions_GatherNPCollisionObjects(void* owner, void* value)
{
    void* saved = value;
    BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(owner, &saved);
}
}   // namespace ns_bhkUtilFunctions_GatherNPCollisionObjects

// @f4 0x141d8ce70
namespace ns_bhkUtilFunctions_FindFirstCollisionObject {
// The callee writes the result through the back-pointer slot.
void BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(void* context, void** slot);

void* bhkUtilFunctions_FindFirstCollisionObject(void* context) {
    void* result = 0;
    void* back = &result;
    BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(context, &back);
    return result;
}
}   // namespace ns_bhkUtilFunctions_FindFirstCollisionObject

// @f4 0x141d8ceb0
namespace ns_bhkUtilFunctions_AddVelocity_hkVector4f {
struct ActionContext;

struct ActionParams {
    uint64_t handle;
    bool* flag;
};

extern void BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(ActionContext* context, const ActionParams& params);

// bhkUtilFunctions_AddVelocity_hkVector4f: 39 bytes.
// src: staging blob f4blk; no named symbol recovered, so bhkUtilFunctions_AddVelocity_hkVector4f.
void bhkUtilFunctions_AddVelocity_hkVector4f(ActionContext* context, uint64_t handle, bool flag)
{
    ActionParams params;
    params.handle = handle;
    params.flag = &flag;
    BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(context, params);
}
}   // namespace ns_bhkUtilFunctions_AddVelocity_hkVector4f

// @f4 0x141d8cee0
namespace ns_bhkUtilFunctions_AddVelocity_NiPoint3 {
extern float fBS2HkScaleSC_bhkUtilFunctions;

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(void* object, void** results);

void bhkUtilFunctions_AddVelocity_NiPoint3(void* object, Vector3* source, uint8_t flag)
{
    float scale = fBS2HkScaleSC_bhkUtilFunctions;
    Vector4 result;
    void* results[2];
    results[0] = &result;
    uint8_t flagValue = flag;
    result.x = scale * source->x;
    result.y = scale * source->y;
    result.z = scale * source->z;
    result.w = 0.0f;
    results[1] = &flagValue;
    BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(object, results);
}
}   // namespace ns_bhkUtilFunctions_AddVelocity_NiPoint3

// @f4 0x141d8cf50
namespace ns_bhkUtilFunctions_AddAngularVelocity_hkVector4f {
struct Arguments {
    void* value;
    bool* flag;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(void* object, Arguments* arguments);

// Packs the value and the address of the flag into a local record for BSVisit_TraverseScenegraphNPCollision_lambda_e0993463.
void bhkUtilFunctions_AddAngularVelocity_hkVector4f(void* object, void* value, bool flag)
{
    Arguments arguments;
    arguments.value = value;
    arguments.flag = &flag;
    BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(object, &arguments);
}
}   // namespace ns_bhkUtilFunctions_AddAngularVelocity_hkVector4f

// @f4 0x141d8cf80
namespace ns_bhkUtilFunctions_AddAngularVelocity_NiPoint3 {
extern float fBS2HkScaleSC_bhkUtilFunctions;

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(void* object, void** results);

void bhkUtilFunctions_AddAngularVelocity_NiPoint3(void* object, Vector3* source, uint8_t flag)
{
    float scale = fBS2HkScaleSC_bhkUtilFunctions;
    Vector4 result;
    void* results[2];
    results[0] = &result;
    uint8_t flagValue = flag;
    result.x = scale * source->x;
    result.y = scale * source->y;
    result.z = scale * source->z;
    result.w = 0.0f;
    results[1] = &flagValue;
    BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(object, results);
}
}   // namespace ns_bhkUtilFunctions_AddAngularVelocity_NiPoint3

// @f4 0x141d8cff0
namespace ns_bhkUtilFunctions_CheckForDynamicBody {
void BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20(void* apThis, bool** appResult);

bool bhkUtilFunctions_CheckForDynamicBody(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20(apThis, &pResult);
	return bResult;
}
}   // namespace ns_bhkUtilFunctions_CheckForDynamicBody

// @f4 0x141d8d020
namespace ns_bhkUtilFunctions_RemoveHavokFromSceneGraph {
// bhkUtilFunctions_RemoveHavokFromSceneGraph: starts a recursive walk of a scene object's tree (BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30) with a fresh visitor, and returns
// the walk's answer. The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30(void* object, const WalkVisitor& visitor);   // the recursive walk

int bhkUtilFunctions_RemoveHavokFromSceneGraph(void* object)
{
    return BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30(object, WalkVisitor());
}
}   // namespace ns_bhkUtilFunctions_RemoveHavokFromSceneGraph

// @f4 0x141d8d040
namespace ns_bhkUtilFunctions_FindRootCollisionObject {
// Walks up from the node through its parents (+0x28) until it reaches `stop`; returns the last node on the way that
// has a body (+0x100), or `stop` when none has one.
char* bhkUtilFunctions_FindRootCollisionObject(char* node, char* stop)
{
    char* found = stop;
    if (node && stop) {
        do {
            if (*reinterpret_cast<void**>(node + 0x100)) {
                found = node;
            }
            if (node == stop) {
                break;
            }
            node = *reinterpret_cast<char**>(node + 0x28);
        } while (node);
    }
    return found;
}
}   // namespace ns_bhkUtilFunctions_FindRootCollisionObject

// @f4 0x141d8d080
namespace ns_bhkUtilFunctions_MoveCollisionToNewObject {
struct Object;
struct ShapeArray;

struct CollisionObject
{
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual CollisionObject* unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void LocalUnk130();
    virtual void unk138();
    virtual void unk140(Object* other);

    long refCount;
    Object* unk10;
};

struct Object
{
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual ShapeArray* unk20();

    void* unk08;
    void* unk10;
    uint8_t unk18[0xe8];
    CollisionObject* collision;
};

struct ShapeArray
{
    uint8_t unk00[0x128];
    Object** shapes;
    uint16_t unk130;
    uint16_t count;
};

void bhkUtilFunctions_MoveCollisionToNewObject(Object* from, Object* to)
{
    if (!from)
        return;
    if (!to)
        return;

    CollisionObject* saved = from->collision;
    if (saved)
        _InterlockedIncrement(&saved->refCount);

    CollisionObject* previous = from->collision;
    if (previous)
    {
        from->collision = 0;
        long count0 = _InterlockedDecrement(&previous->refCount);
        if (count0 == 0)
            previous->LocalUnk08();
    }

    CollisionObject* current = from->collision;
    if (current && current->unk10 != from)
        current->unk140(from);

    CollisionObject* previousTo = to->collision;
    if (previousTo)
    {
        to->collision = 0;
        if (_InterlockedDecrement(&previousTo->refCount) == 0)
            previousTo->LocalUnk08();
    }

    CollisionObject* currentTo = to->collision;
    if (currentTo && currentTo->unk10 != to)
        currentTo->unk140(to);

    if (saved && from->unk10 == to->unk10)
    {
        CollisionObject* linked = saved->unkc8();
        if (linked)
            linked->unk140(to);
    }

    ShapeArray* fromShapes = from->unk20();
    ShapeArray* toShapes = to->unk20();

    if (fromShapes && toShapes)
    {
        for (uint32_t index = 0; fromShapes->count > index; ++index)
        {
            Object* left = fromShapes->count <= index ? 0 : fromShapes->shapes[index];
            Object* right = toShapes->count <= index ? 0 : toShapes->shapes[index];
            if (left && right)
                bhkUtilFunctions_MoveCollisionToNewObject(left, right);
        }
    }

    if (saved && _InterlockedDecrement(&saved->refCount) == 0)
        saved->LocalUnk08();
}
}   // namespace ns_bhkUtilFunctions_MoveCollisionToNewObject

// @f4 0x141d8d220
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
class hkcdVertex;
class hknpShapeSignals;
class hknpShapeKeyMask;
class hkAabb;
class hknpCdBody;
template <class T> struct hkBlockStream;

// src: Havok 2014.1.0 SDK, hkRelArray.h
template <typename T>
class hkRelArray
{
public:
    __forceinline hkRelArray() {}
    __forceinline hkRelArray(unsigned short size, const void* ptr) : m_size(size)
    {
        m_offset = static_cast<unsigned short>(reinterpret_cast<const char*>(ptr) - reinterpret_cast<const char*>(this));
    }
    __forceinline void set(unsigned short size, const void* ptr)
    {
        m_size = size;
        m_offset = static_cast<unsigned short>(reinterpret_cast<const char*>(ptr) - reinterpret_cast<const char*>(this));
    }
    __forceinline T& operator[](int index) const
    {
        const T* ptr = reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
        return const_cast<T&>(ptr[index]);
    }
    __forceinline T& operator[](int index)
    {
        T* ptr = reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
        return ptr[index];
    }
    __forceinline unsigned short getSize() const { return m_size; }
    __forceinline unsigned short getOffset() const { return m_offset; }
    __forceinline const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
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

// src: PDB 1.10.155 (class, the base, the assignment and assign)
class hkcdVertex : public hkVector4f
{
public:
    hkcdVertex& operator=(const hkcdVertex& other)
    {
        hkVector4f::operator=(other);
        return *this;
    }
    void assign(const hkVector4f& v) { hkVector4f::operator=(v); }
    int getId() const { return getInt24W(); }
};

// src: PDB 1.10.155 (struct, the discriminant, the base)
struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    hknpBodyId(int v) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(v) {}
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& h) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(h) {}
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
    bool isBackfaceHit = false; // the accumulator returned together with the inside-hit flag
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
            isBackfaceHit = (fdot < hkSimdFloat32(0.0f));
        }
    }
    return isBackfaceHit || isInsideHit;
}
}
}   // namespace ns_bhkUtilFunctions_IsRaycastResultBackfaceHit
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d8d5e0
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
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual int getNextShapeKeys(hknpShapeKey *keysOut, int maxKeys, hknpShapeKey previousKey,
                                 hknpShapeKeyIteratorState *state) const;
    virtual int getLeafShapes(const hknpShapeKey *keys, int numKeys,
                              hknpShapeCollector *collector) const;

    enum Flags { IS_COMPOSITE = 4 };
    hkFlags<Flags, hkUint16> m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    void *m_properties;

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
        : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf &transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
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
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
    __declspec(align(16)) hkUint8 m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape *>(&m_inplaceTriangle)),
          m_inplaceTriangle(0.01f) {}
    hknpInplaceTriangleShape m_inplaceTriangle;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    char boundsAndMotion[0x90 - 0x50];
};
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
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
    bool result;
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
            result = fdot.isLessZero() != 0;
        } else {
            result = false;
        }
    } else {
        result = false;
    }
    return result;
}
} // namespace bhkUtilFunctions
}   // namespace ns_bhkUtilFunctions_IsShapecastResultBackfaceHit
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d8da30
namespace ns_bhkUtilFunctions_SetLayer {
void BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a(void* object, const uint32_t* value);

// Hands a local copy of the 32-bit value, by address, to BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a.
void bhkUtilFunctions_SetLayer(void* object, uint32_t value)
{
    uint32_t copy = value;
    BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a(object, &copy);
}
}   // namespace ns_bhkUtilFunctions_SetLayer

// @f4 0x141d8da50
namespace ns_bhkUtilFunctions_SetLayerAndGroup {
struct Pair
{
    uint32_t first;
    uint32_t second;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2(void* self, Pair* pair);

void bhkUtilFunctions_SetLayerAndGroup(void* self, uint32_t first, uint32_t second)
{
    if (first || second)
    {
        Pair pair;
        pair.first = first;
        pair.second = second;
        BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2(self, &pair);
    }
}
}   // namespace ns_bhkUtilFunctions_SetLayerAndGroup

// @f4 0x141d8da80
namespace ns_bhkUtilFunctions_SetLayerAndSync {
struct Pair {
    uint32_t value;
    bool flag;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f(void* object, const Pair* pair);

// Hands the value and the flag, packed in a local pair, to BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f.
void bhkUtilFunctions_SetLayerAndSync(void* object, uint32_t value, bool flag)
{
    Pair pair;
    pair.value = value;
    pair.flag = flag;
    BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f(object, &pair);
}
}   // namespace ns_bhkUtilFunctions_SetLayerAndSync

// @f4 0x141d8dab0
namespace ns_bhkUtilFunctions_ScaleDynamicMass {
void BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor(void* object, const float* value);

// Hands a local copy of a positive value, by address, to BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor; ignores values that are not positive.
void bhkUtilFunctions_ScaleDynamicMass(void* object, float value)
{
    if (value > 0.0f) {
        float copy = value;
        BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor(object, &copy);
    }
}
}   // namespace ns_bhkUtilFunctions_ScaleDynamicMass

// @f4 0x141d8dae0
namespace ns_bhkUtilFunctions_AttachBodies {
struct Lock {
    void hknpThreadSafetyCheck_acquireReadAccess() throw();
    void hknpThreadSafetyCheck_releaseReadAccess() throw();
};

struct Guard {
    explicit Guard(Lock* l) throw() : lock(l) { lock->hknpThreadSafetyCheck_acquireReadAccess(); }
    ~Guard() throw() { lock->hknpThreadSafetyCheck_releaseReadAccess(); }
    Lock* lock;
};

struct Entry {
    char pad00[0x40];
    uint32_t flags;             // 0x40
    char pad44[0x68 - 0x44];
    uint32_t value;             // 0x68
    char pad6c[0x90 - 0x6c];
};

struct Index {
    int v;
};

struct Items {
    void* data;
    uint32_t size;
};

struct World {
    char pad00[0x20];
    Entry* entries;   // 0x20
    char pad28[0x690 - 0x28];
    Lock lock;        // 0x690

    void bhkUtilFunctions_AttachBodies(Index index, Items* items);
};

void hknpBSWorld_attachBodies(World* w, int index, void* data, uint32_t size, int mode);
float bhkUtilFunctions_ComputeAttachedBodySystemMass(World* w, int index);
void hknpWorld_rebuildMotionMassProperties(World* w, uint32_t value, int arg);
void hknpBSWorld_setBodyMass(World* w, int index, float v);

void World::bhkUtilFunctions_AttachBodies(Index idx, Items* items) {
    if (items->size == 0)
        return;
    hknpBSWorld_attachBodies(this, idx.v, items->data, items->size, 2);
    Entry* e;
    {
        Guard g(&lock);
        e = &entries[idx.v];
    }
    if (e->flags & 5)
        return;
    float v = bhkUtilFunctions_ComputeAttachedBodySystemMass(this, idx.v);
    Entry* e2;
    {
        Guard g(&lock);
        e2 = &entries[idx.v];
    }
    hknpWorld_rebuildMotionMassProperties(this, e2->value, 0);
    hknpBSWorld_setBodyMass(this, idx.v, v);
}
}   // namespace ns_bhkUtilFunctions_AttachBodies

// @f4 0x141d8dbc0
namespace ns_bhkUtilFunctions_ComputeAttachedBodySystemMass {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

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
    float mass = 0.0f;
    const hknpBody* pBody = &arPhysicsWorld.getBody(aBodyId);
    const hknpMotion* pMotion = &arPhysicsWorld.getMotion(pBody->m_motionId);
    hknpBodyId firstBodyId = pMotion->m_firstAttachedBodyId;
    hknpBodyId attachedBodyId = firstBodyId;
    do
    {
        const bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(&arPhysicsWorld, attachedBodyId);
        if (pCollisionObject)
            mass += pCollisionObject->GetMassFromSystemData();
        pBody = &arPhysicsWorld.getBodyById(attachedBodyId);
        attachedBodyId = pBody->m_nextAttachedBodyId;
    } while (attachedBodyId.m_value != firstBodyId.m_value);
    return mass;
}

}
}   // namespace ns_bhkUtilFunctions_ComputeAttachedBodySystemMass

// @f4 0x141d8e900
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

struct __declspec(align(16)) NiRow {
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
    NiRow row[3];
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            const NiRow& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiNode;
class NiAVObject;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }
};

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
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0A();
    virtual void Virtual0B();
    virtual void Virtual0C();
    virtual void Virtual0D();
    virtual void Virtual0E();
    virtual void Virtual0F();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual1A();
    virtual void Virtual1B();
    virtual void Virtual1C();
    virtual void Virtual1D();
    virtual void Virtual1E();
    virtual void Virtual1F();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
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
    NiCollisionObject** ppCollisionObject;
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(NiAVObject*, FindFirstCollisionObject&);

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8e900
void MoveFirstCollisionObjectToRoot(NiAVObject& arRootObj, NiAVObject* apRootToProcessFrom)
{
    NiNode* pRoot = arRootObj.IsNode();
    if (pRoot) {
        if (!apRootToProcessFrom)
            apRootToProcessFrom = &arRootObj;
        NiCollisionObject* pCollisionObject = 0;
        FindFirstCollisionObject functor = { &pCollisionObject };
        BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(apRootToProcessFrom, functor);
        NiAVObject* pOwner = pCollisionObject ? pCollisionObject->GetSceneGraphObject() : 0;
        if (pOwner && pCollisionObject->GetSceneGraphObject() != pRoot) {
            pRoot->m_spCollisionObject = pCollisionObject;
            if (pRoot->m_spCollisionObject && pRoot->m_spCollisionObject->GetSceneGraphObject() != pRoot)
                pRoot->m_spCollisionObject->SetSceneGraphObject(pRoot);
            pOwner->SetCollisionObject(0);
            pOwner->m_kLocal.rotate = NiMatrix3_IDENTITY;
            pOwner->m_kLocal.translate = NiPoint3_ZERO;
            pOwner->SetBit(true, 2);
            pOwner->SetBit(true, 4);
            pOwner->SetBit(false, 0x10);
        }
    }
}
}
}   // namespace ns_bhkUtilFunctions_MoveFirstCollisionObjectToRoot

// @f4 0x141d8f480
namespace ns_bhkUtilFunctions_GetLeftUp {
// An empty tag passed by value.
struct Tag {
};
void GetDirectionUp_lambda_bbfe5385(Tag tag, void* first, void* second);

void bhkUtilFunctions_GetLeftUp(void* first, void* second)
{
    GetDirectionUp_lambda_bbfe5385(Tag(), first, second);
}
}   // namespace ns_bhkUtilFunctions_GetLeftUp

// @f4 0x141d8f4a0
namespace ns_bhkUtilFunctions_GetFaceUp {
// An empty tag passed by value.
struct Tag {
};
void GetDirectionUp_lambda_51162b4a(Tag tag, void* first, void* second);

void bhkUtilFunctions_GetFaceUp(void* first, void* second)
{
    GetDirectionUp_lambda_51162b4a(Tag(), first, second);
}
}   // namespace ns_bhkUtilFunctions_GetFaceUp

// @f4 0x141d8f4c0
namespace ns_bhkUtilFunctions_GetTriangleCountOfShape {
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
  virtual int getType() const;
  virtual void vf05();
  virtual void vf06();
  virtual void vf07();
  virtual void vf08();
  virtual void vf09();
  virtual void vf0a();
  virtual void vf0b();
  virtual unsigned vf0c() const;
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
  unsigned count = 0;
  switch (arShape.getType()) {
  case 5:
    count = static_cast<const hknpMeshShape &>(arShape).m_numTriangles;
    break;
  case 0:
  case 1:
  case 11:
    count = arShape.vf0c();
    break;
  case 7:
  case 8: {
    const hknpCompoundShape &compound = static_cast<const hknpCompoundShape &>(arShape);
    for (hknpCompoundShape::Iterator it(compound.m_instances); it.valid(); it.next()) {
      const hknpShape *shape = it.element().m_shape;
      if (shape)
        count += GetTriangleCountOfShape(*shape);
    }
    break;
  }
  }
  return count;
}
}   // namespace ns_bhkUtilFunctions_GetTriangleCountOfShape

// @f4 0x141d8f640
namespace ns_bhkUtilFunctions_SetCallbackIsStairs {
extern void* pfGetMaterialStairCallback;

void bhkUtilFunctions_SetCallbackIsStairs(void* rcx)
{
    pfGetMaterialStairCallback = rcx;
}
}   // namespace ns_bhkUtilFunctions_SetCallbackIsStairs

// @f4 0x141d8f650
namespace ns_bhkUtilFunctions_GetMaterialIsStairs {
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
}   // namespace ns_bhkUtilFunctions_GetMaterialIsStairs

// @f4 0x141d8f670
namespace ns_FindCollisionObjectBFSRec {
class NiNode;

// A scene graph object.  src: PC_PDB_2019 NiAVObject
class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual NiNode* IsNode();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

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
    NiAVObject* pObject;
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
    bhkNPCollisionObject* result = bhkNPCollisionObject::GetbhkNPCollisionObject(apObject);
    if (!result) {
        if (apObject->IsNode() && auiCurLevel < auiMaxLevel) {
            NiNode* node = static_cast<NiNode*>(apObject);
            for (uint32_t i = 0; i < node->m_children.m_usSize; ++i) {
                NiAVObject* child = node->m_children.m_pBase[i];
                if (child) {
                    Unknown_Level avchild;
                    avchild.pObject = child;
                    avchild.uiLevel = auiCurLevel + 1;
                    apQueue.Insert(0, avchild);
                }
            }
        }
    }
    if (apQueue.base.size && !result) {
        uint32_t index = apQueue.base.size - 1;
        Unknown_Level next = apQueue.Data()[index];
        apQueue.base.size = index;
        result = FindCollisionObjectBFSRec(next.pObject, apQueue, auiMaxLevel, next.uiLevel);
    }
    return result;
}
}   // namespace ns_FindCollisionObjectBFSRec

// @f4 0x141d8f7f0
namespace ns_bhkUtilFunctions_lambda_93666d3a_operator_call {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, uint32_t* out);

struct bhkUtilFunctions_lambda_93666d3a_operator_call_Struct {
    uint32_t unk00;
};

extern "C" int32_t bhkUtilFunctions_lambda_93666d3a_operator_call(bhkUtilFunctions_lambda_93666d3a_operator_call_Struct* self, void* obj)
{
    uint32_t value;
    bhkNPCollisionObject_GetCollisionFilterInfo(obj, &value);
    uint32_t mixed = (self->unk00 ^ value) & 0x7F;
    value ^= mixed;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*VFunc)(void*, uint32_t);
    VFunc func = reinterpret_cast<VFunc>(reinterpret_cast<uint8_t*>(vtable[0x180 / 8]));
    func(obj, value);
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_93666d3a_operator_call

// @f4 0x141d8f860
namespace ns_bhkUtilFunctions_lambda_65a5f2f2_operator_call {
// Packed settings: a 7-bit layer, then 9 more bits, then a 16-bit group.
struct PackedFlags {
    uint32_t layer : 7;
    uint32_t unk07 : 9;
    uint32_t group : 16;
};

class FlagTarget {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void SetFlags(PackedFlags flags);
};

void bhkNPCollisionObject_GetCollisionFilterInfo(FlagTarget* target, PackedFlags* flags);

// Overrides the target's layer and group with the non-zero values given.
struct FlagOverride {
    uint32_t layer;
    uint32_t group;
};

int32_t bhkUtilFunctions_lambda_65a5f2f2_operator_call(const FlagOverride* override, FlagTarget* target) {
    PackedFlags flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(target, &flags);
    if (override->layer) {
        flags.layer = override->layer;
    }
    if (override->group) {
        flags.group = override->group;
    }
    target->SetFlags(flags);
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_65a5f2f2_operator_call

// @f4 0x141d8f8f0
namespace ns_bhkUtilFunctions_lambda_a6a52f4f_operator_call {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

struct Cls {
    uint32_t unk00;
    uint8_t unk04;
};

struct Cls_b {
    uint8_t unk00[0x18];
    uint16_t flags;
};

extern "C" int bhkUtilFunctions_lambda_a6a52f4f_operator_call(Cls* self, Cls_b* other)
{
    if (self->unk00 != 0) {
        uint32_t out;
        bhkNPCollisionObject_GetCollisionFilterInfo(other, &out);
        uint32_t eax = self->unk00 ^ out;
        eax &= 0x7f;
        out ^= eax;
        void** vtbl = *reinterpret_cast<void***>(other);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x30])(other, out);
    }
    if (self->unk04 != 0) {
        other->flags |= 0x80;
    } else {
        other->flags &= 0xff7f;
    }
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_a6a52f4f_operator_call

// @f4 0x141d8f980
namespace ns_bhkUtilFunctions_lambda_05a06b36_operator_call {

namespace BSVisit {
enum BSVisitControl {
    BSVisit_Continue = 0,
    BSVisit_Stop = 1,
};
}

class hknpBody;

struct hknpBodyId {
    uint32_t m_serialAndIndex;
    hknpBodyId() {}
};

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

// @f4 0x141d8fa50
namespace ns_bhkUtilFunctions_lambda_cbe814fe_operator_call {
void* bhkNPCollisionObject_GetBody(void* obj);
void** BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve(void* target);

struct Owner
{
    void* target; // 0x00
    int bhkUtilFunctions_lambda_cbe814fe_operator_call(void* obj);
};

int Owner::bhkUtilFunctions_lambda_cbe814fe_operator_call(void* obj)
{
    if (bhkNPCollisionObject_GetBody(obj)) {
        void* value = bhkNPCollisionObject_GetBody(obj);
        void** slot = BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve(target);
        if (slot)
            *slot = value;
    }
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_cbe814fe_operator_call

// @f4 0x141d8fab0
namespace ns_bhkUtilFunctions_lambda_9472f4b7_operator_call {
void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(void* table);

// Stores the value into a new slot of the table (BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve), when there is a value and a slot; returns 0.
int bhkUtilFunctions_lambda_9472f4b7_operator_call(void** table, void* value)
{
    if (value) {
        void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(*table);
        if (slot) {
            *slot = value;
        }
    }
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_9472f4b7_operator_call

// @f4 0x141d8fb20
namespace ns_bhkUtilFunctions_lambda_55b07c92_operator_call {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    void*    pScrapHeap;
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
struct SourceRecord
{
    char     pad[0x28];
    uint32_t value;
};

// BSTArrayBase::AddUninitialized  // src: modding community
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, const ScrapAllocatorFunctor& allocator,
                       uint32_t capacity, uint32_t itemSize);

uint32_t bhkUtilFunctions_lambda_55b07c92_operator_call(BSScrapArray<uint32_t>* const* owner, const SourceRecord* record)
{
    uint32_t value = record->value;
    BSScrapArray<uint32_t>* array = *owner;

    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, ScrapAllocatorFunctor(&array->allocator),
                                   array->allocator.uiAllocSize, sizeof(uint32_t));

    uint32_t* slot = (uint32_t*)array->allocator.pBuffer + index;
    if (slot != nullptr)
        *slot = value;
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_55b07c92_operator_call

// @f4 0x141d8fba0
namespace ns_bhkUtilFunctions_lambda_78fd6051_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0;
    void* m8;
};

struct Object2
{
    int m0;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x100];
    Object5* m100;
};

struct Object5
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
    virtual void vf40(void*);
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* bhkNPCollisionObject_ctor(void*, unsigned int, void*);

int bhkUtilFunctions_lambda_78fd6051_operator_call(Object* apArg1, Object3* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* ptr = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x30, 0, 0);
    if (ptr != 0)
    {
        ptr = bhkNPCollisionObject_ctor(ptr, (unsigned int)apArg1->m0->m0, apArg1->m8);
    }
    Object4* owner = apArg2->m10;
    if ((void*)owner->m100 != ptr)
    {
        Object5* old = owner->m100;
        if (ptr != 0)
        {
            _InterlockedIncrement((long*)&((Object5*)ptr)->m8);
        }
        owner->m100 = (Object5*)ptr;
        if (old != 0)
        {
            long count0 = _InterlockedDecrement((long*)&old->m8);
            if (count0 == 0)
            {
                old->vf1();
            }
        }
    }
    Object5* cur = owner->m100;
    if (cur != 0 && cur->m10 != owner)
    {
        cur->vf40(owner);
    }
    ++apArg1->m0->m0;
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_78fd6051_operator_call

// @f4 0x141d8fc80
namespace ns_bhkUtilFunctions_lambda_f19d660e_operator_call {
struct IntArray {
    uint32_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

struct Outer {
    void* unk00;
    void* key;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* key;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(uint8_t* lock, IntArray* array, int32_t itemSize);
int* bhkNPCollisionObject_GetBodyId(Source* source, void** out);

int bhkUtilFunctions_lambda_f19d660e_operator_call(Outer* outer, Source* source)
{
    if (source->key != outer->key)
        return 0;

    void* local;
    int* value = bhkNPCollisionObject_GetBodyId(source, &local);

    IntArray* array = (IntArray*)outer->unk00;
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    uint32_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;

    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_f19d660e_operator_call

// @f4 0x141d8fd10
namespace ns_bhkUtilFunctions_lambda_4187f77e_operator_call {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void** data;
    uint32_t capacity;
};

struct ItemArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct Holder {
    ItemArray* array;
};

struct Item {
    char field00[0x20];
    void* value;
};

int bhkUtilFunctions_lambda_4187f77e_operator_call(Holder* holder, Item* item)
{
    ItemArray* array = holder->array;
    void* value = item->value;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < array->base.size && found == 0xffffffff; ++i) {
        if (array->allocator.data[i] == value)
            found = i;
    }
    if (found == 0xffffffff) {
        uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), array->allocator.capacity, 8);
        if (index != 0xffffffff) {
            void** slot = &array->allocator.data[index];
            if (slot)
                *slot = value;
        }
    }
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_4187f77e_operator_call

// @f4 0x141d8fde0
namespace ns_bhkUtilFunctions_lambda_e0a6c0a9_operator_call {
// src: PC_PDB_2019 0x141d8fde0

struct hknpBodyId
{
    unsigned int m_value;
    hknpBodyId();
};

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;

    char pad_00[0x20];
    void* m_collidable;     // 0x20
};

extern void hkArrayUtil_reserveMore(void* allocator, void* array, int elementSize);
extern char hkContainerHeapAllocator_s_alloc;

struct hknpBodyIdArray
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
    void* const* m_target;
    bhkNPCollisionObject** m_found;
    hknpBodyIdArray* m_ids;
};

int bhkUtilFunctions_lambda_e0a6c0a9_operator_call(const BodyIdCollector* self, bhkNPCollisionObject* apColObj)
{
    if (apColObj->m_collidable != *self->m_target)
        return 0;

    *self->m_found = apColObj;
    self->m_ids->pushBack(apColObj->GetBodyId());

    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_e0a6c0a9_operator_call

// @f4 0x141d8fe90
namespace ns_bhkUtilFunctions_lambda_e1fd6e01_operator_call {
// Four floats handled as one SIMD value.
struct Vector4 {
    Vector4() {}
    Vector4(const Vector4& other) : quad(other.quad) {}

    __m128 quad;
};

// The id of a body in the physics world; 0x7FFFFFFF means none.
struct BodyId {
    uint32_t value;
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

    const Vector4* velocity;
    const bool* absolute;
};

uint32_t SetVelocityFunctor::bhkUtilFunctions_lambda_e1fd6e01_operator_call(Body* body)
{
    if (body->bhkNPCollisionObject_GetBodyId().value != 0x7FFFFFFF) {
        if (!(body->bhkNPCollisionObject_GetBody()->flags & 5)) {
            Vector4 result = *velocity;
            if (!*absolute) {
                Vector4 current;
                if (body->bhkNPCollisionObject_GetLinearVelocity(&current)) {
                    result.quad = _mm_add_ps(result.quad, current.quad);
                }
            }
            body->bhkNPCollisionObject_SetLinearVelocity(&result);
        }
    }
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_e1fd6e01_operator_call

// @f4 0x141d8ff40
namespace ns_bhkUtilFunctions_lambda_e0993463_operator_call {
// Four floats packed for scalar SSE math. // src: PDB 1.10.155, Havok 2013 headers
struct hkVector4f {
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

// Handle of a body in the physics world; 0x7FFFFFFF marks "no body". // src: PDB 1.10.155
struct hknpBodyId {
    int m_value;
};

// A rigid body of the physics system; only the flag word the visitor tests is named. // src: reasoned
struct hknpBody {
    unsigned char pad_00[0x40];
    unsigned short m_flags;
};

struct bhkNPCollisionObject; // src: CommonLibF4

// Captures of the visitor that drives the angular velocities of NPC collision
// objects. // src: PDB 1.10.155
struct SetNPCollisionAngularVelocityVisitor {
    const hkVector4f* velocity; // target angular velocity
    const bool* absolute;       // when false, the body's current angular velocity is added
};

hknpBodyId* bhkNPCollisionObject_GetBodyId(bhkNPCollisionObject* object, hknpBodyId* bodyId); // bhkNPCollisionObject::GetBodyId // src: PDB 1.10.155
hknpBody* bhkNPCollisionObject_GetBody(bhkNPCollisionObject* object);                       // bhkNPCollisionObject::GetBody // src: PDB 1.10.155
bool bhkNPCollisionObject_GetAngularVelocity(bhkNPCollisionObject* object, hkVector4f* angularVelocity); // bhkNPCollisionObject::GetAngularVelocity // src: PDB 1.10.155
void bhkNPCollisionObject_SetAngularVelocity(bhkNPCollisionObject* object, const hkVector4f* angularVelocity); // bhkNPCollisionObject::SetAngularVelocity // src: PDB 1.10.155

// <lambda_e09934638fed2e0279aac207c119b0a0>::operator(): the visitor of a
// scenegraph traversal that sets the angular velocity of each NPC collision
// object it visits. // src: PDB 1.10.155
int bhkUtilFunctions_lambda_e0993463_operator_call(const SetNPCollisionAngularVelocityVisitor* visitor, bhkNPCollisionObject* object)
{
    hknpBodyId bodyId;
    if (bhkNPCollisionObject_GetBodyId(object, &bodyId)->m_value != 0x7FFFFFFF
        && (bhkNPCollisionObject_GetBody(object)->m_flags & 5) == 0) {
        hkVector4f velocity = *visitor->velocity;
        hkVector4f bodyAngVel;
        if (!*visitor->absolute && bhkNPCollisionObject_GetAngularVelocity(object, &bodyAngVel))
            velocity.m_quad = _mm_add_ps(velocity.m_quad, bodyAngVel.m_quad);
        bhkNPCollisionObject_SetAngularVelocity(object, &velocity);
    }
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_e0993463_operator_call

// @f4 0x141d8ffe0
namespace ns_bhkUtilFunctions_lambda_b2064e20_operator_call {
extern "C" void* bhkNPCollisionObject_GetBodyId(void* self, void* out);
extern "C" void* bhkNPCollisionObject_GetBody(void* self);

extern "C" bool bhkUtilFunctions_lambda_b2064e20_operator_call(void** out, void* self)
{
    void* local;
    void* p = bhkNPCollisionObject_GetBodyId(self, &local);
    if (*static_cast<uint32_t*>(p) != 0x7FFFFFFF) {
        void* q = bhkNPCollisionObject_GetBody(self);
        *static_cast<uint8_t*>(*out) = (static_cast<uint8_t*>(q)[0x40] & 5) == 0;
    }
    return *static_cast<uint8_t*>(*out) != 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_b2064e20_operator_call

// @f4 0x141d90040
namespace ns_bhkUtilFunctions_lambda_a13dde30_operator_call {
struct Holder;

// Reference-counted object stored in the holder; slot 40 attaches it to a holder.
struct Attachment
{
    virtual ~Attachment();
    virtual void DeleteThis();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Attach(Holder* holder);

    long refCount;
    Holder* owner;
};

struct Holder
{
    uint8_t unk000[0x100];
    Attachment* attachment;
};

struct HolderVisitor
{
    uint32_t bhkUtilFunctions_lambda_a13dde30_operator_call(Holder* holder);
};

// Releases the holder's attachment, then re-attaches whatever it holds afterwards.
uint32_t HolderVisitor::bhkUtilFunctions_lambda_a13dde30_operator_call(Holder* holder)
{
    Attachment* old = holder->attachment;
    if (old)
    {
        holder->attachment = 0;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    Attachment* current = holder->attachment;
    if (current && current->owner != holder)
        current->Attach(holder);
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_a13dde30_operator_call

// @f4 0x141d900a0
namespace ns_bhkUtilFunctions_lambda_a13dde30_helper_func_cdecl {
struct Cls;

struct RefCounted {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140(Cls* obj);

    volatile long refCount;
    uint32_t unk0c;
    Cls* owner;
};

struct Cls {
    uint8_t unk00[0x100];
    RefCounted* ptr100;
};

extern "C" uint32_t bhkUtilFunctions_lambda_a13dde30_helper_func_cdecl(Cls* self)
{
    RefCounted* p = self->ptr100;
    if (p != nullptr) {
        self->ptr100 = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            p->Unk08();
        }
    }
    RefCounted* q = self->ptr100;
    if (q != nullptr && q->owner != self) {
        q->Unk140(self);
    }
    return 0;
}
}   // namespace ns_bhkUtilFunctions_lambda_a13dde30_helper_func_cdecl

// @f4 0x141d905c0
namespace ns_bhkUtilFunctions_lambda_352b0f28_operator_call {
// <lambda_352b0f28734a2e5dbd1d1a1d8945e53e>::operator()
// src: PC_PDB_2019 0x141d905c0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct hknpBodyId
{
    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& o) : m_serialAndIndex(o.m_serialAndIndex) {}
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    bool operator==(const hknpBodyId& o) const { return m_serialAndIndex == o.m_serialAndIndex; }
    bool operator!=(const hknpBodyId& o) const { return m_serialAndIndex != o.m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

template <class T> class hkArray
{
public:
    int indexOf(const T& t, int startIdx = 0, int endIdx = -1) const
    {
        if (endIdx < 0)
            endIdx = m_size;
        for (int i = startIdx; i < endIdx; ++i)
        {
            if (m_data[i] == t)
                return i;
        }
        return -1;
    }
    void pushBack(const T& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        new (m_data + m_size) T(e);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
};

struct Lambda
{
    hkArray<hknpBodyId>& rBodies;
    const bhkPhysicsSystem* pSystem;
    hknpBodyId kExclude;
    BSContainer::ForEachResult operator()(unsigned int auiIndex) const;
};

BSContainer::ForEachResult Lambda::operator()(unsigned int auiIndex) const
{
    hknpBodyId bodyId = pSystem->GetBodyId(auiIndex);
    if (bodyId.isValid() && kExclude != bodyId)
    {
        if (rBodies.indexOf(bodyId) == -1)
            rBodies.pushBack(bodyId);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_bhkUtilFunctions_lambda_352b0f28_operator_call

// @f4 0x141d90670
namespace ns_GatherConnectedBodies {
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

private:
    char m_data[0x10];
};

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

struct hknpBody
{
    char m_pad0[0x64];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    char m_pad6c[0x90 - 0x6c];
};

struct hknpMotion
{
    char m_pad0[0x28];
    hknpBodyId m_firstAttachedBodyId;
    char m_pad2c[0x80 - 0x2c];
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
    const hknpBodyId first = arWorld.getMotion(arWorld.getBody(aBodyId).m_motionId).m_firstAttachedBodyId;
    hknpBodyId current = first;
    do
    {
        if (current.isValid() && aBodyId != current &&
            arAttachedAndConstrainedBodies.indexOf(current) == -1)
        {
            arAttachedAndConstrainedBodies.pushBack(current);
        }
        current = arWorld.getBody(current).m_nextAttachedBodyId;
    } while (current != first);

    GatherConstrainedSystemBodiesHelper(arWorld, aBodyId, arAttachedAndConstrainedBodies);
}
}   // namespace ns_GatherConnectedBodies

// @f4 0x141d90aa0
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
    ShapeProperty* materialProperty = apParentShape ? apParentShape->GetMaterialProperty() : 0;
    if (materialProperty && materialProperty->numEntries > 0)
    {
        arMaterialOut.uiFilterInfo = materialProperty->entries[aShapeTag].filterInfo;
        uint32_t materialId = materialProperty->entries[aShapeTag].materialId;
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

// @f4 0x141d90bf0
namespace ns_AddUnique_bhkPhysicsSystem_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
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

uint32_t AddUnique_bhkPhysicsSystem_BSScrapArrayAllocator(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace ns_AddUnique_bhkPhysicsSystem_BSScrapArrayAllocator

// @f4 0x141d90ca0
namespace ns_BSCRC32_CRC_MaterialData_bhkUtilFunctions {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_MaterialData_bhkUtilFunctions: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_MaterialData_bhkUtilFunctions(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_MaterialData_bhkUtilFunctions

// @f4 0x141d90cc0
namespace ns_BSCRC32_CRC_MaterialData_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_MaterialData_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_MaterialData_BSIntToType

// @f4 0x141d90d40
namespace ns_Find_bhkPhysicsSystem_BSScrapArrayAllocator {
// An array of pointers, laid out as the engine's dynamic array.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void*& operator[](uint32_t index) { return static_cast<void**>(data)[index]; }
};

struct Owner {
    int32_t Find_bhkPhysicsSystem(void* const& item, uint32_t start);

    void* unk00;
    PointerArray items;
};

// Returns the index of the first entry equal to `item` at or after `start`, or -1.
int32_t Owner::Find_bhkPhysicsSystem(void* const& item, uint32_t start)
{
    int32_t found = -1;
    uint32_t count = items.size;
    for (uint32_t i = start; i < count && found == -1; ++i) {
        if (items[i] == item) {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_Find_bhkPhysicsSystem_BSScrapArrayAllocator

// @f4 0x141d90d90
namespace ns_Find_bhkPhysicsSystem_BSScrapArrayAllocator_bhkPhysicsSystem {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_bhkPhysicsSystem_BSScrapArrayAllocator_bhkPhysicsSystem(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_bhkPhysicsSystem_BSScrapArrayAllocator_bhkPhysicsSystem

// @f4 0x141d90e00
namespace ns_BSTScrapSet_unsigned_int_ForEach_lambda_352b0f28 {
uint64_t bhkUtilFunctions_lambda_352b0f28_operator_call(uint64_t, uint32_t);
uint64_t BSTBTreePolicy_IterateNode_lambda_352b0f28(uint64_t, uint64_t);

void BSTScrapSet_unsigned_int_ForEach_lambda_352b0f28(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    outputValue1 = arg2;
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
}   // namespace ns_BSTScrapSet_unsigned_int_ForEach_lambda_352b0f28

// @f4 0x141d90ea0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_523791d3 {
struct SlotRecord
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    uint32_t first;
    uint32_t second;
};

struct SlotRecordArray
{
    void* unk00;
    void* unk08;
    SlotRecord* data;
};

struct SlotValue
{
    uint32_t first;
    uint32_t second;
    uint16_t index;
};

struct SlotEntry
{
    SlotValue value;
    SlotEntry* next;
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
            } while (entry < last && !entry->next);
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
    };

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    SlotEntry* sentinel;
    void* allocator;
    SlotEntry* entries;

    iterator begin()
    {
        SlotEntry* first = 0;
        SlotEntry* last = 0;
        if (entries)
        {
            last = entries + capacity;
            first = entries;
            bool found = false;
            while (!found && first < last) { if (first->next) found = true; else ++first; }
        }
        return iterator(first, last);
    }
    iterator end() { SlotEntry* last = 0; if (entries) last = entries + capacity; return iterator(last); }

    void BSTScatterTableBase_ForEachImpl_lambda_523791d3(SlotRecordArray** records);
};

// Copies each entry's two values into the record its index selects.
void SlotTable::BSTScatterTableBase_ForEachImpl_lambda_523791d3(SlotRecordArray** records)
{
    for (SlotValue& value : *this)
    {
        uint16_t index = value.index;
        (*records)->data[index].first = value.first;
        (*records)->data[index].second = value.second;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_523791d3

// @f4 0x141d90f40
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c9247df6 {
struct SlotRecord
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    uint32_t first;
    uint32_t second;
};

struct SlotRecordArray
{
    void* unk00;
    void* unk08;
    SlotRecord* data;
};

struct SlotValue
{
    uint32_t first;
    uint32_t second;
    uint16_t index;
};

struct SlotEntry
{
    SlotValue value;
    SlotEntry* next;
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
            } while (entry < last && !entry->next);
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
    };

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    SlotEntry* sentinel;
    void* allocator;
    SlotEntry* entries;

    iterator begin()
    {
        SlotEntry* first = 0;
        SlotEntry* last = 0;
        if (entries)
        {
            last = entries + capacity;
            first = entries;
            bool found = false;
            while (!found && first < last) { if (first->next) found = true; else ++first; }
        }
        return iterator(first, last);
    }
    iterator end() { SlotEntry* last = 0; if (entries) last = entries + capacity; return iterator(last); }

    void BSTScatterTableBase_ForEachImpl_lambda_c9247df6(SlotRecordArray** records);
};

// Copies each entry's two values into the record its index selects.
void SlotTable::BSTScatterTableBase_ForEachImpl_lambda_c9247df6(SlotRecordArray** records)
{
    for (SlotValue& value : *this)
    {
        uint16_t index = value.index;
        (*records)->data[index].first = value.first;
        (*records)->data[index].second = value.second;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c9247df6

// @f4 0x141d90ff0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions {
struct HashEntry {
    uint32_t key0;
    uint32_t key1;
    uint16_t value;
    uint16_t unk0a;
    uint32_t unk0c;
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry* end;
};

bool BSTScatterTableKernel_GetAt_MaterialData(HashTable* table, HashEntry* buckets, uint32_t hash, const uint32_t* key, uint16_t* out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            do {
                if (entry->key0 == key[0] && entry->key1 == key[1]) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions

// @f4 0x141d91140
namespace ns_BSTBTreePolicy_IterateNode_lambda_352b0f28 {
int bhkUtilFunctions_lambda_352b0f28_operator_call(void* a, uint32_t b);

struct Node {
    uint32_t items[8];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_lambda_352b0f28(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x20);
        uint32_t* item = (uint32_t*)node;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode_lambda_352b0f28(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = bhkUtilFunctions_lambda_352b0f28_operator_call(*arg, *item);
            if (r != 1)
                return r;
            item++;
            kid++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode_lambda_352b0f28(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_352b0f28

// @f4 0x141d911d0
namespace ns_BSTScatterTableBase_KillTable_MaterialData {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_MaterialData(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MaterialData

// @f4 0x141d913f0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_MaterialData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_MaterialData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions

// @f4 0x141d91ef0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30 {
struct SceneObject;
struct SceneNode;

// Reference-counted base: the count follows the vtable and slot 1 frees the object.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

// The object attached to a scene object at 0x100; it points back at its owner.
struct AttachedObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void SetOwner(SceneObject* owner);

    SceneObject* owner;
};

struct SceneObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual SceneNode* AsNode();

    void ClearAttached()
    {
        AttachedObject* old = attached;
        if (old != NULL)
        {
            attached = NULL;
            old->DecRefCount();
        }
        if (attached != NULL && attached->owner != this)
            attached->SetOwner(this);
    }

    uint8_t unknown010[0xF0];
    AttachedObject* attached;
};

struct SceneNode : SceneObject
{
    uint8_t unknown108[0x20];
    SceneObject** children;
    unsigned short capacity;
    unsigned short childCount;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30(SceneObject* object, void* context)
{
    int result = 0;
    if (object != NULL)
    {
        object->ClearAttached();

        SceneNode* node = object->AsNode();
        if (node != NULL)
        {
            unsigned int count = node->childCount;
            for (unsigned int i = 0; i < count && result != 1; ++i)
            {
                SceneObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30(child, context);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30

// @f4 0x141d91fe0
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

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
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
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apObject, Functor& arFunctor)
    {
        BSVisitControl eResult = kContinue;
        if (apObject) {
            eResult = arFunctor(apObject);
            if (eResult == kContinue) {
                NiNode* pNode = apObject->IsNode();
                if (pNode) {
                    unsigned int uiCount = pNode->m_kChildren.GetSize();
                    for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                        eResult = TraverseScenegraphAVObjects(pNode->m_kChildren.GetAt(i), arFunctor);
                }
            }
        }
        return eResult;
    }

    template BSVisitControl TraverseScenegraphAVObjects<ScaleDynamicMassFunctor>(NiAVObject* apObject,
                                                                                 ScaleDynamicMassFunctor& arFunctor);
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor

// @f4 0x141d920c0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_05a06b36_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36

// @f4 0x141d921a0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_4187f77e_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e

// @f4 0x141d92280
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_55b07c92_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92

// @f4 0x141d92360
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_65a5f2f2_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2

// @f4 0x141d92440
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_78fd6051_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051

// @f4 0x141d92520
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_93666d3a_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a

// @f4 0x141d92600
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7 {
struct Context
{
    void* registry;
};

class Attached
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual void* Query();      // 0xc8
};

class Node
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual Node* AsNode();       // 0x20

    char pad[0x100 - 8];
    Attached* attached;           // 0x100
    char pad2[0x128 - 0x108];
    Node** children;              // 0x128
    char pad3[0x132 - 0x130];
    uint16_t childCount;                    // 0x132
};

void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(void* registry);

int BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(Node* node, Context* ctx)
{
    uint32_t i = 0;
    int result = 0;
    if (node)
    {
        Attached* a = node->attached;
        if (a)
        {
            if (a->Query())
            {
                void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(ctx->registry);
                if (slot)
                    *slot = a;
            }
        }
        Node* n = node->AsNode();
        if (n)
        {
            uint32_t count = n->childCount;
            if (count)
            {
                do
                {
                    if (result == 1)
                        break;
                    Node* child = n->children[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(child, ctx);
                    ++i;
                } while (i < count);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7

// @f4 0x141d926d0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_a6a52f4f_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f

// @f4 0x141d927b0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_b2064e20_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20

// @f4 0x141d92890
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_b4a1bce6_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6

// @f4 0x141d92970
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_cbe814fe_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe

// @f4 0x141d92a50
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_da74148e {
namespace BSVisit
{
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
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
    virtual bhkNPCollisionObject* AsbhkNPCollisionObject();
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
    NiCollisionObject** ppCollisionObject;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *ppCollisionObject = apCollisionObject;
        return *ppCollisionObject != 0 ? BSVisit::kStop : BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x141d92a50
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollisionObject = apAVObject->m_spCollisionObject;
        if (pCollisionObject && pCollisionObject->AsbhkNPCollisionObject())
        {
            eResult = visitor(pCollisionObject);
        }
        if (eResult == BSVisit::kSkipChildren)
        {
            eResult = BSVisit::kContinue;
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                uint32_t uiCount = pNode->m_children.GetSize();
                for (uint32_t i = 0; i < uiCount && eResult != BSVisit::kStop; ++i)
                {
                    eResult = BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(pNode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_da74148e

// @f4 0x141d92b30
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0993463 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_e0993463_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0993463

// @f4 0x141d92c10
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_e0a6c0a9_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9

// @f4 0x141d92cf0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_e1fd6e01_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01

// @f4 0x141d92dd0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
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
int BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = bhkUtilFunctions_lambda_f19d660e_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e

// @f4 0x141d92ff0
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
BhkPhysicsSystemPtrScrapArray* BhkPhysicsSystemPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BhkPhysicsSystem*));
    return this;
}
}   // namespace ns_BSScrapArray_bhkPhysicsSystem_ctor

// @f4 0x141d93060
namespace ns_BSScrapArray_AVLevel_ctor {
void BSTArray_AVLevel_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_AVLevel_ctor(void* apThis)
{
	BSTArray_AVLevel_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_AVLevel_ctor

// @f4 0x141d93080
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
BhkPhysicsSystemPtrScrapBSTArray* BhkPhysicsSystemPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BhkPhysicsSystem*));
    return this;
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_ctor

// @f4 0x141d930f0
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_ctor {
// The array's allocator type.  src: RTTI — it is the template argument of the
// functor vtable referenced by this function.
class BSScrapArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* self);
bool BSTArrayBase_InitialReserve(void* self, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// A scrap-allocated array: data pointer at +0, a second pointer at +8, a
// flag at +0x10 and the element count (BSTArrayBase) at +0x18.
struct ScrapArray {
    void* data;
    void* end;
    uint32_t field10;
    uint32_t pad;
    uint32_t size;
};

// Constructs a scrap array with room for the larger of the two counts and
// seeds its element count from the second.  src: RTTI (functor vtable).
ScrapArray* BSTArray_AVLevel_BSScrapArrayAllocator_ctor(ScrapArray* self, uint32_t capacity, uint32_t count)
{
    self->data = nullptr;
    self->end = nullptr;
    self->field10 = 0;
    BSTArrayBase_ctor(&self->size);
    self->size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t want = capacity > count ? capacity : count;
    if (BSTArrayBase_InitialReserve(&self->size, functor, want, 16) && count)
        self->size = count;
    return self;
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_ctor

// @f4 0x141d931a0
namespace ns_BSTBTree_ctor_hknpBodyId_BSTScrapSet {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_hknpBodyId_BSTScrapSet(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_hknpBodyId_BSTScrapSet

// @f4 0x141d931f0
namespace ns_BSTBTreePolicy_ctor_hknpBodyId_BSTScrapSet {
struct StackNode
{
    uint64_t savedRegisters[4];
    StackNode* next;
    uint64_t savedState[8];
    uint32_t usedCount;
};

struct StackPool
{
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    StackNode* first;
    StackNode* spare;

    StackPool* BSTBTreePolicy_ctor_hknpBodyId_BSTScrapSet();
};

void BSTObjectArenaScrapAllocBase_ctor(StackPool* pool);
StackNode* BSTObjectArenaScrapAlloc_Allocate(StackPool* pool, size_t size);

StackPool* StackPool::BSTBTreePolicy_ctor_hknpBodyId_BSTScrapSet()
{
    BSTObjectArenaScrapAllocBase_ctor(this);
    capacity = 8;
    count = 0;
    first = 0;
    spare = 0;
    StackNode* node = BSTObjectArenaScrapAlloc_Allocate(this, 128);
    node->usedCount = 0;
    node->next = 0;
    first = node;
    return this;
}
}   // namespace ns_BSTBTreePolicy_ctor_hknpBodyId_BSTScrapSet

// @f4 0x141d93240
namespace ns_BSTDefaultScrapScatterTable_MaterialData_unsigned_short_ctor {
extern const char BSTScatterTableKernel_deadbeef_MaterialData[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_MaterialData_unsigned_short_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_MaterialData;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_MaterialData_unsigned_short_ctor

// @f4 0x141d932a0
namespace ns_BSTHashMapBase_ctor_MaterialData {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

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

// @f4 0x141d93300
namespace ns_BSTHashMapBase_ctor_bhkUtilFunctions {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor_bhkUtilFunctions(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_bhkUtilFunctions

// @f4 0x141d93350
namespace ns_BSTScatterTableBase_ctor_MaterialData {
extern const char BSTScatterTableKernel_deadbeef_MaterialData[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_MaterialData(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_MaterialData;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_MaterialData

// @f4 0x141d93420
namespace ns_BSTScatterTableScrapAllocator_ctor_MaterialData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_MaterialData(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_MaterialData

// @f4 0x141d93460
namespace ns_BSTScrapHashMap_MaterialData_unsigned_short_ctor {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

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

// @f4 0x141d934c0
namespace ns_BSTScrapSet_hknpBodyId_ctor_bhkUtilFunctions {
// src: modding community — the allocator accessor and the sized allocation helper
void BSTObjectArenaScrapAllocBase_ctor(void* object);
void* BSTObjectArenaScrapAlloc_Allocate(void* object, uint32_t bytes);

// A 128-byte heap record owned by the collection.
struct OwnedRecord {
    char prefix[0x20];
    uint64_t handle;       // +0x20
    char middle[0x68 - 0x28];
    uint32_t flags;        // +0x68
    char suffix[0x80 - 0x6c];
};

// The collection header: allocator, element count, stride, record and spare link.
struct Collection {
    void* allocator;       // +0x00
    uint32_t count;        // +0x08
    uint32_t stride;       // +0x0c
    OwnedRecord* record;   // +0x10
    void* spare;           // +0x18
};

// src: reasoned name — constructs a collection with one freshly allocated record.
Collection* ConstructCollection(Collection* self) {
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->stride = 8;
    self->count = 0;
    self->record = nullptr;
    self->spare = nullptr;
    OwnedRecord* record = static_cast<OwnedRecord*>(BSTObjectArenaScrapAlloc_Allocate(self, 0x80));
    record->flags = 0;
    record->handle = 0;
    self->record = record;
    return self;
}
}   // namespace ns_BSTScrapSet_hknpBodyId_ctor_bhkUtilFunctions

// @f4 0x141d93520
namespace ns_CombinedData_ctor {
struct Object;

struct Object
{
    void* m0;
    uint32_t m8;
    uint32_t mc;
    void* m10;
    uint32_t m18;
    uint32_t m1c;
    void* m20;
    uint32_t m28;
    uint32_t m2c;
    void* m30;
    uint32_t m38;
    uint32_t m3c;
    uint32_t m40;
    uint32_t m44;
    uint32_t m48;
    uint32_t m4c;
    uint32_t m50;
    uint32_t m54;
    void* m58;
    void* m60;
    void* m68;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char hkGeometry_vftable[];
extern char BSTScatterTableKernel_deadbeef_MaterialData[];
extern uint8_t MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

Object* CombinedData_ctor(Object* apArg1)
{
    uint32_t zero = 0;
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = hkGeometry_vftable;
    (&apArg1->m10)[0] = (void*)zero;
    zero = 0;
    (&apArg1->m18)[0] = zero;
    apArg1->m1c = 0x80000000;
    (&apArg1->m20)[0] = (void*)zero;
    (&apArg1->m28)[0] = zero;
    auto t1 = apArg1->m2c;
    (*(decltype(t1)*)(0x2c + (char*)apArg1)) = 0x80000000;
    (&apArg1->m30)[0] = (void*)zero;
    (&apArg1->m38)[0] = zero;
    apArg1->m3c = 0x80000000;
    (&apArg1->m4c)[0] = zero;
    (&apArg1->m50)[0] = zero;
    (&apArg1->m54)[0] = zero;
    (&apArg1->m58)[0] = BSTScatterTableKernel_deadbeef_MaterialData;
    if (2 != MemoryManager_Instance_uiinitFence)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    auto* fieldPtr1 = &apArg1->m60;
    (fieldPtr1)[0] = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    (&apArg1->m68)[0] = (void*)zero;
    return apArg1;
}
}   // namespace ns_CombinedData_ctor

// @f4 0x141d93640
namespace ns_hknpDefaultCompressedMeshShapeCinfo_ctor {
// src: PC_PDB_2019 0x141d93640

struct hkGeometry;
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
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_ctor

// @f4 0x141d936a0
namespace ns_hknpShapeInstance_ctor_hknpShape {
// src: PC_PDB_2019 0x141d936a0
// Constructs an hknpShapeInstance with identity defaults, then applies shape and transform.

class hknpShape;

struct hkVector4f
{
    __m128 m_quad;
};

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
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_bhkPhysicsSystem_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_bhkPhysicsSystem_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_bhkPhysicsSystem_dtor

// @f4 0x141d93770
namespace ns_BSScrapArray_AVLevel_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_AVLevel_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_AVLevel_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_AVLevel_dtor

// @f4 0x141d937a0
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_dtor

// @f4 0x141d937d0
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_AVLevel_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_AVLevel_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_dtor

// @f4 0x141d93840
namespace ns_BSTScatterTableBase_dtor_MaterialData {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_MaterialData(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_MaterialData(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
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
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_MaterialData

// @f4 0x141d93930
namespace ns_CombinedData_dtor {
struct RefCounted {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    union {
        uint32_t refCount;
        struct CountHalves {
            uint16_t lowCount;
            uint16_t flag;
        } halves;
    };
};

struct SubObject {
    uint64_t unk00;
};

struct Element {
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
    RefCounted* object;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Element* data;
    uint32_t size;
    uint32_t capacity;
    uint64_t unk40;
    SubObject sub;
};

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc);
}

void BSTScatterTableBase_dtor_MaterialData(SubObject* sub, void* arg);
void hkGeometry_dtor(Container* container);

void CombinedData_dtor(Container* container, void* arg)
{
    BSTScatterTableBase_dtor_MaterialData(&container->sub, arg);

    int index = (int)container->size - 1;
    Element* data = container->data;
    for (; index >= 0; --index) {
        RefCounted* object = data[index].object;
        if (object != 0 && object->halves.flag != 0) {
            uint32_t newCount;
            for (;;) {
                uint32_t count = object->refCount;
                newCount = (((count - 1) ^ count) & 0xffff) ^ count;
                if (_InterlockedCompareExchange((long*)&object->refCount, (long)newCount, (long)count) == (long)count)
                    break;
            }
            if ((uint16_t)newCount == 0)
                object->unk18();
        }
        data[index].object = 0;
    }

    uint32_t capacity = container->capacity;
    container->size = 0;
    if ((int)capacity >= 0)
        GlobalAllocator()->unk20(container->data, (capacity & 0x3fffffff) * 128);
    container->data = 0;
    container->capacity = 0x80000000;
    return hkGeometry_dtor(container);
}
}   // namespace ns_CombinedData_dtor

// @f4 0x141d93a60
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

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpCompressedMeshShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpCompressedMeshShape_operator_new

// @f4 0x141d93a90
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

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpMaskedShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpMaskedShape_operator_new

// @f4 0x141d93ac0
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

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpStaticCompoundShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpStaticCompoundShape_operator_new

// @f4 0x141d93af0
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

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpBSMaterial_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpBSMaterial_operator_delete

// @f4 0x141d93b40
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

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCompressedMeshShapeCinfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x38);
    }
}
}   // namespace ns_hknpCompressedMeshShapeCinfo_operator_delete

// @f4 0x141d93b80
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

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpDefaultCompressedMeshShapeCinfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x50);
    }
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_operator_delete

// @f4 0x141d93cb0
namespace ns_ScaleDynamicMassFunctor_operator_call {
extern "C" void* bhkNPCollisionObject_GetbhkNPCollisionObject(void* self);
extern "C" float bhkNPCollisionObject_GetMass(void* self);
extern "C" bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(void* self);
extern "C" void bhkNPCollisionObject_SetMass(void* self, float value);

extern "C" int ScaleDynamicMassFunctor_operator_call(float* self, void* arg)
{
    void* obj = bhkNPCollisionObject_GetbhkNPCollisionObject(arg);
    float value = bhkNPCollisionObject_GetMass(obj);
    bool flag = bhkNPCollisionObject_IsBodyStaticOrKeyframed(obj);
    if (!flag && value > 0.0f) {
        value = value * *self;
        bhkNPCollisionObject_SetMass(obj, value);
    }
    return 0;
}
}   // namespace ns_ScaleDynamicMassFunctor_operator_call

// @f4 0x141d93d10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MaterialData {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_MaterialData(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MaterialData

// @f4 0x141d93d60
namespace ns_hknpBSMaterial_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpBSMaterial_scalar_deleting_dtor

// @f4 0x141d93dc0
namespace ns_hknpCompressedMeshShapeCinfo_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpCompressedMeshShapeCinfo_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpCompressedMeshShapeCinfo_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpCompressedMeshShapeCinfo_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x38));
  }
  return argument1;
}
}   // namespace ns_hknpCompressedMeshShapeCinfo_scalar_deleting_dtor

// @f4 0x141d93e00
namespace ns_hknpDefaultCompressedMeshShapeCinfo_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpCompressedMeshShapeCinfo_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpDefaultCompressedMeshShapeCinfo_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hknpCompressedMeshShapeCinfo_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x50));
  }
  return argument1;
}
}   // namespace ns_hknpDefaultCompressedMeshShapeCinfo_scalar_deleting_dtor

// @f4 0x141d93e40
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
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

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
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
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

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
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
        T* item = static_cast<T*>(this->data) + aiStartIndex;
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

// @f4 0x141d93ea0
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Add {
extern uint64_t BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve(void);

int BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Add(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x141d949a0
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_AddUninitialized {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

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

// @f4 0x141d94a40
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

void BSScrapArrayAllocator_Deallocate(Object*, unsigned char);

void BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Clear(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m8 != 0)
    {
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1, apArg2);
        }
        apArg1->m18 = 0;
    }
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Clear

// @f4 0x141d94a70
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

void BSScrapArrayAllocator_Deallocate(Object*, unsigned char);

void BSTArray_AVLevel_BSScrapArrayAllocator_Clear(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m8 != 0)
    {
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1, apArg2);
        }
        apArg1->m18 = 0;
    }
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Clear

// @f4 0x141d94b50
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

template <class Entry> struct BSTScatterTableScrapAllocator {};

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
    Entry const* result = 0;
    if (apTable) {
        unsigned int idx = aHashValue & (uiSize - 1);
        Entry const* entry = apTable + idx;
        if (entry && entry->next) {
            do {
                if (entry->key.a == aKey.a && entry->key.b == aKey.b) { result = entry; break; }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2

// @f4 0x141d94bc0
namespace ns_BSTScatterTableBase_GetAtImpl_MaterialData {
// BSTScatterTableBase<BSTScatterTableTraits<`anonymous namespace'::MaterialData,unsigned short,...> >::GetAtImpl
// src: PC_PDB_2019 0x141d94bc0
namespace BSCRC32 { void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiStart); }

struct LocalMaterialData
{
    unsigned int uiA;
    unsigned int uiB;
    bool operator==(const LocalMaterialData& rhs) const { return uiA == rhs.uiA && uiB == rhs.uiB; }
};

struct Entry
{
    LocalMaterialData key;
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

    unsigned int CalculateHash(const LocalMaterialData& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *(const unsigned __int64*)&aKey, 0);
        return uiHash;
    }
    __forceinline Entry* FindEntry(const LocalMaterialData& aKey) const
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
    bool BSTScatterTableBase_GetAtImpl_MaterialData(const LocalMaterialData& aKey, unsigned short& aValue) const;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_MaterialData(const LocalMaterialData& aKey, unsigned short& aValue) const
{
    Entry* pEntry = FindEntry(aKey);
    bool bFound = pEntry != 0;
    if (bFound)
        aValue = pEntry->value;
    return bFound;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MaterialData

// @f4 0x141d94c70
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
        const unsigned short usValue = usIndex;
        kMaterialIndices.Insert(arMaterial, usValue);
    }
    return usIndex;
}
}   // namespace ns_CombinedData_GetMaterialIndex

// @f4 0x141d94da0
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
struct LocalMaterialData
{
    unsigned __int64 unk00;    // 0x00
};

// One slot: its key and mapped value first, then the link that keeps the
// bucket chain; a zero link marks a slot that was never used or was freed.
struct LocalBSTScatterTableEntry
{
    LocalMaterialData            key;     // 0x00
    unsigned short                    value;   // 0x08
    LocalBSTScatterTableEntry*   next;    // 0x10  null while the slot is free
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
    LocalBSTScatterTableEntry* pEntry = 0;
    if (uiFree)
    {
        unsigned int uiMask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & uiMask;
            if (apTable[uiLastFree].next == 0)
                pEntry = &apTable[uiLastFree];
        }
        while (pEntry == 0);
        --uiFree;
    }
    return pEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MaterialData

// @f4 0x141d94e20
namespace ns_BSTScatterTableDefaultHashPolicy_MaterialData_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_MaterialData_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_MaterialData_Hash

// @f4 0x141d94e90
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

void BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_InitialReserve(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_InitialReserve(&apArg1->m18, &tmp, apArg2, 8);
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_InitialReserve

// @f4 0x141d94ed0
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

void BSTArray_AVLevel_BSScrapArrayAllocator_InitialReserve(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_InitialReserve(&apArg1->m18, &tmp, apArg2, 0x10);
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InitialReserve

// @f4 0x141d94f10
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InitialSetup {
// The array of AVLevel records that the Havok utilities build up, and the
// scrap-heap allocator it uses.

class ScrapHeap;

// Allocator backed by the calling thread's scrap heap.
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;    // 0x00
    void* pData;         // 0x08
    unsigned int Count;  // 0x10
};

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

// @f4 0x141d94f90
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Insert {
struct Element
{
    void* first;
    void* second;
};

class BSScrapArrayAllocator
{
public:
    void* heap;
    Element* data;
    uint32_t capacity;
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;
    bool Insert(uint32_t aiIndex, const Element& aValue);
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool ScrapArray::Insert(uint32_t aiIndex, const Element& aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool inserted = BSTArrayBase_InsertUninitialized(&base, functor, data, capacity, aiIndex, sizeof(Element));
    if (inserted)
        new (data + aiIndex) Element(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Insert

// @f4 0x141d95010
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

bool BSTArray_AVLevel_BSScrapArrayAllocator_InsertUninitialized(void* storage, uint32_t index)
{
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    Functor functor;
    uint32_t capacity = array->capacity;
    void* data = array->data;
    functor.allocator = storage;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    return BSTArrayBase_InsertUninitialized(&array->elements, &functor, data, capacity, index, 0x10);
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InsertUninitialized

// @f4 0x141d95050
namespace ns_BSTScatterTableKernel_NoOpFunctor_MaterialData {
// Empty stub: returns immediately without touching any state.
void BSTScatterTableKernel_NoOpFunctor_MaterialData() {
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_MaterialData

// @f4 0x141d95060
namespace ns_BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey {
// src: PC_PDB_2019 0x141d95060
struct BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey
{
    BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey();
};

BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey::BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey()
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey

// @f4 0x141d95070
namespace ns_BSTScatterTableEntry_QKey_MaterialData {
// src: PC_PDB_2019 0x141d95070  `anonymous namespace'::MaterialData const& BSTScatterTableEntry<`anonymous namespace'::MaterialData,unsigned short,BSTScatterTableDefaultKVStorage>::QKey() const
struct BSTScatterTableEntry_QKey_MaterialData
{
    BSTScatterTableEntry_QKey_MaterialData();
};

BSTScatterTableEntry_QKey_MaterialData::BSTScatterTableEntry_QKey_MaterialData()
{
}
}   // namespace ns_BSTScatterTableEntry_QKey_MaterialData

// @f4 0x141d95080
namespace ns_BSTHashMapBase_QSize_BSTBTreePolicy {
// src: PC_PDB_2019 0x141d95080
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int BSTHashMapBase_QSize_BSTBTreePolicy() const;
};

int hkArrayBase::BSTHashMapBase_QSize_BSTBTreePolicy() const
{
    return size;
}
}   // namespace ns_BSTHashMapBase_QSize_BSTBTreePolicy

// @f4 0x141d95090
namespace ns_BSTHashMapBase_QSize_MaterialData {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
};
unsigned int BSTHashMapBase_QSize_MaterialData(const Record* record)
{
    return record->unk0c - record->unk10;
}
}   // namespace ns_BSTHashMapBase_QSize_MaterialData

// @f4 0x141d950a0
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_QSize {
// src: PC_PDB_2019 0x141d950a0
struct BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_QSize
{
    uint8_t pad0[0x38];   // 0x00
    int value;                // 0x38
    int get() const;
};

int BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_QSize::get() const
{
    return value;
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x141d950b0
namespace ns_BSTScrapSet_unsigned_int_QSize {
// src: PC_PDB_2019 0x141d950b0  unsigned int BSTScrapSet<unsigned int>::QSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int BSTScrapSet_unsigned_int_QSize() const;
};

int hkArrayBase::BSTScrapSet_unsigned_int_QSize() const
{
    return size;
}
}   // namespace ns_BSTScrapSet_unsigned_int_QSize

// @f4 0x141d950c0
namespace ns_BSTBTreePolicy_QSizeImpl {
// src: PC_PDB_2019 0x141d950c0  unsigned int BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::QSizeImpl() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int BSTBTreePolicy_QSizeImpl() const;
};

int hkArrayBase::BSTBTreePolicy_QSizeImpl() const
{
    return size;
}
}   // namespace ns_BSTBTreePolicy_QSizeImpl

// @f4 0x141d950d0
namespace ns_BSTScatterTableBase_QSizeImpl_MaterialData {
struct Unk {
    int unk00;
    int unk04;
    int unk08;
};

int BSTScatterTableBase_QSizeImpl_MaterialData(Unk* self) {
    return self->unk04 - self->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_MaterialData

// @f4 0x141d950e0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_MaterialData {
extern unsigned char BSTScatterTableKernel_deadbeef_MaterialData[];

void* BSTScatterTableKernel_QTerminatorAddr_MaterialData()
{
    return BSTScatterTableKernel_deadbeef_MaterialData;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_MaterialData

// @f4 0x141d950f0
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

// @f4 0x141d95100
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

// @f4 0x141d95110
namespace ns_BSTScatterTableBase_Rehash_MaterialData {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_MaterialData();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_MaterialData()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_MaterialData

// @f4 0x141d951f0
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve {
class hknpBody;

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int aSize) const;

    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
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
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x141d95290
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2 {
class BSTScatterTable {
public:
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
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

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_MaterialData(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2

// @f4 0x141d953e0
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
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_MaterialData();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_MaterialData();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions_2

// @f4 0x141d954a0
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

class hkMemoryAllocator
{
public:
    void* vtable;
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

// @f4 0x141d95510
namespace ns_hkArrayBase_hknpShapeInstance_pushBack {
struct BigEntryArray
{
    void* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, BigEntryArray* array, int itemSize);
void hknpShapeInstance_ctor_hknpCompoundShape(void* dest, const void* src);

void hkArrayBase_hknpShapeInstance_pushBack(BigEntryArray* array, void* lock, const void* src)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x80);

    char* slot = (char*)array->data + ((int64_t)array->size << 7);
    if (slot != 0)
        hknpShapeInstance_ctor_hknpCompoundShape(slot, src);

    array->size++;
}
}   // namespace ns_hkArrayBase_hknpShapeInstance_pushBack

// @f4 0x141d95570
namespace ns_hkArrayBase_hknpBSMaterial_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpBSMaterial_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_reserve

// @f4 0x141d955c0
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

// @f4 0x141d957b0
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

// @f4 0x141d957c0
namespace ns_hkArrayBase_hknpBSMaterial_getSize {
// src: PC_PDB_2019 0x141d957c0  int hkArrayBase<hknpBSMaterial>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_getSize

// @f4 0x141d957d0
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

// @f4 0x141d957e0
namespace ns_hkArrayBase_hkGeometry_Triangle_isEmpty {
// A one-byte yes/no result returned by value.
struct BoolResult
{
	bool m_value;  // 00
};

// An object holding a 32-bit count at +8.
struct CountedObject
{
	void* unk00;
	unsigned int m_count;  // 08

	BoolResult hkArrayBase_hkGeometry_Triangle_isEmpty() const;
};

// Returns whether the count is zero.
BoolResult CountedObject::hkArrayBase_hkGeometry_Triangle_isEmpty() const
{
	BoolResult result;
	result.m_value = m_count == 0;
	return result;
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_isEmpty

// @f4 0x141d957f0
namespace ns_hkcdRayCastResult_isInsideHit {
// Stand-in for the object whose first dword is a flags word.
class FlagObject {
public:
    int flags;
    int hkcdRayCastResult_isInsideHit();
};

// Returns the flags word masked with bit 2 (value 4).
int FlagObject::hkcdRayCastResult_isInsideHit()
{
    return flags & 4;
}
}   // namespace ns_hkcdRayCastResult_isInsideHit

// @f4 0x141d95800
namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_pushBack {
struct HavokAllocator;
struct HavokReferencedObject;

struct CollisionEntry
{
    __m128 firstTransformColumn;
    __m128 secondTransformColumn;
    __m128 thirdTransformColumn;
    __m128 translation;
    __m128 bounds;
    HavokReferencedObject* shape;
    std::aligned_storage<0x28, 8>::type shapeState;
};

struct CollisionEntries
{
    CollisionEntry* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(HavokAllocator* allocator, CollisionEntries* array, int32_t entrySize);
void hknpShapeInstance_ctor_hknpCompoundShape(CollisionEntry* destination, const CollisionEntry& source);

void hkArray_hknpShapeInstance_hkContainerHeapAllocator_pushBack(CollisionEntries* array, const CollisionEntry& source)
{
    if (static_cast<uint32_t>(array->count) == (array->capacityAndFlags & 0x3fffffffu))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(CollisionEntry));

    CollisionEntry* destination = array->entries + array->count;
    if (destination)
        hknpShapeInstance_ctor_hknpCompoundShape(destination, source);
    ++array->count;
}
}   // namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_pushBack

// @f4 0x142af7aa0
namespace ns_init_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC {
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
}   // namespace ns_init_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC

// @f4 0x142af7ad0
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkUtilFunctions {
extern float fHk2BSScaleSC_bhkUtilFunctions;
extern float fBS2HkScaleSC_bhkUtilFunctions;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkUtilFunctions()
{
    fBS2HkScaleSC_bhkUtilFunctions = 1.0f / fHk2BSScaleSC_bhkUtilFunctions;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkUtilFunctions

// @f4 0x142af7af0
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkUtilFunctions {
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
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkUtilFunctions

// @f4 0x142bfff10
namespace ns_atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC;
void BSFixedString_dtor(void *object);

void atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC() { BSFixedString_dtor(&bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC); }
}   // namespace ns_atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC
