// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x140d38b40
namespace ns_Main_Run_WindowsMessageLoop {
// The menu mouse cursor (only what this unit uses).
class MenuCursor {
public:
    void GetCursorConstraints(float& afLeft, float& afRight, float& afTop, float& afBottom);

    bool HasCursorConstraints() const {
        return fConstraintLeft != 0.0f || fConstraintRight != 0.0f || fConstraintTop != 0.0f || fConstraintBottom != 0.0f;
    }

    uint8_t aUnknown[0x24];
    int32_t iCursorX;
    int32_t iCursorY;
    uint8_t aUnknown2[0x10];
    float fConstraintLeft;
    float fConstraintRight;
    float fConstraintTop;
    float fConstraintBottom;
    uint32_t uiUnknown4C;
    uint32_t uiShowCount;
    bool bSetCursorPosition;
};

// The renderer's window data (only what this unit uses).
struct RendererWindowData {
    uint8_t aUnknown[0x30];
    HWND hWnd;
};

class Main {
public:
    void Run_WindowsMessageLoop();
};

bool BSInputDeviceManager_IsGamepadConnected(void* apObject);

extern void* BSTSingletonSDMBase_pinstanceS_116;
extern RendererWindowData* appMain_2;
extern bool bBackgroundMouse_G_uValue_str;
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_254;
extern uint32_t BSGraphics_gState_uiScreenWidth;
extern uint32_t BSGraphics_gState_uiScreenHeight;

// Pumps the window messages; while the game window is active, the cursor is kept inside the window.
// src: PC_PDB_2019 0x140d38b40
void Main::Run_WindowsMessageLoop() {
    MSG kMsg;
    memset(&kMsg, 0, sizeof(kMsg));
    HWND hWnd = appMain_2->hWnd;
    bool bClipCursor = !BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_116) && GetActiveWindow() == hWnd && !bBackgroundMouse_G_uValue_str &&
                       (BSTSingletonSDMBase_pinstanceS_254->uiShowCount <= 0 || BSTSingletonSDMBase_pinstanceS_254->HasCursorConstraints());
    RECT kOldClip;
    if (!bBackgroundMouse_G_uValue_str) {
        MenuCursor* pCursor = BSTSingletonSDMBase_pinstanceS_254;
        bool bSetPosition = pCursor->bSetCursorPosition;
        pCursor->bSetCursorPosition = false;
        if (bSetPosition) {
            POINT kPoint;
            kPoint.x = BSTSingletonSDMBase_pinstanceS_254->iCursorX;
            kPoint.y = BSTSingletonSDMBase_pinstanceS_254->iCursorY;
            ClientToScreen(hWnd, &kPoint);
            SetCursorPos(kPoint.x, kPoint.y);
        }
        if (bClipCursor) {
            GetClipCursor(&kOldClip);
            RECT kClip;
            GetWindowRect(hWnd, &kClip);
            MenuCursor* pMenuCursor = BSTSingletonSDMBase_pinstanceS_254;
            if (pMenuCursor->uiShowCount <= 0) {
                float fWidth = (float)BSGraphics_gState_uiScreenWidth;
                kClip.left += (int)(fWidth * 0.25f);
                float fHeight = (float)BSGraphics_gState_uiScreenHeight;
                kClip.top += (int)(fHeight * 0.25f);
                kClip.right += (int)(fWidth * -0.25f);
                kClip.bottom += (int)(fHeight * -0.25f);
            } else if (pMenuCursor->HasCursorConstraints()) {
                float fLeft = 0.0f;
                float fRight = 0.0f;
                float fTop = 0.0f;
                float fBottom = 0.0f;
                pMenuCursor->GetCursorConstraints(fLeft, fRight, fTop, fBottom);
                float fWidth = (float)BSGraphics_gState_uiScreenWidth;
                kClip.left += (int)(fWidth * fLeft);
                float fHeight = (float)BSGraphics_gState_uiScreenHeight;
                kClip.top += (int)(fHeight * fTop);
                kClip.right -= (int)(fWidth * fRight);
                kClip.bottom -= (int)(fHeight * fBottom);
            }
            ClipCursor(&kClip);
        }
    }
    while (PeekMessageA(&kMsg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&kMsg);
        DispatchMessageA(&kMsg);
    }
    if (bClipCursor) {
        ClipCursor(&kOldClip);
    }
}
}   // namespace ns_Main_Run_WindowsMessageLoop
