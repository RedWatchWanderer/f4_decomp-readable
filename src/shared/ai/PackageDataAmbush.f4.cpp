// Functions of shared/ai/PackageDataAmbush in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14071fa40
namespace ns_TESAmbushPackageData_dtor {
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

// src: RTTI (TESAmbushPackageData)
class TESAmbushPackageData : public TESPackageData {
public:
    virtual ~TESAmbushPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESAmbushPackageData vtable, then the TESPackageData base's)
TESAmbushPackageData::~TESAmbushPackageData()
{
    delete owned;
}
}   // namespace ns_TESAmbushPackageData_dtor
