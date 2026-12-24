// Functions of shared/havok/BGSConveyorBelt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1400590e0
namespace ns_BGSConveyorBelt_ConveyorBelt_Remove {
class hknpLinearSurfaceVelocity : public hkReferencedObject {};

class TESObjectREFR;
struct ReferenceVTable {
    void* slotsBeforeGet3D[140];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};
class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->Get3D(this); }
private:
    const ReferenceVTable* vtable;
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : object(0), boneIndex(-1) {}
    ~BSFlattenedBoneRef() { if (object) object->DecRefCount(); }
    NiAVObject* object;
    int boneIndex;
};

class BSFlattenedBoneTree {
public:
    static bool GetBoneByName(NiAVObject*, const BSFixedString&, BSFlattenedBoneRef&);
};

namespace BGSConveyorBelt {
enum Errors { Success = 1, NoSurfaceVelocity = 5 };
class ConveyorBelt {
public:
    Errors Remove(TESObjectREFR& arReference);
private:
    unsigned char initAction[16];
    hkRefPtr<hknpLinearSurfaceVelocity> spSurfVel;
    BSFixedString Target;
    hkVector4f LinVelLS;
    bool On, Reverse;
};
}

// BSVisit::TraverseScenegraphNPCollision specialized for Remove's visitor.
struct ClearSurfaceVelocity { BGSConveyorBelt::ConveyorBelt* belt; };
namespace BSVisit { enum BSVisitControl : int; }
extern "C" BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_1365669b(NiAVObject*, const ClearSurfaceVelocity&);

// src: PC_PDB_2019 0x1400590e0
BGSConveyorBelt::Errors BGSConveyorBelt::ConveyorBelt::Remove(TESObjectREFR& arReference)
{
    // Q14: Keep one result through the surface-velocity cleanup.
    Errors result = NoSurfaceVelocity;
    if (spSurfVel) {
        if (NiAVObject* root = arReference.Get3D()) {
            BSFlattenedBoneRef refData;
            if (BSFlattenedBoneTree::GetBoneByName(root, Target, refData)) {
                ClearSurfaceVelocity visitor = { this };
                BSVisit_TraverseScenegraphNPCollision_lambda_1365669b(refData.object, visitor);
            }
        }
        spSurfVel = 0;
        result = Success;
    }
    return result;
}
}   // namespace ns_BGSConveyorBelt_ConveyorBelt_Remove
