// Functions of bsmain/BSMultiStreamInstanceTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141cc45a0
namespace ns_BSMultiStreamInstanceTriShape_OnVisible {
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct NiPlane {
    NiPoint3 normal;
    float constant;
};

struct NiFrustumPlanesExtra {
    uint32_t field_0;
    uint32_t field_4;
};

struct NiFrustumPlanes {
    NiPlane cullingPlanes[6];
    uint32_t activePlanes;
    uint32_t field_64;
    NiFrustumPlanesExtra field_68;
};

struct NiMatrix3 {
    float entry[3][4];
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiCamera {
    uint8_t field_00[0x70];
    NiTransform world;
};

struct NiCullingProcess {
    uint8_t field_00[0x18];
    NiCamera* camera;
    uint8_t field_20[0x1c];
    NiFrustumPlanes planes;
};

struct BSMultiStreamInstance {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_0a();
    virtual void vfunc_0b();
    virtual void vfunc_0c();
    virtual void vfunc_0d();
    virtual void vfunc_0e();
    virtual void vfunc_0f();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_1a();
    virtual void vfunc_1b();
    virtual void vfunc_1c();
    virtual void vfunc_1d();
    virtual void vfunc_1e();
    virtual void vfunc_1f();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_2a();
    virtual void vfunc_2b();
    virtual bool IsVisible(NiFrustumPlanes& planes);

    uint8_t field_08[0x48];
    bool visible;
    bool culled;
};

struct BSMultiStreamInstanceTriShape {
    uint8_t field_00[0x170];
    BSTArrayHeapAllocator instanceAllocator;
    BSTArrayBase instanceArray;
    uint8_t field_184[0xc];
    float viewDistance;
};

NiPlane* NiPlane_ctor_NiPoint3_NiPoint3(NiPlane* plane, const NiPoint3& normal, const NiPoint3& point);
void BSGeometry_OnVisible(BSMultiStreamInstanceTriShape* shape, NiCullingProcess* process);

// Tests every instance against the culling planes, with the far plane pulled in to the view distance when one is
// set, and reports the shape as visible when any instance passed.
void BSMultiStreamInstanceTriShape_OnVisible(BSMultiStreamInstanceTriShape* shape, NiCullingProcess* process)
{
    NiFrustumPlanes planes = process->planes;
    float viewDistance = shape->viewDistance;
    if (viewDistance != 0.0f) {
        const NiTransform& world = process->camera->world;
        NiPoint3 direction(world.rotate.entry[0][0], world.rotate.entry[0][1], world.rotate.entry[0][2]);
        NiPoint3 point = direction * viewDistance;
        point += world.translate;
        NiPoint3 normal = -direction;
        NiPlane farPlane;
        planes.cullingPlanes[1] = *NiPlane_ctor_NiPoint3_NiPoint3(&farPlane, normal, point);
    }

    uint32_t visibleCount = 0;
    for (uint32_t index = 0; index < shape->instanceArray.size; ++index) {
        BSMultiStreamInstance* instance = static_cast<BSMultiStreamInstance**>(shape->instanceAllocator.data)[index];
        if (instance) {
            if (!instance->culled) {
                uint32_t activePlanes = planes.activePlanes;
                bool visible = instance->IsVisible(planes);
                instance->visible = visible;
                planes.activePlanes = activePlanes;
                visibleCount += visible;
            } else {
                instance->visible = false;
            }
        }
    }
    if (visibleCount != 0) {
        BSGeometry_OnVisible(shape, process);
    }
}
}   // namespace ns_BSMultiStreamInstanceTriShape_OnVisible
