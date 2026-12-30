// HUDMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/GameMenuBase.h"
#include "types/HUDModeType.h"
#include "types/UserEventEnabledEvent.h"

class HUDData;
class HUDModeType;
struct RequestHUDModesEvent;
class UIMessage;
class UserEventEnabledEvent;

class HUDMenu : public GameMenuBase, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<RequestHUDModesEvent>
{
public:
    virtual ~HUDMenu();
    virtual int ProcessMessage(UIMessage &);
    void UpdateHUD();
    bool OnHUDMessage(const HUDData &);
    void OnHUDMessage_SetMode(const HUDData &);
    virtual int ProcessEvent(const UserEventEnabledEvent &, BSTEventSource<UserEventEnabledEvent> *);
    virtual int ProcessEvent(const RequestHUDModesEvent &, BSTEventSource<RequestHUDModesEvent> *);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void MapCodeObjectFunctions();
    void InitializeHUD();
    void UpdateHUDOpacity();
    bool CheckHudMode(const HUDModeType &);
    void OnHUDModeChanged();
    void SetHUDColor();

    __declspec(align(8)) uint8_t HUDObjectsA[0x110];   // BSTSmallArray<std::unique_ptr<HUDComponentBase,std::default_delete<HUDComponentBase> >,32>, 0xf0
    BSTArray<HUDModeType,BSTArrayHeapAllocator> HUDModesA;   // 0x200
    int eHUDShowMenuState;   // 0x218
};   // 0x220
