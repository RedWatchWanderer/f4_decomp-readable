// The objects of the V.A.T.S. menu's source file, game/interface/menus/VATSMenu.cpp in the original source (src: PDB 1.10.155): the menu's
// registration, its list of targets, one setting and the names of the controls that it asks for.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSREADWRITELOCK_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSINGLETONSDM_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define SUBGRAPHIDENTIFIER_SPECIAL_MEMBERS
#define UI_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AnimationSpeedInformationConstants.h"
#include "BSAttachTechniques.h"
#include "BSPointerHandleManager.h"
#include "BSResourceEntryDB.h"
#include "BSSubGraphDataTypes.h"
#include "BSTArray.inl"
#include "MovementDefines.h"
#include "NewOverloads.h"
#include "Scaleform_Render_Matrix3x4.h"
#include "Setting.h"
#include "UserEventDefines.h"
#include "bhkconvert.h"
#include "types/TMenuFactory.h"
#include "types/VATSMenu.h"
#include "types/VATSMenuPrivate.h"

// @f4 0x142a8c7a0  game/interface/menus/VATSMenu.cpp:121
// @f4 0x142bd1400
SettingT<INISettingCollection> bVATSMovementEvents("bVATSMovementEvents:VATS", false);

namespace VATSMenuPrivate {
char VATSMenuName[] = "VATSMenu";
void StaticUpdate();

// @f4 0x142a8c750  game/interface/menus/VATSMenu.cpp:236
TMenuFactory<VATSMenu, VATSMenuName> VATSMenuFactory(StaticUpdate);

// @f4 0x142a8c720  game/interface/menus/VATSMenu.cpp:329
// @f4 0x142bd1320
BSTArray<PotentialVATSTarget, BSTArrayHeapAllocator> PotentialTargets;
}

// The names of the controls. Each definition makes the function and the one that gives its string back at the end.

// @f4 0x140be7ad0  bsdevices/UserEventDefines.h:103
// @f4 0x142bd12a0
DEFINE_USER_EVENT(ApplyCritical)

// @f4 0x140be7c20  bsdevices/UserEventDefines.h:109
// @f4 0x142bd12c0
DEFINE_USER_EVENT(ChangePart)

// @f4 0x140be7c80  bsdevices/UserEventDefines.h:110
// @f4 0x142bd12d0
DEFINE_USER_EVENT(Click)

// @f4 0x140be7d00  bsdevices/UserEventDefines.h:117
// @f4 0x142bd12e0
DEFINE_USER_EVENT(Cursor)

// @f4 0x140be7db0  bsdevices/UserEventDefines.h:143
// @f4 0x142bd12f0
DEFINE_USER_EVENT(NextPart)

// @f4 0x140be7e10  bsdevices/UserEventDefines.h:145
// @f4 0x142bd1300
DEFINE_USER_EVENT(NextTarget)

// @f4 0x140be7ec0  bsdevices/UserEventDefines.h:149
// @f4 0x142bd1310
DEFINE_USER_EVENT(Pick)

// @f4 0x140be7f20  bsdevices/UserEventDefines.h:155
// @f4 0x142bd13e0
DEFINE_USER_EVENT(PrevPart)

// @f4 0x140be7f80  bsdevices/UserEventDefines.h:157
// @f4 0x142bd13f0
DEFINE_USER_EVENT(PrevTarget)

// This file's own copies of functions that the compiler makes from the shared headers

// @f4 0x142a8c5b0  bsmain/bspointerhandlemanager.h:615
// @f4 0x142a8c5e0  bsmain/bspointerhandlemanager.h:614
// @f4 0x142bd11c0
template class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >;

// @f4 0x142a8c640  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd1220
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::HandleType, 16384>;

// @f4 0x142a8c650  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd1230
template struct BSResource::StreamerTraits<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::HandleType, 64>;

// @f4 0x142a8c660  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd1240
template struct BSResource::StreamerTraits<BSResource::EntryDB<BShkbHkxDB::DBTraits>::HandleType, 1024>;

// @f4 0x142a8c670  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd1250
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>::HandleType, 8192>;

// @f4 0x142a8c680  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd1260
template struct BSResource::StreamerTraits<BSResource::EntryDB<LipSynchAnimDB::DBTraits>::HandleType, 64>;

// @f4 0x142a8c690  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd1270
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>::HandleType, 64>;

// @f4 0x142a8c6a0  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd1280
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSModelDB::DBTraits>::HandleType, 4096>;

// @f4 0x142a8c6b0  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd1290
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSTextureDB::DBTraits>::HandleType, 1024>;

// @f4 0x142a8c5f0  bscore/bstsingleton.h:138
template class Scaleform::Render::Matrix3x4<float>;

// Start-up functions of the constants in the shared headers, and those of the map in BSAttachTechniques.h
// @f4 0x142a8c6d0  bscore/bscoremath.h:47
// @f4 0x142a8c6f0  bscore/bscoremath.h:44
// @f4 0x142a8c710  bsanimation/BSSubGraphDataTypes.h:71
// @f4 0x142a8c800  bshavok/bhkconvert.h:58
// @f4 0x142a8c820  bspathfinding/MovementDefines.h:247
// @f4 0x142a8c860  bspathfinding/MovementDefines.h:205
// @f4 0x142a8c880  bspathfinding/MovementDefines.h:208
// @f4 0x142a8d3c0  bshavok/bhkconvert.h:61
// @f4 0x142a8d3f0  bshavok/bhkconvert.h:55
// @f4 0x142a8c6c0  bsmain/BSAttachTechniques.h:86
// @f4 0x142bd12b0
// @f4 0x142a8c840  bsanimation/AnimationSpeedInformation.h:148
