// Functions of shared/ai/PackageDataUseWeapon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "types/PackageLocation.h"

// @f4 0x1407241c0  shared/ai/PackageDataUseWeapon.cpp:116

class PackageTarget;
void PackageTarget_dtor(PackageTarget* data);


// Package data base.  src: RTTI
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// Package data of the use-weapon procedure.  src: RTTI
class TESUseWeaponPackageData : public TESPackageData {
public:
    virtual ~TESUseWeaponPackageData();

    PackageTarget* pAttackTarget;
    PackageLocation* pTargetLocation;
};

TESUseWeaponPackageData::~TESUseWeaponPackageData() {
    if (PackageTarget* data = pAttackTarget) {
        PackageTarget_dtor(data);
        MemoryManager::Instance().Deallocate(data, false);
    }
    pAttackTarget = 0;
    delete pTargetLocation;
    pTargetLocation = 0;
}
