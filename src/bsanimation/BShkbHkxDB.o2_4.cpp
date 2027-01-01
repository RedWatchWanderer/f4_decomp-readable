// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfbee0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB()
{
}

// @f4 0x142bfbef0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::HktExtensionSC'

extern char HktExtensionSC;
void BSFixedString_dtor(void *object);

void atexit_HktExtensionSC() { BSFixedString_dtor(&HktExtensionSC); }

// @f4 0x142bfbf00
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::HkxExtensionSC'

extern char HkxExtensionSC;
void BSFixedString_dtor(void *object);

void atexit_HkxExtensionSC() { BSFixedString_dtor(&HkxExtensionSC); }

// @f4 0x142bfbf10
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::ProjecthkxDBDataName'

extern char ProjecthkxDBDataName;
void BSFixedString_dtor(void *object);

void atexit_ProjecthkxDBDataName() { BSFixedString_dtor(&ProjecthkxDBDataName); }

// @f4 0x142bfbf20
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::TxtExtensionSC'

extern char TxtExtensionSC;
void BSFixedString_dtor(void *object);

void atexit_TxtExtensionSC() { BSFixedString_dtor(&TxtExtensionSC); }

// @f4 0x142bfbf30
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::hkxDBDataName'

extern char hkxDBDataName;
void BSFixedString_dtor(void *object);

void atexit_hkxDBDataName() { BSFixedString_dtor(&hkxDBDataName); }

// @f4 0x142bfbf40
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<BSAnimationDBData>,32,BSTSingletonImplicit> >::QInst...'

extern char instance_at_8_BShkbHkxDB;
void BSTScatterTableBase_dtor_BSAnimationDBData(void *object);

void atexit_BSTSingletonImplicit_instance_BSAnimationDBData() { BSTScatterTableBase_dtor_BSAnimationDBData(&instance_at_8_BShkbHkxDB); }

// @f4 0x142bfbf50
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::registerProjectDBData'

extern char IBSTCreator_BSAnimationDBData_vftable;
extern void* registerProjectDBData;

void atexit_registerProjectDBData()
{
    registerProjectDBData = &IBSTCreator_BSAnimationDBData_vftable;
}

// @f4 0x142bfbf60
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::registerhkxDBData'

extern char IBSTCreator_BSAnimationDBData_vftable;
extern void* registerhkxDBData;

void atexit_registerhkxDBData()
{
    registerhkxDBData = &IBSTCreator_BSAnimationDBData_vftable;
}
