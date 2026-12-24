// Functions of bsmain/BSPortal in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142af4bd0
namespace ns_init_BSPortal_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPortal_ms_RTTI;
extern TypeInfo BSOcclusionPlane_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPortal type by name.  src: STRING "BSPortal"
void init_BSPortal_ms_RTTI()
{
    NiRTTI_ctor(&BSPortal_ms_RTTI, "BSPortal", &BSOcclusionPlane_ms_RTTI);
}
}   // namespace ns_init_BSPortal_ms_RTTI

// @f4 0x142af4bf0
namespace ns_init_BSPortalSharedNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPortalSharedNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPortalSharedNode type by name.  src: STRING "BSPortalSharedNode"
void init_BSPortalSharedNode_ms_RTTI()
{
    NiRTTI_ctor(&BSPortalSharedNode_ms_RTTI, "BSPortalSharedNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BSPortalSharedNode_ms_RTTI
