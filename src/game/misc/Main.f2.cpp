// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <windows.h>
#include "BSTArray.h"
#include "Actor.h"
#include "BSPointerHandle.h"

// @f4 0x140d38b40  game/misc/Main.cpp:10558
namespace ns_Main_Run_WindowsMessageLoop {
// The menu mouse cursor (only what this unit uses).
class MenuCursor {
public:
    void GetCursorConstraints(float& afLeft, float& afRight, float& afTop, float& afBottom);

    bool HasCursorConstraints() const {
        return fLeftConstraintPct != 0.0f || fRightConstraintPct != 0.0f || fTopConstraintPct != 0.0f || fBottomConstraintPct != 0.0f;
    }

    uint8_t aUnknown[0x24];
    int32_t iCursorPosX;
    int32_t iCursorPosY;
    uint8_t aUnknown2[0x10];
    float fLeftConstraintPct;
    float fRightConstraintPct;
    float fTopConstraintPct;
    float fBottomConstraintPct;
    float fGamepadCursorSpeed;
    uint32_t uiRegisteredCursors;
    bool bForceOSCursorPos;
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

extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern RendererWindowData* appMain;
extern bool bBackgroundMouse_G_uValue_str;
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern uint32_t BSGraphics_gState_uiScreenWidth;
extern uint32_t BSGraphics_gState_uiScreenHeight;

// Pumps the window messages; while the game window is active, the cursor is kept inside the window.
// src: PC_PDB_2019 0x140d38b40
void Main::Run_WindowsMessageLoop() {
    MSG msg;
    memset(&msg, 0, sizeof(msg));
    HWND hgameWindow = appMain->hWnd;
    bool bshouldClipCursor = !BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) && GetActiveWindow() == hgameWindow && !bBackgroundMouse_G_uValue_str &&
                       (BSTSingletonSDMBase_pinstanceS_MenuCursor->uiRegisteredCursors <= 0 || BSTSingletonSDMBase_pinstanceS_MenuCursor->HasCursorConstraints());
    RECT rcOldClip;
    if (!bBackgroundMouse_G_uValue_str) {
        MenuCursor* pCursor = BSTSingletonSDMBase_pinstanceS_MenuCursor;
        bool bSetPosition = pCursor->bForceOSCursorPos;
        pCursor->bForceOSCursorPos = false;
        if (bSetPosition) {
            POINT kPoint;
            kPoint.x = BSTSingletonSDMBase_pinstanceS_MenuCursor->iCursorPosX;
            kPoint.y = BSTSingletonSDMBase_pinstanceS_MenuCursor->iCursorPosY;
            ClientToScreen(hgameWindow, &kPoint);
            SetCursorPos(kPoint.x, kPoint.y);
        }
        if (bshouldClipCursor) {
            GetClipCursor(&rcOldClip);
            RECT rcClip;
            GetWindowRect(hgameWindow, &rcClip);
            MenuCursor* pMenuCursor = BSTSingletonSDMBase_pinstanceS_MenuCursor;
            if (pMenuCursor->uiRegisteredCursors <= 0) {
                float fWidth = (float)BSGraphics_gState_uiScreenWidth;
                rcClip.left += (int)(fWidth * 0.25f);
                float fHeight = (float)BSGraphics_gState_uiScreenHeight;
                rcClip.top += (int)(fHeight * 0.25f);
                rcClip.right += (int)(fWidth * -0.25f);
                rcClip.bottom += (int)(fHeight * -0.25f);
            } else if (pMenuCursor->HasCursorConstraints()) {
                float fLeft = 0.0f;
                float frightPct = 0.0f;
                float ftopPct = 0.0f;
                float fBottomPct = 0.0f;
                pMenuCursor->GetCursorConstraints(fLeft, frightPct, ftopPct, fBottomPct);
                float fWidth = (float)BSGraphics_gState_uiScreenWidth;
                rcClip.left += (int)(fWidth * fLeft);
                float fHeight = (float)BSGraphics_gState_uiScreenHeight;
                rcClip.top += (int)(fHeight * ftopPct);
                rcClip.right -= (int)(fWidth * frightPct);
                rcClip.bottom -= (int)(fHeight * fBottomPct);
            }
            ClipCursor(&rcClip);
        }
    }
    while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    if (bshouldClipCursor) {
        ClipCursor(&rcOldClip);
    }
}
}   // namespace ns_Main_Run_WindowsMessageLoop

// @f4 0x140d3a0a0  game/misc/Main.cpp:5332
namespace ns_Main_OnIdle_UpdateSky {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiColor {
  float r, g, b;
  NiColor() : r(0), g(0), b(0) {}
};
struct NiTransform {
  float m_Rotate[3][4];
  NiPoint3 m_Translate;
  float m_fScale;
};
struct NiAVObject {
  char sceneState[0x70];
  NiTransform m_kWorld;
};
struct Sun {
  char skyObject[0x18];
  NiAVObject *spSunGlareNode;
};
namespace NVGodrays {
struct MediumSettings {
  NiColor vScatterAir, vScatterFwd, vScatterBack;
  float fScatterFwdPhase, fScatterBackPhase;
};
struct PostprocessSettings {
  float fIntensity;
};
} // namespace NVGodrays
struct Sky {
  char environment[0x80];
  Sun *pSun;
  void *skyObjects[4];
  NiColor SkyColor[19];
  void Update(float);
  void GetGodraysSettings(NVGodrays::MediumSettings *,
                     NVGodrays::PostprocessSettings *);
};
class TESObjectCELL;
struct TES {
  char grid[0x58];
  TESObjectCELL* pInteriorCell;
  char cellData[0x38];
  Sky *pSky;
};
struct NiCamera {
  bool WorldPtToScreenPt(const NiPoint3 &, float &, float &, float) const;
};
struct SceneGraph {
  char viewState[0x140];
  NiCamera *camera;
};
struct ImageSpaceEffectSunbeams {
  char state[8];
  bool bIsActive;
};
struct EffectList {
  char state[0x10];
  ImageSpaceEffectSunbeams *sunEffect;
};
struct Effects {
  char state[0x18];
  EffectList *effects;
};
struct Main {
  char eventsAndVisibleActors[0x2a];
  bool bFreezeTime;
  char taskHeaps[0x1a5];
  bool bInMenuMode, bInDialog;
  void OnIdle_UpdateSky() const;
};
extern TES *tes_2;
extern SceneGraph *Main_spWorldRoot;
extern Effects *ImageSpaceManager_pInstance;
extern bool ImageSpaceEffectSunbeams_bEnabled;
extern float ImageSpaceEffectSunbeams_fIntensity, Main_fFrameAnimTime;
extern NiPoint2 ImageSpaceEffectSunbeams_SunPos;
extern NiColor ImageSpaceEffectSunbeams_GlareColor;
bool NVGodrays_IsEnabled();
void DrawWorld_SetGodraySettings(const NVGodrays::MediumSettings *,
                   const NVGodrays::PostprocessSettings *);

// src: PC_PDB_2019 0x140d3a0a0
void Main::OnIdle_UpdateSky() const {
  if ((bInMenuMode && !bInDialog) || bFreezeTime || !tes_2 ||
      !tes_2->pSky)
    return;
  ImageSpaceEffectSunbeams *psunbeams = ImageSpaceManager_pInstance->effects->sunEffect;
  if (ImageSpaceEffectSunbeams_bEnabled && !tes_2->pInteriorCell &&
      tes_2->pSky->pSun) {
    NiPoint3 sunpos =
        tes_2->pSky->pSun->spSunGlareNode->m_kWorld.m_Translate;
    NiPoint2 tpos;
    Main_spWorldRoot->camera->WorldPtToScreenPt(sunpos, tpos.x, tpos.y, 0.00001f);
    if (tpos.x >= 0 && tpos.x <= 1 && tpos.y >= 0 && tpos.y <= 1) {
      if (ImageSpaceEffectSunbeams_fIntensity < 1) {
        ImageSpaceEffectSunbeams_fIntensity += 0.05f;
        if (ImageSpaceEffectSunbeams_fIntensity > 1)
          ImageSpaceEffectSunbeams_fIntensity = 1;
      }
      ImageSpaceEffectSunbeams_SunPos = tpos;
      ImageSpaceEffectSunbeams_GlareColor = tes_2->pSky->SkyColor[15];
      psunbeams->bIsActive = true;
    } else {
      if (ImageSpaceEffectSunbeams_fIntensity > 0) {
        ImageSpaceEffectSunbeams_fIntensity -= 0.05f;
        if (ImageSpaceEffectSunbeams_fIntensity < 0)
          ImageSpaceEffectSunbeams_fIntensity = 0;
      }
      if (ImageSpaceEffectSunbeams_fIntensity == 0)
        psunbeams->bIsActive = false;
      else
        psunbeams->bIsActive = true;
    }
  }
  tes_2->pSky->Update(Main_fFrameAnimTime);
  if (NVGodrays_IsEnabled()) {
    NVGodrays::MediumSettings mediumSettings;
    NVGodrays::PostprocessSettings postSettings;
    tes_2->pSky->GetGodraysSettings(&mediumSettings, &postSettings);
    DrawWorld_SetGodraySettings(&mediumSettings, &postSettings);
  }
}
}   // namespace ns_Main_OnIdle_UpdateSky

// @f4 0x140d43060  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BSPointerHandle_Actor {
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned handle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

namespace TupleUtils {
    template <class K, class V>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<K, V>& value, const BSTTuple<K, V>& pivot) const {
            return value.first > pivot.first;
        }
    };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<float, ActorHandle > ActorEntry;
typedef TupleUtils::FirstObjectSortingFunctor<float, ActorHandle > ActorOrder;
static_assert(sizeof(ActorEntry) == sizeof(uint64_t), "Actor entry swap size");

template <>
// src: PC_PDB_2019 0x140d43060
unsigned ArrayPartitionRecursive(BSTArray<ActorEntry, BSTArrayHeapAllocator>& arArray,
                                 const ActorOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ActorEntry& pivot = arArray[aiLowIndex];
    unsigned iright = aiHighIndex;
    while (left < iright) {
        while (left < iright && arFunctor(arArray[iright], pivot))
            --iright;
        while (left < iright && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < iright) {
            ActorEntry& lower = arArray[left];
            ActorEntry& upper = arArray[iright];
            uint64_t temp;
            memcpy(&temp, &lower, sizeof(lower));
            memcpy(&lower, &upper, sizeof(lower));
            memcpy(&upper, &temp, sizeof(upper));
        }
    }
    ActorEntry& first = arArray[aiLowIndex];
    ActorEntry& end = arArray[iright];
    uint64_t temp;
    memcpy(&temp, &first, sizeof(first));
    memcpy(&first, &end, sizeof(first));
    memcpy(&end, &temp, sizeof(end));
    return iright;
}
}   // namespace ns_ArrayPartitionRecursive_BSPointerHandle_Actor

// @f4 0x140d4d240  bsmenu/MenuCursor.h:44
struct MenuCursor_HasCursorConstraints_Struct
{
    uint8_t unk00[0x3c];
    float fLeftConstraintPct;
    float fRightConstraintPct;
    float fTopConstraintPct;
    float fBottomConstraintPct;
};

extern "C" bool MenuCursor_HasCursorConstraints(MenuCursor_HasCursorConstraints_Struct* self)
{
    if (self->fLeftConstraintPct == 0.0f)
    {
        if (self->fRightConstraintPct == 0.0f)
        {
            if (self->fTopConstraintPct == 0.0f)
            {
                if (self->fBottomConstraintPct == 0.0f)
                {
                    return false;
                }
            }
        }
    }
    return true;
}
