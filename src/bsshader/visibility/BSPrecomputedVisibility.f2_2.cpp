// Functions of bsshader/visibility/BSPrecomputedVisibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1427ad1f0
namespace ns_BSPrecomputedVisibility_CellVisibilityData_CheckPointInTome {
extern "C" void Umbra_Tome_getBounds(void* self, void* out1, void* out2);

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
};

extern "C" bool BSPrecomputedVisibility_CellVisibilityData_CheckPointInTome(Cls* self, const Vec3* point)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        float minv[4];
        float maxv[4];
        Umbra_Tome_getBounds(p, minv, maxv);
        float x = point->x;
        if (x > minv[0]) {
            float y = point->y;
            if (y > minv[1]) {
                float z = point->z;
                if (z > minv[2]) {
                    if (x < maxv[0]) {
                        if (y < maxv[1]) {
                            if (z < maxv[2]) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_CheckPointInTome

// @f4 0x1427ae1a0
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_IsPointInBounds {
namespace Umbra
{
class Vector3
{
public:
    float x;
    float y;
    float z;
};

class TomeCollection
{
public:
    void getBounds(Vector3& aabbMin, Vector3& aabbMax) const;
};
}

extern float real_7f7fffff;
extern float real_ff7fffff;
void Umbra_Tome_getBounds(void* tome, Umbra::Vector3* aabbMin, Umbra::Vector3* aabbMax);

namespace BSPrecomputedVisibility
{
class MultiCellVisibilityData
{
public:
    bool IsPointInBounds(NiPoint3 const& arPosition, float aBuffer) const;

private:
    unsigned char pad00[0xd8];
    void* pSingleCellUmbraTome;
    Umbra::TomeCollection* spUmbraTomeCollection;
};
}

// src: PC_PDB_2019 0x1427ae1a0
bool BSPrecomputedVisibility::MultiCellVisibilityData::IsPointInBounds(NiPoint3 const& arPosition, float aBuffer) const
{
    Umbra::Vector3 aabbMin;
    Umbra::Vector3 aabbMax;

    aabbMin.x = real_7f7fffff;
    aabbMin.y = real_7f7fffff;
    aabbMin.z = real_7f7fffff;
    aabbMax.x = real_ff7fffff;
    aabbMax.y = real_ff7fffff;
    aabbMax.z = real_ff7fffff;

    if (*(int*)((unsigned char*)this + 0x80) == 1) {
        if (pSingleCellUmbraTome)
            Umbra_Tome_getBounds(pSingleCellUmbraTome, &aabbMin, &aabbMax);
    } else {
        if (spUmbraTomeCollection) {
            Umbra::TomeCollection* collection = *(Umbra::TomeCollection**)((unsigned char*)spUmbraTomeCollection + 8);
            if (collection)
                collection->getBounds(aabbMin, aabbMax);
        }
    }

    aabbMin.x -= aBuffer;
    aabbMin.y -= aBuffer;
    aabbMin.z -= aBuffer;
    aabbMax.x += aBuffer;
    aabbMax.y += aBuffer;
    aabbMax.z += aBuffer;

    if (arPosition.x < aabbMin.x || arPosition.y < aabbMin.y || arPosition.z < aabbMin.z ||
        arPosition.x > aabbMax.x || arPosition.y > aabbMax.y || arPosition.z > aabbMax.z)
        return false;

    return true;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_IsPointInBounds
