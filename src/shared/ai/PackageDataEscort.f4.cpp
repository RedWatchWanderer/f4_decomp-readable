// Functions of shared/ai/PackageDataEscort in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140723190
namespace ns_TESEscortPackageData_dtor {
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

// src: RTTI (TESEscortPackageData)
class TESEscortPackageData : public TESPackageData {
public:
    virtual ~TESEscortPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESEscortPackageData vtable, then the TESPackageData base's)
TESEscortPackageData::~TESEscortPackageData()
{
    delete owned;
}
}   // namespace ns_TESEscortPackageData_dtor
