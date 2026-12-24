// Functions of shared/tempeffects/BSTerrainEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14073aa90
namespace ns_BSTerrainEffect_BoneAdjustment_SampleOrientation {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 cross(const NiPoint3 &p) const {
        return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
    }
    void unitize() {
        float square = y * y;
        square += x * x;
        square += z * z;
        float length = sqrtf(square);
        if (length > 1e-6f) {
            float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

struct __declspec(align(16)) NiMatrix3 {
    float entry[3][4];
    NiPoint3 rotate(const NiPoint3 &p) const {
        return NiPoint3(entry[1][0] * p.y + entry[0][0] * p.x + entry[2][0] * p.z,
                        entry[1][1] * p.y + entry[0][1] * p.x + entry[2][1] * p.z,
                        entry[1][2] * p.y + entry[0][2] * p.x + entry[2][2] * p.z);
    }
};

extern const NiPoint3 NiPoint3_UNIT_Z, NiPoint3_ZERO_2;
struct Terrain;
extern Terrain* tes_2;
bool TES_GetLandNormal(Terrain*, const NiPoint3&, NiPoint3&, NiPoint3&);
struct SceneObject {
    char transformData[160];
    NiPoint3 position;
};
struct Alignment {
    NiMatrix3 rotation;
    SceneObject* object;
};
void NiMatrix3_MakeRotation_float_float_float_float(NiMatrix3*, float, float, float, float);

void BSTerrainEffect_BoneAdjustment_SampleOrientation(Alignment* alignment, const NiMatrix3& basis) {
    NiPoint3 surface, normal;
    TES_GetLandNormal(tes_2, alignment->object->position, surface, normal);
    NiPoint3 direction = basis.rotate(normal);
    NiPoint3 axis = direction.cross(NiPoint3_UNIT_Z);
    axis.unitize();
    if (axis.x != NiPoint3_ZERO_2.x || axis.y != NiPoint3_ZERO_2.y || axis.z != NiPoint3_ZERO_2.z) {
        float dot = direction.x * NiPoint3_UNIT_Z.x;
        dot += direction.y * NiPoint3_UNIT_Z.y;
        dot += direction.z * NiPoint3_UNIT_Z.z;
        float angle = dot > -1.0f ? (dot < 1.0f ? acosf(dot) : 0.0f) : 3.14159274f;
        NiMatrix3_MakeRotation_float_float_float_float(&alignment->rotation, angle, axis.x, axis.y, axis.z);
    }
}
}   // namespace ns_BSTerrainEffect_BoneAdjustment_SampleOrientation

// @f4 0x14073d140
namespace ns_PhysicsWorldHandler_AddToWorld {
struct Point3 {
    float x;
    float y;
    float z;

    bool operator==(const Point3& other) const { return x == other.x && y == other.y && z == other.z; }
};

struct Vector4 {
    Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    float x;
    float y;
    float z;
    float w;
};

// The body's id, returned by value.
struct Unknown_Id {
    ~Unknown_Id() {}

    uint32_t value;
};

struct Unknown_World;
class Unknown_Body {
public:
    Unknown_Id bhkNPCollisionObject_GetBodyId();
};
struct Unknown_Entity;

extern Point3 NiPoint3_ZERO_2;
extern float fBS2HkScaleSC_BSTerrainEffect;
extern Vector4 g_vectorfConstants_31_m128_f32_0;

void bhkWorld_AddObjects(Unknown_World* world, Unknown_Entity* entity, bool arg2, bool arg3, uint32_t arg4, bool arg5, void* arg6);
Unknown_Body* bhkNPCollisionObject_GetbhkNPCollisionObject(Unknown_Entity* entity);
bool bhkNPCollisionObject_IsTrigger(Unknown_Body* body);
void bhkNPCollisionObject_SetLinearVelocity(Unknown_Body* body, const Vector4* linear);
void bhkNPCollisionObject_SetAngularVelocity(Unknown_Body* body, const Vector4* angular);

class Unknown {
public:
    uint64_t unk00;
    Unknown_World* unk08;
    uint32_t unk10;

    void PhysicsWorldHandler_AddToWorld(Unknown_Entity* entity, const Point3* linear, const Point3* angular);
};

// Sets the entity's linear and angular velocity, scaled to the physics world.
void Unknown::PhysicsWorldHandler_AddToWorld(Unknown_Entity* entity, const Point3* linear, const Point3* angular)
{
    if (!unk08) {
        return;
    }
    bhkWorld_AddObjects(unk08, entity, true, true, unk10, true, nullptr);
    Unknown_Body* body = bhkNPCollisionObject_GetbhkNPCollisionObject(entity);
    if (!body) {
        return;
    }
    if (body->bhkNPCollisionObject_GetBodyId().value == 0x7fffffff) {
        return;
    }
    if (bhkNPCollisionObject_IsTrigger(body)) {
        return;
    }
    if (*linear == NiPoint3_ZERO_2 && *angular == NiPoint3_ZERO_2) {
        bhkNPCollisionObject_SetLinearVelocity(body, &g_vectorfConstants_31_m128_f32_0);
    } else {
        float scale = fBS2HkScaleSC_BSTerrainEffect;
        Vector4 linearScaled(linear->x * scale, linear->y * scale, linear->z * scale, 0.0f);
        Vector4 angularScaled(angular->x * scale, angular->y * scale, angular->z * scale, 0.0f);
        bhkNPCollisionObject_SetLinearVelocity(body, &linearScaled);
        bhkNPCollisionObject_SetAngularVelocity(body, &angularScaled);
    }
}
}   // namespace ns_PhysicsWorldHandler_AddToWorld
