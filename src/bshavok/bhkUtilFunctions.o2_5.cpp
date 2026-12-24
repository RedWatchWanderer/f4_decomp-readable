// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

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
void* bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(void* map, const uint32_t* key);

// Looks the key up with bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId and returns the found entry's value (+0x10), or null.
void* bhkUtilFunctions_GetAVObjectFromBodyID(void* map, uint32_t key)
{
    char* entry = static_cast<char*>(bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(map, &key));
    if (entry) {
        return *reinterpret_cast<void**>(entry + 0x10);
    }
    return 0;
}
}   // namespace ns_bhkUtilFunctions_GetAVObjectFromBodyID

// @f4 0x141d8c7a0
namespace ns_bhkUtilFunctions_GenerateCombinedShape_hkLocalArray_hknpBodyCinfo_hkVector4f {
void TGenerateCombinedShape_hkLocalArray_hknpBodyCinfo();

void bhkUtilFunctions_GenerateCombinedShape_hkLocalArray_hknpBodyCinfo_hkVector4f(void)
{
    TGenerateCombinedShape_hkLocalArray_hknpBodyCinfo();
    return;
}
}   // namespace ns_bhkUtilFunctions_GenerateCombinedShape_hkLocalArray_hknpBodyCinfo_hkVector4f

// @f4 0x141d8c7b0
namespace ns_bhkUtilFunctions_GenerateCombinedShape_bhkUtilFunctions {
void TGenerateCombinedShape_bhkUtilFunctions();

void bhkUtilFunctions_GenerateCombinedShape_bhkUtilFunctions(void)
{
    TGenerateCombinedShape_bhkUtilFunctions();
    return;
}
}   // namespace ns_bhkUtilFunctions_GenerateCombinedShape_bhkUtilFunctions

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
namespace ns_bhkUtilFunctions_AddVelocity_NiAVObject_hkVector4f_bool {
struct ActionContext;

struct ActionParams {
    uint64_t handle;
    bool* flag;
};

extern void BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(ActionContext* context, const ActionParams& params);

// bhkUtilFunctions_AddVelocity_NiAVObject_hkVector4f_bool: 39 bytes.
// src: staging blob f4blk; no named symbol recovered, so bhkUtilFunctions_AddVelocity_NiAVObject_hkVector4f_bool.
void bhkUtilFunctions_AddVelocity_NiAVObject_hkVector4f_bool(ActionContext* context, uint64_t handle, bool flag)
{
    ActionParams params;
    params.handle = handle;
    params.flag = &flag;
    BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(context, params);
}
}   // namespace ns_bhkUtilFunctions_AddVelocity_NiAVObject_hkVector4f_bool

// @f4 0x141d8cee0
namespace ns_bhkUtilFunctions_AddVelocity_NiAVObject_NiPoint3_bool {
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

void bhkUtilFunctions_AddVelocity_NiAVObject_NiPoint3_bool(void* object, Vector3* source, uint8_t flag)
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
}   // namespace ns_bhkUtilFunctions_AddVelocity_NiAVObject_NiPoint3_bool

// @f4 0x141d8cf50
namespace ns_bhkUtilFunctions_AddAngularVelocity_NiAVObject_hkVector4f_bool {
struct Arguments {
    void* value;
    bool* flag;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(void* object, Arguments* arguments);

// Packs the value and the address of the flag into a local record for BSVisit_TraverseScenegraphNPCollision_lambda_e0993463.
void bhkUtilFunctions_AddAngularVelocity_NiAVObject_hkVector4f_bool(void* object, void* value, bool flag)
{
    Arguments arguments;
    arguments.value = value;
    arguments.flag = &flag;
    BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(object, &arguments);
}
}   // namespace ns_bhkUtilFunctions_AddAngularVelocity_NiAVObject_hkVector4f_bool

// @f4 0x141d8cf80
namespace ns_bhkUtilFunctions_AddAngularVelocity_NiAVObject_NiPoint3_bool {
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

void bhkUtilFunctions_AddAngularVelocity_NiAVObject_NiPoint3_bool(void* object, Vector3* source, uint8_t flag)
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
}   // namespace ns_bhkUtilFunctions_AddAngularVelocity_NiAVObject_NiPoint3_bool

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
