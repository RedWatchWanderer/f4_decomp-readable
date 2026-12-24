#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
#include "hkPlanarPrelude.h"
struct _Emit_0x141f1aa30 : hkcdPlanarGeometryPredicates {
    typedef void (*Fn)(const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, hkVector4dComparison&, hkVector4dComparison&);
    static Fn get() { return &hkcdPlanarGeometryPredicates::computeExactDet4; }
};
void (* const _p_0x141f1aa30)(const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, const hkcdPlanarGeometryPrimitives::Plane&, hkVector4dComparison&, hkVector4dComparison&) = _Emit_0x141f1aa30::get();
