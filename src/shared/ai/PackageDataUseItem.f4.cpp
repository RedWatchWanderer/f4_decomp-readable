// Functions of shared/ai/PackageDataUseItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140723c40
namespace ns_TESUseItemPackageData_dtor {
// An object a package data owns and deletes through its virtual destructor.  src: reasoned
class PackageDataOwnedObject {
public:
    virtual ~PackageDataOwnedObject();
};

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESUseItemPackageData)
class TESUseItemPackageData : public TESPackageData {
public:
    virtual ~TESUseItemPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESUseItemPackageData vtable, then the TESPackageData base's)
TESUseItemPackageData::~TESUseItemPackageData()
{
    delete owned;
}
}   // namespace ns_TESUseItemPackageData_dtor
