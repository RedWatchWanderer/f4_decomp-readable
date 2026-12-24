// Functions of shared/ai/PackageDataFollow in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140723550
namespace ns_TESFollowPackageData_dtor {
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

// src: RTTI (TESFollowPackageData)
class TESFollowPackageData : public TESPackageData {
public:
    virtual ~TESFollowPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESFollowPackageData vtable, then the TESPackageData base's)
TESFollowPackageData::~TESFollowPackageData()
{
    delete owned;
}
}   // namespace ns_TESFollowPackageData_dtor
