// PipboyPlayerInfoData: class
// src: PDB 1.10.155 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "enums/BSEventNotifyControl.h"
#include "shared/PipboyDataGroup.h"

class PipboyObject;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
namespace PlayerCharacterQuestEvent { struct Event; }
namespace PlayerDifficultySettingChanged { struct Event; }

class PipboyPlayerInfoData : public PipboyDataGroup,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public BSTEventSink<ActorEquipManagerEvent::Event>,
    public BSTEventSink<LevelIncrease::Event>,
    public BSTEventSink<PerkPointIncreaseEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSink<HourPassed::Event>,
    public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
    public BSTEventSink<PlayerUpdateEvent>,
    public BSTEventSink<BGSInventoryItemEvent::Event>,
    public BSTEventSink<PlayerActiveEffectChanged::Event>,
    public BSTEventSink<PlayerCharacterQuestEvent::Event>,
    public BSTEventSink<PlayerDifficultySettingChanged::Event>
{
public:
    static const BSFixedString CurrentHealthKeySC;
    static const BSFixedString MaxHealthKeySC;
    static const BSFixedString InventoryEncumbranceKeySC;
    static const BSFixedString MaxInventoryEncumbranceKeySC;
    static const BSFixedString GoldKeySC;
    static const BSFixedString PerkPointsKeySC;
    static const BSFixedString ActionPointKeySC;
    static const BSFixedString MaxActionPointKeySC;
    static const BSFixedString LevelKeySC;
    static const BSFixedString ExperiencePercentKeySC;
    static const BSFixedString PlayerNameKeySC;
    static const BSFixedString DateMonthKeySC;
    static const BSFixedString DateDayKeySC;
    static const BSFixedString DateYearKeySC;
    static const BSFixedString TimeHourKeySC;
    static const BSFixedString TotalDamageKeySC;
    static const BSFixedString TotalResistKeySC;
    static const BSFixedString SlotResistKeySC;
    static const BSFixedString TypeKeySC;
    static const BSFixedString ValueKeySC;
    static const BSFixedString CurrentHPGainKeySC;

    virtual ~PipboyPlayerInfoData();
    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();
    virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent&, BSTEventSource<ActorValueEvents::ActorValueChangedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event&, BSTEventSource<BGSInventoryListEvent::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const ActorEquipManagerEvent::Event&, BSTEventSource<ActorEquipManagerEvent::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const LevelIncrease::Event&, BSTEventSource<LevelIncrease::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const PerkPointIncreaseEvent&, BSTEventSource<PerkPointIncreaseEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent&, BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const HourPassed::Event&, BSTEventSource<HourPassed::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const SPECIALMenuEvent::NameChangedEvent&, BSTEventSource<SPECIALMenuEvent::NameChangedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const PlayerUpdateEvent&, BSTEventSource<PlayerUpdateEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event&, BSTEventSource<BGSInventoryItemEvent::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event&, BSTEventSource<PlayerActiveEffectChanged::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const PlayerCharacterQuestEvent::Event&, BSTEventSource<PlayerCharacterQuestEvent::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const PlayerDifficultySettingChanged::Event&, BSTEventSource<PlayerDifficultySettingChanged::Event>*);

    const PipboyObject& QDataObject() const;

    PipboyObject& rPlayerInfoObject;   // 0x100
};
