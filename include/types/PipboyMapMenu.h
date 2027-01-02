// PipboyMapMenu: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/PipboySubMenu.h"
#include "types/MapMarker.h"
#include "enums/MARKER_TYPE.h"
#include "BSScaleformExternalTexture.h"
#include "Scaleform_GFx_Value.h"

class PipboyObject;
namespace Scaleform { namespace GFx { class Movie; class Value; }}

class PipboyMapMenu : public PipboySubMenu
{
public:
    // virtual functions of this class in vftable order
    virtual ~PipboyMapMenu();
    virtual void UpdateData();
    PipboyMapMenu(Scaleform::GFx::Value &, Scaleform::GFx::Value &);
    void SetMapPageObj(Scaleform::GFx::Value &);
    void ClearMapPageObj();
    bool CheckFastTravel(unsigned int);
    void CheckPlayerMarker();
    void UpdateMarkers(Scaleform::GFx::Value &, MapMarker::MARKER_SCOPE);
    void UpdateTravelLocationMarkers(Scaleform::GFx::Value &, Scaleform::GFx::Movie *);
    void UpdateDoorMarkers(Scaleform::GFx::Value &, Scaleform::GFx::Movie *);
    void UpdateQuestMarkers(Scaleform::GFx::Value &, Scaleform::GFx::Movie *, MapMarker::MARKER_SCOPE);
    void UpdatePlayerMarker(Scaleform::GFx::Value &, Scaleform::GFx::Movie *, MapMarker::MARKER_SCOPE);
    void UpdateCustomMarker(Scaleform::GFx::Value &, Scaleform::GFx::Movie *, MapMarker::MARKER_SCOPE);
    void UpdatePowerArmorMarker(Scaleform::GFx::Value &, Scaleform::GFx::Movie *, MapMarker::MARKER_SCOPE);
    static void UpdateMarker(Scaleform::GFx::Value &, const PipboyObject &, const char *, MARKER_TYPE);
    void InitMapTextures();
    void CheckForMapTexturesLoaded();
    void SetCenteredQuestMarker(unsigned int);
    void SetCenteredMapMarker(unsigned int);
    void GetCenterMarker(bool);
    void ClearPlayerMarker();
    void SetPlayerMarker(float, float);
    void OnLeftStickInput(float, float);
    void OnRightStickInput(float, float);
    BSScaleformExternalTexture WorldMapTexture;   // 0x18
    Scaleform::GFx::Value MapPageObj;   // 0x30
    unsigned int CenteredQuestMarkerID;   // 0x50
    unsigned int CenteredMapMarkerID;   // 0x54
    unsigned int uiQueuedFastTravelId;   // 0x58
    bool bMapTexturesSentToMenu;   // 0x5c
    bool bRequestedDelayedLocalMapRender;   // 0x5d
};   // size 0x60

static_assert(sizeof(PipboyMapMenu) == 0x60, "sizeof(PipboyMapMenu)");
static_assert(offsetof(PipboyMapMenu, WorldMapTexture) == 0x18, "offsetof(PipboyMapMenu, WorldMapTexture)");
static_assert(offsetof(PipboyMapMenu, MapPageObj) == 0x30, "offsetof(PipboyMapMenu, MapPageObj)");
static_assert(offsetof(PipboyMapMenu, CenteredQuestMarkerID) == 0x50, "offsetof(PipboyMapMenu, CenteredQuestMarkerID)");
static_assert(offsetof(PipboyMapMenu, CenteredMapMarkerID) == 0x54, "offsetof(PipboyMapMenu, CenteredMapMarkerID)");
static_assert(offsetof(PipboyMapMenu, uiQueuedFastTravelId) == 0x58, "offsetof(PipboyMapMenu, uiQueuedFastTravelId)");
static_assert(offsetof(PipboyMapMenu, bMapTexturesSentToMenu) == 0x5c, "offsetof(PipboyMapMenu, bMapTexturesSentToMenu)");
static_assert(offsetof(PipboyMapMenu, bRequestedDelayedLocalMapRender) == 0x5d, "offsetof(PipboyMapMenu, bRequestedDelayedLocalMapRender)");
