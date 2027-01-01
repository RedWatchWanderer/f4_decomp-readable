// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AITimer.h"
#include "layout/BSTSmartPointer_BSPathingSolution.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"
#include "layout/CombatCoveredPathParameters.h"
#include "layout/NiPointer_CombatAimController.h"
#include "layout/NiPointer_CombatCoverLocation.h"
#include "layout/NiPointer_CombatCoverSearch.h"
#include "layout/NiPointer_CombatCoverSearchResult.h"
#include "layout/NiPointer_CombatPath.h"
#include "layout/NiPointer_CombatSuppressiveFireBehavior.h"

namespace layout {
struct CombatPathT_CombatCoveredPath_CombatPathRequestCovered
{
    char pad00[0x40];
    int eInternalState;   // 0x40
    char pad44[0x4];
    NiPointer_CombatPath spCoveredPath;   // 0x48
    NiPointer_CombatCoverLocation spCoverLocation;   // 0x50
    NiPointer_CombatCoverSearchResult spCoverSearchResult;   // 0x58
    NiPointer_CombatAimController spAimController;   // 0x60
    NiPointer_CombatSuppressiveFireBehavior spSuppressiveFireBehavior;   // 0x68
    AITimer CoverTimer;   // 0x70
    BSTSmartPointer_CombatPathingRequest spRequest;   // 0x78
    NiPointer_CombatCoverSearch spCoverSearch;   // 0x80
    BSTSmartPointer_BSPathingSolution spPath;   // 0x88
    CombatCoveredPathParameters Parameters;   // 0x90
};   // 0xa0
}
