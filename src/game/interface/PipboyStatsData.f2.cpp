// Functions of game/interface/PipboyStatsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140c41300  game/interface/PipboyStatsData.cpp:368
class ActorValueInfo;
struct Owner;

class BSFixedString {
public:
    const char* pData;
};

class ActorValueOwner {
public:
    virtual void v0();
    virtual float GetActorValue(const ActorValueInfo& akInfo);
};

struct Player {
    char pad[0x58];
    ActorValueOwner avOwner;
};

class PipboyValue {
public:
    virtual void v0();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void OnValueChanged();
    char pad08[0x10];
    float value;
};

extern const char* PipboyStatsData_DefaultConditionKeySC;
extern Player* pPlayer_2;

void* ScatterTableFindValue(Owner* owner, const uint64_t& key);

class PipboyStatsData {
public:
    char pad[0xc8];
    Owner* rPlayerStatsObject;

private:
    void UpdateEntry(const ActorValueInfo& arActorValue);
    const BSFixedString& GetKeyByActorValue(const ActorValueInfo& arActorValue);
};

// src: PC_PDB_2019 0x140c41300
void PipboyStatsData::UpdateEntry(const ActorValueInfo& arActorValue)
{
    const BSFixedString& key = GetKeyByActorValue(arActorValue);
    if (key.pData != PipboyStatsData_DefaultConditionKeySC) {
        float fValue = pPlayer_2->avOwner.GetActorValue(arActorValue);
        PipboyValue* member = (PipboyValue*)ScatterTableFindValue(rPlayerStatsObject, *(const uint64_t*)&key);
        if (member->value != fValue) {
            member->value = fValue;
            member->OnValueChanged();
        }
    }
}
