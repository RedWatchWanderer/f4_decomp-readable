// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfbee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB

// @f4 0x142bfbef0
namespace ns_atexit_HktExtensionSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HktExtensionSC;
void BSFixedString_dtor(void *object);

void atexit_HktExtensionSC() { BSFixedString_dtor(&HktExtensionSC); }
}   // namespace ns_atexit_HktExtensionSC

// @f4 0x142bfbf00
namespace ns_atexit_HkxExtensionSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HkxExtensionSC;
void BSFixedString_dtor(void *object);

void atexit_HkxExtensionSC() { BSFixedString_dtor(&HkxExtensionSC); }
}   // namespace ns_atexit_HkxExtensionSC

// @f4 0x142bfbf10
namespace ns_atexit_ProjecthkxDBDataName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ProjecthkxDBDataName_BShkbHkxDB;
void BSFixedString_dtor(void *object);

void atexit_ProjecthkxDBDataName() { BSFixedString_dtor(&ProjecthkxDBDataName_BShkbHkxDB); }
}   // namespace ns_atexit_ProjecthkxDBDataName

// @f4 0x142bfbf20
namespace ns_atexit_TxtExtensionSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TxtExtensionSC;
void BSFixedString_dtor(void *object);

void atexit_TxtExtensionSC() { BSFixedString_dtor(&TxtExtensionSC); }
}   // namespace ns_atexit_TxtExtensionSC

// @f4 0x142bfbf30
namespace ns_atexit_hkxDBDataName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char hkxDBDataName_BShkbHkxDB;
void BSFixedString_dtor(void *object);

void atexit_hkxDBDataName() { BSFixedString_dtor(&hkxDBDataName_BShkbHkxDB); }
}   // namespace ns_atexit_hkxDBDataName

// @f4 0x142bfbf40
namespace ns_atexit_BSTSingletonImplicit_instance_BShkbHkxDB {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BShkbHkxDB;
void BSTScatterTableBase_dtor_BShkbHkxDB_3(void *object);

void atexit_BSTSingletonImplicit_instance_BShkbHkxDB() { BSTScatterTableBase_dtor_BShkbHkxDB_3(&instance_at_8_BShkbHkxDB); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BShkbHkxDB

// @f4 0x142bfbf50
namespace ns_atexit_registerProjectDBData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSAnimationDBData_vftable;
extern void* registerProjectDBData;

void atexit_registerProjectDBData()
{
    registerProjectDBData = &IBSTCreator_BSAnimationDBData_vftable;
}
}   // namespace ns_atexit_registerProjectDBData

// @f4 0x142bfbf60
namespace ns_atexit_registerhkxDBData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSAnimationDBData_vftable;
extern void* registerhkxDBData;

void atexit_registerhkxDBData()
{
    registerhkxDBData = &IBSTCreator_BSAnimationDBData_vftable;
}
}   // namespace ns_atexit_registerhkxDBData
