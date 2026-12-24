// Functions of bshavok/bhkPhysicsSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"

// @f4 0x141d839e0
namespace ns_bhkPhysicsSystem_CopyMembers {
class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpPhysicsSystem;

struct NiCloningProcess
{
    unsigned char m_kCloneMap[48];
    unsigned char m_kProcessMap[48];
    int m_eCopyType;
    char m_cAppendChar;
    char padding[3];
    NiPoint3 Scale;
};

class bhkPhysicsSystem
{
public:
    unsigned char NiObjectBase[16];
    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;

    void CopyMembers(bhkPhysicsSystem* apDest, NiCloningProcess& arCloning);
};

extern "C" {
extern const float real_3f800000;
void NiObject_CopyMembers(void* source, void* destination, NiCloningProcess* cloning);
hknpPhysicsSystemData* hknpPhysicsSystemData_ctor_void(hknpPhysicsSystemData* data);
hknpPhysicsSystemData* ScaleSystem_hknpPhysicsSystemData_hknpPhysicsSystemData_hkSimdFloat32(hknpPhysicsSystemData* destination, hknpPhysicsSystemData* source, const __m128* scale);
}

// src: PC_PDB_2019 0x141d839e0
void bhkPhysicsSystem::CopyMembers(bhkPhysicsSystem* apDest, NiCloningProcess& arCloning)
{
    NiObject_CopyMembers(this, apDest, &arCloning);

    float scale = arCloning.Scale.x;
    if (scale == real_3f800000 || this->spSystemData.val() == nullptr)
    {
        apDest->spSystemData = this->spSystemData;
    }
    else
    {
        hknpPhysicsSystemData* newData = static_cast<hknpPhysicsSystemData*>(hkMemoryRouter::getInstance().heap().blockAlloc(120));
        if (newData != nullptr)
        {
            newData = hknpPhysicsSystemData_ctor_void(newData);
        }

        __m128 scaleVector = _mm_shuffle_ps(_mm_load_ss(&scale), _mm_load_ss(&scale), 0);
        newData = ScaleSystem_hknpPhysicsSystemData_hknpPhysicsSystemData_hkSimdFloat32(newData, this->spSystemData.val(), &scaleVector);
        apDest->spSystemData.setAndDontIncrementRefCount(newData);
    }
}
}   // namespace ns_bhkPhysicsSystem_CopyMembers
