// UserEventDefines.h: the names of the controls as strings, one function per name (bsdevices/UserEventDefines.h).
// src: PDB 1.10.155 (names and order); in the game every string is the name of its function without the Q.
//
// A source file that defines one of these functions writes, for example,
//     DEFINE_USER_EVENT(Click)
// and #define BSFIXEDSTRING_SPECIAL_MEMBERS before its first #include. The function makes its string at the first call.
#pragma once
#include "BSFixedString.h"

#define DEFINE_USER_EVENT(Name)                  \
    const BSFixedString& UserEvents::Q##Name()   \
    {                                            \
        static BSFixedString Name##Str(#Name);   \
        return Name##Str;                        \
    }

namespace UserEvents {
const BSFixedString& QAccept();
const BSFixedString& QActivate();
const BSFixedString& QAlternateControlsKey();
const BSFixedString& QApplyCritical();
const BSFixedString& QAutoMove();
const BSFixedString& QBack();
const BSFixedString& QCameraPath();
const BSFixedString& QCancel();
const BSFixedString& QChangePart();
const BSFixedString& QClick();
const BSFixedString& QCloseMenu();
const BSFixedString& QConsole();
const BSFixedString& QConsoleToggles();
const BSFixedString& QCursor();
const BSFixedString& QDown();
const BSFixedString& QDualAttack();
const BSFixedString& QForceRelease();
const BSFixedString& QForward();
const BSFixedString& QJump();
const BSFixedString& QLand();
const BSFixedString& QLeft();
const BSFixedString& QLeftStick();
const BSFixedString& QLook();
const BSFixedString& QLShoulder();
const BSFixedString& QLTrigger();
const BSFixedString& QL3();
const BSFixedString& QMelee();
const BSFixedString& QMove();
const BSFixedString& QMultiActivateA();
const BSFixedString& QMultiActivateB();
const BSFixedString& QMultiActivateX();
const BSFixedString& QMultiActivateY();
const BSFixedString& QNextPage();
const BSFixedString& QNextPart();
const BSFixedString& QNextTarget();
const BSFixedString& QPageDown();
const BSFixedString& QPageUp();
const BSFixedString& QPause();
const BSFixedString& QPick();
const BSFixedString& QPickNext();
const BSFixedString& QPickPrevious();
const BSFixedString& QPipboy();
const BSFixedString& QPrevPage();
const BSFixedString& QPrevPart();
const BSFixedString& QPrevTarget();
const BSFixedString& QPrimaryAttack();
const BSFixedString& QQuickContainerDown();
const BSFixedString& QQuickContainerUp();
const BSFixedString& QQCOpenTransferMenu();
const BSFixedString& QQCTakeItem();
const BSFixedString& QQuickContainerPerk();
const BSFixedString& QQuickData();
const BSFixedString& QQuickInventory();
const BSFixedString& QQuickkeys();
const BSFixedString& QQuickkeyUp();
const BSFixedString& QQuickkeyDown();
const BSFixedString& QQuickkeyLeft();
const BSFixedString& QQuickkeyRight();
const BSFixedString& QQuickkey1();
const BSFixedString& QQuickkey2();
const BSFixedString& QQuickkey3();
const BSFixedString& QQuickkey4();
const BSFixedString& QQuickkey5();
const BSFixedString& QQuickkey6();
const BSFixedString& QQuickkey7();
const BSFixedString& QQuickkey8();
const BSFixedString& QQuickkey9();
const BSFixedString& QQuickkey10();
const BSFixedString& QQuickkey11();
const BSFixedString& QQuickkey12();
const BSFixedString& QQuickload();
const BSFixedString& QQuickMap();
const BSFixedString& QQuickRadio();
const BSFixedString& QQuicksave();
const BSFixedString& QQuickStats();
const BSFixedString& QReadyWeapon();
const BSFixedString& QRight();
const BSFixedString& QRightStick();
const BSFixedString& QRotateLeft();
const BSFixedString& QRotateRight();
const BSFixedString& QRShoulder();
const BSFixedString& QRTrigger();
const BSFixedString& QR3();
const BSFixedString& QRun();
const BSFixedString& QScreenshot();
const BSFixedString& QSecondaryActivate();
const BSFixedString& QSecondaryAttack();
const BSFixedString& QSelect();
const BSFixedString& QSneak();
const BSFixedString& QSpecialActivate();
const BSFixedString& QSprint();
const BSFixedString& QSteady();
const BSFixedString& QStrafeLeft();
const BSFixedString& QStrafeRight();
const BSFixedString& QToggleAlwaysRun();
const BSFixedString& QTogglePOV();
const BSFixedString& QUp();
const BSFixedString& QVATS();
const BSFixedString& QXButton();
const BSFixedString& QYButton();
const BSFixedString& QZoomIn();
const BSFixedString& QZoomOut();
const BSFixedString& QKeyDown();
const BSFixedString& QKeyLeft();
const BSFixedString& QKeyRight();
const BSFixedString& QKeyUp();
}
