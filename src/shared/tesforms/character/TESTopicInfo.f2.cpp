// Functions of shared/tesforms/character/TESTopicInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140623580  shared/tesforms/character/TESTopicInfo.cpp:1963
class TESTopicInfo;
class PlayerCharacter;

extern "C" PlayerCharacter* pPlayer_2;

class PlayerCharacter
{
public:
    void AddSayOnceTopicInfo(const TESTopicInfo* apInfo);
};

struct TESTopic
{
    uint8_t pad00[0x30];
    uint8_t m_Data_cFlags;
};

class TESGlobal;
class TESTopicInfo
{
public:
    virtual ~TESTopicInfo();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void SetChangeFlag(uint32_t auiFlag);

    uint8_t pad08[0x18];
    TESTopic* pParentTopic;
    TESGlobal* pResetGlobal;
    uint8_t pad30[0x13];
    uint8_t bSaidOnce;
    union
    {
        uint16_t usFlags;
        struct
        {
            uint8_t ucFlagsLow;
            uint8_t ucFlagsHigh;
        };
    };
    uint16_t m_Data_usTimeUntilReset;

    TESTopicInfo* GetParentInfoGroup() const;
    void SetChildInfoSaid(const TESTopicInfo& arChild);
    void SetAllSaidTrackingData();
};

// src: PC_PDB_2019 0x140623580
void TESTopicInfo::SetAllSaidTrackingData()
{
    if (pParentTopic->m_Data_cFlags & 1) {
        usFlags |= 0x8000;
    }

    if ((static_cast<uint8_t>(usFlags >> 4) & 1) == 0) {
        bSaidOnce = 1;
        SetChangeFlag(0x80000000);
    }

    if (static_cast<float>(m_Data_usTimeUntilReset) * (1.0f / 65535.0f) != 0.0f || pResetGlobal != 0) {
        pPlayer_2->AddSayOnceTopicInfo(this);
    }

    TESTopicInfo* pparentgroup = GetParentInfoGroup();
    if (pparentgroup) {
        if ((static_cast<uint8_t>(~(pparentgroup->usFlags >> 11)) & 1) != 0) {
            pparentgroup->SetChildInfoSaid(*this);
        }
        if ((pparentgroup->ucFlagsHigh & 1) != 0) {
            pparentgroup->SetAllSaidTrackingData();
        }
    }
}
